# Lab 12: ESP32 in ottica IoT (HTTP e tunnelling)

## 1. Il quadro generale

Nel lab 11 l'ESP32 parlava via MQTT e il backend HTTP era una parte separata. Qui li **colleghiamo**: l'ESP32 diventa un **client HTTP** e parla direttamente con il backend Java.

```
 ESP32  --HTTP POST /api/data-->  (ngrok)  -->  Backend Java (Vert.x, porta 8080)
 ESP32  --HTTP GET  /api/data-->  (ngrok)  -->        "
```

| | MQTT (lab 11) | HTTP (lab 12) |
|---|---|---|
| Modello | publish/subscribe, passa da un broker | client/server, richiesta/risposta |
| Chi inizia | chiunque pubblica quando vuole | sempre il **client** (qui l'ESP32) |
| Connessione | resta aperta | una richiesta per volta (apri, invia, chiudi) |
| Peso | molto leggero | più "verboso" (header testuali) ma universale |

## 2. HTTP in breve

Una richiesta HTTP contiene:
- **Metodo**: cosa voglio fare. Qui ne servono due:
  - `GET`: leggo una risorsa (non modifica nulla).
  - `POST`: invio dati al server (crea/aggiunge qualcosa).
- **URL**: dove si trova la risorsa, es. `http://host:8080/api/data`.
- **Header**: metadati. Il più importante qui è `Content-Type: application/json`, che dice al server in che formato è il body.
- **Body**: i dati (solo per POST e simili).

La risposta contiene un **codice di stato** e, eventualmente, un body:

| Codice | Significato |
|---|---|
| 200 | OK |
| 400 | richiesta sbagliata (es. body non JSON) |
| 404 | risorsa non trovata |
| 500 | errore interno del server |

**REST**: stile in cui ogni risorsa ha un URL (`/api/data`) e il metodo HTTP dice cosa farci (GET = leggi, POST = aggiungi).

## 3. La libreria `HTTPClient`

Fa parte del core `arduino-esp32` (insieme a `WiFi.h`). Lo schema è sempre lo stesso:

```cpp
HTTPClient http;
http.begin(url);                 // prepara la richiesta
int code = http.GET();           // oppure http.POST(body)
String payload = http.getString(); // body della risposta
http.end();                      // libera le risorse
```

- Il valore di ritorno di `GET()`/`POST()`:
  - **> 0**: è il codice HTTP del server (200, 404, ...).
  - **< 0**: errore della libreria, la richiesta non è proprio arrivata (es. `-1` = connessione rifiutata/fallita).
- `http.end()` va **sempre** chiamato, altrimenti la memoria e il socket non vengono liberati.

Tutti e tre gli sketch hanno la stessa struttura:
1. `connectToWifi()`: `WiFi.begin(ssid, password)` e attesa finché lo stato è `WL_CONNECTED`, poi stampa l'IP.
2. In `loop()`: se il Wi-Fi è connesso fa la richiesta, altrimenti si riconnette.

## 4. `esp32/esp-http-get`: GET verso un servizio pubblico

Chiede le previsioni della temperatura per il Campus di Cesena all'API pubblica **Open-Meteo**:

```
https://api.open-meteo.com/v1/forecast?latitude=44.14805&longitude=12.23546&hourly=temperature_2m
```

- La parte dopo `?` è la **query string**: parametri `chiave=valore` separati da `&` (latitudine, longitudine, quali dati voglio).
- La risposta è un **JSON** con le temperature orarie, stampato così com'è sul monitor seriale.
- Ripete ogni 2 secondi (`delay(2000)`).

Nota: l'URL è `https`. La libreria usa TLS, ma senza certificato CA non verifica l'identità del server: va bene per una prova, non per dati sensibili.

## 5. Il backend Java: `java/http-backend`

È **identico** a quello del lab 11 (vedi `lab-activity-11/explain.md`, sezione 6). In breve:

| Rotta | Cosa fa |
|---|---|
| `POST /api/data` | riceve `{"value": ..., "place": "..."}`, aggiunge il timestamp e lo salva. **400** se il body non è JSON, **200** altrimenti. |
| `GET /api/data` | restituisce in JSON gli **ultimi 10** valori (il più recente per primo). |

- `RunBackend`: avvia il server Vert.x sulla porta **8080**.
- I dati stanno **in memoria**: riavviando il backend si perdono.
- `TestBackend`: client Java di prova (una POST e poi una GET).

## 6. `esp32/esp-http-post-json-basic`: l'ESP32 invia dati

```cpp
int sendData(String address, float value, String place){
   HTTPClient http;
   http.begin(address + "/api/data");
   http.addHeader("Content-Type", "application/json");
   String msg = String("{ \"value\": ") + String(value) +
                ", \"place\": \"" + place + "\" }";
   int retCode = http.POST(msg);
   http.end();
   return retCode;
}
```

- `addHeader("Content-Type", "application/json")`: senza questo header il server non tratterebbe il body come JSON.
- Il JSON è costruito **a mano** concatenando stringhe (da qui il "basic" nel nome). Risultato: `{ "value": 17.00, "place": "lab_2_2" }`. Le virgolette interne vanno escapate con `\"`.
- In `loop()`, ogni **5 secondi**: genera un valore casuale con `random(15,20)` (intero da 15 a **19**, il massimo è escluso), lo invia e stampa `ok` se il codice è 200, altrimenti `error: <codice>`.

Per JSON più complessi conviene una libreria come **ArduinoJson**, che evita errori di formattazione.

## 7. `esp32/esp-http-get-json-basic`: l'ESP32 legge i dati

Uguale a `esp-http-get`, ma l'URL è `serviceURI + "/api/data"`: legge dal **nostro** backend gli ultimi 10 valori e stampa il JSON ricevuto ogni 2 secondi. Il JSON non viene interpretato, solo stampato.

Usando insieme i due sketch (o lo sketch POST + `curl localhost:8080/api/data` sul PC) si vede il ciclo completo: l'ESP scrive, il backend salva, chiunque può leggere.

## 8. Tunnelling con ngrok

### Il problema
L'ESP32 deve raggiungere il PC su cui gira il backend. Ci sono due casi:

| Situazione | Cosa usare come `serviceURI` |
|---|---|
| ESP e PC sulla **stessa rete** (stesso Wi-Fi), nessun firewall che blocca | l'IP locale del PC, es. `http://192.168.1.10:8080` |
| il PC **non è raggiungibile** (rete diversa, hotspot del telefono, rete universitaria con porte bloccate) | un **tunnel**, es. ngrok |

Attenzione: sull'ESP **`localhost` è l'ESP stesso**, non il PC. Serve sempre l'IP del PC o un URL pubblico.

### Cos'è un tunnel
Un programma sul PC (il client ngrok) apre una connessione **in uscita** verso i server di ngrok, che assegnano un **URL pubblico**. Tutto ciò che arriva a quell'URL viene inoltrato attraverso il tunnel alla porta locale indicata.

```
 ESP32  -->  https://xxxx.ngrok-free.dev  -->  server ngrok  ==tunnel==>  PC: localhost:8080
```

Funziona anche dietro NAT e firewall perché la connessione la apre il PC verso l'esterno (di solito permessa), non il contrario.

### Uso
1. Registrati su ngrok e prendi l'**authtoken**.
2. Installa la CLI e configura il token:
   ```bash
   ngrok config add-authtoken <your-authtoken>
   ```
3. Avvia il backend (`RunBackend`), poi il tunnel verso la porta 8080:
   ```bash
   ngrok http 8080 --scheme http,https
   ```
   Di default ngrok espone solo `https`; `--scheme http,https` attiva entrambi.
4. Copia l'URL pubblico mostrato da ngrok (`Forwarding ...`) in `serviceURI` nello sketch, **senza** `/` finale (lo sketch aggiunge già `/api/data`).

ngrok mostra anche le richieste ricevute: utile per capire se l'ESP sta davvero arrivando al server.

## 9. Come provare tutto

1. **GET pubblico**: in `esp-http-get.ino` imposta `ssid` e `password` (solo Wi-Fi a **2.4 GHz**), carica lo sketch e apri il monitor seriale a **115200** baud.
2. **Backend**: avvia `RunBackend` (porta 8080). Verifica con `TestBackend` o `curl localhost:8080/api/data`.
3. **Raggiungibilità**: stessa rete → usa l'IP del PC (su Fedora potrebbe servire aprire la porta: `sudo firewall-cmd --add-port=8080/tcp`); altrimenti avvia ngrok.
4. **POST dall'ESP**: in `esp-http-post-json-basic.ino` imposta Wi-Fi e `serviceURI`, carica: sul monitor vedi `ok`, sul backend `New value: ... from lab_2_2`.
5. **GET dall'ESP**: stessa cosa con `esp-http-get-json-basic.ino`: vedi il JSON con gli ultimi valori.

## 10. Riepilogo

| Esempio | Ruolo | Tecnologia |
|---|---|---|
| `esp-http-get` | GET ogni 2 s all'API meteo Open-Meteo, stampa il JSON | `WiFi.h` + `HTTPClient` |
| `esp-http-post-json-basic` | POST ogni 5 s di un valore casuale al backend | `HTTPClient`, JSON costruito a mano |
| `esp-http-get-json-basic` | GET ogni 2 s degli ultimi valori dal backend | `HTTPClient` |
| `RunBackend` / `DataService` | API REST con gli ultimi 10 valori (stesso del lab 11) | Vert.x Web |
| `TestBackend` | client di prova per l'API | Vert.x WebClient |
| ngrok | rende il backend locale raggiungibile da un URL pubblico | tunnelling |
