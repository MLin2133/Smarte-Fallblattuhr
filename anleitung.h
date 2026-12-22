#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
Smarte Fallblattuhr Pro (Siemens 12V) – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Die Smarte Fallblattuhr Pro ist eine intelligente, vollständig lokal im Heimnetz arbeitende Steuerung für historische 12V-Fallblatt-Nebenuhren (z. B. Siemens Frankreich, Bodet, Pragotron, T&N) auf Basis eines Wemos D1 Mini (ESP8266) und eines 1,3-Zoll-OLED-Displays. Der Mikrocontroller ersetzt eine zentrale Mutteruhr, indem er jede Minute einen polwechselnden 12V-Gleichstromimpuls (+12V / -12V im Wechsel) über eine H-Brücke (DRV8871 oder L298N) an die Uhrenspule ausgibt. Die Uhrzeit wird automatisch über NTP synchronisiert (inkl. automatischer deutscher Sommer-/Winterzeitumstellung). Nach einem Stromausfall erkennt der ESP8266 anhand des im Flash-Speicher gesicherten Blattstandes die Differenz zur echten Zeit und spult die Fallblätter im schonenden Schnellvorlauf automatisch vor. Über ein 1,3" OLED-Display mit Drehencoder sowie ein passwortgeschütztes Web-Dashboard lassen sich Blattstand, Polarität, Impulslänge, Nachtruhe, Ton, Status-LED und ntfy-Push komfortabel verwalten.

1.0 Highlights & Ausstattung
- Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://fallblattuhr.local bzw. IP-Adresse) zur Festlegung von Admin-Passwort, aktuellem mechanischen Blattstand, Impulslänge (Standard: 700 ms) und optionaler ntfy-Push-Benachrichtigung.
- Ausfallsichere LittleFS-Speicherung & Intelligente Zeitumstellung: Nach jedem Minutenschritt werden Blattstand und letzte Polarität sicher im LittleFS-Dateisystem (/state.json & /config.json) abgelegt. Bei Umstellung auf Sommerzeit (+1 Std.) spult die Uhr automatisch 60 Minuten vor; bei Umstellung auf Winterzeit (-1 Std.) pausiert sie mechanikschonend für 60 Minuten, statt 23 Stunden durchzurasseln.
- Lokale Bedienung (7 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106) mit Drehgeber (Rotary Encoder), individueller Startgrafik inkl. ML-Logo (bootscreen.h), Live-Statusanzeige („SYNCHRON“ / „VORLAUF“ / „NACHTRUHE“ / „WINTERZEIT“), direkter Kalibrierung am Gerät, Polaritäts-Umkehr, Impulslängen-Anpassung, akustischem Feedback über einen Piezo-Buzzer (D8) sowie einer WS2812B-Status-LED an D4 (Grün = synchron, Cyan = 12V-Impuls aktiv, Orange = Schnellvorlauf, Gelb = Winterzeit-Pause, Blau = Warte auf NTP, Aus = Nachtruhe).
- Smartes Web-Dashboard: Live-NTP-Datum & Uhrzeit, mechanischer Blattstand, Gesamtzähler der geschalteten Impulse, 1-Klick-Buttons für „+1 Minute vorschalten“ und „Polarität umkehren“, bequeme Blätter-Kalibrierung per Uhrzeit-Eingabe, Ereignis-Protokoll (letzte 40 Vorgänge mit CSV-Export), JSON-Backup & Restore sowie passwortgeschützte Einstellungen für Impulslänge (300–1500 ms), Schnellvorlauf-Pause (800–3000 ms), ntfy-Push-Server & Kanal, Nachtruhe-Zeiten, NTP-Zeitserver, Ton-/LED-Steuerung, Passwort-Änderung, WLAN-/Werks-Reset, ESP-Neustart und direktes Browser-Firmware-Update (.bin).
- WLAN & kabellose Updates (OTA & Web-Updater): Integrierter WiFiManager (WLAN: Fallblattuhr-Setup / IP: 192.168.4.1), automatische Uhrzeit-Synchronisation (NTP) sowie kabellose Firmware-Updates sowohl direkt aus der Arduino IDE (ArduinoOTA) als auch per .bin-Upload direkt im Web-Dashboard.

