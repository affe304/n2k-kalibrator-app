# N2K-kalibrator v3.1 (ESP32)

Kalibrerar vind, logg, kurs och djup på NMEA 2000 och skickar ut de rättade värdena på bussen. Plattan visar seglingsdata, vind, prestanda och kalibrering via WiFi.

## Kom igång
1. Flasha: `pio run -e tcan485 -t upload` (eller `-e devkit` för ESP32-DevKit + SN65HVD230 på GPIO17/16).
2. Anslut plattan till WiFi **N2K-Calibrator** (fabrikslösen `sailing1234` – byt det under Inställningar → Kalibratorns WiFi-lösenord) och öppna **http://192.168.4.1**.
3. Lägg sidan på hemskärmen och sätt plattans skärmsläckning till "aldrig".

## Appen
| Flik | Innehåll |
|---|---|
| **Segling** | TWS, TWA, STW, VMG, % av bästa, AWS, AWA, kurs, djup, krängning, SOG, TWD, mål-TWA ("gå 3° högre"). Rått värde under varje siffra. TWS-graf för 10 min. Tryck på en ruta för helskärm. |
| **Vind** | Vindinstrument (AWA, TWA och mål-TWA), vindskift med lyft/ras på aktuell bog, TWD-graf för 15 min. |
| **Prestanda** | Egen polar som lär sig själv, målvinklar för bästa VMG, slag- och gippanalys (vinkel, fartfall, återhämtning och förlorade meter), seglingspass (distans, maxvärden, antal slag) och nedladdning av CSV-logg (upp till ca 1 h). |
| **Kalibrering** | Sex steg i rätt ordning, med status och förslag som sparas med ett tryck. |

Överst finns läget (kryss/slör/läns), lyft/ras, larm och tema (mörkt, dag eller rött nattläge).

## Kalibrering – gör i den här ordningen
1. **Kompassvarv.** Motora ett lugnt varv i 2–4 kn. Kursen jämförs med GPS och deviationen fylls i per 45°.
2. **Logg mot GPS.** 30 s åt varje håll på samma linje i strömfritt vatten.
3. **Logg per krängning.** Mäts automatiskt hela tiden (krängning från PGN 127257, t.ex. DST810). Använd bara den om staplarna inte är platta, och stäng då av givarens egen korrigering så att det inte korrigeras två gånger.
4. **Nolla AWA.** Motora rakt mot vinden och tryck.
5. **TWA på kryss.** Om TWD hoppar vid slag föreslås en korrektion av |AWA|. Ta flera slag i jämn vind, eftersom pendlande vind i takt med slagen ger falska hopp.
   - **5b. Masttvist (valbar, av från början).** Rättar AWA för sig på varje bog och växer med AWS². Mät vindriktningen för motor med seglen nere, segla kryss, och mät gärna för motor igen, allt inom en timme. Kan krocka med RSW:ens egen funktion: den kompenserar själv för masttvist, så felet kan rättas två gånger. Inte provat på sjön än. Jämför hoppet vid slag före och efter.
6. **TWS kryss mot läns.** AWS-faktor per vindvinkel så att vindstyrkan inte ändras med kursen.
7. **Djup.** Offset från givaren (+ till vattenlinjen, − till kölen), eller skriv in ett känt djup så räknas offseten ut.
8. **Vattentemperatur.** Offset, eller skriv in rätt temperatur från en termometer.

Steg 5 och 6 påverkar varandra lite. Ta två omgångar så att det landar.

### Avancerat: vindtabeller per vindstyrka
Störningen från masttoppen ändras med vindstyrkan, så en enda tabell kan bli rätt i medelvind men fel i lätt och hård vind. Under **Inställningar → Avancerat: vindtabeller per vindstyrka** får lätt, medel och hård vind (mittpunkter 6, 11 och 17 kn, går att ändra) egna AWS- och AWA-tabeller. Mellan mittpunkterna vägs tabellerna ihop efter kalibratorns utjämnade TWS, så att inget hoppar när vinden ändras.
- Första gången läget slås på kopieras de vanliga tabellerna till alla tre, så inget ändras i stunden.
- Mätningarna hamnar av sig själva i den vindstyrka som gäller just nu. I appens steg 5 och 6 väljer du vilken vindstyrka som visas och sparas med **Använd**.
- Simuleringen i `test/sim.cpp` visar skillnaden: med fel som beror på vindstyrkan blir en tabell kalibrerad i medelvind ca +4 % fel i 6 kn och −5 % i 17 kn. Per vindstyrka blir alla under 0,3 %.

Ordningen spelar roll. Kompassfel ger falska TWD-hopp, och loggfel ger falsk TWS-skillnad. Testet i `test/sim.cpp` visar att förslagen hittar inlagda fel och att TWS-skillnad och TWD-hopp krymper mot noll efter två omgångar.

