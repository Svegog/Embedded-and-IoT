# Lab 10: ESP32-S3 e FreeRTOS, confronto con Arduino

## 1. Hardware

| | Arduino Uno (ATmega328P) | ESP32-S3 (DevKitC-1) |
|---|---|---|
| CPU | 8 bit AVR, 1 core, 16 MHz | 32 bit Xtensa LX7, **2 core**, fino a 240 MHz |
| RAM | 2 KB | 512 KB di SRAM (più PSRAM su alcuni modelli) |
| Tensione logica | 5 V | **3.3 V** (i pin non reggono i 5 V) |
| Connettività | nessuna | **Wi-Fi e Bluetooth LE** integrati |
| Sistema operativo | nessuno (bare metal) | **FreeRTOS** sotto il core Arduino |

Il chip e la scheda sono tre livelli diversi:
- **SoC** (ESP32-S3): il chip vero e proprio.
- **Modulo** (ESP32-S3-WROOM-1): il SoC più flash, quarzo e antenna, saldato su una piccola scheda schermata.
- **Scheda di sviluppo** (ESP32-S3-DevKitC-1): il modulo più USB, regolatore di tensione, pulsanti BOOT e RST, LED RGB e pin per la breadboard.

Pinout: vedi `pinout.png`. Sull'S3 **i GPIO 22–25 non esistono**.

## 2. FreeRTOS sotto il core Arduino

Con il core `arduino-esp32` usi le stesse API di Arduino (`setup`, `loop`, `digitalWrite`, `Serial`). Sotto però gira FreeRTOS:

- `setup()` e `loop()` non sono il `main`. Girano dentro un **task FreeRTOS** (`loopTask`, priorità 1) sul **core 1**, che è il core dell'applicazione.
- Il **core 0** è usato di default dagli stack radio (Wi-Fi e Bluetooth).
- `delay()` non è un'attesa attiva come sull'AVR: chiama `vTaskDelay()`, cioè **sospende il task e lascia la CPU** agli altri task pronti.

| | Arduino Uno | ESP32 + FreeRTOS |
|---|---|---|
| Multitasking | lo scrivi tu: scheduler cooperativo con `millis()` e macchine a stati (lab precedenti) | già presente nel kernel |
| Tipo di scheduler | cooperativo (ogni task deve ritornare) | **preemptive a priorità fissa**, con time slicing tra task di uguale priorità |
| `delay()` | attesa attiva che blocca tutto | cede la CPU agli altri task |
| Parallelismo | nessuno | reale, su 2 core |

Caratteristiche principali di FreeRTOS: task con priorità, code (queue) per comunicare tra task, semafori e mutex, timer software, gestione degli interrupt.

La versione usata da ESP-IDF deriva da FreeRTOS 10.5.1 con modifiche per l'**SMP** (multiprocessing simmetrico su 2 core).

## 3. Gli esempi

### `esp-example-00`: su quale core gira il codice?

```cpp
Serial.println(xPortGetCoreID());
```

`xPortGetCoreID()` restituisce il core su cui sta girando il codice in quel momento. Sia `setup()` sia `loop()` stampano **1**.

### `esp-example-01`: task su core diversi

```cpp
xTaskCreatePinnedToCore(Task1code, "Task1", 10000, NULL, 1, &Task1, 0);
xTaskCreatePinnedToCore(Task2code, "Task2", 10000, NULL, 1, &Task2, 1);
```

| Parametro | Significato |
|---|---|
| `Task1code` | funzione del task, firma `void f(void*)` |
| `"Task1"` | nome, utile per il debug |
| `10000` | dimensione dello stack: **in byte** su ESP-IDF (nel FreeRTOS standard è in word) |
| `NULL` | parametro passato alla funzione come `void*` |
| `1` | priorità (0 = la più bassa) |
| `&Task1` | handle per gestire il task in seguito (sospenderlo, eliminarlo, cambiarne la priorità) |
| `0` / `1` | core su cui fissare il task |

`xTaskCreate()` fa la stessa cosa ma senza fissare il core: lo sceglie lo scheduler.

Cosa succede:
- Task1, sul core 0, fa lampeggiare il LED sul pin 2 ogni 500 ms.
- Task2, sul core 1, fa lampeggiare il LED sul pin 5 ogni 1 s.
- `loop()` continua a girare sul core 1 e stampa ogni 10 s.

Note:
- Ogni task è un `for(;;)` infinito: un task **non deve mai fare `return`**. Se deve finire, chiama `vTaskDelete(NULL)`.
- Tre "loop infiniti" convivono solo perché `delay()` cede la CPU.
- `Serial` è usato da più task senza protezione, quindi le stampe possono mescolarsi. Il `delay(500)` iniziale di Task1 serve a sfasarle.

### `gpio-interrupts`: interrupt sui GPIO

