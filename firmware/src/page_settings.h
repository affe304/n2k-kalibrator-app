#pragma once
#include <pgmspace.h>

const char SETTINGS_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="sv"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>N2K Kalibrator</title>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Semi+Condensed:wght@500;600;700&family=IBM+Plex+Sans:wght@400;500;600&display=swap">
<style>
:root{--bg:#0d1b2a;--card:#1b263b;--fg:#e0e6ed;--mut:#8a9bb0;--acc:#4cc9f0;--ok:#80ed99;--warn:#ffb703}
*{box-sizing:border-box}body{margin:0;font-family:system-ui,sans-serif;background:var(--bg);color:var(--fg)}
header{padding:14px 16px;gap:10px;font-weight:600;font-size:18px;display:flex;justify-content:space-between;align-items:center}
header small{color:var(--mut);font-weight:400;font-size:12px}
.card{background:var(--card);margin:10px;border-radius:12px;padding:14px}
h2{margin:0 0 10px;font-size:15px;display:flex;justify-content:space-between;align-items:center}
.live{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;font-variant-numeric:tabular-nums;margin-bottom:10px}
.live div{background:var(--bg);border-radius:8px;padding:6px 8px}
.live b{display:block;font-size:20px}.live span{font-size:11px;color:var(--mut)}
.cal b{color:var(--ok)}
label{display:flex;justify-content:space-between;align-items:center;margin:6px 0;font-size:14px;gap:10px}
input[type=number]{width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg);font-size:15px}
.dev{display:grid;grid-template-columns:repeat(4,1fr);gap:6px}
.dev label{flex-direction:column;align-items:stretch;margin:0;font-size:12px;color:var(--mut)}
.dev input{width:100%}
button{background:var(--card2);color:var(--fg);border:0;border-radius:8px;padding:8px 12px;font-size:14px;margin:4px 4px 0 0}
button.pri{background:var(--acc);color:#000;font-weight:600}
.save{position:sticky;bottom:0;background:var(--bg);padding:10px;text-align:center}
.save button{width:100%;padding:14px;font-size:16px}
.hint{font-size:12px;color:var(--mut);margin:6px 0 0}
#msg{color:var(--ok);font-size:13px;height:16px}
.stale{opacity:.35}
.pnav{display:flex;gap:8px;flex-wrap:wrap;padding:0 16px 12px}.pnav a{flex:1;min-width:max-content;text-align:center;padding:12px 14px;border-radius:12px;background:var(--card,#1b263b);border:1px solid var(--line,#2b3a55);color:var(--fg,#e0e6ed);text-decoration:none;font-weight:600;font-size:15px}.pnav a.on{background:var(--acc,#4cc9f0);border-color:var(--acc,#4cc9f0);color:#000}

/* Appens färger och teman */:root{--bg:#0C151A;--card:#121F26;--card2:#18282F;--fg:#E4ECEF;--mut:#8599A2;--line:#24363F;--acc:#D95A96;--ok:#6BCB93;--warn:#F0B35A;--bad:#F08A80}body.day{--bg:#F3F6F7;--card:#FFFFFF;--card2:#EEF2F4;--fg:#14232B;--mut:#66777F;--line:#D5DEE2;--acc:#B8246E;--ok:#1D7A4A;--warn:#A15C00;--bad:#B3261E}body.red{--bg:#000;--card:#120000;--card2:#1e0000;--fg:#ff3b30;--mut:#a3261f;--acc:#ff3b30;--ok:#ff3b30;--warn:#ff3b30;--bad:#ff3b30;--line:#2a0000}body{font-family:"IBM Plex Sans",system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}h1,h2,h3{font-family:"Barlow Semi Condensed","Roboto Condensed","Arial Narrow",system-ui,sans-serif}input,td,.v,b{font-variant-numeric:tabular-nums}button.pri,.pri{background:var(--acc);color:#fff}body.red button.pri{color:#000}
table.gpsT{margin-top:10px;border-collapse:collapse}table.gpsT td,table.gpsT th{padding:4px 8px;text-align:left}
</style></head><body>
<div id="tbar" data-title="Inställningar"><small id="stat">–</small></div><script src="meny.js"></script>

<div class="card"><h2>Racefunktioner</h2>
 <label>Avdrift i sann vind<input type="checkbox" id="leeOn"></label>
 <label>Stadig vind till plottern före start<input type="checkbox" id="holdOn"></label>
 <label>Stripchart (kalibrerat mot rått)<input type="checkbox" id="stripOn"></label>
 <label>Polar per bog<input type="checkbox" id="polTackOn"></label>
 <label>Masttvist (rättar AWA per bog)<input type="checkbox" id="twistOn"></label>
 <p class="hint">Slå av det du inte vill ha. Av betyder att kalibratorn inte räknar, skickar eller sparar något för funktionen och att appen gömmer den. Inställningarna för avdrift och stadig vind finns längre ner.</p>
</div>

<div class="card"><h2>Vind (skenbar) <label><input type="checkbox" id="enWind">på</label></h2>
 <div class="live" id="l-wind"></div>
 <label>AWA-offset (°)<input type="number" step="0.5" id="awaOffset"></label>
 <p class="hint" id="bandsOnHint" style="display:none;color:var(--warn)">Vindtabeller per vindstyrka är på (se Avancerat nedan). Tabellerna här används inte då.</p>
 <p class="hint">AWS-faktor per skenbar vindvinkel (interpoleras). Kryss brukar behöva lägre värde än läns:</p>
 <div class="dev" id="awsT"></div>
 <p class="hint">AWA-korrektion (°) som läggs till |AWA| per vinkel. Fylls i av steg 5 i appens kalibrering:</p>
 <div class="dev" id="awaT"></div>
 <label>Källadress (255 = alla)<input type="number" id="srcWind"></label>
 <button onclick="zeroAWA()">Nolla AWA nu (rakt mot vinden)</button>
 <p class="hint">Motora rakt mot vinden och tryck. Kontrollera sedan att AWA blir lika på babord och styrbord bog.</p>
</div>

<div class="card"><h2>Avancerat: vindtabeller per vindstyrka <label><input type="checkbox" id="twsBands" onchange="bandsUi()">på</label></h2>
 <p class="hint">Störningen från masttoppen ändras med vindstyrkan. Här får lätt, medel och hård vind egna AWS- och AWA-tabeller. Mellan mittpunkterna vägs tabellerna ihop efter TWS, så att inget hoppar. Första gången det slås på kopieras de vanliga tabellerna till alla tre, så inget ändras i stunden. Kalibrera sedan varje vindstyrka i appens steg 5 och 6.</p>
 <div id="bandBox" style="display:none">
  <p class="hint">Mittpunkt för varje vindstyrka (TWS, kn):</p>
  <div class="dev" id="bandTwsT"></div>
  <div style="margin:10px 0 4px" id="bandTabs"></div>
  <p class="hint" id="bandNowTxt"></p>
  <p class="hint">AWS-faktor per skenbar vindvinkel:</p>
  <div class="dev" id="bAwsT"></div>
  <p class="hint">AWA-korrektion (°) som läggs till |AWA|:</p>
  <div class="dev" id="bAwaT"></div>
 </div>
</div>

<div class="card"><h2>Fart genom vatten <label><input type="checkbox" id="enStw">på</label></h2>
 <div class="live" id="l-stw"></div>
 <label>Faktor<input type="number" step="0.01" id="stwFactor"></label>
 <label>Källadress (255 = alla)<input type="number" id="srcStw"></label>
 <button id="btnStw" onclick="avgStw()">Mät mot SOG (30 s)</button>
 <p class="hint">Kör i strömfritt vatten, gärna båda riktningarna och använd medelvärdet.</p>
</div>

<div class="card"><h2>Logg per krängning <label><input type="checkbox" id="heelOn">på</label></h2>
 <div class="live" id="l-heel"></div>
 <p class="hint">STW-faktor per krängning (B = babord nere). Fylls i av steg 3 i appens kalibrering. Använd inte om givaren redan korrigerar själv.</p>
 <div class="dev" id="heelT"></div>
 <label>Källadress krängning (255 = alla)<input type="number" id="srcHeel"></label>
</div>

<div class="card"><h2>Sann vind ut</h2>
 <label>Skicka egen sann vind (130306)<input type="checkbox" id="sendTrue"></label>
 <p class="hint">Kalibratorn räknar sann vind ur kalibrerad AWA, AWS och STW. Välj den som källa i plottern om den är bättre än t.ex. RSW:s. Se RSW-testet under Vind i appen.</p>
</div>

<div class="card"><h2>Avdrift</h2>
 <label>Avdriftsfaktor K<input type="number" step="0.5" min="0" max="25" id="leeK"></label>
 <label>Visa i plottern som<select id="leeShow"><option value="1">daggpunkt (°C = grader avdrift)</option><option value="2">skenbar vindköld (°C = grader avdrift)</option><option value="3">lufttemperatur (°C = grader avdrift)</option><option value="0">bara PGN 128000</option></select></label>
 <p class="hint">Avdrift i grader = K × krängning ÷ STW². Med K 10, 20° krängning och 6 kn blir det 5,6°. Båten rör sig då genom vattnet i en annan kurs än fören pekar, och sann vind räknas mot den. Avdriften skickas som PGN 128000, men Axiomen visar inte den. Därför går den också ut som en temperatur som Axiomen kan visa i en datarad: lägg till Daggpunkt (eller det du valt) under Miljö. Minus = båten glider åt babord. Välj ett värde som ingen riktig givare skickar på bussen. Låt appens kalibrering (steg 5) föreslå K efter några slag. Kräver krängningsgivare.</p>
</div>

<div class="card"><h2>Masttvist</h2>
 <label>Vind från babord, ° vid 20 kn AWS<input type="number" step="0.1" min="-10" max="10" id="twistP"></label>
 <label>Vind från styrbord, ° vid 20 kn AWS<input type="number" step="0.1" min="-10" max="10" id="twistS"></label>
 <p class="hint">Grader som läggs till vindvinkeln på kryss. Rättningen växer med lasten i riggen: en fjärdedel vid 10 kn skenbar vind, hel vid 20 kn. Den slutar växa vid 25 kn och påverkar inte läns. Slås på under Racefunktioner. Låt helst appens kalibrering (steg 5b) föreslå värdena. <b>Kan krocka med RSW:ens egen funktion:</b> Raymarine RSW kompenserar själv för masttvist, så felet kan rättas två gånger eller ändras när RSW:en kalibrerar om sig. Blir hoppet vid slag större: slå av funktionen eller sätt båda värdena till 0.</p>
</div>

<div class="card"><h2>Stadig vind före start</h2>
 <label>Under fart (kn)<input type="number" step="0.5" min="1" max="6" id="holdKn"></label>
 <p class="hint">Under startsekvensen (15 min före till 1 min efter skottet) eller när du trycker Håll vinden i Race-fliken: när farten är under gränsen eller båten girar skickas den senaste stadiga TWD och TWS i stället för den sanna vinden, som annars slänger när båten står still. Axiomens SmartStart, bias och laylines blir lugna. Gäller bara Egen sann vind ut.</p>
</div>

<div class="card"><h2>Variation</h2>
 <label>Källa (0 = från bussen, 1 = manuell)<input type="number" min="0" max="1" id="varMode"></label>
 <label>Manuell variation (°, + = ost)<input type="number" step="0.1" id="varManual"></label>
 <p class="hint">Behövs för kompassvarvet och sann vindriktning. I Sverige ca +5 till +8°.</p>
</div>

<div class="card"><h2>Larm</h2>
 <label>Grunt vatten under (m, 0 = av)<input type="number" step="0.1" id="alarmDepth"></label>
 <label>Hård vind över (kn TWS, 0 = av)<input type="number" step="1" id="alarmTws"></label>
 <p class="hint">Larmar på plattan (tryck "Ljud av" en gång så blir det "Ljud på").</p>
</div>

<div class="card"><h2>Kurs <label><input type="checkbox" id="enHdg">på</label></h2>
 <div class="live" id="l-hdg"></div>
 <label>Offset (°)<input type="number" step="0.5" id="hdgOffset"></label>
 <label>Källadress (255 = alla)<input type="number" id="srcHdg"></label>
 <p class="hint">Deviation (°) som läggs till vid respektive okalibrerad kurs, interpoleras däremellan:</p>
 <div class="dev" id="dev"></div>
</div>

<div class="card"><h2>GPS och antennernas plats</h2>
 <div style="display:flex;gap:18px;align-items:flex-start;flex-wrap:wrap">
 <svg id="gpsBoat" viewBox="0 0 80 160" width="70" height="140" aria-label="Båten ovanifrån med antennernas plats">
  <path d="M40 4 C62 40 66 90 60 156 L20 156 C14 90 18 40 40 4Z" fill="none" stroke="currentColor" stroke-opacity=".5" stroke-width="2"/>
  <line x1="40" y1="4" x2="40" y2="156" stroke="currentColor" stroke-opacity=".2" stroke-dasharray="3 4"/>
  <circle cx="40" cy="4" r="3.5" fill="var(--cal,#5B93E6)"/>
  <circle id="gpsDot" cx="40" cy="4" r="5" fill="var(--acc,#D95A96)"/><text id="gpsT1" x="40" y="4" font-size="9" fill="#fff" text-anchor="middle" dy="3">1</text>
  <circle id="gpsDot2" cx="40" cy="4" r="5" fill="var(--warn,#F0B35A)" style="display:none"/><text id="gpsT2" x="40" y="4" font-size="9" fill="#000" text-anchor="middle" dy="3" style="display:none">2</text>
 </svg>
 <div style="display:grid;grid-template-columns:auto auto auto;gap:6px 12px;align-items:center">
  <span></span><b>GPS 1</b><b>GPS 2</b>
  <span>Källadress</span><input type="number" id="gpsSrc1" min="0" max="255" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"><input type="number" id="gpsSrc2" min="0" max="255" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)">
  <span>Bakom fören (m)</span><input type="number" step="0.1" min="0" max="40" id="gpsAft" oninput="gpsDraw()" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"><input type="number" step="0.1" min="0" max="40" id="gpsAft2" oninput="gpsDraw()" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)">
  <span>Från mitten (m, + sb, − bb)</span><input type="number" step="0.1" min="-10" max="10" id="gpsStb" oninput="gpsDraw()" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"><input type="number" step="0.1" min="-10" max="10" id="gpsStb2" oninput="gpsDraw()" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)">
 </div></div>
 <label>Använd<select id="gpsPick"><option value="0">den med bäst precision (HDOP)</option><option value="1">GPS 1, GPS 2 som reserv</option><option value="2">GPS 2, GPS 1 som reserv</option></select></label>
 <h3 style="margin:14px 0 4px">Övriga källor</h3>
 <label>Kurs och fart över grund (COG/SOG)<input type="number" id="srcCog"></label>
 <label>Variation<input type="number" id="srcVar"></label>
 <label>Rodervinkel<input type="number" id="srcRud"></label>
 <p class="hint">Automatiskt: COG/SOG tas från samma GPS som positionen. Med flera GPS (plotter, AIS, GPS-puck, instrumentsystem) väljer kalibratorn den med bäst precision (HDOP) och håller kvar den så länge den inte är klart sämre – välj GPS 1 och 2 ovan för att bestämma själv.</p>
 <label>Larm om de skiljer mer än (m, 0 = av)<input type="number" step="1" min="0" max="500" id="gpsAlarm" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"></label>
 <label>Båtens längd för bilden (m)<input type="number" step="0.5" id="gpsLen" value="12" oninput="gpsDraw()" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"></label>
 <table class="gpsT" id="gpsTab"></table>
 <p class="hint">255 i källadress betyder automatiskt för GPS 1 och ingen för GPS 2. Tryck på en hörd GPS nedan för att lägga in den. Positionen räknas om från antennen till fören med båtens kurs, och det gäller kartan, spåret, jämförelsen med AIS-båtar och rutten. Lämna 0 och 0 för att använda antennens position som den är. Positionen som plottern får ändras inte.</p>
 <p id="gpsNow" style="margin:6px 0 0;opacity:.8"></p>
</div>

<div class="card"><h2>Prestanda till plottern <label><input type="checkbox" id="humOn">på</label></h2>
 <p id="humNow" style="margin:0 0 8px;font-weight:600">–</p>
 <label>Visas som<select id="humMode"><option value="0">procent (100 = lika snabb som den följda båten)</option><option value="1">50 + skillnad (50 = lika, 55 = 5 % snabbare)</option></select></label>
 <label>Instans<input type="number" id="humInst" min="0" max="252" style="width:90px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"></label>
 <p class="hint">Välj en båt att följa i appen (markera den i kartan och tryck Följ). Kalibratorn räknar ut vår VMG i procent av den båtens, utjämnat över ungefär en minut, och skickar det som luftfuktighet (PGN 130313, utomhus). Lägg in luftfuktighet som datafält på plottern. Har båten en riktig fuktgivare: välj en annan instans och visa den instansen.</p>
</div>

<div class="card"><h2>Djup <label><input type="checkbox" id="enDepth">på</label></h2>
 <div class="live" id="l-depth"></div>
 <label>Sätt offset i N2K-meddelandet<input type="checkbox" id="depthSetOffset"></label>
 <label>Offset (m)<input type="number" step="0.05" id="depthOffset"></label>
 <label>Källadress (255 = alla)<input type="number" id="srcDepth"></label>
 <p class="hint">+ = givare till vattenlinje (djup under ytan), − = givare till kölen (djup under köl).</p>
</div>

<div class="card"><h2>Vattentemperatur <label><input type="checkbox" id="enTemp">på</label></h2>
 <div class="live" id="l-temp"></div>
 <label>Offset (°C)<input type="number" step="0.1" id="tempOffset"></label>
 <label>Källadress (255 = alla)<input type="number" id="srcTemp"></label>
 <p class="hint">Läggs till vattentemperaturen (PGN 130310, 130311, 130312 och 130316) som skickas ut kalibrerad.</p>
</div>

<div class="card"><h2>Läge</h2>
 <label><input type="checkbox" id="oneBus"> En buss – läs givarna och skicka kalibrerat på samma buss (t.ex. B&amp;G)</label>
 <p class="hint">För system där givarna inte tystnar när plottern väljer en annan källa, som B&amp;G. Kalibratorn läser på plotterbussen och skickar de kalibrerade värdena tillbaka på samma buss, även om ESP RX är ansluten (den används då inte). Välj sedan kalibratorn (Spruce Hill Calibrator) som källa för vind, fart, kurs och djup i plottern. Har båten en H5000 som redan kalibrerar: kalibrera inte samma sak på båda ställena, och ange gärna källadressen för H5000 eller givaren under respektive storhet så att kalibratorn inte läser fel källa.</p>
 <label><input type="checkbox" id="listenOnly"> Bara lyssna – skickar inget på bussen</label>
 <p class="hint">För en ensam kalibrator på den vanliga, odelade bussen. Den syns inte för plottern och påverkar inget, men du ser kalibrerade värden, statistik och kalibreringsförslag i appen. När ESP RX på givarbussen är ansluten gäller inte läget: då är plottern beroende av kalibratorn, så den skickar alltid.</p>
 <p class="hint" id="linkSt"></p>
 <button onclick="saveMode()">Spara och starta om</button>
</div>

<div class="card"><h2>Kalibratorns WiFi</h2>
 <button onclick="showQR()">Visa QR-kod för att ansluta</button>
 <p class="hint">Andra telefoner och plattor skannar koden med kameran och ansluter direkt till N2K-Calibrator. Visas bara när du själv är ansluten till N2K-Calibrator.</p>
 <p id="apInfo" style="margin:12px 0 8px;opacity:.8"></p>
 <p id="apNow" style="margin:0 0 8px;opacity:.8"></p>
 <p id="sysNow" style="margin:0 0 8px;opacity:.8"></p>
 <label>Nytt lösenord (8–63 tecken)<input type="password" id="apPass" style="width:160px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"></label>
 <button onclick="saveApPass()">Byt och starta om</button>
 <p style="margin:8px 0 0;opacity:.8">Gäller nätet N2K-Calibrator och uppdatering via VS Code. ESP RX får det nya lösenordet automatiskt. Anslut sedan telefon och platta på nytt.</p>
</div>
<div class="card"><h2>Båtens WiFi</h2>
 <p id="staInfo" style="margin:0 0 10px;font-weight:600">–</p>
 <button id="scanBtn" style="display:none" onclick="NativeNet.scanWifi()">Skanna routerns QR-kod</button>
 <label>Nätverksnamn<input type="text" id="staSsid" style="width:160px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"></label>
 <label>Lösenord<input type="password" id="staPass" style="width:160px;padding:6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg)"></label>
 <button onclick="saveWifi()">Spara och starta om</button>
 <p class="hint">Valfritt. Eget nät "N2K-Calibrator" finns alltid kvar. På båtens nät: http://calibrator.local eller IP-adressen som visas överst.</p>
</div>

<div class="card"><h2>Fabriksåterställning</h2>
 <p style="margin:0 0 8px">Alla inställningar tillbaka till leveransläget: kalibrering, källor, larm, lägen, racefunktioner och startlinjen. Loggarna på SD-kortet raderas aldrig.</p>
 <label>Radera också det inlärda (polarer, startpolar, AIS-polarer, målpolar, banor, rutter, följd båt och statistik)<input type="checkbox" id="frLearned"></label>
 <label>Återställ också WiFi (båtens nät tas bort, lösenordet blir sailing1234)<input type="checkbox" id="frWifi"></label>
 <button style="background:var(--bad,#f85149);color:#fff;border:0;border-radius:10px;padding:12px 18px;font-weight:700;margin-top:8px" onclick="factory()">Återställ och starta om</button>
 <p class="hint">Kalibratorn startar om efter en stund. Med WiFi återställt: anslut till N2K-Calibrator med lösenordet sailing1234. ESP RX hittar nätet själv. Telefoner och plattor som har banor, rutter eller AIS-polarer sparade kan lägga tillbaka dem när de ansluter – rensa dem där också om allt ska bort.</p>
</div>

<div class="save"><div id="msg"></div><button class="pri" onclick="save()">Spara</button></div>

<div id="qrBox" onclick="this.style.display='none'" style="display:none;position:fixed;inset:0;background:rgba(0,0,0,.92);z-index:99;flex-direction:column;align-items:center;justify-content:center;padding:20px;text-align:center">
 <div id="qrImg" style="width:min(80vw,340px)"></div>
 <p id="qrTxt" style="margin:14px 0 0;font-size:16px"></p>
 <p class="hint">Skanna med kameran. Tryck för att stänga.</p>
</div>

<script>/* qrcode-generator 2.0.4 (c) 2009 Kazuhiko Arase, MIT-licens. "QR Code" är ett registrerat varumärke som tillhör DENSO WAVE. */
var qrcode=function(){var t=function(t,r){var e=t,n=g[r],o=null,i=0,a=null,u=[],f={},c=function(t,r){o=function(t){for(var r=new Array(t),e=0;e<t;e+=1){r[e]=new Array(t);for(var n=0;n<t;n+=1)r[e][n]=null}return r}(i=4*e+17),l(0,0),l(i-7,0),l(0,i-7),s(),h(),d(t,r),e>=7&&v(t),null==a&&(a=p(e,n,u)),w(a,r)},l=function(t,r){for(var e=-1;e<=7;e+=1)if(!(t+e<=-1||i<=t+e))for(var n=-1;n<=7;n+=1)r+n<=-1||i<=r+n||(o[t+e][r+n]=0<=e&&e<=6&&(0==n||6==n)||0<=n&&n<=6&&(0==e||6==e)||2<=e&&e<=4&&2<=n&&n<=4)},h=function(){for(var t=8;t<i-8;t+=1)null==o[t][6]&&(o[t][6]=t%2==0);for(var r=8;r<i-8;r+=1)null==o[6][r]&&(o[6][r]=r%2==0)},s=function(){for(var t=B.getPatternPosition(e),r=0;r<t.length;r+=1)for(var n=0;n<t.length;n+=1){var i=t[r],a=t[n];if(null==o[i][a])for(var u=-2;u<=2;u+=1)for(var f=-2;f<=2;f+=1)o[i+u][a+f]=-2==u||2==u||-2==f||2==f||0==u&&0==f}},v=function(t){for(var r=B.getBCHTypeNumber(e),n=0;n<18;n+=1){var a=!t&&1==(r>>n&1);o[Math.floor(n/3)][n%3+i-8-3]=a}for(n=0;n<18;n+=1){a=!t&&1==(r>>n&1);o[n%3+i-8-3][Math.floor(n/3)]=a}},d=function(t,r){for(var e=n<<3|r,a=B.getBCHTypeInfo(e),u=0;u<15;u+=1){var f=!t&&1==(a>>u&1);u<6?o[u][8]=f:u<8?o[u+1][8]=f:o[i-15+u][8]=f}for(u=0;u<15;u+=1){f=!t&&1==(a>>u&1);u<8?o[8][i-u-1]=f:u<9?o[8][15-u-1+1]=f:o[8][15-u-1]=f}o[i-8][8]=!t},w=function(t,r){for(var e=-1,n=i-1,a=7,u=0,f=B.getMaskFunction(r),c=i-1;c>0;c-=2)for(6==c&&(c-=1);;){for(var g=0;g<2;g+=1)if(null==o[n][c-g]){var l=!1;u<t.length&&(l=1==(t[u]>>>a&1)),f(n,c-g)&&(l=!l),o[n][c-g]=l,-1==(a-=1)&&(u+=1,a=7)}if((n+=e)<0||i<=n){n-=e,e=-e;break}}},p=function(t,r,e){for(var n=A.getRSBlocks(t,r),o=b(),i=0;i<e.length;i+=1){var a=e[i];o.put(a.getMode(),4),o.put(a.getLength(),B.getLengthInBits(a.getMode(),t)),a.write(o)}var u=0;for(i=0;i<n.length;i+=1)u+=n[i].dataCount;if(o.getLengthInBits()>8*u)throw"code length overflow. ("+o.getLengthInBits()+">"+8*u+")";for(o.getLengthInBits()+4<=8*u&&o.put(0,4);o.getLengthInBits()%8!=0;)o.putBit(!1);for(;!(o.getLengthInBits()>=8*u||(o.put(236,8),o.getLengthInBits()>=8*u));)o.put(17,8);return function(t,r){for(var e=0,n=0,o=0,i=new Array(r.length),a=new Array(r.length),u=0;u<r.length;u+=1){var f=r[u].dataCount,c=r[u].totalCount-f;n=Math.max(n,f),o=Math.max(o,c),i[u]=new Array(f);for(var g=0;g<i[u].length;g+=1)i[u][g]=255&t.getBuffer()[g+e];e+=f;var l=B.getErrorCorrectPolynomial(c),h=k(i[u],l.getLength()-1).mod(l);for(a[u]=new Array(l.getLength()-1),g=0;g<a[u].length;g+=1){var s=g+h.getLength()-a[u].length;a[u][g]=s>=0?h.getAt(s):0}}var v=0;for(g=0;g<r.length;g+=1)v+=r[g].totalCount;var d=new Array(v),w=0;for(g=0;g<n;g+=1)for(u=0;u<r.length;u+=1)g<i[u].length&&(d[w]=i[u][g],w+=1);for(g=0;g<o;g+=1)for(u=0;u<r.length;u+=1)g<a[u].length&&(d[w]=a[u][g],w+=1);return d}(o,n)};f.addData=function(t,r){var e=null;switch(r=r||"Byte"){case"Numeric":e=M(t);break;case"Alphanumeric":e=x(t);break;case"Byte":e=m(t);break;case"Kanji":e=L(t);break;default:throw"mode:"+r}u.push(e),a=null},f.isDark=function(t,r){if(t<0||i<=t||r<0||i<=r)throw t+","+r;return o[t][r]},f.getModuleCount=function(){return i},f.make=function(){if(e<1){for(var t=1;t<40;t++){for(var r=A.getRSBlocks(t,n),o=b(),i=0;i<u.length;i++){var a=u[i];o.put(a.getMode(),4),o.put(a.getLength(),B.getLengthInBits(a.getMode(),t)),a.write(o)}var g=0;for(i=0;i<r.length;i++)g+=r[i].dataCount;if(o.getLengthInBits()<=8*g)break}e=t}c(!1,function(){for(var t=0,r=0,e=0;e<8;e+=1){c(!0,e);var n=B.getLostPoint(f);(0==e||t>n)&&(t=n,r=e)}return r}())},f.createTableTag=function(t,r){t=t||2;var e="";e+='<table style="',e+=" border-width: 0px; border-style: none;",e+=" border-collapse: collapse;",e+=" padding: 0px; margin: "+(r=void 0===r?4*t:r)+"px;",e+='">',e+="<tbody>";for(var n=0;n<f.getModuleCount();n+=1){e+="<tr>";for(var o=0;o<f.getModuleCount();o+=1)e+='<td style="',e+=" border-width: 0px; border-style: none;",e+=" border-collapse: collapse;",e+=" padding: 0px; margin: 0px;",e+=" width: "+t+"px;",e+=" height: "+t+"px;",e+=" background-color: ",e+=f.isDark(n,o)?"#000000":"#ffffff",e+=";",e+='"/>';e+="</tr>"}return e+="</tbody>",e+="</table>"},f.createSvgTag=function(t,r,e,n){var o={};"object"==typeof arguments[0]&&(t=(o=arguments[0]).cellSize,r=o.margin,e=o.alt,n=o.title),t=t||2,r=void 0===r?4*t:r,(e="string"==typeof e?{text:e}:e||{}).text=e.text||null,e.id=e.text?e.id||"qrcode-description":null,(n="string"==typeof n?{text:n}:n||{}).text=n.text||null,n.id=n.text?n.id||"qrcode-title":null;var i,a,u,c,g=f.getModuleCount()*t+2*r,l="";for(c="l"+t+",0 0,"+t+" -"+t+",0 0,-"+t+"z ",l+='<svg version="1.1" xmlns="http://www.w3.org/2000/svg"',l+=o.scalable?"":' width="'+g+'px" height="'+g+'px"',l+=' viewBox="0 0 '+g+" "+g+'" ',l+=' preserveAspectRatio="xMinYMin meet"',l+=n.text||e.text?' role="img" aria-labelledby="'+y([n.id,e.id].join(" ").trim())+'"':"",l+=">",l+=n.text?'<title id="'+y(n.id)+'">'+y(n.text)+"</title>":"",l+=e.text?'<description id="'+y(e.id)+'">'+y(e.text)+"</description>":"",l+='<rect width="100%" height="100%" fill="white" cx="0" cy="0"/>',l+='<path d="',a=0;a<f.getModuleCount();a+=1)for(u=a*t+r,i=0;i<f.getModuleCount();i+=1)f.isDark(a,i)&&(l+="M"+(i*t+r)+","+u+c);return l+='" stroke="transparent" fill="black"/>',l+="</svg>"},f.createDataURL=function(t,r){t=t||2,r=void 0===r?4*t:r;var e=f.getModuleCount()*t+2*r,n=r,o=e-r;return I(e,e,function(r,e){if(n<=r&&r<o&&n<=e&&e<o){var i=Math.floor((r-n)/t),a=Math.floor((e-n)/t);return f.isDark(a,i)?0:1}return 1})},f.createImgTag=function(t,r,e){t=t||2,r=void 0===r?4*t:r;var n=f.getModuleCount()*t+2*r,o="";return o+="<img",o+=' src="',o+=f.createDataURL(t,r),o+='"',o+=' width="',o+=n,o+='"',o+=' height="',o+=n,o+='"',e&&(o+=' alt="',o+=y(e),o+='"'),o+="/>"};var y=function(t){for(var r="",e=0;e<t.length;e+=1){var n=t.charAt(e);switch(n){case"<":r+="&lt;";break;case">":r+="&gt;";break;case"&":r+="&amp;";break;case'"':r+="&quot;";break;default:r+=n}}return r};return f.createASCII=function(t,r){if((t=t||1)<2)return function(t){t=void 0===t?2:t;var r,e,n,o,i,a=1*f.getModuleCount()+2*t,u=t,c=a-t,g={"██":"█","█ ":"▀"," █":"▄","  ":" "},l={"██":"▀","█ ":"▀"," █":" ","  ":" "},h="";for(r=0;r<a;r+=2){for(n=Math.floor((r-u)/1),o=Math.floor((r+1-u)/1),e=0;e<a;e+=1)i="█",u<=e&&e<c&&u<=r&&r<c&&f.isDark(n,Math.floor((e-u)/1))&&(i=" "),u<=e&&e<c&&u<=r+1&&r+1<c&&f.isDark(o,Math.floor((e-u)/1))?i+=" ":i+="█",h+=t<1&&r+1>=c?l[i]:g[i];h+="\n"}return a%2&&t>0?h.substring(0,h.length-a-1)+Array(a+1).join("▀"):h.substring(0,h.length-1)}(r);t-=1,r=void 0===r?2*t:r;var e,n,o,i,a=f.getModuleCount()*t+2*r,u=r,c=a-r,g=Array(t+1).join("██"),l=Array(t+1).join("  "),h="",s="";for(e=0;e<a;e+=1){for(o=Math.floor((e-u)/t),s="",n=0;n<a;n+=1)i=1,u<=n&&n<c&&u<=e&&e<c&&f.isDark(o,Math.floor((n-u)/t))&&(i=0),s+=i?g:l;for(o=0;o<t;o+=1)h+=s+"\n"}return h.substring(0,h.length-1)},f.renderTo2dContext=function(t,r){r=r||2;for(var e=f.getModuleCount(),n=0;n<e;n++)for(var o=0;o<e;o++)t.fillStyle=f.isDark(n,o)?"black":"white",t.fillRect(o*r,n*r,r,r)},f};t.stringToBytes=(t.stringToBytesFuncs={default:function(t){for(var r=[],e=0;e<t.length;e+=1){var n=t.charCodeAt(e);r.push(255&n)}return r}}).default,t.createStringToBytes=function(t,r){var e=function(){for(var e=S(t),n=function(){var t=e.read();if(-1==t)throw"eof";return t},o=0,i={};;){var a=e.read();if(-1==a)break;var u=n(),f=n()<<8|n();i[String.fromCharCode(a<<8|u)]=f,o+=1}if(o!=r)throw o+" != "+r;return i}(),n="?".charCodeAt(0);return function(t){for(var r=[],o=0;o<t.length;o+=1){var i=t.charCodeAt(o);if(i<128)r.push(i);else{var a=e[t.charAt(o)];"number"==typeof a?(255&a)==a?r.push(a):(r.push(a>>>8),r.push(255&a)):r.push(n)}}return r}};var r,e,n,o,i,a=1,u=2,f=4,c=8,g={L:1,M:0,Q:3,H:2},l=0,h=1,s=2,v=3,d=4,w=5,p=6,y=7,B=(r=[[],[6,18],[6,22],[6,26],[6,30],[6,34],[6,22,38],[6,24,42],[6,26,46],[6,28,50],[6,30,54],[6,32,58],[6,34,62],[6,26,46,66],[6,26,48,70],[6,26,50,74],[6,30,54,78],[6,30,56,82],[6,30,58,86],[6,34,62,90],[6,28,50,72,94],[6,26,50,74,98],[6,30,54,78,102],[6,28,54,80,106],[6,32,58,84,110],[6,30,58,86,114],[6,34,62,90,118],[6,26,50,74,98,122],[6,30,54,78,102,126],[6,26,52,78,104,130],[6,30,56,82,108,134],[6,34,60,86,112,138],[6,30,58,86,114,142],[6,34,62,90,118,146],[6,30,54,78,102,126,150],[6,24,50,76,102,128,154],[6,28,54,80,106,132,158],[6,32,58,84,110,136,162],[6,26,54,82,110,138,166],[6,30,58,86,114,142,170]],e=1335,n=7973,i=function(t){for(var r=0;0!=t;)r+=1,t>>>=1;return r},(o={}).getBCHTypeInfo=function(t){for(var r=t<<10;i(r)-i(e)>=0;)r^=e<<i(r)-i(e);return 21522^(t<<10|r)},o.getBCHTypeNumber=function(t){for(var r=t<<12;i(r)-i(n)>=0;)r^=n<<i(r)-i(n);return t<<12|r},o.getPatternPosition=function(t){return r[t-1]},o.getMaskFunction=function(t){switch(t){case l:return function(t,r){return(t+r)%2==0};case h:return function(t,r){return t%2==0};case s:return function(t,r){return r%3==0};case v:return function(t,r){return(t+r)%3==0};case d:return function(t,r){return(Math.floor(t/2)+Math.floor(r/3))%2==0};case w:return function(t,r){return t*r%2+t*r%3==0};case p:return function(t,r){return(t*r%2+t*r%3)%2==0};case y:return function(t,r){return(t*r%3+(t+r)%2)%2==0};default:throw"bad maskPattern:"+t}},o.getErrorCorrectPolynomial=function(t){for(var r=k([1],0),e=0;e<t;e+=1)r=r.multiply(k([1,C.gexp(e)],0));return r},o.getLengthInBits=function(t,r){if(1<=r&&r<10)switch(t){case a:return 10;case u:return 9;case f:case c:return 8;default:throw"mode:"+t}else if(r<27)switch(t){case a:return 12;case u:return 11;case f:return 16;case c:return 10;default:throw"mode:"+t}else{if(!(r<41))throw"type:"+r;switch(t){case a:return 14;case u:return 13;case f:return 16;case c:return 12;default:throw"mode:"+t}}},o.getLostPoint=function(t){for(var r=t.getModuleCount(),e=0,n=0;n<r;n+=1)for(var o=0;o<r;o+=1){for(var i=0,a=t.isDark(n,o),u=-1;u<=1;u+=1)if(!(n+u<0||r<=n+u))for(var f=-1;f<=1;f+=1)o+f<0||r<=o+f||0==u&&0==f||a==t.isDark(n+u,o+f)&&(i+=1);i>5&&(e+=3+i-5)}for(n=0;n<r-1;n+=1)for(o=0;o<r-1;o+=1){var c=0;t.isDark(n,o)&&(c+=1),t.isDark(n+1,o)&&(c+=1),t.isDark(n,o+1)&&(c+=1),t.isDark(n+1,o+1)&&(c+=1),0!=c&&4!=c||(e+=3)}for(n=0;n<r;n+=1)for(o=0;o<r-6;o+=1)t.isDark(n,o)&&!t.isDark(n,o+1)&&t.isDark(n,o+2)&&t.isDark(n,o+3)&&t.isDark(n,o+4)&&!t.isDark(n,o+5)&&t.isDark(n,o+6)&&(e+=40);for(o=0;o<r;o+=1)for(n=0;n<r-6;n+=1)t.isDark(n,o)&&!t.isDark(n+1,o)&&t.isDark(n+2,o)&&t.isDark(n+3,o)&&t.isDark(n+4,o)&&!t.isDark(n+5,o)&&t.isDark(n+6,o)&&(e+=40);var g=0;for(o=0;o<r;o+=1)for(n=0;n<r;n+=1)t.isDark(n,o)&&(g+=1);return e+=Math.abs(100*g/r/r-50)/5*10},o),C=function(){for(var t=new Array(256),r=new Array(256),e=0;e<8;e+=1)t[e]=1<<e;for(e=8;e<256;e+=1)t[e]=t[e-4]^t[e-5]^t[e-6]^t[e-8];for(e=0;e<255;e+=1)r[t[e]]=e;var n={glog:function(t){if(t<1)throw"glog("+t+")";return r[t]},gexp:function(r){for(;r<0;)r+=255;for(;r>=256;)r-=255;return t[r]}};return n}();function k(t,r){if(void 0===t.length)throw t.length+"/"+r;var e=function(){for(var e=0;e<t.length&&0==t[e];)e+=1;for(var n=new Array(t.length-e+r),o=0;o<t.length-e;o+=1)n[o]=t[o+e];return n}(),n={getAt:function(t){return e[t]},getLength:function(){return e.length},multiply:function(t){for(var r=new Array(n.getLength()+t.getLength()-1),e=0;e<n.getLength();e+=1)for(var o=0;o<t.getLength();o+=1)r[e+o]^=C.gexp(C.glog(n.getAt(e))+C.glog(t.getAt(o)));return k(r,0)},mod:function(t){if(n.getLength()-t.getLength()<0)return n;for(var r=C.glog(n.getAt(0))-C.glog(t.getAt(0)),e=new Array(n.getLength()),o=0;o<n.getLength();o+=1)e[o]=n.getAt(o);for(o=0;o<t.getLength();o+=1)e[o]^=C.gexp(C.glog(t.getAt(o))+r);return k(e,0).mod(t)}};return n}var A=function(){var t=[[1,26,19],[1,26,16],[1,26,13],[1,26,9],[1,44,34],[1,44,28],[1,44,22],[1,44,16],[1,70,55],[1,70,44],[2,35,17],[2,35,13],[1,100,80],[2,50,32],[2,50,24],[4,25,9],[1,134,108],[2,67,43],[2,33,15,2,34,16],[2,33,11,2,34,12],[2,86,68],[4,43,27],[4,43,19],[4,43,15],[2,98,78],[4,49,31],[2,32,14,4,33,15],[4,39,13,1,40,14],[2,121,97],[2,60,38,2,61,39],[4,40,18,2,41,19],[4,40,14,2,41,15],[2,146,116],[3,58,36,2,59,37],[4,36,16,4,37,17],[4,36,12,4,37,13],[2,86,68,2,87,69],[4,69,43,1,70,44],[6,43,19,2,44,20],[6,43,15,2,44,16],[4,101,81],[1,80,50,4,81,51],[4,50,22,4,51,23],[3,36,12,8,37,13],[2,116,92,2,117,93],[6,58,36,2,59,37],[4,46,20,6,47,21],[7,42,14,4,43,15],[4,133,107],[8,59,37,1,60,38],[8,44,20,4,45,21],[12,33,11,4,34,12],[3,145,115,1,146,116],[4,64,40,5,65,41],[11,36,16,5,37,17],[11,36,12,5,37,13],[5,109,87,1,110,88],[5,65,41,5,66,42],[5,54,24,7,55,25],[11,36,12,7,37,13],[5,122,98,1,123,99],[7,73,45,3,74,46],[15,43,19,2,44,20],[3,45,15,13,46,16],[1,135,107,5,136,108],[10,74,46,1,75,47],[1,50,22,15,51,23],[2,42,14,17,43,15],[5,150,120,1,151,121],[9,69,43,4,70,44],[17,50,22,1,51,23],[2,42,14,19,43,15],[3,141,113,4,142,114],[3,70,44,11,71,45],[17,47,21,4,48,22],[9,39,13,16,40,14],[3,135,107,5,136,108],[3,67,41,13,68,42],[15,54,24,5,55,25],[15,43,15,10,44,16],[4,144,116,4,145,117],[17,68,42],[17,50,22,6,51,23],[19,46,16,6,47,17],[2,139,111,7,140,112],[17,74,46],[7,54,24,16,55,25],[34,37,13],[4,151,121,5,152,122],[4,75,47,14,76,48],[11,54,24,14,55,25],[16,45,15,14,46,16],[6,147,117,4,148,118],[6,73,45,14,74,46],[11,54,24,16,55,25],[30,46,16,2,47,17],[8,132,106,4,133,107],[8,75,47,13,76,48],[7,54,24,22,55,25],[22,45,15,13,46,16],[10,142,114,2,143,115],[19,74,46,4,75,47],[28,50,22,6,51,23],[33,46,16,4,47,17],[8,152,122,4,153,123],[22,73,45,3,74,46],[8,53,23,26,54,24],[12,45,15,28,46,16],[3,147,117,10,148,118],[3,73,45,23,74,46],[4,54,24,31,55,25],[11,45,15,31,46,16],[7,146,116,7,147,117],[21,73,45,7,74,46],[1,53,23,37,54,24],[19,45,15,26,46,16],[5,145,115,10,146,116],[19,75,47,10,76,48],[15,54,24,25,55,25],[23,45,15,25,46,16],[13,145,115,3,146,116],[2,74,46,29,75,47],[42,54,24,1,55,25],[23,45,15,28,46,16],[17,145,115],[10,74,46,23,75,47],[10,54,24,35,55,25],[19,45,15,35,46,16],[17,145,115,1,146,116],[14,74,46,21,75,47],[29,54,24,19,55,25],[11,45,15,46,46,16],[13,145,115,6,146,116],[14,74,46,23,75,47],[44,54,24,7,55,25],[59,46,16,1,47,17],[12,151,121,7,152,122],[12,75,47,26,76,48],[39,54,24,14,55,25],[22,45,15,41,46,16],[6,151,121,14,152,122],[6,75,47,34,76,48],[46,54,24,10,55,25],[2,45,15,64,46,16],[17,152,122,4,153,123],[29,74,46,14,75,47],[49,54,24,10,55,25],[24,45,15,46,46,16],[4,152,122,18,153,123],[13,74,46,32,75,47],[48,54,24,14,55,25],[42,45,15,32,46,16],[20,147,117,4,148,118],[40,75,47,7,76,48],[43,54,24,22,55,25],[10,45,15,67,46,16],[19,148,118,6,149,119],[18,75,47,31,76,48],[34,54,24,34,55,25],[20,45,15,61,46,16]],r=function(t,r){var e={};return e.totalCount=t,e.dataCount=r,e},e={};return e.getRSBlocks=function(e,n){var o=function(r,e){switch(e){case g.L:return t[4*(r-1)+0];case g.M:return t[4*(r-1)+1];case g.Q:return t[4*(r-1)+2];case g.H:return t[4*(r-1)+3];default:return}}(e,n);if(void 0===o)throw"bad rs block @ typeNumber:"+e+"/errorCorrectionLevel:"+n;for(var i=o.length/3,a=[],u=0;u<i;u+=1)for(var f=o[3*u+0],c=o[3*u+1],l=o[3*u+2],h=0;h<f;h+=1)a.push(r(c,l));return a},e}(),b=function(){var t=[],r=0,e={getBuffer:function(){return t},getAt:function(r){var e=Math.floor(r/8);return 1==(t[e]>>>7-r%8&1)},put:function(t,r){for(var n=0;n<r;n+=1)e.putBit(1==(t>>>r-n-1&1))},getLengthInBits:function(){return r},putBit:function(e){var n=Math.floor(r/8);t.length<=n&&t.push(0),e&&(t[n]|=128>>>r%8),r+=1}};return e},M=function(t){var r=a,e=t,n={getMode:function(){return r},getLength:function(t){return e.length},write:function(t){for(var r=e,n=0;n+2<r.length;)t.put(o(r.substring(n,n+3)),10),n+=3;n<r.length&&(r.length-n==1?t.put(o(r.substring(n,n+1)),4):r.length-n==2&&t.put(o(r.substring(n,n+2)),7))}},o=function(t){for(var r=0,e=0;e<t.length;e+=1)r=10*r+i(t.charAt(e));return r},i=function(t){if("0"<=t&&t<="9")return t.charCodeAt(0)-"0".charCodeAt(0);throw"illegal char :"+t};return n},x=function(t){var r=u,e=t,n={getMode:function(){return r},getLength:function(t){return e.length},write:function(t){for(var r=e,n=0;n+1<r.length;)t.put(45*o(r.charAt(n))+o(r.charAt(n+1)),11),n+=2;n<r.length&&t.put(o(r.charAt(n)),6)}},o=function(t){if("0"<=t&&t<="9")return t.charCodeAt(0)-"0".charCodeAt(0);if("A"<=t&&t<="Z")return t.charCodeAt(0)-"A".charCodeAt(0)+10;switch(t){case" ":return 36;case"$":return 37;case"%":return 38;case"*":return 39;case"+":return 40;case"-":return 41;case".":return 42;case"/":return 43;case":":return 44;default:throw"illegal char :"+t}};return n},m=function(r){var e=f,n=t.stringToBytes(r),o={getMode:function(){return e},getLength:function(t){return n.length},write:function(t){for(var r=0;r<n.length;r+=1)t.put(n[r],8)}};return o},L=function(r){var e=c,n=t.stringToBytesFuncs.SJIS;if(!n)throw"sjis not supported.";!function(){var t=n("友");if(2!=t.length||38726!=(t[0]<<8|t[1]))throw"sjis not supported."}();var o=n(r),i={getMode:function(){return e},getLength:function(t){return~~(o.length/2)},write:function(t){for(var r=o,e=0;e+1<r.length;){var n=(255&r[e])<<8|255&r[e+1];if(33088<=n&&n<=40956)n-=33088;else{if(!(57408<=n&&n<=60351))throw"illegal char at "+(e+1)+"/"+n;n-=49472}n=192*(n>>>8&255)+(255&n),t.put(n,13),e+=2}if(e<r.length)throw"illegal char at "+(e+1)}};return i},D=function(){var t=[],r={writeByte:function(r){t.push(255&r)},writeShort:function(t){r.writeByte(t),r.writeByte(t>>>8)},writeBytes:function(t,e,n){e=e||0,n=n||t.length;for(var o=0;o<n;o+=1)r.writeByte(t[o+e])},writeString:function(t){for(var e=0;e<t.length;e+=1)r.writeByte(t.charCodeAt(e))},toByteArray:function(){return t},toString:function(){var r="";r+="[";for(var e=0;e<t.length;e+=1)e>0&&(r+=","),r+=t[e];return r+="]"}};return r},S=function(t){var r=t,e=0,n=0,o=0,i={read:function(){for(;o<8;){if(e>=r.length){if(0==o)return-1;throw"unexpected end of file./"+o}var t=r.charAt(e);if(e+=1,"="==t)return o=0,-1;t.match(/^\s$/)||(n=n<<6|a(t.charCodeAt(0)),o+=6)}var i=n>>>o-8&255;return o-=8,i}},a=function(t){if(65<=t&&t<=90)return t-65;if(97<=t&&t<=122)return t-97+26;if(48<=t&&t<=57)return t-48+52;if(43==t)return 62;if(47==t)return 63;throw"c:"+t};return i},I=function(t,r,e){for(var n=function(t,r){var e=t,n=r,o=new Array(t*r),i={setPixel:function(t,r,n){o[r*e+t]=n},write:function(t){t.writeString("GIF87a"),t.writeShort(e),t.writeShort(n),t.writeByte(128),t.writeByte(0),t.writeByte(0),t.writeByte(0),t.writeByte(0),t.writeByte(0),t.writeByte(255),t.writeByte(255),t.writeByte(255),t.writeString(","),t.writeShort(0),t.writeShort(0),t.writeShort(e),t.writeShort(n),t.writeByte(0);var r=a(2);t.writeByte(2);for(var o=0;r.length-o>255;)t.writeByte(255),t.writeBytes(r,o,255),o+=255;t.writeByte(r.length-o),t.writeBytes(r,o,r.length-o),t.writeByte(0),t.writeString(";")}},a=function(t){for(var r=1<<t,e=1+(1<<t),n=t+1,i=u(),a=0;a<r;a+=1)i.add(String.fromCharCode(a));i.add(String.fromCharCode(r)),i.add(String.fromCharCode(e));var f,c,g,l=D(),h=(f=l,c=0,g=0,{write:function(t,r){if(t>>>r!=0)throw"length over";for(;c+r>=8;)f.writeByte(255&(t<<c|g)),r-=8-c,t>>>=8-c,g=0,c=0;g|=t<<c,c+=r},flush:function(){c>0&&f.writeByte(g)}});h.write(r,n);var s=0,v=String.fromCharCode(o[s]);for(s+=1;s<o.length;){var d=String.fromCharCode(o[s]);s+=1,i.contains(v+d)?v+=d:(h.write(i.indexOf(v),n),i.size()<4095&&(i.size()==1<<n&&(n+=1),i.add(v+d)),v=d)}return h.write(i.indexOf(v),n),h.write(e,n),h.flush(),l.toByteArray()},u=function(){var t={},r=0,e={add:function(n){if(e.contains(n))throw"dup key:"+n;t[n]=r,r+=1},size:function(){return r},indexOf:function(r){return t[r]},contains:function(r){return void 0!==t[r]}};return e};return i}(t,r),o=0;o<r;o+=1)for(var i=0;i<t;i+=1)n.setPixel(i,o,e(i,o));var a=D();n.write(a);for(var u=function(){var t=0,r=0,e=0,n="",o={},i=function(t){n+=String.fromCharCode(a(63&t))},a=function(t){if(t<0);else{if(t<26)return 65+t;if(t<52)return t-26+97;if(t<62)return t-52+48;if(62==t)return 43;if(63==t)return 47}throw"n:"+t};return o.writeByte=function(n){for(t=t<<8|255&n,r+=8,e+=1;r>=6;)i(t>>>r-6),r-=6},o.flush=function(){if(r>0&&(i(t<<6-r),t=0,r=0),e%3!=0)for(var o=3-e%3,a=0;a<o;a+=1)n+="="},o.toString=function(){return n},o}(),f=a.toByteArray(),c=0;c<f.length;c+=1)u.writeByte(f[c]);return u.flush(),"data:image/gif;base64,"+u};return t}();qrcode.stringToBytesFuncs["UTF-8"]=function(t){return function(t){for(var r=[],e=0;e<t.length;e++){var n=t.charCodeAt(e);n<128?r.push(n):n<2048?r.push(192|n>>6,128|63&n):n<55296||n>=57344?r.push(224|n>>12,128|n>>6&63,128|63&n):(e++,n=65536+((1023&n)<<10|1023&t.charCodeAt(e)),r.push(240|n>>18,128|n>>12&63,128|n>>6&63,128|63&n))}return r}(t)},function(t){"function"==typeof define&&define.amd?define([],t):"object"==typeof exports&&(module.exports=t())}(function(){return qrcode});
</script>

<script>
const $=id=>document.getElementById(id);
const nums=['twistP','twistS','leeK','holdKn','leeShow','srcCog','srcVar','srcRud','gpsAft','gpsStb','gpsSrc1','gpsSrc2','gpsAft2','gpsStb2','gpsPick','gpsAlarm','humInst','humMode','awaOffset','stwFactor','hdgOffset','depthOffset','srcWind','srcStw','srcHdg','srcDepth','srcHeel','varMode','varManual','alarmDepth','alarmTws','tempOffset','srcTemp'];
const bools=['twistOn','leeOn','holdOn','stripOn','polTackOn','humOn','enWind','enStw','enHdg','enDepth','depthSetOffset','heelOn','sendTrue','enTemp','twsBands'];
let L={};
const dv=$('dev');for(let i=0;i<8;i++)dv.innerHTML+=`<label>${i*45}°<input type="number" step="0.5" id="dev${i}"></label>`;
const AWSA=[30,45,60,90,120,150,180],at=$('awsT'),ac=$('awaT'),ht=$('heelT');AWSA.forEach((a,i)=>{at.innerHTML+=`<label>${a}°<input type="number" step="0.01" id="aws${i}"></label>`;ac.innerHTML+=`<label>${a}°<input type="number" step="0.5" id="awc${i}"></label>`});
// Avancerat: vindtabeller per vindstyrka. BT håller alla tre, rutorna visar den valda.
const BNAME=['Lätt','Medel','Hård'];let BT={aws:[[1,1,1,1,1,1,1],[1,1,1,1,1,1,1],[1,1,1,1,1,1,1]],awc:[[0,0,0,0,0,0,0],[0,0,0,0,0,0,0],[0,0,0,0,0,0,0]]},BI=1;
BNAME.forEach((n,b)=>$('bandTwsT').innerHTML+=`<label>${n}<input type="number" step="0.5" id="btws${b}"></label>`);
AWSA.forEach((a,i)=>{$('bAwsT').innerHTML+=`<label>${a}°<input type="number" step="0.01" id="baws${i}" oninput="BT.aws[BI][${i}]=parseFloat(this.value)||1"></label>`;
 $('bAwaT').innerHTML+=`<label>${a}°<input type="number" step="0.5" id="bawc${i}" oninput="BT.awc[BI][${i}]=parseFloat(this.value)||0"></label>`});
function bandsUi(){
 const on=$('twsBands').checked;$('bandBox').style.display=on?'':'none';$('bandsOnHint').style.display=on?'':'none';
 $('bandTabs').innerHTML=BNAME.map((n,b)=>`<button class="${b===BI?'pri':''}" onclick="BI=${b};bandsUi()">${n}</button>`).join('');
 AWSA.forEach((_,i)=>{$('baws'+i).value=BT.aws[BI][i];$('bawc'+i).value=BT.awc[BI][i]});
}
for(let i=0;i<13;i++){const h=-30+i*5;ht.innerHTML+=`<label>${h?Math.abs(h)+(h<0?' B':' S'):'0'}°<input type="number" step="0.01" id="hl${i}"></label>`}

function f(v,d){return v===undefined?'–':v.toFixed(d)}
function box(t,v,d,u,cls){return `<div class="${cls||''}"><span>${t}</span><b>${f(v,d)}</b><span>${u}</span></div>`}
function sAWA(a){return a===undefined?undefined:(a>180?a-360:a)}
function row(id,items,age){$(id).innerHTML=items.join('');$(id).classList.toggle('stale',age<0||age>5000)}

async function poll(){
 try{
  L=await (await fetch('/api/live')).json();
  row('l-wind',[box('AWA rå',L.awa.r,0,'°'),box('AWA kal',L.awa.c,0,'°','cal'),box('AWS kal',L.aws.c,1,'kn','cal')],L.awa.a);
  row('l-stw',[box('STW rå',L.stw.r,2,'kn'),box('STW kal',L.stw.c,2,'kn','cal'),box('SOG',L.sog.r,2,'kn')],L.stw.a);
  row('l-hdg',[box('Kurs rå',L.hdg.r,0,'°'),box('Kurs kal',L.hdg.c,0,'°','cal'),box('COG',L.cog.r,0,'°')],L.hdg.a);
  row('l-depth',[box('Under givare',L.dep.r,1,'m'),box('Med offset',L.dep.c,1,'m','cal'),box('Källa',L.dep.s,0,'')],L.dep.a);
  if(L.tmp)row('l-temp',[box('Givaren',L.tmp.r,1,'°C'),box('Kalibrerad',L.tmp.c,1,'°C','cal'),box('Källa',L.tmp.s,0,'')],L.tmp.a);
  row('l-heel',[box('Krängning',L.heel.c,1,'°'),box('Källa',L.heel.s,0,''),box('Variation',L.var,1,'°')],L.heel.a);
  $('bandNowTxt').textContent=L.bands&&L.band!==undefined?'Gäller nu: '+BNAME[L.band].toLowerCase()+' vind':'';
  wifiShow(L.wifi);
  if(L.sys){const u=L.sys,h=Math.floor(u.up/3600),m=Math.floor(u.up/60)%60;$('sysNow').textContent='Igång '+(h?h+' h ':'')+m+' min · senaste start: '+u.rr+' · start nr '+u.boots+' · ledigt minne '+Math.round(u.heap/1024)+' kB (lägst '+Math.round(u.minHeap/1024)+' kB)'}
  gpsLive(L);
  $('stat').textContent=(L.sta?(L.wifi&&L.wifi.ssid?L.wifi.ssid+' ':'')+L.sta+' · ':'')+`adr ${L.addr} · ${L.dual?'två bussar':'en bus'} · skickat ${L.tx}`+(L.dual?` · genomsläppt ${L.pass}`:'');
 }catch(e){$('stat').textContent='ingen kontakt'}
}


// ---------- Källval: rullistor med de enheter som faktiskt skickar varje storhet ----------
const SRC_PGN={srcWind:[130306],srcStw:[128259],srcHeel:[127257],srcHdg:[127250],srcDepth:[128267],srcTemp:[130310,130311,130312,130316],gpsSrc1:[129025,129029],gpsSrc2:[129025,129029],srcCog:[129026],srcVar:[127258],srcRud:[127245]};
let DEVS=[],OWN=-1;
async function srcFill(){try{const j=await (await fetch('/api/devices')).json();DEVS=j.devs||[];OWN=j.own}catch(e){return}
 for(const id in SRC_PGN){let el=$(id);if(!el)continue;const cur=el.value===''?'255':String(el.value);
  if(el.tagName!=='SELECT'){const sel=document.createElement('select');sel.id=id;sel.style.cssText=el.style.cssText;sel.oninput=el.oninput;sel.onchange=el.onchange;el.replaceWith(sel);el=sel}
  const pg=SRC_PGN[id],who=DEVS.filter(d=>d.a!==OWN&&d.p.some(p=>pg.includes(p[0])));
  const none=id==='gpsSrc2'?'Ingen':'Automatiskt (alla)';
  let o=`<option value="255">${none}</option>`;
  for(const d of who){const name=d.m||d.mi||('Enhet');const age=Math.min(...d.p.filter(p=>pg.includes(p[0])).map(p=>p[2]));
   o+=`<option value="${d.a}">${name} – adress ${d.a}${d.b===1?', givarbussen':''}${age>15000?' (tyst nu)':''}</option>`}
  if(cur!=='255'&&!who.some(d=>String(d.a)===cur))o+=`<option value="${cur}">adress ${cur} – hörs inte nu</option>`;
  el.innerHTML=o;el.value=cur}}

async function load(){await load_();await srcFill();gpsDraw()}
async function load_(){
 const c=await (await fetch('/api/config')).json();
 nums.forEach(k=>$(k).value=c[k]);bools.forEach(k=>$(k).checked=c[k]);
 gpsDraw();
 c.dev.forEach((v,i)=>$('dev'+i).value=v);
 c.aws.forEach((v,i)=>$('aws'+i).value=v);
 c.awaCorr.forEach((v,i)=>$('awc'+i).value=v);
 c.heel.forEach((v,i)=>$('hl'+i).value=v);
 $('staSsid').value=c.staSsid||'';
 if(c.awsB&&c.awaCorrB){BT={aws:c.awsB.map(r=>r.slice()),awc:c.awaCorrB.map(r=>r.slice())}}
 (c.bandTws||[6,11,17]).forEach((v,b)=>$('btws'+b).value=v);
 bandsUi();
 $('apInfo').textContent=c.apDefault?'Fabrikslösenordet används – byt det innan du är i gästhamn.':'Eget lösenord är satt.';
}
async function save(){
 const c={};nums.forEach(k=>c[k]=parseFloat($(k).value));bools.forEach(k=>c[k]=$(k).checked);
 c.dev=[...Array(8)].map((_,i)=>parseFloat($('dev'+i).value)||0);
 c.aws=AWSA.map((_,i)=>parseFloat($('aws'+i).value)||1);
 c.awaCorr=AWSA.map((_,i)=>parseFloat($('awc'+i).value)||0);
 c.heel=[...Array(13)].map((_,i)=>parseFloat($('hl'+i).value)||1);
 c.bandTws=[0,1,2].map(b=>parseFloat($('btws'+b).value)||[6,11,17][b]);c.awsB=BT.aws;c.awaCorrB=BT.awc;
 const r=await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(c)});
 $('msg').textContent=r.ok?'Sparat ✓':'Fel vid sparning';setTimeout(()=>$('msg').textContent='',2500);
 load();
}
function zeroAWA(){
 if(L.awa.r===undefined)return alert('Ingen vinddata');
 $('awaOffset').value=(-L.awa.r).toFixed(1);
 $('msg').textContent='Tryck Spara för att använda';
}
function avgStw(){
 let n=0,s=0,w=0,t=30;const b=$('btnStw');b.disabled=true;
 const iv=setInterval(()=>{
  if(L.sog.r!==undefined&&L.stw.r>0.5){s+=L.sog.r;w+=L.stw.r;n++}
  b.textContent=`Mäter… ${--t} s`;
  if(t<=0){clearInterval(iv);b.disabled=false;b.textContent='Mät mot SOG (30 s)';
   if(n<10)return alert('För lite data (behöver STW > 0,5 kn och GPS)');
   $('stwFactor').value=(s/w).toFixed(3);$('msg').textContent=`Faktor ${(s/w).toFixed(3)} – tryck Spara`;}
 },1000);
}
async function saveMode(){
 if(!confirm('Byta läge och starta om kalibratorn?'))return;
 await fetch('/api/mode',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({listen:$('listenOnly').checked,oneBus:$('oneBus').checked})}).catch(()=>{});
 $('msg').textContent='Startar om…';setTimeout(()=>location.reload(),6000);
}
async function loadMode(){try{const l=await (await fetch('/api/live')).json();$('listenOnly').checked=!!l.listen;$('oneBus').checked=!!l.oneBus;
 $('linkSt').textContent=l.oneBus?'En buss: läser och skickar på plotterbussen'+(l.listen?' – men Bara lyssna är på, så inget skickas.':'.'):l.dual?'Delad buss via MCP2515.':l.link?'ESP RX (givarbussen) är ansluten – delad buss aktiv, '+l.linkMsgs+' meddelanden mottagna.'+(l.listen?' Bara lyssna gäller inte nu.':''):'Ingen ESP RX ansluten – kör på en buss.'}catch(e){}}
async function saveApPass(){
 const p=$('apPass').value;
 if(p.length<8||p.length>63){alert('Lösenordet måste ha 8–63 tecken');return;}
 if(!confirm('Byta lösenord på N2K-Calibrator? Kalibratorn startar om och du måste ansluta igen med det nya lösenordet.'))return;
 const r=await fetch('/api/appass',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({pass:p})}).then(r=>r.json()).catch(()=>null);
 alert(r&&r.ok?('Bytt. '+(r.b?'ESP RX fick också det nya lösenordet.':'ESP RX var inte ansluten och har kvar det gamla lösenordet. Data från givarna kommer fram ändå, men ESP RX kan inte uppdateras över WiFi förrän lösenordet byts tillbaka eller ESP RX flashas med USB.')+' Anslut igen till N2K-Calibrator.'):'Kalibratorn startar om – anslut igen med det nya lösenordet.');
}
function gpsDraw(){
 const len=Math.max(3,parseFloat($('gpsLen').value)||12);
 try{localStorage.setItem('gpsLen',len)}catch(e){}
 const put=(dot,t,a,b,show)=>{const y=4+Math.min(1,(parseFloat(a)||0)/len)*152,x=40+Math.max(-1,Math.min(1,(parseFloat(b)||0)/(len*0.17)))*22;
  for(const e of [$(dot),$(t)]){e.style.display=show?'':'none'}$(dot).setAttribute('cx',x);$(dot).setAttribute('cy',y);$(t).setAttribute('x',x);$(t).setAttribute('y',y)};
 put('gpsDot','gpsT1',$('gpsAft').value,$('gpsStb').value,true);
 put('gpsDot2','gpsT2',$('gpsAft2').value,$('gpsStb2').value,(parseInt($('gpsSrc2').value)||255)!==255);
}
try{const v=localStorage.getItem('gpsLen');if(v)$('gpsLen').value=v}catch(e){}
function gpsSet(n,s){$('gpsSrc'+n).value=s;gpsDraw();$('msg').textContent='Tryck Spara för att använda den';setTimeout(()=>$('msg').textContent='',5000)}
function gpsLive(L){
 const e=$('gpsNow');if(!e)return;
 const g=L.gps||[];
 $('gpsTab').innerHTML=g.length?'<tr><th>Hörd GPS</th><th>HDOP</th><th>satelliter</th><th></th><th></th></tr>'+g.map(x=>`<tr><td>adress ${x.s}${x.n?' · GPS '+x.n:''}${x.use?' · <b>används</b>':''}${x.a>3?' · '+x.a+' s sedan':''}${x.nofix?' · ingen fix':''}</td><td>${x.hdop??'–'}</td><td>${x.sat??'–'}</td><td><button onclick="gpsSet(1,${x.s})">GPS 1</button></td><td><button onclick="gpsSet(2,${x.s})">GPS 2</button></td></tr>`).join(''):'<tr><td class="hint">Ingen GPS hörd än.</td></tr>';
 let t='';
 if(!L.pos)t='Ingen GPS-position just nu.';
 else if(L.posRef==='bow'&&L.posAnt){const dn=(L.pos[0]-L.posAnt[0])*111320,de=(L.pos[1]-L.posAnt[1])*111320*Math.cos(L.pos[0]*Math.PI/180);t='Räknar om till fören: '+Math.hypot(dn,de).toFixed(1)+' m från antennen.'}
 else t='Använder antennens position'+((parseFloat($('gpsAft').value)||parseFloat($('gpsStb').value))?' tills det finns kurs (kompass, eller COG över 1 kn).':'.');
 if(L.gpsDiff!=null)t+=' GPS 1 och 2 skiljer '+L.gpsDiff+' m.'+(L.alarm&&L.alarm.gpsOn?' ⚠ Över larmgränsen!':'');
 e.textContent=t;
 const h=$('humNow');
 if(!L.follow)h.textContent='Ingen båt följs. Välj en i appens karta.';
 else h.textContent='Följer MMSI '+L.follow.m+(L.follow.pct!=null?' · vi går '+L.follow.pct+' % av dess VMG':' · väntar på data (vår och dess fart, kurs och sann vind)')+(L.follow.hum?'':' · skickas inte (slå på ovan)');
}
function sig(r){return r>=-60?'stark':r>=-70?'bra':r>=-80?'svag':'mycket svag'}
function wifiShow(w){
 if(!w)return;
 const e=$('staInfo');
 if(w.on){e.textContent='✓ Ansluten till '+w.ssid+' · '+w.ip+' · signal '+sig(w.rssi)+' ('+w.rssi+' dBm, kanal '+w.ch+')';e.style.color='var(--ok,#3fb950)'}
 else if(w.ssid){e.textContent='✕ Inte ansluten till '+w.ssid+' – '+(w.err||'');e.style.color='var(--bad,#f85149)'}
 else{e.textContent='Inget båtnät inlagt. Kalibratorn har bara sitt eget nät.';e.style.color=''}
 $('apNow').textContent='Eget nät '+w.ap+' ('+w.apIp+'): '+w.apN+' '+(w.apN==1?'enhet ansluten':'enheter anslutna');
}
async function saveWifi(){
 if(!confirm('Spara WiFi och starta om kalibratorn?'))return;
 await fetch('/api/wifi',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ssid:$('staSsid').value,pass:$('staPass').value})}).catch(()=>{});
 $('msg').textContent='Startar om…';setTimeout(()=>location.reload(),6000);
}
async function factory(){
 const l=$('frLearned').checked,w=$('frWifi').checked;
 if(!confirm('Återställa kalibratorn till fabriksinställningarna?\n\nInställningar och kalibrering raderas'+(l?', liksom allt inlärt':'')+(w?' och WiFi återställs':'')+'. Det går inte att ångra.'))return;
 if(!confirm('Säker? Kalibratorn startar om och börjar från noll.'))return;
 const r=await fetch('/api/factory',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({learned:l,wifi:w})}).then(r=>r.ok).catch(()=>false);
 $('msg').textContent=r?(w?'Återställd. Anslut till N2K-Calibrator med lösenordet sailing1234.':'Återställd. Startar om…'):'Återställningen gick inte igenom.';
 if(r&&!w)setTimeout(()=>location.reload(),8000);
}
// ---------- QR-kod för WiFi ----------
// Standardformatet som telefonkameror förstår: WIFI:T:WPA;S:namn;P:lösenord;;
function qrEsc(v){return String(v).replace(/([\\;,:"])/g,'\\$1')}
function wifiStr(ssid,pass){return 'WIFI:T:'+(pass?'WPA':'nopass')+';S:'+qrEsc(ssid)+';'+(pass?'P:'+qrEsc(pass)+';':'')+';'}
function qrSvg(text){
 qrcode.stringToBytes=qrcode.stringToBytesFuncs['UTF-8'];
 const q=qrcode(0,'M');q.addData(text,'Byte');q.make();
 const n=q.getModuleCount(),m=4,w=n+2*m;let d='';
 for(let r=0;r<n;r++)for(let c=0;c<n;c++)if(q.isDark(r,c))d+='M'+(c+m)+' '+(r+m)+'h1v1h-1z';
 return '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 '+w+' '+w+'" shape-rendering="crispEdges" style="width:100%;display:block;background:#fff;border-radius:10px"><path d="'+d+'" fill="#000"/></svg>';
}
async function showQR(){
 let r;try{r=await fetch('/api/apqr')}catch(e){return alert('Ingen kontakt med kalibratorn')}
 const j=await r.json().catch(()=>({}));
 if(!r.ok)return alert(j.err||'Kunde inte hämta WiFi-uppgifterna');
 $('qrImg').innerHTML=qrSvg(wifiStr(j.ssid,j.pass));
 $('qrTxt').textContent=j.ssid;
 $('qrBox').style.display='flex';
}
function parseWifi(t){
 if(!t||!/^WIFI:/i.test(t))return null;
 const parts=[];let f='';
 for(let i=5;i<t.length;i++){const ch=t[i];if(ch=='\\'&&i+1<t.length){f+=t[++i];continue}if(ch==';'){parts.push(f);f='';continue}f+=ch}
 if(f)parts.push(f);
 const o={};parts.forEach(x=>{const k=x.indexOf(':');if(k>0)o[x.slice(0,k).toUpperCase()]=x.slice(k+1)});
 return {ssid:o.S||'',pass:o.P||''};
}
// Svar från appens skanner (NativeNet.scanWifi)
window.__wifiQR=r=>{
 let w=r||{};
 if(!w.ssid&&w.raw)w=parseWifi(w.raw)||w;
 if(w.err)return alert(w.err);
 if(!w.ssid)return alert('QR-koden innehåller inget WiFi-nät');
 $('staSsid').value=w.ssid;$('staPass').value=w.pass||'';
 $('msg').textContent='Båtens WiFi ifyllt – tryck Spara och starta om';setTimeout(()=>$('msg').textContent='',6000);
};
if(window.NativeNet&&NativeNet.scanWifi)$('scanBtn').style.display='';
if(/[?&]qr=1/.test(location.search))showQR();
load();loadMode();poll();setInterval(poll,1000);
</script></body></html>)rawliteral";
