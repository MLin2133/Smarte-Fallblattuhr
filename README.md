# 🕰️ Smarte Fallblattuhr Pro (Siemens 12V / ESP8266)

Eine autarke, smarte Steuerung für klassische **12V-Fallblatt-Nebenuhren** (z. B. Siemens Frankreich, Bodet, Pragotron, T&N) auf Basis eines **ESP8266** (Wemos D1 Mini / NodeMCU). Die Steuerung erzeugt vollautomatisch polwechselnde 12V-Minutenimpulse über eine H-Brücke, synchronisiert sich per **NTP** (inkl. automatischer Sommer-/Winterzeit), spult nach Stromausfällen selbstständig vor, lässt sich lokal über ein **1,3" SH1106 OLED-Display** samt **Drehencoder (KY-040)** bedienen und bietet ein umfangreiches **Web-Dashboard** inkl. Nachtruhe, Impuls-Protokoll, ntfy-Push und OTA-Updates.

---

## ✨ Features

* **Polwechselnde 12V-Minutenimpulse & Schnellvorlauf:** Steuert klassische 1/1-Minuten-Nebenuhren über eine 12V-H-Brücke (DRV8871 / L298N) mit einstellbarer Impulslänge (300–1500 ms, Standard: **700 ms**) und schonendem Schnellvorlauf nach Stromausfällen oder Zeitumstellungen.
* **Ausfallsichere Zustandsspeicherung (LittleFS):** Speichert den aktuellen mechanischen Stand der Fallblätter sowie die letzte Spulen-Polarität nach jedem Minutenschritt dauerhaft in `/state.json` und alle Einstellungen in `/config.json` im Flash-Speicher.
* **Intelligente Winterzeit-Logik:** Erkennt bei der Rückstellung von Sommer- auf Winterzeit (Uhr geht 1 Stunde vor), dass die Mechanik nicht rückwärts laufen kann, und pausiert schonend für 60 Minuten, statt 23 Stunden (1380 Impulse) durchzuklackern.
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Blatt-Stand, Kalibrierung, Polarität, Impulslänge, Nachtruhe sowie Ton & LED am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Schoner nach 60 Sekunden und langem Druck >= 900 ms für sofortigen `+1 Min` Handimpuls).
* **Konfigurierbare Nachtruhe (Schlafzimmer-Modus):** Pausiert die mechanischen Minutenimpulse, akustischen Signale und Status-LED während festgelegter Ruhezeiten (Standard: 22:00–07:00 Uhr) vollständig und holt die verpassten Minuten morgens automatisch nach.
* **Piezo-Buzzer, WS2812B-Status-LED & ntfy-Push:** Akustische Rückmeldung und Sync-Melodie über Buzzer an `D8`, farbliche Statusanzeige über WS2812B an `D4` (`Grün` = Synchron, `Cyan` = 12V-Impuls aktiv, `Orange` = Schnellvorlauf, `Gelb` = Winterzeit-Pause, `Blau` = Warte auf NTP, `Aus` = Nachtruhe) sowie optionale Push-Mitteilungen via `ntfy`.
* **Impuls-Protokoll & Statistik:** Speichert die letzten 40 Schaltvorgänge, Schnellvorläufe und Synchronisationen dauerhaft mit Datum, Uhrzeit und Auslöser im Speicher inklusive Gesamtzähler und CSV-Export.
* **Zero-Hardcode Setup & JSON-Backup:** Alle WLAN-Zugangsdaten, Uhren-Parameter und Passwörter werden bequem über eine Einrichtungsseite im Browser konfiguriert, lokal gespeichert und lassen sich als JSON-Backup sichern/wiederherstellen.
* **OTA-Updates & mDNS:** Erreichbar unter `http://fallblattuhr.local` (oder über die lokale IP-Adresse) sowie kabellose Firmware-Updates per `ArduinoOTA` und direkt per `.bin`-Upload im Web-Dashboard.

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware
* **ESP8266 Board** (z. B. Wemos D1 Mini oder NodeMCU v2/v3, **4 MB Flash**)
* **12V-H-Brücke / Motortreiber** (z. B. **DRV8871** Breakout-Board oder **L298N** – *bei L298N zwingend den 5V-Regler-Jumper abziehen!*)
* **12V DC Netzteil** (mind. 500 mA–1 A, z. B. Mean Well IRM-10-24)
* **DC-DC Step-Down-Wandler** (z. B. **LM2596** oder **MP1584EN**, eingestellt auf **5,0 V DC** für den Wemos D1 Mini)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **WS2812B RGB-LED (1 Pixel)** (mit 330-Ω-Schutzwiderstand in der Datenleitung)
* **Passiver Piezo-Buzzer** (für akustische Rückmeldung & Sync-Melodie)

