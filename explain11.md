# Lab 11: ESP32 in ottica IoT (Wi-Fi, MQTT, HTTP)

## 1. Il quadro generale

L'obiettivo è portare i dati da un dispositivo embedded (ESP32) fino a un'applicazione su PC o web.

```
 ESP32  --publish-->  BROKER MQTT  --deliver-->  Backend Java  <--HTTP-->  Web app / client
(sensore)           (smista i messaggi)         (subscriber)              (GET/POST /api/data)
```

Ci sono due modelli di comunicazione diversi:

| | MQTT (prima parte) | HTTP (seconda parte) |
|---|---|---|
| Modello | **publish/subscribe** | **client/server** (richiesta/risposta) |
| Chi parla con chi | nessuno parla direttamente con l'altro: tutti parlano col **broker** | il client chiede, il server risponde |
| Ruoli | tutti i client sono "pari": chiunque può pubblicare o iscriversi | ruoli fissi |
| Adatto per | dispositivi piccoli, dati inviati spesso, reti instabili | esporre un'API a web app e altri servizi |

Nota: in questo lab le due parti sono **separate**. Il backend MQTT e il backend HTTP non sono collegati tra loro: unirli (subscriber MQTT che salva i dati e li espone via HTTP) è il passo successivo.

## 2. Wi-Fi sull'ESP32

L'ESP32 ha il Wi-Fi integrato (standard 802.11). Si usa la libreria `WiFi.h`, inclusa nel core `arduino-esp32`.

Modalità principali:
- `WIFI_STA` (**station**): l'ESP si collega a un access point esistente, come un telefono.
- `WIFI_AP` (**access point**): l'ESP crea una sua rete.

### `esp32/esp-wifi-scan`: scansione delle reti

```cpp
WiFi.mode(WIFI_STA);
WiFi.disconnect();          // parte "pulito"
int n = WiFi.scanNetworks(); // bloccante, ritorna quante reti ha trovato
```

Per ogni rete stampa:
- `WiFi.SSID(i)`: il nome della rete.
- `WiFi.RSSI(i)`: la potenza del segnale in dBm (valore negativo: più è vicino a 0, migliore è il segnale; es. -40 ottimo, -90 pessimo).
- `*` se la rete è protetta da password (`encryptionType != WIFI_AUTH_OPEN`).

Poi aspetta 5 secondi e rifà la scansione.

## 3. MQTT in breve

**MQTT** (Message Queuing Telemetry Transport) è un protocollo leggero sopra TCP, pensato per l'IoT. Porta standard: **1883**.

Concetti chiave:
- **Broker**: il server centrale che riceve i messaggi e li inoltra a chi è interessato. Esempi: `broker.mqtt-dashboard.com` (pubblico, online), Mosquitto (da installare), Moquette/Vert.x (dentro un programma Java).
- **Topic**: una stringa che fa da "canale", es. `campus-temperature`. Può essere gerarchica: `casa/cucina/temp`.
- **Publish**: invio un messaggio su un topic.
- **Subscribe**: chiedo al broker di ricevere tutti i messaggi di un topic.
- **Client ID**: ogni client deve avere un ID **univoco**. Se due client usano lo stesso ID, il broker scollega il primo. Per questo gli esempi aggiungono un numero casuale o il timestamp.

**QoS** (Quality of Service), quanto è garantita la consegna:

| QoS | Garanzia | Costo |
|---|---|---|
| 0 | al massimo una volta (può perdersi) | minimo |
| 1 | almeno una volta (può arrivare duplicato) | medio |
| 2 | esattamente una volta | massimo (più scambi di messaggi) |

Il QoS vale per ogni tratta separatamente: quello del `publish` è tra mittente e broker, quello del `subscribe` è tra broker e destinatario.

Attenzione: un broker pubblico è visibile a **chiunque** conosca il topic. Non mandarci dati sensibili.

## 4. `esp32/esp-mqtt`: l'ESP32 come client MQTT

Libreria: **PubSubClient**.

```cpp
WiFiClient espClient;              // connessione TCP
PubSubClient client(espClient);    // MQTT sopra quella connessione
```

### `setup()`
1. `setup_wifi()`: si collega alla rete (`WiFi.begin(ssid, password)`) e aspetta finché lo stato non è `WL_CONNECTED`. Poi stampa l'IP ottenuto.
2. `randomSeed(micros())`: inizializza il generatore casuale (serve per il client ID).
3. `client.setServer(mqtt_server, 1883)`: indica quale broker usare.
4. `client.setCallback(callback)`: registra la funzione da chiamare quando arriva un messaggio.

### `loop()`
1. Se non è connesso al broker chiama `reconnect()`: prova a connettersi con un client ID casuale, e se ci riesce **si iscrive** al topic. Se fallisce stampa il codice d'errore (`client.state()`) e riprova dopo 5 secondi.
2. `client.loop()`: **va chiamato spesso**. Mantiene viva la connessione (keep alive) e controlla se sono arrivati messaggi, chiamando la callback.
3. Ogni 10 secondi (controllo con `millis()`, non bloccante) crea il messaggio `"ciao mondo #N"` e lo pubblica con `client.publish(topic, msg)`.