- Su ESP32 **qualsiasi GPIO** può generare un interrupt. Sull'Uno solo i pin 2 e 3.
- `attachInterruptArg(pin, isr, arg, mode)` passa un argomento all'ISR (qui un puntatore allo struct `Button`). Così **una sola ISR gestisce più bottoni**. Sull'AVR non esiste.
- `attachInterrupt(pin, isr, mode)` è la versione classica, senza argomento.
- `ARDUINO_ISR_ATTR` (cioè `IRAM_ATTR`) carica l'ISR nella **RAM interna**. Serve perché durante le operazioni sulla flash la cache viene disattivata: un'ISR che sta in flash non sarebbe eseguibile e farebbe crashare la scheda.
- `INPUT_PULLUP` con `FALLING`: il bottone collega il pin a GND, quindi premerlo porta il segnale da HIGH a LOW.
- In `loop()`, dopo 10 s viene chiamato `detachInterrupt(button1.PIN)`: da quel momento il bottone 1 non viene più contato.
- L'ISR fa il minimo indispensabile (incrementa e alza un flag). Il lavoro "pesante" (`Serial.printf`) lo fa `loop()`. È la stessa regola che vale su Arduino.
- **Attenzione:** i pin 23 e 18 vengono da un esempio per l'ESP32 "classico". **Il GPIO 23 non esiste sull'S3**: va sostituito con un GPIO valido preso da `pinout.png`.

### `blink-RGB`: LED RGB integrato

- La DevKitC-1 ha un LED RGB indirizzabile (tipo WS2812) collegato a `RGB_BUILTIN`, invece del semplice LED sul pin 13 dell'Uno.
- `digitalWrite(RGB_BUILTIN, HIGH/LOW)` accende il LED in bianco o lo spegne, usando un driver nascosto basato sulla periferica RMT.
- `rgbLedWrite(pin, r, g, b)` imposta il colore, con ogni componente da 0 a 255.
- `RGB_BRIGHTNESS` è la luminosità di default.
- Dopo aver usato `digitalWrite` sul LED RGB, quel pin non si può più pilotare come un normale pin HIGH/LOW.

## 4. Configurazione pratica

- **Board Manager URL**: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
- **Scheda**: `ESP32S3 Dev Module`
- **Tools > USB CDC On Boot**:
  - scheda con 2 porte USB: `Disabled` se usi la porta UART;
  - scheda con 1 porta USB: `Enabled`.
- Se la porta non viene vista: installa il driver USB-UART (CP210x o CH340).
- Se il Serial Monitor non mostra nulla: premi **RST** e controlla il baud rate (**115200**).
- Se l'upload fallisce: tieni premuto **BOOT**, premi e rilascia RST, poi rilascia BOOT. Così la scheda entra in modalità di download.

## 5. Domande di verifica

### Q1: cosa succede se un task fa `for(;;)` senza nessun `delay()`?

Il task non cede mai la CPU, ma dato che lo scheduler è preemptive l'effetto **dipende dalle priorità**:

- **Task con priorità più alta** (es. i task Wi-Fi sul core 0): lo interrompono comunque appena sono pronti.
- **Task con la stessa priorità** (es. `loopTask`, priorità 1): continuano a girare grazie al time slicing a ogni tick.
- **Task con priorità più bassa**: non girano più (**starvation**).

Il caso critico è il **task IDLE**. Su ogni core ce n'è uno (IDLE0, IDLE1), con priorità **0**. Gira quando nessun altro task è pronto e fa manutenzione, per esempio libera la memoria dei task eliminati.

ESP-IDF ha un **Task Watchdog Timer (TWDT)** che controlla che il task IDLE giri periodicamente. Se un task a priorità 1 monopolizza il core 0:
1. IDLE0 non gira più;
2. dopo circa 5 s scatta il watchdog;
3. sul seriale compare un errore tipo:

```
E (xxxx) task_wdt: Task watchdog got triggered. The following tasks did not reset the watchdog in time:
E (xxxx) task_wdt:  - IDLE0 (CPU 0)
```

**Regola:** ogni task deve cedere la CPU periodicamente con `delay()`, `vTaskDelay()` o un'attesa su una coda o un semaforo.

### Q2: le variabili condivise tra ISR e `loop()`

```cpp
struct Button {
  const uint8_t PIN;
  uint32_t numberKeyPresses;
  bool pressed;
};
```

`pressed` viene scritto nell'ISR e letto in `loop()`. Il compilatore non vede scritture di `pressed` dentro `loop()`, quindi può decidere di leggerlo una sola volta, tenerlo in un registro e non rileggerlo più dalla memoria. Risultato: premi il bottone e non viene stampato nulla.

**Soluzione:** dichiarare i campi `volatile`:

```cpp
struct Button {
  const uint8_t PIN;
  volatile uint32_t numberKeyPresses;
  volatile bool pressed;
};
```

`volatile` dice al compilatore: "questa variabile può cambiare fuori dal flusso normale del codice, rileggila sempre dalla memoria".

**Limite:** `volatile` **non rende atomiche le operazioni**. `numberKeyPresses += 1` è lettura, poi modifica, poi scrittura: se un altro contesto tocca la variabile nel mezzo, un aggiornamento va perso. Su ESP32 i core sono due, quindi il rischio è reale. Si protegge la sezione critica con uno spinlock:

```cpp
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

// dentro l'ISR
portENTER_CRITICAL_ISR(&mux);
s->numberKeyPresses++;
portEXIT_CRITICAL_ISR(&mux);

// nel codice normale (loop / task)
portENTER_CRITICAL(&mux);
uint32_t n = button1.numberKeyPresses;
portEXIT_CRITICAL(&mux);
```

È l'equivalente di `noInterrupts()` / `interrupts()` su Arduino, ma funziona anche con più core.

## Riferimenti

- Arduino ESP32: https://docs.espressif.com/projects/arduino-esp32/en/latest
- FreeRTOS su ESP-IDF: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/freertos.html
- Pinout dell'ESP32: https://randomnerdtutorials.com/esp32-pinout-reference-gpios/
- Esempi Espressif: https://github.com/espressif/arduino-esp32/tree/master/libraries/ESP32/examples