1.1 Warum eine eigene smarte Mutteruhr statt eines einfachen Taktgebers? (Pro & Kontra)
Vorteile der Smarten Fallblattuhr Pro (Pros)
- 100 % autonom & atomuhrgenau: Kein manuelles Nachstellen bei Stromausfällen oder bei der Sommer-/Winterzeitumstellung mehr nötig.
- Mechanikschonender Betrieb: Einstellbare Impulslänge und definierte Ruhepausen beim Schnellvorlauf schonen die 40–50 Jahre alte Spule und Mechanik der Siemens-Uhr.
- Nachtruhe-Funktion: Auf Wunsch bleibt die Uhr nachts komplett lautlos stehen und holt die verpassten Minuten morgens zur eingestellten Weckzeit automatisch nach.
- Unauffällige Integration: Die kompakte Elektronik (Wemos D1 Mini, DRV8871/L298N, Step-Down-Wandler) passt problemlos unsichtbar mit in das Gehäuse der Fallblattuhr.

Vorteile eines simplen Quarz-Taktgebers (Kontras des ESP8266-Controllers)
- Geringerer Ruhestrom: Ein reiner Quarz-Impulsgeber ohne WLAN benötigt weniger Standby-Strom, bietet dafür aber weder automatische Zeitumstellung noch Web-Kalibrierung oder Schnellvorlauf nach Stromausfall.

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: Hardware & 12V-Stromversorgung vorbereiten
1. Stelle den DC-DC Step-Down-Wandler (LM2596 oder MP1584EN) an einem 12V-DC-Netzteil mit einem Multimeter vorab auf exakt 5,0 V DC ein, BEVOR du den Wemos D1 Mini anschließt.
2. Verbinde 12V+ und GND mit der H-Brücke (DRV8871 oder L298N). WICHTIG bei Verwendung eines L298N: Ziehe den 5V-Regler-Jumper auf der Platine ab, damit der Wemos sauber über den Step-Down-Wandler versorgt wird (bei Spannungen über 12 V überhitzt der Onboard-Regler).
3. Klemme die beiden Ausgänge OUT1 und OUT2 der H-Brücke direkt an die zwei Anschlussklemmen der Siemens-Fallblattuhr.

Schritt 2: Firmware flashen & WLAN verbinden (WiFiManager)
1. Öffne Smart_Fallblattuhr_Pro.ino in der Arduino IDE (bootscreen.h und anleitung.h müssen im selben Ordner liegen).
2. Stelle unter Werkzeuge zwingend die richtige Flash-Größe ein: Board „LOLIN(WEMOS) D1 R2 & mini“, Flash Size „4MB (FS:2MB OTA:~1019KB)“ sowie bei Erstinstallation Erase Flash „All Flash Contents“ (ohne FS-Partition werden Einstellungen und Blattstand nicht gespeichert).
3. Flashe den Sketch auf deinen Wemos D1 Mini. Nach dem Start öffnet das Gerät automatisch für 3 Minuten (180 Sekunden) den WLAN-Hotspot „Fallblattuhr-Setup“.
4. Verbinde dich mit „Fallblattuhr-Setup“ (ohne Passwort), öffne im Browser http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus, gib das WLAN-Passwort ein und bestätige mit „Save“.

Schritt 3: Ersteinrichtung im Browser & Polaritäts-Check
1. Sobald der Controller mit deinem WLAN verbunden ist, öffne http://fallblattuhr.local (oder die auf OLED-Menüseite 7 angezeigte IP-Adresse) im Browser:
  - Lege dein persönliches Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
  - Lies die Uhrzeit ab, die gerade mechanisch auf den Fallblättern steht (z. B. 14:22), und trage sie als Startwert ein.
  - Prüfe die Impulslänge (Standard: 700 ms).
  - Optional: Trage deinen ntfy-Kanalnamen für Push-Mitteilungen ein.
2. Klicke auf „Einrichtung abschließen & starten“.
3. Polaritäts-Test: Falls der erste Impuls das Fallblatt nicht weiterbewegt (weil zufällig dieselbe Polarität gesendet wurde wie beim letzten Impuls in den 80er Jahren), klicke im Web-Dashboard oder am Drehgeber (Menüseite 3) einmal auf „Polarität umkehren“ – danach läuft die Uhr dauerhaft im Takt.

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Beim Einschalten zeigt das Display für 2,2 Sekunden den Startbildschirm („Fallblattuhr Pro – 12V Nebenuhr Sync“ inkl. ML-Logo). Nach 60 Sekunden Inaktivität schaltet sich das Display automatisch ab (OLED-Schoner) – der erste Dreh oder Klick weckt es auf.
Durch Drehen wechselst du zwischen den 7 Menü-Ansichten (ein langer Druck >= 900 ms löst auf jeder Seite sofort einen +1-Minuten-Impuls aus):

