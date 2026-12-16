# Lab 09: Architetture a eventi (Observer e FSM asincrone)

## 1. Il quadro generale

Nei lab precedenti il controllo era **a polling**: il `loop()` (o lo scheduler cooperativo) interroga continuamente i sensori ("il bottone è premuto?"). Qui si passa a un'architettura **a eventi**: è il dispositivo stesso a segnalare che è successo qualcosa, tramite un **interrupt**.

| | Polling (lab precedenti) | Event-driven (questo lab) |
|---|---|---|
| Chi si accorge del cambiamento | il codice, controllando di continuo | l'hardware, tramite interrupt |
| Rischio | perdere eventi brevi tra un controllo e l'altro | race condition tra ISR e codice normale |
| CPU | sempre occupata a controllare | lavora solo quando arriva un evento |

Due approcci, in ordine:
1. **`pattern-observer-example`**: pattern Observer. Il bottone notifica direttamente i suoi listener **dentro l'ISR**.
2. **`button-led-async-fsm`**: FSM asincrona. Il bottone mette l'evento in una **coda**, e la FSM lo elabora dopo, nel `loop()` (architettura a **event loop**).

Entrambi usano la libreria **EnableInterrupt** (da installare dal Library Manager).

## 2. Interrupt e pin sull'Arduino Uno

- Sull'Uno solo i **pin 2 e 3** hanno un interrupt esterno dedicato (`attachInterrupt`).
- Gli esempi usano i **pin 4 e 5**: per questo serve **EnableInterrupt**, che sfrutta i *pin change interrupt* (PCINT) disponibili su tutti i pin.
- `enableInterrupt(pin, isr, CHANGE)`: l'ISR scatta su **entrambi i fronti** (pressione e rilascio).
- I bottoni sono configurati con `INPUT` e `isPressed()` ritorna `digitalRead(pin) == HIGH`: serve una **resistenza di pull-down** esterna (premuto = HIGH).

## 3. Il problema: un'ISR non può essere un metodo

Un'ISR deve essere una funzione `void f()` **senza parametri**. Un metodo di istanza non va bene, perché ha bisogno di `this`. Quindi come si fa a sapere **quale oggetto** `Button` ha generato l'interrupt?

Soluzione: l'**`InterruptDispatcher`** (singleton globale `interruptDispatcher`).

```
 pin 4 cambia
     │
     ▼
 notifyInterrupt_4()          (static, è l'ISR vera)
     │
     ▼
 interruptDispatcher.notifyInterrupt(4)
     │
     ▼
 sourceRegisteredOnPin[4]->notifyInterrupt(4)   (metodo virtuale dell'oggetto)
```

- Ci sono **14 funzioni statiche** `notifyInterrupt_0 … _13`, una per pin: sono dei "trampolini" che aggiungono il numero del pin.
- `bind(pin, src)` salva l'oggetto nella tabella `sourceRegisteredOnPin[pin]` e registra l'ISR giusta con `enableInterrupt`.
- `EventSource::bindInterrupt(pin)` è il modo con cui un oggetto si registra.

Confronto: su ESP32 (lab 10) `attachInterruptArg` passa direttamente un `void*` all'ISR, e tutto questo meccanismo non serve.

## 4. `pattern-observer-example`: pattern Observer

### Le classi

| Classe | Ruolo |
|---|---|
| `EventSource` | base astratta: ha `notifyInterrupt(pin)` (chiamato dal dispatcher) e `bindInterrupt(pin)` |
| `Button` | interfaccia: `isPressed()` |
| `ButtonListener` | interfaccia dell'**osservatore**: `notifyButtonPressed()`, `notifyButtonReleased()` |
| `AbstractButton` | è sia `EventSource` sia `Button`; tiene un array di massimo **5 listener** (`addListener`) |
| `ButtonImpl` | implementazione concreta: legge il pin, fa il debouncing e notifica i listener |

### Cosa succede quando premi

`ButtonImpl::notifyInterrupt`:
1. **Debouncing**: se sono passati meno di 30 ms dall'ultimo evento, lo ignora.
2. Legge lo stato del pin: se HIGH chiama `notifyButtonPressed()` su tutti i listener, altrimenti `notifyButtonReleased()`.

### Lo sketch

- Due bottoni (pin 4 e 5) e **un solo listener** registrato su entrambi.
- `MyListener` incrementa `count` sia alla pressione sia al rilascio.
- `loop()` stampa continuamente il conteggio.

### Punto chiave: i listener girano **dentro l'ISR**

Tutta la catena (dispatcher → bottone → listener) viene eseguita in contesto di interrupt. Conseguenze:
- il codice dei listener deve essere **breve** (niente `Serial`, niente `delay`);
- `count` è condiviso tra ISR e `loop()`, quindi:
  - è **`volatile`**, così il compilatore lo rilegge sempre dalla memoria;
  - `getCount()` lo legge tra `noInterrupts()` e `interrupts()`. Su AVR un `int` è 16 bit: la lettura richiede **due istruzioni**, e un interrupt nel mezzo darebbe un valore "misto" (metà vecchio e metà nuovo).

## 5. `button-led-async-fsm`: FSM asincrona con coda di eventi

L'idea: l'ISR **non fa il lavoro**, crea solo un evento e lo mette in coda. Il lavoro lo fa il `loop()`, fuori dall'interrupt.