### La callback

```cpp
void callback(char* topic, byte* payload, unsigned int length)
```

- La **firma è imposta dalla libreria**: puoi cambiare il nome della funzione, non i parametri.
- `payload` **non è terminato da `\0`**: per questo si usa `String((char*)payload, length)` invece di trattarlo come stringa C.

Siccome l'ESP pubblica e si iscrive allo **stesso topic**, riceve anche i propri messaggi: ogni 10 secondi vedi sia "Publishing message" sia "Message arrived".

## 5. `java/mqtt-backend`: il lato PC

Dipendenze (in `pom.xml`): **Eclipse Paho** per il client MQTT, **Vert.x** per il broker.

### `SimplePublisher`
Si connette al broker pubblico, pubblica una sola volta `"hello from the backend!"` con QoS 1, poi si disconnette.

### `SimpleSubscriber`
1. Registra una `MqttCallback` con tre metodi:
   - `messageArrived`: chiamato a ogni messaggio ricevuto (qui lo stampa).
   - `connectionLost`: chiamato se la connessione cade.
   - `deliveryComplete`: serve solo a chi pubblica, qui è vuoto.
2. Si connette e si iscrive al topic con QoS 1.
3. Resta in ascolto per 60 secondi (`Thread.sleep`), poi chiude.

### `MQTTBroker`
Un broker MQTT minimale scritto con Vert.x, in ascolto sulla porta 1883.
Per ogni client che si connette stampa le informazioni della richiesta (client ID, username/password, *last will*, keep alive) e **accetta** la connessione.

È solo dimostrativo: accetta le connessioni ma **non gestisce publish e subscribe**, quindi non inoltra i messaggi. Gli altri esempi usano infatti il broker pubblico.

> *Last will*: messaggio che il client lascia al broker al momento della connessione; il broker lo pubblica se il client si scollega in modo anomalo. Utile per sapere che un dispositivo è "morto".

### Attenzione ai topic
L'ESP usa il topic `campus-temperature`, i programmi Java usano `esiot-2025`. Per farli parlare tra loro **il topic deve essere lo stesso** (e anche il broker).

## 6. `java/http-backend`: esporre i dati via HTTP

Un piccolo servizio REST con **Vert.x**, sulla porta **8080**.

- `RunBackend`: avvia Vert.x e ci "deploya" il `DataService`.
- `DataService` (un *verticle*, cioè un componente Vert.x che gira sull'event loop): definisce due rotte.

| Rotta | Cosa fa |
|---|---|
| `POST /api/data` | riceve un JSON tipo `{"value": 22.5, "place": "aula 1"}`, aggiunge il timestamp e lo salva. Se il body non è JSON risponde **400**, altrimenti **200**. |
| `GET /api/data` | restituisce l'elenco dei dati salvati in JSON. |

- I dati sono tenuti **in memoria** in una lista: solo gli **ultimi 10** (i più recenti in testa, il più vecchio viene scartato). Riavviando il programma si perdono.
- `DataPoint`: semplice classe con `value`, `time`, `place`.
- `TestBackend`: client di prova. Fa una POST con un valore casuale tra 20 e 25, aspetta 1 secondo, poi fa una GET e stampa il risultato.

Si può provare anche da terminale:

```bash
curl -X POST localhost:8080/api/data -H "Content-Type: application/json" -d '{"value":21.3,"place":"lab"}'
curl localhost:8080/api/data
```

## 7. Come provare tutto

1. **Wi-Fi scan**: carica `esp-wifi-scan` sull'ESP32, apri il monitor seriale a **115200** baud.
2. **ESP + MQTT**:
   - in `esp-mqtt.ino` imposta `ssid` e `password` della tua rete (l'ESP32 supporta solo il Wi-Fi a **2.4 GHz**);
   - carica lo sketch e apri il monitor seriale;
   - avvia `SimpleSubscriber` dopo aver messo nel codice Java lo stesso topic dell'ESP: vedrai arrivare i messaggi "ciao mondo #N".
3. **HTTP**: avvia `RunBackend`, poi `TestBackend` (o i comandi `curl`).

## 8. Riepilogo

| Esempio | Ruolo | Tecnologia |
|---|---|---|
| `esp-wifi-scan` | elenca le reti Wi-Fi vicine | `WiFi.h` |
| `esp-mqtt` | pubblica un messaggio ogni 10 s e si iscrive allo stesso topic | `WiFi.h` + PubSubClient |
| `SimplePublisher` | pubblica un messaggio dal PC | Paho |
| `SimpleSubscriber` | riceve i messaggi per 60 s | Paho |
| `MQTTBroker` | broker locale dimostrativo (accetta solo le connessioni) | Vert.x MQTT |
| `RunBackend` / `DataService` | API REST con gli ultimi 10 valori | Vert.x Web |
| `TestBackend` | client di prova per l'API | Vert.x WebClient |