1. BLATT-STAND (1/7):
  - Zeigt groß den gespeicherten mechanischen Stand der Fallblätter sowie darunter die aktuelle NTP-Uhrzeit und nächste Schaltpolarität bzw. den Schnellvorlauf-/Nachtruhe-Status. Ein kurzer Klick löst sofort einen manuellen +1-Minuten-Impuls aus.
2. KALIBRIEREN (2/7):
  - Kurzer Klick aktiviert den Bearbeitungsmodus: Zuerst die Stunde per Drehen einstellen und klicken, danach die Minute per Drehen einstellen und mit einem weiteren Klick im LittleFS speichern.
3. POLARITÄT (3/7):
  - Zeigt die nächste Schaltpolarität (+12V / -12V). Ein kurzer Klick kehrt die Polarität dauerhaft um; ein langer Druck (>= 900 ms) schaltet +1 Minute vor.
4. 12V IMPULS (4/7):
  - Kurzer Klick aktiviert den Bearbeitungsmodus, Drehen passt die 12V-Impulsdauer in 50-ms-Schritten (300 bis 1500 ms) an, erneuter Klick speichert im Flash.
5. NACHTRUHE (5/7):
  - Kurzer Klick schaltet die Nachtruhe dauerhaft AN oder AUS und zeigt darunter den konfigurierten Zeitraum (Standard: 22:00 - 07:00 Uhr).
6. TON & LED (6/7):
  - Zeigt den Status von Piezo-Buzzer und Status-LED. Ein kurzer Klick schaltet die akustischen Signale AN oder AUS.
7. WLAN & INFO (7/7):
  - Zeigt die lokale IP-Adresse, die WLAN-Signalstärke in dBm, den Gesamtzähler der geschalteten Minutenimpulse sowie die Adresse http://fallblattuhr.local. Ein kurzer Klick startet den LED-Regenbogentest.

4. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)
A. Pin-Belegung am Wemos D1 Mini
- 1,3" OLED Display (SH1106): VCC / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- 1,3" OLED Display (SH1106): SCL / SDA -> Wemos D1 / D2 (I2C Takt- und Datenleitung, Ausrichtung: U8G2_R0)
- Drehgeber (KY-040): + / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- Drehgeber (KY-040): CLK / DT / SW -> Wemos D6 / D7 / D3 (Drehrichtung A/B und Tastendruck)
- 12V H-Brücke (DRV8871 / L298N): IN1 / IN2 -> Wemos D5 (GPIO 14) / D0 (GPIO 16) (Steuersignale für polwechselnde +12V / -12V Impulse)
- WS2812B LED (1 Pixel): DIN / 5V / GND -> Wemos D4 (mit 330 Ohm Schutzwiderstand) / 5V / G (farbliche Statusanzeige & Impuls-Blitz)
- Piezo-Buzzer (passiv): + / - -> Wemos D8 (GPIO 15) / G (akustische Rückmeldung & Sync-Melodie)
- Stromversorgung Wemos D1 Mini: 5V / G -> Ausgang OUT+ / OUT- des auf 5,0 V eingestellten Step-Down-Wandlers (LM2596 / MP1584EN)

B. Anschluss der 12V-Leistungsseite & Uhrenspule (Sicherheitshinweis!)
- 12V-Netzteil: Versorgt parallel den Eingang (IN+ / IN-) des Step-Down-Wandlers sowie den Leistungseingang (VM / GND) der H-Brücke. Niemals 12 V direkt an einen Pin des Wemos D1 Mini anlegen!
- L298N-Hinweis: Wird statt eines DRV8871 ein klassisches L298N-Modul verwendet, empfiehlt es sich, den 5V-Enable-Jumper auf der Platine abzuziehen und den Wemos über den separaten Step-Down-Wandler mit stabilen 5,0 V zu versorgen (bei Spannungen über 12 V muss der Jumper zwingend abgezogen werden).
- Siemens-Fallblattuhr: Die beiden Ausgänge OUT1 und OUT2 der H-Brücke werden direkt mit den zwei Anschlussklemmen des Uhrenwerks verbunden.
)rawliteral";