```
 ISR (bottone)                         loop()
 ─────────────                         ──────
 new ButtonPressed(this)               checkEvents()
        │                                   │
        ▼                                   ▼
 generateEvent(ev) ──► EventQueue ──► dequeue ──► handleEvent(ev) ──► delete ev
                     (enqueue)
```

### Le classi (`async_fsm.h`)

| Classe | Ruolo |
|---|---|
| `Event` | un evento con un **tipo** intero (`getType()`) |
| `Observer` | chi riceve eventi: `notifyEvent(ev)` |
| `EventSource` | chi genera eventi: ha **un solo** observer (`registerObserver`) e lo notifica con `generateEvent(ev)` |
| `EventQueue` | coda circolare di 20 puntatori a `Event` (`head`, `tail`, modulo `MAX_EVQUEUE_SIZE`) |
| `AsyncFSM` | base astratta delle FSM: è un `Observer`, ha una coda; `notifyEvent` **accoda**, `checkEvents` **estrae ed elabora**; le sottoclassi implementano `handleEvent` |

Gli eventi concreti sono in `Button.h`: `ButtonPressed` (tipo 1) e `ButtonReleased` (tipo 2), entrambi con un puntatore al bottone sorgente (`getSource()`).

### `checkEvents()`

```cpp
noInterrupts();
bool isEmpty = eventQueue.isEmpty();
interrupts();
if (!isEmpty){
  noInterrupts();
  Event* ev = eventQueue.dequeue();
  interrupts();
  if (ev != NULL){ handleEvent(ev); delete ev; }
}
```

- Accesso alla coda protetto con `noInterrupts()`, perché l'ISR la modifica (`enqueue`).
- `handleEvent` invece gira **con gli interrupt abilitati**: può essere lungo e usare `Serial`.
- Elabora **un evento per chiamata** di `loop()`.
- L'evento è stato creato con `new` nell'ISR, quindi va liberato con `delete` dopo l'uso.

### La FSM dello sketch

```
        BUTTON_PRESSED
   ┌──────────────────────►┐
  OFF                      ON
   ◄──────────────────────┘
        BUTTON_RELEASED
```

- `OFF` + pressione → accende il LED (pin 13), incrementa `count`, va in `ON`.
- `ON` + rilascio → spegne il LED, incrementa `count`, va in `OFF`.
- Eventi non previsti nello stato corrente vengono **ignorati** (es. due pressioni di fila).
- Il costruttore si registra come observer del bottone (`button->registerObserver(this)`).
- `Led`/`Light` e `Console` sono le stesse astrazioni dei lab sulla OOP.

### Observer vs FSM asincrona

| | Observer | Async FSM |
|---|---|---|
| Dove gira la logica | nell'ISR | nel `loop()` |
| Listener per sorgente | fino a 5 | 1 |
| Comunicazione | chiamata diretta | coda di eventi |
| Logica lunga (`Serial`, calcoli) | no | sì |
| Ordine degli eventi | immediato | FIFO, conservato |

## 6. Note e problemi nel codice

- **Maiuscole negli `#include`**: lo sketch fa `#include "buttonImpl.h"` e `"led.h"`, ma i file sono `ButtonImpl.h` e `Led.h`. Su Windows/macOS compila, **su Linux no** (filesystem case-sensitive).
- **`NUM_PINS` è 13** ma il costruttore del dispatcher scrive `notifyFunctions[13]`: accesso **fuori dall'array** (indici validi 0–12).
- **Coda piena**: `enqueue` non controlla se c'è spazio. Con 20 eventi non elaborati `tail` raggiunge `head` e la coda sembra **vuota**: si perdono tutti gli eventi.
- **`new` dentro l'ISR**: allocare memoria dinamica in un interrupt è rischioso (heap minuscolo da 2 KB, malloc non rientrante se il `loop()` sta già allocando).
- **`observer` non inizializzato**: `bindInterrupt` viene chiamato nel costruttore del bottone, prima di `registerObserver`. Un interrupt in quel momento userebbe un puntatore casuale (il controllo `!= NULL` non basta, perché non vale NULL).
- **`lastEventTime`** è `int` nell'esempio Observer: `millis()` è `unsigned long`, quindi dopo ~32 s il valore va in overflow. Nell'esempio FSM è `long`, va meglio.
- **`Serial.print("")` "bug/race fix"**: workaround lasciato nel codice originale senza spiegazione. Non stampa nulla, e chiamare `Serial` dentro un'ISR in generale andrebbe evitato.

## 7. Come provare

1. Installa **EnableInterrupt** dal Library Manager.
2. **Observer**: bottoni (con pull-down) sui pin 4 e 5, monitor seriale a **9600**. Ogni pressione e ogni rilascio aumentano il contatore di 1.
3. **Async FSM**: bottone sul pin 4, LED sul pin 13 (o quello integrato). Il LED resta acceso finché tieni premuto; sul seriale vedi `ON`/`OFF` e il conteggio.

## 8. Riepilogo

| Esempio | Idea | Dove gira la logica |
|---|---|---|
| `pattern-observer-example` | il bottone notifica direttamente i listener registrati | nell'ISR |
| `button-led-async-fsm` | il bottone produce eventi in coda, una FSM li consuma | nel `loop()` (event loop) |
| `InterruptDispatcher` (entrambi) | collega l'ISR di un pin all'oggetto giusto | nell'ISR |