### Pin-Belegung (ESP8266 / Wemos D1 Mini / NodeMCU)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL | `D1` | GPIO 5 |
| **1,3" OLED (SH1106)** | SDA | `D2` | GPIO 4 |
| **KY-040 Encoder** | CLK | `D6` | GPIO 12 |
| **KY-040 Encoder** | DT | `D7` | GPIO 13 |
| **KY-040 Encoder** | SW (Button) | `D3` | GPIO 0 |
| **12V H-Brücke (DRV8871 / L298N)** | IN1 (Impuls +12V) | `D5` | GPIO 14 |
| **12V H-Brücke (DRV8871 / L298N)** | IN2 (Impuls -12V) | `D0` | GPIO 16 |
| **WS2812B LED** | DIN (über 330 Ω) | `D4` | GPIO 2 |
| **Piezo-Buzzer (passiv)** | `+` (`-` an GND) | `D8` | GPIO 15 |

*(Hinweis: Da `D8` / GPIO 15 beim Booten des ESP8266 auf LOW liegen muss, darf nur ein passiver Piezo-Buzzer ohne aktiven Pull-Up gegen 3,3 V angeschlossen werden.)*

### Schaltplan & Gesamtverkabelung

![Gesamtverkabelung](Anschlussplan.svg)

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

*(Alle übrigen Bibliotheken inklusive `ESP8266WebServer`, `ESP8266mDNS`, `LittleFS` und `ArduinoOTA` sind bereits im ESP8266-Boardpaket enthalten.)*
---

## 🚀 Installation & Ersteinrichtung

### 1. Hardware & Stromversorgung vorbereiten (Wichtig!)
1. **Step-Down-Wandler vorab auf 5,0 V einregeln:** Verbinde das `12V DC`-Netzteil mit `IN+` und `IN-` des LM2596/MP1584EN (**Wemos D1 Mini noch nicht anschließen!**). Miss mit einem Multimeter an `OUT+` und `OUT-` und drehe das Potentiometer auf exakt **5,0 V DC**.
2. **H-Brücke anschließen:** Verbinde `12V+` und `GND` mit den Leistungseingängen (`VM` / `GND`) der H-Brücke. Falls ein **L298N** verwendet wird, **unbedingt den 5V-Regler-Jumper abziehen**, da der Onboard-Regler bei 24 V zerstört wird.
3. **Uhrenspule anklemmen:** Verbinde `OUT1` und `OUT2` der H-Brücke direkt mit den zwei Anschlussklemmen der Siemens-Fallblattuhr (Polung ist egal, da sie per Software invertiert werden kann).


## 🚀 Installation & Ersteinrichtung

Du musst den Quellcode **nicht** bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und `ntfy`-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