## RSW-test (Vind-fliken)
Om en annan enhet, t.ex. Raymarine RSW, skickar egen sann vind (130306 med vatten- eller markreferens) läser kalibratorn den. Den jämförs sedan på samma sätt som kalibratorns egen:
- **TWS kryss mot läns** ska vara under 3 %.
- **TWD-hopp vid slag** ska vara under 2°.

Appen ger ett utlåtande: "RSW ok" eller "RSW visar X". Om kalibratorns vind är bättre, slå på **Egen sann vind ut**. Kalibratorn skickar då sann vind (vattenreferens plus TWD) ur sina kalibrerade värden, och du väljer den som källa i plottern. Knappen **Vindkorrigering** stänger av AWA- och AWS-korrigeringen, så att du kan mäta RSW:en orörd.

RSW läser själv kurs (127250), krängning (127257) och logg (128259) från bussen. Gör därför kompassvarv och logg mot GPS först. I läget `dubbel` ser RSW:en bara kalibratorns kalibrerade logg.

## Vad som går ut på bussen
- Kalibrerat: **130306** (skenbar vind, och sann vind om du slår på det), **128259** (STW), **127250** (kurs), **128267** (djup med offset), vattentemperatur i **130310**, **130311**, **130312** och **130316** (samma PGN som givaren skickar).
- Med två bussar skickas övrig standarddata vidare till plotterbussen, men aldrig tillverkarspecifika meddelanden (t.ex. Raymarines autopilot, larm och skärmsynk), eftersom de hör ihop med avsändarens adress.
- Läses men skickas inte om: **127257** (krängning), **127258** (variation), **129026** (COG/SOG).
- Sann vind räknar plottern själv ur de kalibrerade värdena. ESP32:an räknar den bara för appen.

**Två lägen:**
- **En bus (standard):** kalibratorn skickar med egen källadress. Välj "N2K Kalibrator" som källa i plottern.
- **`dubbel`:** givarna sitter bakom kalibratorn på ett eget segment.
- **Två ESP (ESP TX/RX + ESP RX):** givarna sitter på ett eget segment och ESP RX lyssnar där. ESP RX syns i plotterns enhetslista på givarbussen som "N2K Kalibrator givarsida", men skickar ingen data och kan inte väljas som källa. CTX på ESP RX måste vara kopplad till GPIO17 för det. Kan kortet inte sända går det över till att bara lyssna, så att datan fortsätter att komma fram. Status finns på ESP RX:s `/api/info` (`node`, `addr`, `why`).

## Polaren
Den sparar bästa 10-sekundersfarten per TWS (4–24 kn) och TWA (30–180°), men bara när kursen varit stadig. Den sparas i ESP32:an var femte minut och med "Spara nu". Radera den om du byter segel eller båt.

## Enheter och NMEA (/enheter)
- **Enheter:** alla enheter som hörs, per buss, med tillverkare och typ (adressanspråk 60928), modell, program och serienummer (produktinfo 126996) och varje PGN de skickar med avkodat värde och takt. På plotterbussen frågar kalibratorn själv efter namn och produktinfo medan sidan är öppen. Givarbussen hörs bara, så där syns modellnamn först när plottern på den bussen frågar, och annars gissas typen av datan.
- **Flöde:** de senaste meddelandena med tid, buss, avsändare, PGN, avkodat värde och rådata. Filter, paus och val av buss. "Skickat" är det kalibratorn själv skickar.

## Test in och ut (/test)
För varje värde (AWA, AWS, STW, kurs, djup, vattentemperatur): råvärdet från givaren, det kalibrerade värdet, vad som senast gick ut till plottern och ändringen. Sidan säger om det kalibrerade värdet går ut, och varnar om plottern får samma värde från en annan källa (välj då N2K Kalibrator som källa i plottern).
**Testa i plottern** lägger på en tydlig avvikelse i 30 s (vind och kurs +15°, AWS +5 kn, STW +1 kn, vattentemperatur +3 °C, djup 1 m grundare) och går sedan tillbaka av sig själv. Samma ändring ska synas på plottern. Testa inte med autopiloten inkopplad. Finns också under Kalibrering → Kontrollera mot plottern.

## Simulerat AIS-mål
Knappen **AIS** på kartan slår av och på ett gult testmål ("TESTMÅL (simulerat)") som kör förbi båten, för att prova kartan och CPA. Det finns bara i appen och skickas aldrig till plottern.

## Inställningar (/installningar)
Allt finns där att justera för hand: tabeller för AWS och AWA, krängningstabell, deviation, djupoffset, variation (från bussen eller manuell), larm för grunt vatten och hård vind, källadress per givare och båtens WiFi.

## Filer
- `src/core.h`: all kalibrering och analys. Den använder ingen Arduino-kod och kan testas på datorn.
- `src/main.cpp`: N2K, WiFi och webb-API.
- `src/app.html`: plattappen. `tools/embed.py` bygger `page_app.h` automatiskt vid bygget.
- `test/sim.cpp`: simulerad segling med kända fel:
  `g++ -std=c++11 -I src -I <ArduinoJson>/src test/sim.cpp -o sim && ./sim`