### Option 1: 1-Klick-Installation im Browser (Empfohlen)
1. Öffne den **[Circuit Boards & Grain Web-Flasher](https://mlin2133.github.io/Smart-Pro-Flasher/)** mit **Google Chrome**, **Microsoft Edge** oder **Brave**.
2. Verbinde deinen **Wemos D1 Mini (ESP8266)** per Daten-USB-Kabel mit dem Computer *(bei der **Smarten Spardose Pro** vorher `RX`/`TX` kurz abziehen)*.
3. Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf **„Firmware jetzt per USB flashen“** und wähle den USB-COM-Port (`CH340` / `CP2102`) aus.

### Option 2: Fertige `.bin`-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste `.bin`-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:
* 📥 **Direkt-Download:** (https://github.com/MLin2133/Smart-Pro-Flasher/raw/main/firmware/fallblattuhr.bin)

### Ersteinrichtung nach dem Flashen
1. Verbinde dich nach dem Neustart mit dem offenen WLAN-Hotspot **`Fallblattuhr-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://fallblattuhr.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten**.

### 2. Dateien vorbereiten & flashen (Wichtig: 4 MB Flash!)
1. Öffne `Smart_Fallblattuhr_Pro.ino` in der Arduino IDE und stelle sicher, dass **`bootscreen.h`** im selben Sketch-Ordner liegt.
2. Wähle unter **Werkzeuge** zwingend die richtige Speicheraufteilung aus (ohne LittleFS-Partition werden Einstellungen und Blattstand nicht gespeichert):
   * **Board:** `LOLIN(WEMOS) D1 R2 & mini` (oder `NodeMCU 1.0 (ESP-12E Module)`)
   * **Flash Size:** **`4MB (FS:2MB OTA:~1019KB)`**
   * **Erase Flash:** Bei Erstinstallation oder Projektwechsel einmalig auf **`All Flash Contents`** stellen.
3. Kompiliere den Sketch und lade ihn per USB auf deinen ESP8266 (dabei vorher die externe `5V`-Leitung vom Step-Down-Wandler trennen).

### 3. WLAN & Basis-Setup durchführen
1. Nach dem ersten Start spannt der ESP8266 für 3 Minuten ein eigenes offenes WLAN auf: **`Fallblattuhr-Setup`** (ohne Passwort).
2. Verbinde dich mit diesem WLAN und öffne im Browser **`http://192.168.4.1`**, um dein 2,4-GHz-Heimnetz einzurichten.
3. Öffne anschließend im Browser **`http://fallblattuhr.local`** (oder die im Router / auf OLED-Seite 7 angezeigte IP-Adresse).
4. Es erscheint automatisch die **Ersteinrichtungs-Maske**:
   * **Admin- & OTA-Passwort** festlegen (schützt Einstellungen und Over-the-Air-Updates)
   * **Aktuelle Blatt-Anzeige** eintragen (welche Uhrzeit steht gerade mechanisch auf den Fallblättern?)
   * **Impulslänge** prüfen (Standard: `700 ms`, ideal für Siemens 12V)
   * *(Optional)* **ntfy-Kanalname** und **ntfy-Server** für Push-Benachrichtigungen hinterlegen
5. Klicke auf **„Einrichtung abschließen & starten“** – die Uhr synchronisiert sich nun automatisch mit der NTP-Zeit!

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Bootscreen & Standby:** Beim Start zeigt das Display für 2,2 Sekunden den Startbildschirm inkl. ML-Logo. Nach **60 Sekunden Inaktivität** schaltet sich das Display automatisch ab (OLED-Schoner). Der erste Dreh oder Klick weckt es auf, ohne versehentlich Impulse auszulösen.
* **Langer Druck (`>= 900 ms`):** Löst auf jeder Menüseite sofort einen manuellen **`+1 Minute`-Impuls** aus.
* **Navigation:** Durch **Drehen** wechselst du durch die 7 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Kurzer Klick`) |
| :--- | :--- | :--- |
| **1/7** | **Blatt-Stand** | Zeigt groß den gespeicherten Stand der Fallblätter sowie darunter die aktuelle NTP-Uhrzeit, nächste Polarität (`+12V`/`-12V`) bzw. `Vorlauf`/`Nachtruhe`/`Winterzeit`. **Klick:** Löst manuell `+1 Minute` aus. |
| **2/7** | **Kalibrieren** | **Klick & Drehen:** Stellt zunächst die Stunde (Klick) und anschließend die Minute (Klick speichert) des gespeicherten Blattstands direkt am Gerät ein. |
| **3/7** | **Polaritaet** | Zeigt die nächste Schaltpolarität (`+12V (IN1)` / `-12V (IN2)`). **Klick:** Kehrt die Polarität um (nützlich bei der Erstinbetriebnahme, falls der 1. Impuls nicht schaltet). |
| **4/7** | **12V Impuls** | **Klick & Drehen:** Passt die 12V-Impulsdauer in 50-ms-Schritten (`300–1500 ms`) an; erneuter Klick speichert im LittleFS. |
| **5/7** | **Nachtruhe** | **Klick:** Schaltet die Nachtruhe dauerhaft `AN` oder `AUS` und zeigt darunter den eingestellten Zeitraum (z. B. `22:00 - 07:00`). |
| **6/7** | **Ton & LED** | Zeigt den Status von Piezo-Buzzer und Status-LED. **Klick:** Schaltet die akustischen Signale dauerhaft `AN` oder `AUS`. |
| **7/7** | **WLAN & Info** | Zeigt die IP-Adresse, die WLAN-Signalstärke (`RSSI`), den Gesamtzähler der geschalteten Impulse sowie `fallblattuhr.local`. **Klick:** Startet den LED-Regenbogentest. |

### Im Web-Dashboard (`http://fallblattuhr.local` bzw. IP-Adresse)
* **Hauptkarte:** Live-Datum & Uhrzeit, mechanischer Blattstand, Betriebsstatus (`SYNCHRON (BEREIT)` / `SCHNELLVORLAUF` / `NACHTRUHE AKTIV` / `WINTERZEIT-PAUSE AKTIV`), NTP-Uhrzeit, nächste Polarität, Gesamtzähler der Minutenimpulse sowie Schnell-Buttons für **+1 Minute vorschalten** und **Polarität umkehren**.
* **Blätter-Kalibrierung:** Eingabefeld (`HH:MM`), um die aktuell auf den Fallblättern sichtbare Zeit einzugeben – nach dem Speichern spult der ESP8266 die Uhr vollautomatisch auf die exakte Uhrzeit vor.
* **Ereignis-Protokoll:** Die letzten 40 System- und Schaltvorgänge mit **CSV-Export** (`fallblattuhr_protokoll.csv`).
* **Einstellungen (Passwortgeschützt):**
  * **Uhren-Parameter:** Impulslänge (`300–1500 ms`, Standard: `700 ms`), Schnellvorlauf-Pause (`800–3000 ms`, Standard: `1200 ms`), NTP-Zeitserver (`pool.ntp.org` oder Router-IP).
  * **Nachtruhe & Benachrichtigungen:** Nachtruhe aktivieren/deaktivieren, Start-/Endzeit (z. B. `22` bis `7` Uhr), `ntfy`-Kanalname und Serveradresse (`http://ntfy.sh`).
  * **Bedienung & Hardware-Test:** Ton (`AN`/`AUS`), LED (`AN`/`AUS`), Test-Ton (Sync-Melodie), LED-Regenbogentest und OLED-Display aufwecken.
  * **Wartung & Backup:** JSON-Backup speichern (`fallblattuhr_backup.json`) & wiederherstellen, Passwort ändern, WLAN zurücksetzen, Werkseinstellungen, ESP-Neustart und direktes `.bin`-Firmware-Update.

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard:** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`fallblattuhr @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Fallblattuhr-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Zugangsdaten (WLAN, Admin-Passwort, ntfy-Topic), der aktuelle mechanische Uhrenstand, die Polarität sowie die Einstellungen werden ausschließlich lokal im **LittleFS**-Dateisystem (`/config.json` & `/state.json`) deines ESP8266 abgelegt.
* Über den Button **„Einstellungen sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration jederzeit als `.json`-Datei sichern und bei Bedarf wiederherstellen.

---

## 🖨️ 3D-Druck-Gehäuse (Kompakt-Modulgehäuse)

Für den sauberen Einbau im Uhrengehäuse oder als eigenständiges Tisch-/Wandmodul steht ein passgenaues **3D-Druck-Gehäuse** zur Verfügung (`fallblattuhr_gehaeuse.scad`):

* **Frontdeckel:** Ausschnitt für das **1,3" OLED-Display** (`30,0 × 16,5 mm` + rückseitige Montage-Pins), Bohrung für den **KY-040 Drehencoder** (`7,2 mm`) sowie eine **5,2-mm-Öffnung** für die WS2812B-Status-LED (plus optionale Schallöffnung für den Piezo-Buzzer).
* **Unterteil:** Getrennte Aufnahmen für den **Wemos D1 Mini**, die **12V-H-Brücke (DRV8871 / L298N)** und den **DC-DC Step-Down-Wandler (LM2596 / MP1584EN)** sowie Zugentlastungen/Kabeleinführungen für die `12V DC`-Zuleitung und die zwei Impulsleitungen zur Siemens-Uhr.
* **Druckempfehlung:**
  * **Material:** **PETG** oder **PLA+** (bei Einbau nahe am 12V-Netzteil bevorzugt PETG wegen höherer Wärmebeständigkeit)
  * **Einstellungen:** `0,20 mm` Schichthöhe, `20–25 %` Infill, `3` Wandlinien – beide Teile liegen flach auf dem Druckbett und benötigen **keine Stützstrukturen (Supports)**.

---

## ⚡ 12V-Stromversorgung & Step-Down-Wandler (Wichtige Inbetriebnahme)

Da die Siemens-Fallblattuhr **24 V DC** für die Minutenimpulse benötigt, der Wemos D1 Mini aber mit **5,0 V DC** arbeitet, werden beide Komponenten aus einem gemeinsamen **12V-DC-Netzteil** versorgt:

### Benötigte Bauteile
* **1× 12V DC Steckernetzteil oder Einbaunetzteil** (mind. `500 mA`–`1 A`, z. B. Mean Well IRM-10-24)
* **1× DC-DC Step-Down-Wandler `LM2596` oder `MP1584EN`** (vorab eingestellt auf exakt **5,0 V DC**)
* **1× 12V-H-Brücke `DRV8871` (empfohlen) oder `L298N`**

### Aufbau & Inbetriebnahme (Wichtige Reihenfolge!)
1. **Step-Down-Wandler vorab auf 5,0 V einregeln:** Das `12V DC`-Netzteil an `IN+` und `IN-` des LM2596/MP1584EN anschließen (**Wemos D1 Mini noch nicht verbinden!**). Mit einem Multimeter an `OUT+` und `OUT-` messen und die Spindel am Potentiometer so lange drehen, bis exakt **5,0 V DC** anliegen.
2. **H-Brücke anschließen:** `+12V` und `GND` parallel an `VM` und `GND` der H-Brücke klemmen. **Wichtig beim L298N:** Vor dem Einschalten unbedingt den **5V-Regler-Jumper** auf der Platine abziehen, da der Onboard-Spannungsregler bei 24 V zerstört wird.
3. **Wemos D1 Mini anschließen:** `OUT+` des Step-Down-Wandlers mit dem **`5V`-Pin** und `OUT-` mit **`G` (GND)** des Wemos D1 Mini verbinden.
4. **Sicherheitshinweise:**
   * Niemals `12V` direkt an einen GPIO- oder `5V`/`3V3`-Pin des ESP8266 anlegen.
   * Falls später einmal ein USB-Kabel zum Flashen an den Wemos D1 Mini angeschlossen wird, vorher die `5V`-Leitung vom Step-Down-Wandler trennen (künftige Firmware-Updates laufen ohnehin bequem kabellos per Browser-`.bin`-Upload oder per `ArduinoOTA`).


## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee unterstützen möchtest, freue ich mich sehr darüber:

[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MLin2133)

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Bei Projekten, die mit Kleinspannung (`bis 24V DC`), Wechselspannung (`8V–12V AC` Klingeltrafo) oder in der Nähe von Netzspannung (`230V AC`, z. B. im Sicherungskasten auf einer Hutschiene) betrieben werden, sind die geltenden VDE-Vorschriften und Sicherheitsregeln einzuhalten. Arbeiten an 230V-Anlagen dürfen ausschließlich von einer ausgebildeten Elektrofachkraft durchgeführt werden.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten (z. B. ESP8266, FRITZ!Box, Uhrenmechanik) oder Gebäuden übernommen.