- `test/twist_test.cpp`: masttvist (rättning per bog med AWS², vindriktning för motor som facit, pendlande vind, vad hoppet följer). Byggs som `lee_test`.
- `test/lee_test.cpp`: avdrift (förslag på K ur hoppet vid slag), stadig vind före start och polar per bog:
  `g++ -std=c++17 -I src -I <ArduinoJson>/src test/lee_test.cpp -o lt && ./lt`

## API
`/api/live` (2 Hz), `/api/stats`, `/api/polar`, `/api/config` (GET/POST), `/api/action?do=…` (POST), `/api/log.csv`, `/api/devices` (enhetslistan), `/api/flow?since=N` (meddelanden efter nummer N), `/api/verify` (testsidan), `/api/action?do=test&q=awa|aws|stw|hdg|dep|tmp` och `do=testStop`. `/api/strip?s=1800` (stripchart var 2:a sekund: TWD, TWS kalibrerat och rått, STW, krängning, avdrift). `do=applyLee` / `do=leeOff` (avdrift). `/api/start` tar `{"hold":true}` för att hålla vinden för hand. `do=applyAws` och `do=applyTwa` tar `&band=0|1|2` i det avancerade läget. `/api/apqr` ger namn och lösenord för QR-koden (bara till enheter på N2K-Calibrator).

## Hårdvara
LilyGO T-CAN485 (CAN på GPIO27/26), eller ESP32-DevKit + SN65HVD230 (CTX → GPIO17, CRX → GPIO16) + Traco TSR 1-2450. Kortets 120 Ω-terminering ska vara av på dropkabel. Gärna en TVS-diod (P6KE27CA) över 12 V.

## Skärmkalibratorn (Freenove FNK0104S)
Samma kalibrator på ett ESP32-S3-kort med 4" pekskärm (480x320), byggs med `pio run -e skarm -t upload`.
Allt i appen fungerar som vanligt. Dessutom visar skärmen fem sidor:

1. **Vind** – instrument med skenbar och sann vind, fart, vindstyrkor, vindriktning och djup.
2. **Prestanda** – procent av målfarten (målpolaren, annars egen polar) med en gubbe som ler, är sur eller har solglasögon, krängning och följd båt.
3. **Race** – spökbåten (avstånd, före/efter), följd båt, vindskift de senaste 15 min (lyft/ras), toppfart, slag och distans.
4. **Spår** – de senaste 4 timmarnas spår med AIS-båtar, spöket, vindpil och skalstock.
5. **Status** – firmware, buss, WiFi, SD, minne och knappar: simulatorn på/av, nattläge (allt rött) och ljusstyrka.

Svep åt sidan eller tryck vid vänster/höger kant för att byta sida. Ny toppfart firas med konfetti, slag och gippar
visas som en kort ruta och "DU LEDER!" när du går förbi spöket. Sida, nattläge och ljusstyrka sparas.

**Koppling:** CAN-transceivern SN65HVD230 på kortets UART-kontakt: TXD (IO43) → CTX, RXD (IO44) → CRX, GND.
3,3 V till transceivern från I2C-kontakten (UART-kontaktens matning är 5 V). USB-C är S3:ans egen USB, så
serieutskrifter och uppladdning går via den. SD-kortet sitter i kortets egen kortplats (SDIO).
Kortet har en CAN-styrenhet: kör **En buss** (B&G) eller bara lyssna. Delad buss med ESP RX går inte på det här kortet.

**Första gången** kan `firmware-skarm-fnk0104s-hel.bin` från releasen skrivas på adress 0x0 med en webbflashare
(t.ex. espressif.github.io/esptool-js) – håll BOOT intryckt när USB ansluts om kortet inte hittas. Sedan uppdaterar appen
kortet själv (den känner igen skärmkortet och skickar rätt fil).

**Flasha från Windows utan att bygga:** S3-bygget kan stoppa på Windows med "CreateProcess: No such file or directory"
(kommandoraden blir för lång). Lägg då `firmware-skarm-fnk0104s-hel.bin` som `firmware/bin/skarm-hel.bin` och kör
Upload i miljön `skarm_bin` – den flashar den färdiga filen.

**Förhandsvisa sidorna på datorn:** `tools/skarm_preview/bygg.sh` ritar alla sidor med exempeldata till PNG-bilder.

## SD-modul på ESP TX/RX (DevKit)
Allt på kortets vänstra sida (samma sida som VIN och GND):

| SD-modulen | ESP32-DevKit |
|---|---|
| VCC | VIN (5 V) |
| GND | GND |
| CS | GPIO 32 |
| SCK | GPIO 14 |
| MISO | GPIO 27 |
| MOSI | GPIO 13 |

GPIO 12 används inte: den styr flashminnets spänning vid start, och SD-kortets pull-up kan då hindra kortet från att starta.
Formatera kortet som FAT32 och packa upp `karta-vastkusten.zip` i roten.
