#pragma once
#include <pgmspace.h>
// GENERERAD från app.html av tools/embed.py – ändra i app.html
const char APP_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="sv"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<meta name="mobile-web-app-capable" content="yes"><meta name="apple-mobile-web-app-capable" content="yes">
<title>Segling</title>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Semi+Condensed:wght@500;600;700&family=IBM+Plex+Sans:wght@400;500;600&family=IBM+Plex+Mono:wght@400;500&display=swap">
<style>
:root{--bg:#0b1622;--card:#14273a;--card2:#1b3149;--fg:#e8eef4;--mut:#8aa0b6;--raw:#8a8f96;--cal:#4cc9f0;--ok:#80ed99;--warn:#ffb703;--bad:#ff6b6b;--line:#22384f}
body.day{--bg:#eef1f4;--card:#fff;--card2:#e3e8ee;--fg:#0d1620;--mut:#56626e;--raw:#9aa0a6;--cal:#0a6fb8;--ok:#1a8a3a;--warn:#b86e00;--bad:#c62828;--line:#d6dde4}
body.red{--bg:#000;--card:#120000;--card2:#1e0000;--fg:#ff3b30;--mut:#a3261f;--raw:#7a1c17;--cal:#ff3b30;--ok:#ff3b30;--warn:#ff3b30;--bad:#ff3b30;--line:#2a0000}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}html,body{margin:0;height:100%}
body{font-family:system-ui,-apple-system,sans-serif;background:var(--bg);color:var(--fg);display:flex;flex-direction:column;user-select:none}
button{font:inherit;color:var(--fg);background:var(--card2);border:0;border-radius:10px;padding:10px 14px;cursor:pointer}
button.pri{background:var(--cal);color:#000;font-weight:600}body.red button.pri{color:#000}
button:disabled{opacity:.4}
.top{display:flex;align-items:center;gap:8px;padding:8px 10px;font-size:14px;color:var(--mut)}
#t-cal .acc>h3,#t-cal .acc .step h3{cursor:pointer}#t-cal .acc>h3::after,#t-cal .acc .step h3::after{content:' ▸';color:var(--mut)}#t-cal .acc.open>h3::after,#t-cal .acc.open .step h3::after{content:' ▾'}
#t-cal .acc:not(.open):not(.hasStep)>*:not(h3){display:none}#t-cal .acc.hasStep:not(.open) .step>div:last-child>*:not(h3){display:none}#t-cal .acc:not(.open){padding-top:10px;padding-bottom:10px}
.rpbar{display:flex;flex-wrap:wrap;gap:8px 12px;align-items:center;margin:0 10px 8px;padding:10px 12px;border-radius:12px;background:#3a2a0a;color:#ffd48a;font-size:15px}.rpbar select,.rpbar button{min-height:40px}.rpbar label{display:flex;gap:6px;align-items:center}
.pill{padding:5px 12px;border-radius:999px;background:var(--card);color:var(--fg);font-weight:600}
.pill.lift{color:var(--ok)}.pill.ras{color:var(--bad)}
.sp{flex:1}
.alarm{display:none;margin:0 10px 6px;padding:12px;border-radius:12px;background:var(--bad);color:#fff;font-weight:700;font-size:20px;text-align:center;animation:blink 1s infinite}
@keyframes blink{50%{opacity:.55}}
main{flex:1;overflow:auto;padding:0 10px 10px}
.tab{display:none;flex-direction:column;gap:10px;min-height:100%}.tab.on{display:flex}
nav{display:flex;gap:6px;padding:8px 10px calc(8px + env(safe-area-inset-bottom));background:var(--bg);border-top:1px solid var(--line)}
nav button{flex:1;padding:14px 6px;font-size:15px;background:transparent;color:var(--mut)}
nav button.on{background:var(--card);color:var(--fg);font-weight:600}
.grid{display:grid;grid-template-columns:repeat(4,1fr);gap:10px}
.tile{background:var(--card);border-radius:14px;padding:10px 14px;font-variant-numeric:tabular-nums;min-height:110px;position:relative;cursor:pointer}
.tile .l{font-size:13px;color:var(--mut)}
.tile .v{font-size:clamp(32px,5.2vw,58px);font-weight:650;line-height:1.1;color:var(--cal);white-space:nowrap}
.tile .r{font-size:14px;color:var(--raw)}
.tile.big{grid-column:span 2;grid-row:span 2}.tile.big .v{font-size:clamp(70px,13vw,150px)}
.stale .v{opacity:.3}
.card{background:var(--card);border-radius:14px;padding:14px 16px}
.card h3{margin:0 0 8px;font-size:16px;display:flex;justify-content:space-between;align-items:center;gap:8px}
.card h3 small{font-weight:400;color:var(--mut);font-size:13px}
.chart{height:220px;position:relative}.chart canvas{width:100%;height:100%;display:block}
.row{display:flex;gap:10px;flex-wrap:wrap}.row>*{flex:1;min-width:280px}
table{width:100%;border-collapse:collapse;font-variant-numeric:tabular-nums;font-size:15px}
td,th{padding:6px 4px;text-align:right}td:first-child,th:first-child{text-align:left}th{font-weight:400;color:var(--mut);font-size:12px}
tr+tr td{border-top:1px solid var(--line)}
.kv{display:grid;grid-template-columns:repeat(auto-fill,minmax(140px,1fr));gap:8px}
.stTop{display:flex;flex-wrap:wrap;gap:10px;align-items:center}.stClock{font:700 clamp(64px,16vw,120px)/1 var(--fd);font-variant-numeric:tabular-nums;min-width:4ch;color:var(--mut)}
.stClock.run{color:var(--fg)}.stClock.last{color:var(--warn)}.stClock.ten{color:var(--bad)}.stClock.race{color:var(--ok)}
.stBtns{display:flex;flex-wrap:wrap;gap:6px;flex:1;min-width:220px}.stBtns button{flex:1;min-width:80px;min-height:48px}
.kv div{background:var(--card2);border-radius:10px;padding:8px 10px}.kv b{display:block;font-size:24px;color:var(--cal);font-variant-numeric:tabular-nums}.kv span{font-size:12px;color:var(--mut)}
.hint{font-size:13px;color:var(--mut);margin:6px 0}
.btns{display:flex;gap:8px;flex-wrap:wrap;margin-top:10px}.btns button{flex:1;min-width:120px}
.step{display:flex;gap:12px}.num{flex:none;width:34px;height:34px;border-radius:50%;background:var(--cal);color:#000;font-weight:700;display:flex;align-items:center;justify-content:center}
.status{font-size:13px;padding:2px 8px;border-radius:6px;background:var(--card2);color:var(--mut)}.status.ok{color:var(--ok)}.status.warn{color:var(--warn)}
.sectors{display:grid;grid-template-columns:repeat(8,1fr);gap:4px;margin-top:8px}.sectors div{background:var(--card2);border-radius:8px;padding:6px 2px;text-align:center;font-size:12px;color:var(--mut)}
.sectors div.done{outline:2px solid var(--ok);color:var(--fg)}
.focus{position:fixed;inset:0;background:var(--bg);display:none;flex-direction:column;align-items:center;justify-content:center;z-index:9;cursor:pointer}
.focus .l{font-size:28px;color:var(--mut)}.focus .v{font-size:32vw;font-weight:700;color:var(--cal);line-height:1;font-variant-numeric:tabular-nums}.focus .r{font-size:24px;color:var(--raw)}
.toast{position:fixed;left:50%;bottom:90px;transform:translateX(-50%);background:var(--card2);padding:12px 18px;border-radius:12px;display:none;z-index:10;font-size:15px}
svg text{font-family:system-ui,sans-serif}
.map{position:relative;height:62vh;border-radius:14px;overflow:hidden;background:#cfd8df;touch-action:none}body:not(.day) .map{background:#16283a}
.map canvas{width:100%;height:100%;display:block}
.mapbtn{position:absolute;right:10px;top:10px;display:flex;flex-direction:column;gap:6px}.mapbtn button{width:46px;height:46px;padding:0;font-size:22px;background:var(--card);opacity:.92}
.attr{position:absolute;left:6px;bottom:4px;font-size:11px;color:#333;background:rgba(255,255,255,.7);padding:1px 5px;border-radius:4px}
.leg{display:flex;flex-wrap:wrap;gap:4px 14px;font-size:13px;color:var(--mut);align-items:center}.leg i{display:inline-block;width:22px;height:4px;border-radius:2px;margin-right:5px;vertical-align:middle}
.chat{display:flex;flex-direction:column;gap:8px;max-height:52vh;overflow:auto;padding:4px 0}
.msg{padding:10px 14px;border-radius:14px;max-width:88%;white-space:pre-wrap;line-height:1.45;font-size:16px;user-select:text;-webkit-user-select:text}
.msg.u{align-self:flex-end;background:var(--cal);color:#000}.msg.a{align-self:flex-start;background:var(--card2)}.msg.e{align-self:flex-start;background:var(--card2);color:var(--bad)}
.ask{display:flex;gap:8px;margin-top:8px}.ask textarea{flex:1;font:inherit;font-size:16px;color:var(--fg);background:var(--card2);border:0;border-radius:10px;padding:10px 12px;resize:none;user-select:text;-webkit-user-select:text}
.chips{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}.chips button{font-size:14px;padding:8px 12px}.chips button.sel{background:var(--cal);color:#000;font-weight:600}
.aiset{display:grid;grid-template-columns:1fr auto;gap:8px;align-items:center}.aiset input,.aiset select{font:inherit;color:var(--fg);background:var(--card2);border:0;border-radius:10px;padding:10px 12px;user-select:text;-webkit-user-select:text}

/* ---------- Kölvatten-stil: samma färger, typsnitt och kort som Kölvatten ---------- */
:root{--bg:#0C151A;--card:#121F26;--card2:#18282F;--fg:#E4ECEF;--ink2:#B9C8CE;--mut:#8599A2;--line:#24363F;--grid:#1B2B33;
 --acc:#D95A96;--accs:rgba(217,90,150,.14);--cal:#5B93E6;--raw:#7f939b;--ok:#6BCB93;--warn:#F0B35A;--bad:#F08A80;
 --sh:0 1px 2px rgba(0,0,0,.3),0 4px 16px rgba(0,0,0,.25);--rad:14px;
 --fd:"Barlow Semi Condensed","Roboto Condensed","Arial Narrow",system-ui,sans-serif;--fb:"IBM Plex Sans",system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;--fm:"IBM Plex Mono",ui-monospace,"SF Mono",Menlo,Consolas,monospace}
body.day{--bg:#F3F6F7;--card:#FFFFFF;--card2:#EEF2F4;--fg:#14232B;--ink2:#3B4D56;--mut:#66777F;--line:#D5DEE2;--grid:#E6ECEF;
 --acc:#B8246E;--accs:rgba(184,36,110,.10);--cal:#2E6FD0;--raw:#8d9aa0;--ok:#1D7A4A;--warn:#A15C00;--bad:#B3261E;--sh:0 1px 2px rgba(20,35,43,.06),0 4px 16px rgba(20,35,43,.06)}
body{background:var(--bg);font-family:var(--fb);letter-spacing:0}
body.red{background:#000;--acc:#ff3b30;--accs:rgba(255,59,48,.15);--line:#2a0000;--sh:none}
h1,h2,h3,.card h3,.tile .l,nav button,.pill{font-family:var(--fd)}
button{border-radius:10px;transition:transform .08s,background .15s;font-weight:600}button:active{transform:scale(.97)}
button.pri{background:var(--acc);color:#fff}body.red button.pri{color:#000}
.top{padding:10px 12px 8px;gap:8px}
.top button{min-height:48px;min-width:48px;padding:10px 16px;font-size:16px;font-family:var(--fd);font-weight:600;background:var(--card);border:1px solid var(--line);box-shadow:var(--sh)}
.pill{background:var(--accs);color:var(--acc);border:0;font-weight:700;letter-spacing:.02em}
#stat{font-size:13px;color:var(--mut)}
.tile,.card{border-radius:var(--rad);background:var(--card);border:1px solid var(--line);box-shadow:var(--sh)}
.tile .l{font-size:14px;letter-spacing:.04em;text-transform:uppercase;font-weight:600;color:var(--mut)}
.tile .v{font-family:var(--fm);font-weight:500;letter-spacing:-.02em;color:var(--fg);text-shadow:none}
body.red .tile .v{color:var(--fg)}
.tile .r{font-size:13px;color:var(--mut);font-family:var(--fm)}
.card h3{font-size:19px;font-weight:700;letter-spacing:.01em}
.card h3 small{font-family:var(--fb);font-weight:400}
.kv div{background:var(--card2);border-radius:10px;border:1px solid var(--line)}.kv b{font-family:var(--fm);font-weight:500;color:var(--fg)}
td{font-family:var(--fm);font-variant-numeric:tabular-nums}td:first-child{font-family:var(--fb)}
nav{gap:4px;padding:6px 8px calc(6px + env(safe-area-inset-bottom));background:var(--card);border-top:1px solid var(--line)}
nav button{display:flex;flex-direction:column;align-items:center;gap:3px;padding:8px 4px 7px;font-size:14px;font-weight:600;border-radius:12px;color:var(--mut);background:transparent}
nav button svg{width:24px;height:24px;stroke:currentColor;fill:none;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
nav button.on{background:var(--accs);color:var(--acc)}
.toast{border-radius:12px;border:1px solid var(--line);box-shadow:var(--sh);background:var(--card)}
.status{background:var(--card2)}.num{background:var(--acc);color:#fff}
.kolvfr{width:100%;height:calc(100vh - 190px);border:1px solid var(--line);border-radius:var(--rad);background:#F3F6F7}
#recBtn{display:none;align-items:center;gap:6px}#recBtn i{width:10px;height:10px;border-radius:50%;background:var(--mut);display:inline-block}
#recBtn.on i{background:var(--acc);animation:blink 1.2s infinite}#recBtn.on{color:var(--fg);border-color:color-mix(in srgb,var(--bad) 50%,var(--line))}
.sheet{position:fixed;inset:0;background:rgba(0,0,0,.45);display:none;align-items:flex-end;justify-content:center;z-index:11}
.sheet>div{width:min(640px,100%);background:var(--card);border:1px solid var(--line);border-radius:22px 22px 0 0;padding:18px 18px calc(18px + env(safe-area-inset-bottom));display:flex;flex-direction:column;gap:12px}
.sheet h2{margin:0;font-size:20px}.sheet .opts{display:flex;flex-wrap:wrap;gap:8px}.sheet .opts button{flex:1;min-width:90px}
.sheet label{display:flex;align-items:center;gap:10px;font-size:16px}.sheet input[type=time]{font:inherit;color:var(--fg);background:var(--card2);border:1px solid var(--line);border-radius:10px;padding:8px}
.sheet input[type=checkbox]{width:22px;height:22px}
.topbtns{display:flex;gap:8px;margin-left:auto}
@media (max-width:980px){.topbtns{width:100%}.topbtns button{flex:1;padding:10px 6px}}
@media (orientation:portrait){.grid{grid-template-columns:repeat(2,1fr)}}
</style></head><body>
<div class="top">
 <span class="pill" id="mode">–</span><span class="pill" id="liftp" style="display:none"></span>
 <span id="stat"></span><span class="sp"></span>
 <div class="topbtns">
 <button id="recBtn" onclick="recOpen()"><i></i><span id="recTxt">Logga</span></button>
 <button onclick="menuOpen()">☰ Meny</button>
 </div>
</div>
<div id="menuMain" hidden></div>
<div class="alarm" id="alarm"></div>
<div class="rpbar" id="simBar" style="display:none;background:#2a1a3a;color:#e0c8ff"><b>⚙ Simulator</b> <span>påhittade värden – inte riktig segling</span> <button onclick="location.href='/test'">Inställningar</button><button onclick="fetch('/api/sim',{method:'POST',body:'{&quot;stop&quot;:true}'})">Stoppa</button></div>
<div class="rpbar" id="rpBar" style="display:none"><b>▶ Uppspelning</b> <span id="rpTxt"></span>
 <select id="rpSpd" onchange="rpCmd({speed:+this.value})"><option value="1">1×</option><option value="2">2×</option><option value="5">5×</option><option value="10">10×</option><option value="20">20×</option></select>
 <label><input type="checkbox" id="rpRep" onchange="rpCmd({repeat:this.checked})"> repris</label>
 <label><input type="checkbox" id="rpOut" onchange="rpCmd({out:this.checked})"> till skärmarna</label>
 <button id="rpNx" onclick="rpCmd({next:true})">Nästa</button><button id="rpPz" onclick="rpCmd({pause:!(L.replay&&L.replay.pause)})">Paus</button><button onclick="rpCmd({stop:true})">Stoppa</button>
 <div id="rpClips" style="flex-basis:100%;display:flex;flex-wrap:wrap;gap:6px"></div></div>
<div class="sheet" id="rpDlg" style="display:none" onclick="if(event.target===this)this.style.display='none'"><div class="card" style="max-width:520px;margin:auto">
 <h3>Spela upp <small id="rpDlgN"></small></h3>
 <p class="hint">Loggen spelas upp i kalibratorn och går ut på bussen till plotterns skärmar – fart, vind, kurs, position och AIS-båtar som de var. Givarna används inte under tiden och ESP RX slutar skicka. Bra i hamn för att visa passet.</p>
 <div class="btns"><button class="pri" onclick="rpGo(true)">Höjdpunkter</button><button onclick="rpGo(false)">Hela loggen</button></div>
 <label style="display:flex;gap:8px;align-items:center;margin-top:10px"><input type="checkbox" id="rpDRep" checked> Repris (börja om när den är slut)</label>
 <label style="display:flex;gap:8px;align-items:center"><input type="checkbox" id="rpDOut" checked> Skicka till skärmarna (av = bara i appen)</label>
 <label>Hastighet <select id="rpDSpd"><option value="1">1×</option><option value="2">2×</option><option value="5">5×</option><option value="10">10×</option></select></label>
 <p class="hint">Höjdpunkter = toppfart, hårdaste byn, mest krängning och längsta surf, en minut var. Kalibrera inte och segla inte efter plottern under uppspelning – den visar gammal data.</p>
 <div class="btns"><button onclick="$('rpDlg').style.display='none'">Avbryt</button></div></div></div>
<main>
<!-- SEGLING -->
<section class="tab on" id="t-sail">
 <div class="grid" id="tiles"></div>
 
 <div class="card"><h3>Sann vind, 10 min <small>grå = rå · blå = kalibrerad · skuggat = läns</small></h3><div class="chart"><canvas id="cvTws"></canvas></div></div>
</section>
<!-- RACE -->
<section class="tab" id="t-race">
 <div class="row">
  <div style="display:flex;flex-direction:column;gap:10px">
<div class="card" id="stCard"><h3>Start <small id="stSub">ingen linje</small></h3>
  <div class="stTop"><div class="stClock" id="stClock">5:00</div>
   <div class="stBtns"><button class="pri" id="stGo" onclick="stGo()">Starta 5 min</button><button onclick="stCmd({timer:'sync'})">Synka</button><button onclick="stCmd({timer:'minus'})">−1 min</button><button onclick="stCmd({timer:'plus'})">+1 min</button><button id="stStop" onclick="stCmd({timer:'stop'})">Stopp</button></div></div>
  <canvas id="stCv" height="150" style="width:100%;margin-top:10px"></canvas>
  <div class="kv"><div><b id="stDtl">–</b><span id="stDtlL">till linjen, m</span></div><div><b id="stTtl">–</b><span>tid till linjen</span></div><div><b id="stBurn">–</b><span id="stBurnL">tid att bränna</span></div><div><b id="stBias">–</b><span>gynnad ände</span></div></div>
  <div class="btns"><button onclick="stCmd({ping:'boat'})">Pinga båtänden</button><button onclick="stCmd({ping:'pin'})">Pinga pinnen</button><button id="stHold" onclick="stCmd({hold:!(L.start&&L.start.holdMan)})">Håll vinden</button></div>
  <p class="hint" id="stHoldT" style="margin:4px 0 0"></p>
  <p class="hint" id="stMsg">Kör fören mot kommittébåten och tryck Pinga båtänden, sedan samma vid pinnen. Positionen räknas om till fören.</p>
  <details style="margin-top:6px"><summary class="hint" style="cursor:pointer">Startsekvens och startpolar</summary>
   <div style="display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-top:8px"><label class="hint">Sekvens <select id="stSeq" onchange="stCmd({seq:+this.value})"><option value="300">5 min</option><option value="240">4 min</option><option value="180">3 min</option><option value="60">1 min</option></select></label>
    <label class="hint"><input type="checkbox" id="stLearn" onchange="stCmd({learn:this.checked})"> lär av mina starter</label></div>
   <p class="hint">Startpolaren är målpolaren gånger en procentsats: farten före start, med störd vind och utan gennaker. Den räknar tid till linjen. Efter några starter används vad Vaga faktiskt gick de sista 3 minuterna.</p>
   <div class="kv" id="stPol"></div>
   <div class="btns"><button onclick="stDef()">Spara procentsatser</button><button onclick="if(confirm('Glöm det startpolaren har lärt sig?'))stCmd({reset:true})">Glöm det inlärda</button><button onclick="if(confirm('Ta bort linjen?'))stCmd({clear:true})">Ta bort linjen</button></div>
  </details></div>
<div class="card" id="crsCard"><h3>Bana <small id="crsInfo">ingen bana</small></h3>
  <div class="kv" id="crsKv" style="display:none"><div><b id="crsNext">–</b><span>nästa märke</span></div><div><b id="crsDist">–</b><span>distans, nm</span></div><div><b id="crsBrg">–</b><span>bäring</span></div><div><b id="crsTwa">–</b><span>TWA dit</span></div><div><b id="crsEta">–</b><span>tid dit enligt polaren</span></div><div><b id="crsTot">–</b><span>kvar av banan, nm</span></div></div>
  <div id="crsList"></div>
  <div class="btns"><button class="pri" onclick="$('crsImg').click()">Fota plotterns rutt</button><button onclick="$('crsFile').click()">Läs in fil</button><button id="crsPickB" onclick="crsPick(-1)">Lägg till märke i kartan</button><button onclick="crsToRoute()">Rutt till nästa märke</button><button onclick="crsClear()">Ta bort banan</button></div>
  <input type="file" id="crsImg" accept="image/*" capture="environment" style="display:none" onchange="crsPhoto(this.files[0]);this.value=''">
  <input type="file" id="crsFile" accept=".gpx,.kml,.csv,.txt" style="display:none" onchange="crsImportFile(this.files[0]);this.value=''">
  <p class="hint" id="crsHint">Fota plotterns rutt- eller waypointlista där positionerna syns – AI läser av namn och positioner (kräver API-nyckel under Fråga → AI-inställningar och internet). Syns inte positionerna: banan läggs in med namnen och du trycker ut märkena i kartan. Fil: GPX (export från plottern), KML eller CSV med namn, lat, lon. Märket räknas som rundat när båten varit inom 60 m och avståndet ökar igen. Kontrollera alltid märkena mot sjökortet.</p></div>
<div class="card"><h3>Vindskift</h3><div class="kv">
    <div><b id="wTwd">–</b><span>TWD nu</span></div><div><b id="wRef">–</b><span>medel 15 min</span></div>
    <div><b id="wShift">–</b><span>skift</span></div><div><b id="wLift">–</b><span>lyft / ras på bogen</span></div></div>
    <p class="hint">Lyft: du kan gå högre (kryss) eller djupare (läns) än för 15 min sedan. Ras: tvärtom – överväg att slå.</p></div>
  </div>
  <div style="display:flex;flex-direction:column;gap:10px">
 <div class="card" id="ghCard"><h3>Spökbåt <small id="ghInfo">av</small></h3>
  <div class="btns" style="margin-top:0"><select id="ghMode" onchange="ghUi()"><option value="0">Seglar målpolaren</option><option value="1">Seglar vår polar</option><option value="2">Vårt gamla pass från SD-kortet</option></select>
   <select id="ghLog" style="display:none"></select></div>
  <label>Försprång i sekunder (+ före oss, − efter oss)<input type="number" id="ghOff" value="0" step="10" min="-1800" max="1800" style="width:110px"></label>
  <label style="display:flex;gap:8px;align-items:center"><input type="checkbox" id="ghOut" checked onchange="if(GH.on)ghCmd({out:this.checked})"> Visa på plotterns skärmar (AIS på vår egen buss)</label>
  <div class="kv" id="ghKv" style="display:none"><div><b id="ghLead">–</b><span id="ghLeadL">före / efter, m</span></div><div><b id="ghDist">–</b><span>avstånd, m</span></div><div><b id="ghSog">–</b><span>spökets fart, kn</span></div></div>
  <div class="btns"><button class="pri" id="ghGo" onclick="ghStart()">Starta spöket</button><button onclick="ghCmd({stop:true})">Stoppa</button></div>
  <p class="hint">Spöket startar där vi är och seglar med samma vind som vi mäter. Med bana seglar det märkena med bästa kryss- och länsvinkel och slår vid lay-linjen; utan bana håller det samma vindvinkel som vi. Gamla passet: kalibratorn letar upp stället i loggen där båten var här och spelar upp det därifrån. Spöket skickas som en AIS-båt bara på vår egen buss – aldrig ut över radio.</p></div>
<div class="card" id="winCard"><h3>Vinner eller tappar <small id="winSub">mot polaren</small></h3>
  <div class="kv"><div><b id="winPol">–</b><span>mot polaren, m/min i VMG</span></div><div id="folKv" style="display:none"><b id="folPct">–</b><span id="folName">% av följd båts VMG</span></div></div>
  <div class="rivbox"></div>
  <p class="hint" id="winH">Markera båtar i kartan (tryck på en båt → Markera för jämförelse). Höjd = vinkeln mellan kursen över grund och vinden: lägre vinkel går högre. Ledning och m/min räknas längs vinden (mot vinden på kryss, med vinden på läns), eller mot ruttens mål.</p></div>
<div class="card"><h3>Slag och gippar <small id="manNow"></small></h3>
    <table><thead><tr><th></th><th>sedan</th><th>vinkel</th><th>fart före</th><th>lägst</th><th>åter</th><th>förlust</th></tr></thead><tbody id="manT"></tbody></table>
    <p class="hint">Åter = sekunder tills farten är 90 % av före. Förlust = meter VMG jämfört med att segla vidare.</p></div>
  </div>
 </div>
<div class="card"><h3>AIS-båtarnas polar <small id="apInfo">samlar…</small></h3>
   <div class="btns" style="margin-top:0"><select id="apBoat" onchange="apDraw()"></select><select id="apTws" onchange="apDraw()"></select></div>
   <svg id="apSvg" viewBox="0 0 420 420" style="width:100%;max-height:44vh"></svg>
   <div class="scroll"><table><thead><tr><th>TWA</th><th>dess fart</th><th>vår polar</th><th>mål</th><th>skillnad</th><th>mätningar</th></tr></thead><tbody id="apT"></tbody></table></div>
   <p class="hint">Appen samlar fart över grund mot vindvinkel för AIS-båtar runt omkring, med vår sanna vind (TWD/TWS) som referens, när de håller stadig kurs. Värdet är den 80:e percentilen av mätningarna. Ström och olika vind där de är påverkar – jämför helst båtar nära oss. Sparas i kalibratorn så att alla skärmar ser samma.</p>
   <div class="btns"><button onclick="if(confirm('Radera all insamlad AIS-polar?'))apReset()">Radera insamlat</button></div></div>
</section>
<!-- VIND -->
<section class="tab" id="t-wind">
 <div class="row">
  <div class="card" style="display:flex;justify-content:center"><svg id="inst" viewBox="0 0 400 400" style="width:100%;max-width:460px"></svg></div>
  <div style="display:flex;flex-direction:column;gap:10px">
   
   <div class="card"><h3>TWD 15 min</h3><div class="chart" style="height:180px"><canvas id="cvTwd"></canvas></div></div>
  </div>
 </div>
 <div class="card" id="scCard"><h3>Stripchart <small id="scInfo">–</small></h3>
  <div class="chips" id="scSet" style="margin-top:0"></div>
  <div class="chart" style="height:240px;margin-top:8px"><canvas id="cvSc"></canvas></div>
  <div id="scLeg" style="display:flex;flex-wrap:wrap;gap:4px 14px;font-size:13px;margin-top:4px"></div>
  <p class="hint">Heldraget = kalibrerat, det som går ut till plottern. Streckat = rått från givarna. Var 2:a sekund. Gör TWD en trappa vid varje slag visar TWA fel – den kalibrerade linjen ska ligga still genom slagen. Lodräta streck = slag och gipp. Rosa fält = vinden hålls till plottern före start.</p>
 </div>
 <div class="card"><h3>RSW-test <span class="status" id="rswSt">–</span></h3>
  <p class="hint" id="rswNone" style="display:none">Ingen annan sann vind på bussen. RSW skickar troligen bara skenbar vind – då räknar plottern sann vind själv.</p>
  <div class="row" style="gap:10px">
   <div><table><thead><tr><th>Nu</th><th>RSW</th><th>Kalibratorn</th><th>skillnad</th></tr></thead><tbody id="rswLive"></tbody></table></div>
   <div><table><thead><tr><th>Över tid</th><th>RSW</th><th>Kalibratorn</th><th>bra under</th></tr></thead><tbody id="rswStat"></tbody></table></div>
  </div>
  <p id="rswVerd" style="font-size:17px;margin:10px 0 4px"></p>
  <p class="hint">Gör kompassvarv och logg mot GPS först – RSW räknar med samma kurs och fart. Segla sedan kryss och läns flera gånger i jämn vind.</p>
  <div class="btns"><button id="bWind" onclick="toggleCfg('enWind')">Vindkorrigering</button><button id="bTrue" onclick="toggleCfg('sendTrue')">Egen sann vind ut</button><button onclick="act('resetBins','Statistiken nollställd')">Nollställ</button></div>
 </div>
</section>
<!-- PRESTANDA -->
<section class="tab" id="t-perf">
 <div class="row">
  <div class="card"><h3>Din polar <small id="polInfo"></small></h3><svg id="pol" viewBox="0 0 420 420" style="width:100%;max-height:52vh"></svg><div id="polLeg" style="display:flex;flex-wrap:wrap;gap:4px 12px;font-size:13px"></div>
   <div class="chips" id="polTk"></div><p id="polTkT" style="font-weight:600;margin:6px 0 0"></p>
   <p class="hint">Polaren lär sig själv: bästa 10-sekundersfart per vindstyrka och vinkel med stadig kurs. Babord och styrbord lärs också var för sig. Är en bog tydligt snabbare i samma vind pekar det på fel i AWA-offset, kompass eller avdrift – inte på båten.</p>
   <div class="btns"><button onclick="act('savePolar','Polaren sparad')">Spara nu</button><button onclick="if(confirm('Radera hela polaren?'))act('resetPolar','Polaren raderad')">Radera polar</button></div></div>
  <div style="display:flex;flex-direction:column;gap:10px">
   <div class="card"><h3>Mål</h3><div class="kv">
    <div><b id="pPerf">–</b><span>% av din bästa</span></div><div><b id="pVmg">–</b><span>VMG kn</span></div>
    <div><b id="pUp">–</b><span>mål kryss TWA / STW</span></div><div><b id="pDn">–</b><span>mål läns TWA / STW</span></div>
    <div><b id="pTgt">–</b><span id="pTgtL">% av målpolaren</span></div><div><b id="pTgtV">–</b><span>målfart nu, kn</span></div><div><b id="pTUp">–</b><span>målpolar kryss TWA / STW</span></div><div><b id="pTDn">–</b><span>målpolar läns TWA / STW</span></div></div></div>
   
   <div class="card"><h3>Seglingspass <small id="sessT"></small></h3><div class="kv" id="sess"></div>
    <div class="btns"><button onclick="location.href='/api/log.csv'">Ladda ner logg (CSV)</button><button onclick="if(confirm('Nollställa passet?'))act('resetSession','Nytt pass')">Nytt pass</button></div></div>
  </div>
 </div>
 <div class="row">
  <div class="card"><h3>Målpolar <small id="tpInfo">ingen vald</small></h3>
   <label>Båtmodell<select id="tpSel" onchange="tpChoose(this.value)"><option value="">Ingen – bara den lärda polaren</option><option value="xp38">X-Yachts Xp 38 (ORC)</option><option value="file">Egen polarfil…</option></select></label>
   <input type="file" id="tpFile" accept=".pol,.txt,.csv,.tsv" style="display:none" onchange="tpImport(this.files[0])">
   <svg id="tpSvg" viewBox="0 0 420 420" style="width:100%;max-height:44vh"></svg><div id="tpLeg" style="display:flex;flex-wrap:wrap;gap:4px 12px;font-size:13px"></div>
   <p class="hint">Målpolaren är vad båten ska klara. Den används för % av målpolaren, målvinklar och -farter, och i rutten där den lärda polaren saknar värde. Den delas med alla skärmar via kalibratorn. Egen fil: tabell med TWA i första kolumnen och TWS i första raden (Expedition, OpenCPN och B&amp;G-format fungerar). Xp 38-polaren kommer från ett ORC-certifikat för en Xp 38 (FIN-11448, 2023); 165° och 180° är uppskattade.</p></div>
  
 </div>

 <div class="card" id="helmCard"><h3>Kryss: krängning och roder <small id="hmInfo">–</small></h3>
  <div class="btns" style="margin-top:0"><select id="hmBand" onchange="hmDraw()"><option value="0">Lätt vind, under 8 kn</option><option value="1" selected>Medel, 8–14 kn</option><option value="2">Hård vind, över 14 kn</option></select>
   <label style="display:flex;gap:6px;align-items:center"><input type="checkbox" id="hmFlip" onchange="try{localStorage.setItem('hmFlip',this.checked?1:0)}catch(e){};hmDraw()"> vänd rodrets tecken</label></div>
  <p id="hmBest" style="font-weight:600;margin:8px 0"></p>
  <svg id="hmSvg" viewBox="0 0 640 345" style="width:100%"></svg>
  <div class="row" style="gap:10px"><svg id="hmHeel" viewBox="0 0 320 150" style="width:100%"></svg><svg id="hmRud" viewBox="0 0 320 150" style="width:100%"></svg></div>
  <p class="hint">Kalibratorn samlar VMG på kryss i procent av vår bästa VMG enligt polaren, per krängning och lovartsroder (rodret vänt mot lä för att hålla emot lovgirighet). Bara stadig kryss räknas: TWA 25–65°, minst 30 s efter slag, fart över 2 kn. Grönt = bättre VMG, rött = sämre. Siffran i rutan = VMG i procent; håll på en ruta för antal sekunder. Rodervinkel kräver att autopilotens roderlägesgivare skickar PGN 127245; utan den samlas bara krängningen (raden "okänt"). Spela upp gamla loggar under Loggar för att fylla på från tidigare race. Ser lovartsrodret ut att ha fel tecken (mest negativa värden på kryss): kryssa i "vänd rodrets tecken".</p>
  <div class="btns"><button onclick="if(confirm('Nollställa krängnings- och roderstatistiken?'))fetch('/api/helm',{method:'POST',body:'{\"reset\":1}'}).then(hmLoad)">Nollställ</button></div></div>
</section>
<!-- KALIBRERING -->
<section class="tab" id="t-cal">
 <div class="card"><div class="step"><div class="num">1</div><div style="flex:1">
  <h3>Kompassvarv <span class="status" id="cs1">–</span></h3>
  <p class="hint">Motora ett lugnt varv (2–4 kn, gärna två) i strömfritt vatten. Kursen jämförs med GPS och deviationen fylls i per 45°-sektor.</p>
  <div class="sectors" id="sect"></div>
  <div class="btns"><button id="swBtn" onclick="swing()">Starta varv</button><button class="pri" onclick="act('applySwing','Deviation uppdaterad')">Använd</button></div></div></div></div>

 <div class="card"><div class="step"><div class="num">2</div><div style="flex:1">
  <h3>Logg mot GPS <span class="status" id="cs2">–</span></h3>
  <p class="hint">Kör rakt i strömfritt vatten, 30 s åt varje håll på samma linje. Faktorn blir medel av båda.</p>
  <div class="kv"><div><b id="lgF">–</b><span>nuvarande faktor</span></div><div><b id="lgA">–</b><span>riktning 1</span></div><div><b id="lgB">–</b><span>riktning 2</span></div><div><b id="lgS">–</b><span>förslag</span></div></div>
  <div class="btns"><button onclick="logMeas(0)" id="lgBa">Mät riktning 1</button><button onclick="logMeas(1)" id="lgBb">Mät riktning 2</button><button class="pri" onclick="logApply()">Använd</button></div></div></div></div>

 <div class="card"><div class="step"><div class="num">3</div><div style="flex:1">
  <h3>Logg per krängning <span class="status" id="cs3">–</span></h3>
  <p class="hint">Mäts hela tiden mot GPS. Staplarna visar hur loggen läser vid olika krängning (1,00 = rätt). Har givaren redan egen krängningskorrigering (t.ex. DST810) – använd bara detta om staplarna inte är platta, och nollställ då givarens egen korrigering.</p>
  <svg id="heelSvg" viewBox="0 0 1000 220" style="width:100%"></svg>
  <div class="btns"><button onclick="act('resetHeel','Mätningen nollställd')">Nollställ mätning</button><button onclick="act('heelOff','Krängningskorrigering av')">Stäng av</button><button class="pri" onclick="act('applyHeel','Krängningstabell aktiv')">Använd</button></div></div></div></div>

 <div class="card"><div class="step"><div class="num">4</div><div style="flex:1">
  <h3>Nolla AWA <span class="status" id="cs4">–</span></h3>
  <p class="hint">Motora rakt mot vinden och tryck. Rättar vindgivarens montering.</p>
  <div class="kv"><div><b id="zA">–</b><span>AWA rå nu</span></div><div><b id="zO">–</b><span>nuvarande offset</span></div></div>
  <div class="btns"><button class="pri" onclick="zeroAwa()">Nolla AWA nu</button></div></div></div></div>

 <div class="card" id="bandCard" style="display:none"><div class="step"><div class="num">≈</div><div style="flex:1">
  <h3>Vindstyrka <span class="status" id="bandNow">–</span></h3>
  <p class="hint">Avancerat läge: lätt, medel och hård vind har egna tabeller. Mätningarna hamnar av sig själva i den vindstyrka som gäller just nu. Välj här vilken vindstyrka steg 5 och 6 visar och sparar. Slås av och på under Inställningar.</p>
  <div class="chips" id="bandSel"></div></div></div></div>

 <div class="card"><div class="step"><div class="num">5</div><div style="flex:1">
  <h3>TWA på kryss <span class="status" id="cs5">–</span></h3>
  <p class="hint">Om vindriktningen (TWD) hoppar när du slår visar TWA fel. Segla kryss minst en minut på varje bog, gärna flera slag. Undvik pendlande vind i takt med slagen.</p>
  <div class="kv"><div><b id="twP">–</b><span id="twPl">TWD babords bog</span></div><div><b id="twS">–</b><span id="twSl">TWD styrbords bog</span></div><div><b id="twJ">–</b><span>hopp vid slag</span></div><div><b id="twG">–</b><span>förslag |AWA|</span></div><div><b id="twL">–</b><span id="twLl">förslag avdrift</span></div></div>
  <p class="hint" id="twLh">Hoppet kan rättas på två sätt. <b>AWA-tabellen</b> passar när felet är ungefär lika stort i all vind. <b>Avdrift</b> passar när hoppet är störst i lätt vind och mycket krängning – båten glider i lä och kalibratorn räknar då med kurs genom vattnet. Välj ett av dem, segla några slag till och titta igen. Avdriften kräver krängningsgivare.</p>
  <div class="btns"><button onclick="act('resetBins','Statistiken nollställd')">Nollställ</button><button class="pri" onclick="act('applyTwa'+bandArg(),'TWA-korrektion sparad'+bandTxt())">Rätta AWA-tabellen</button><button id="twLb" onclick="act('applyLee'+bandArg(),'Avdrift sparad')">Rätta med avdrift</button><button id="twLo" style="display:none" onclick="act('leeOff','Avdrift av')">Avdrift av</button></div></div></div></div>

 <div class="card" id="mtCard" style="display:none"><div class="step"><div class="num">5b</div><div style="flex:1">
  <h3>Masttvist <span class="status" id="csMt">–</span></h3>
  <p class="hint">Rättar vindvinkeln för sig på varje bog, mer ju hårdare det blåser. Gör steg 1, 2 och 4 först. Mät sedan vindriktningen för motor med seglen nere, rakt mot vinden i ungefär 2 minuter. Segla kryss med flera slag, och mät gärna för motor en gång till efteråt. Allt inom en timme.</p>
  <div class="kv"><div><b id="mtR">–</b><span id="mtRl">vindriktning för motor</span></div><div><b id="mtP">–</b><span id="mtPl">vind från babord</span></div><div><b id="mtS">–</b><span id="mtSl">vind från styrbord</span></div></div>
  <p class="hint"><b>Kan krocka med RSW:ens egen funktion.</b> Raymarine RSW kompenserar själv för masttvist. Då kan felet rättas två gånger, eller ändras när RSW:en kalibrerar om sig. Jämför hoppet vid slag i steg 5 före och efter. Blir det större: tryck Nollställ.</p>
  <p class="hint" id="mtT"></p><p class="hint" id="mtC"></p>
  <div class="btns"><button id="mtB" onclick="act(S.twist&&S.twist.left!==undefined?'twistRefStop':'twistRef',S.twist&&S.twist.left!==undefined?'Mätningen stoppad':'Mäter – håll rakt mot vinden')">Mät för motor</button><button onclick="act('twistZero','Masttvisten nollställd')">Nollställ</button><button class="pri" id="mtU" onclick="act('applyTwist','Masttvist sparad')">Använd</button></div></div></div></div>

 <div class="card"><div class="step"><div class="num">6</div><div style="flex:1">
  <h3>Vindstyrka kryss mot läns <span class="status" id="cs6">–</span></h3>
  <p class="hint">TWS ska vara lika oavsett kurs. Segla kryss och läns minst en minut vardera.</p>
  <table><thead><tr><th>Medel-TWS</th><th>rå</th><th>kal</th><th>min</th></tr></thead><tbody id="binT"></tbody></table>
  <div class="kv" style="margin-top:8px"><div><b id="bD">–</b><span>kryss mot läns</span></div><div><b id="bS">–</b><span id="bSl">förslag AWS-faktor kryss</span></div></div>
  <div class="btns"><button onclick="act('resetBins','Statistiken nollställd')">Nollställ</button><button class="pri" onclick="act('applyAws'+bandArg(),'AWS-faktor sparad'+bandTxt())">Använd</button></div></div></div></div>

 <div class="card"><div class="step"><div class="num">7</div><div style="flex:1">
  <h3>Djup <span class="status" id="cs7">–</span></h3>
  <p class="hint">Offset från givaren: + = givare till vattenlinjen (djup under ytan), − = givare till kölen (djup under köl). Eller skriv in ett känt djup, t.ex. uppmätt med lod vid bryggan, så räknas offseten ut.</p>
  <div class="kv"><div><b id="dpR">–</b><span>under givare</span></div><div><b id="dpO">–</b><span>offset nu</span></div><div><b id="dpC">–</b><span>visas</span></div></div>
  <div class="aiset" style="margin-top:8px"><span>Offset (m)</span><input type="number" step="0.05" id="dpOff" oninput="this.dataset.ed=1"></div>
  <div class="aiset" style="margin-top:8px"><span>eller känt djup (m)</span><input type="number" step="0.1" id="dpKnown" oninput="dpFromKnown()"></div>
  <div class="btns"><button onclick="depthOwn()">Givarens egen offset</button><button class="pri" onclick="depthUse()">Använd</button></div></div></div></div>

 <div class="card"><div class="step"><div class="num">8</div><div style="flex:1">
  <h3>Vattentemperatur <span class="status" id="cs8">–</span></h3>
  <p class="hint">Mät vattnet med en termometer nära givaren och skriv in rätt temperatur, eller ange offseten direkt. Den kalibrerade temperaturen skickas ut till plottern.</p>
  <div class="kv"><div><b id="tpR">–</b><span>givaren</span></div><div><b id="tpO">–</b><span>offset nu</span></div><div><b id="tpC">–</b><span>visas</span></div></div>
  <div class="aiset" style="margin-top:8px"><span>Offset (°C)</span><input type="number" step="0.1" id="tpOff" oninput="this.dataset.ed=1"></div>
  <div class="aiset" style="margin-top:8px"><span>eller rätt temperatur (°C)</span><input type="number" step="0.1" id="tpKnown" oninput="tpFromKnown()"></div>
  <div class="btns"><button onclick="tempReset()">Nollställ</button><button class="pri" onclick="tempUse()">Använd</button></div></div></div></div>

 <div class="card"><h3>Kontrollera mot plottern</h3>
  <p class="hint">Se vad som går ut till plottern för varje värde, och skicka ett testvärde i 30 sekunder för att se att plottern verkligen använder kalibratorn.</p>
  <div class="btns"><button class="pri noDemo" onclick="location.href='/test'">Öppna testsidan</button></div></div>
</section>
<!-- KARTA -->
<section class="tab" id="t-map">
 <div class="map" id="mapBox"><canvas id="cvMap"></canvas>
  <div class="mapbtn"><button onclick="mapZoom(1)">+</button><button onclick="mapZoom(-1)">−</button><button id="mOff" onclick="vtToggle()" title="Offline-karta från kalibratorns SD-kort" style="font-size:11px;font-weight:700;display:none">SD</button><button id="mRt" onclick="rtPick()" title="Välj mål för rutt" style="font-size:12px;font-weight:700">Rutt</button><button id="mFol" onclick="MAP.follow=true;drawMap()" title="Följ båten">⌖</button><button id="mSim" onclick="simAisToggle()" title="Simulerat AIS-mål på/av" style="font-size:12px;font-weight:600">AIS</button></div>
  <div class="attr">© OpenStreetMap-bidragsgivare · OpenSeaMap</div></div>
 <div class="card" id="rtCard"><h3>Rutt <small id="rtInfo">välj ett mål i kartan</small></h3>
  <div class="kv" id="rtKv" style="display:none"><div><b id="rtEta">–</b><span>beräknad ankomst</span></div><div><b id="rtTime">–</b><span>seglingstid</span></div><div><b id="rtDist">–</b><span>distans, nm</span></div><div><b id="rtMan">–</b><span>slag / gippar</span></div><div><b id="rtHdg">–</b><span>styr nu (sann kurs)</span></div><div><b id="rtTwa">–</b><span>TWA / fart enligt rutt</span></div></div>
  <div class="btns"><button class="pri" id="rtPickB" onclick="rtPick()">Välj mål i kartan</button><button onclick="rtRun()">Räkna om</button><button onclick="rtClear()">Ta bort rutten</button></div>
  <p class="hint">Rutten räknas med isokroner: prognosmodellen med bäst betyg, din polar (lärd ombord, annars en standardpolar) och land från sjökortet. Den undviker land men känner inte till grund, bojar eller farleder – kontrollera alltid mot sjökortet.</p></div>
 
 <div class="card" id="rivMapCard" style="display:none"><h3>Markerade båtar <small>jämfört med oss</small></h3><div class="rivbox"></div></div>
 <div class="card" id="aisCard" style="display:none"><h3 id="aisT">–</h3><div class="kv" id="aisKv"></div>
  <p class="hint" id="aisH"></p><div class="btns"><button class="pri" id="aisRiv" onclick="rivToggle(AIS.sel)">Markera för jämförelse</button><button id="aisFol" onclick="folToggle(AIS.sel)">Följ</button><button onclick="AIS.sel=null;aisCardDraw();drawMap()">Stäng</button></div></div>
 <div class="card"><div class="kv">
  <div><b id="mTw">–</b><span>sann vind TWD / TWS</span></div><div><b id="mCur">–</b><span>ström sätter mot / fart</span></div>
  <div><b id="mPos">–</b><span>position</span></div><div><b id="mTrk">–</b><span>spår</span></div></div>
  <h3 style="margin-top:14px">Prognos <small id="fcInfo">hämtas när GPS och internet finns</small></h3>
  <div class="aiset"><select id="fcSel" onchange="fcSetSel(this.value)"></select><span id="fcNow" style="font-size:14px;color:var(--mut)"></span></div>
  <div style="display:flex;align-items:center;gap:10px;margin-top:8px"><span class="hint" style="margin:0;white-space:nowrap">Tid</span><input type="range" id="fcH" min="0" max="48" step="1" value="0" style="flex:1" oninput="FC.h=+this.value;$('fcHl').textContent=FC.h?'+'+FC.h+' h':'nu';drawMap()"><b id="fcHl" style="min-width:48px;text-align:right">nu</b></div>
  <div class="chips" id="fcOn"></div>
  <table style="margin-top:8px"><thead><tr><th>Modell</th><th>betyg 3 h</th><th>betyg alla pass</th><th>riktning</th><th>styrka</th></tr></thead><tbody id="fcRank"><tr><td colspan="5" class="hint">Betyg sätts efter 30 minuters uppmätt sann vind med GPS.</td></tr></tbody></table>
  <p class="hint">Betyg A–E efter medelfelet i vindvektorn i förhållande till vindstyrkan: A under 15 %, B under 25 %, C under 35 %, D under 50 %, E över. Riktning och styrka = uppmätt minus prognos. Alla pass sparas i surfplattan.</p>
  <div class="leg" style="margin-top:10px"><span>Vindpilar, kn:</span><span><i style="background:#3a86ff"></i>&lt;8</span><span><i style="background:#2bb673"></i>8–14</span><span><i style="background:#f4a100"></i>14–20</span><span><i style="background:#e63946"></i>&gt;20</span><span><i style="background:#c05cff"></i>ström</span><span><i style="background:#ff6b9a"></i>AIS (tryck för detaljer)</span><span><i style="background:repeating-linear-gradient(90deg,#999 0 5px,transparent 5px 8px)"></i>prognos (tunn, vit kant)</span></div>
  <p class="hint">Vindpilarna pekar dit vinden blåser och strömpilarna dit strömmen sätter. Strömmen räknas som GPS-rörelsen minus farten genom vattnet längs kursen, så avdrift vid kryss syns som lite extra ström åt lä. Sjökort och prognos hämtas från internet; utan internet visas bara spåret på ett rutnät. Auto väljer den modell som stämt bäst med din uppmätta vind. Uppmätt vind är från masttoppen och räknas ner 5 % till prognosernas 10 m.</p>
  <div class="btns"><button onclick="if(confirm('Radera spåret?')){MAP.track=[];mapSave();drawMap()}">Rensa spår</button></div></div>
</section>
<!-- KÖLVATTEN -->
<section class="tab" id="t-kolv">
 <div class="card" id="sdCard" style="display:none"><h3>Loggar i kalibratorn <small id="sdSum"></small></h3><div id="sdList"></div>
  <p class="hint">Kalibratorn loggar all NMEA-trafik från båda bussarna och sina kalibrerade värden till SD-kortet. Alla som är anslutna till kalibratorn kan öppna turerna här.</p></div>
 <div class="card" style="padding:10px 12px"><h3>Kölvatten <small><a id="kolvExt" href="https://affe304.github.io/kolvatten/" target="_blank" rel="noopener" style="color:var(--acc)">öppna i egen flik</a></small></h3>
  <p class="hint" id="kolvHint" style="margin:0">Analys av loggade turer, samma som på affe304.github.io/kolvatten. Kräver internet.</p></div>
 <div class="btns" id="kolvNat" style="display:none"><button class="pri" onclick="NativeNet.kolv()">Öppna Kölvatten med surfplattans loggar</button></div>
 <iframe class="kolvfr" id="kolvFr" title="Kölvatten" loading="lazy" allow="fullscreen"></iframe>
</section>
<!-- FRÅGA AI -->
<section class="tab" id="t-ai">
 <div class="card"><h3>Fråga om datan <small id="aiInfo"></small></h3>
  <div class="chat" id="aiLog"><div class="msg a">Fråga vad du vill om vinden, kalibreringen, polaren eller passet. Jag får med alla aktuella värden, statistik, polar, inställningar och de senaste 10 minuternas sanna vind.</div></div>
  <div class="chips" id="aiChips"></div>
  <div class="ask"><textarea id="aiQ" rows="2" placeholder="Varför skiljer vindstyrkan mellan kryss och läns?"></textarea><button class="pri" id="aiSend" onclick="aiAsk()">Fråga</button></div>
  <div class="btns"><button onclick="aiClear()">Ny konversation</button><button onclick="$('aiCfg').style.display=$('aiCfg').style.display==='none'?'block':'none'">AI-inställningar</button></div>
 </div>
 <div class="card" id="aiCfg" style="display:none"><h3>AI-inställningar</h3>
  <div class="aiset"><input id="aiKey" type="password" placeholder="API-nyckel (sk-ant-…)" autocomplete="off"><button onclick="aiSaveKey()">Spara</button>
   <select id="aiModel" onchange="try{localStorage.setItem('aiModel',this.value)}catch(e){}"><option value="claude-haiku-5-5">Haiku 5.5 – snabb och billig</option><option value="claude-sonnet-5-5">Sonnet 5.5 – grundligare</option></select><span></span></div>
  <p class="hint">Nyckeln sparas bara i den här surfplattan, aldrig i kalibratorn. Surfplattan måste ha internet. I Android-appen används mobildata automatiskt samtidigt som WiFi mot kalibratorn. I webbläsaren: låt kalibratorn ansluta till båtens WiFi under Inställningar och öppna sidan via calibrator.local.</p>
 </div>
</section>
</main>
<nav><button class="on" data-t="sail"><svg viewBox="0 0 24 24"><path d="M12 3v15M12 3l7 13H12M12 6L6 16h6M4 20h16"/></svg>Segling</button><button data-t="race"><svg viewBox="0 0 24 24"><path d="M5 21V4M5 4h12l-3 4 3 4H5"/></svg>Race</button><button data-t="wind"><svg viewBox="0 0 24 24"><path d="M3 8h11a3 3 0 1 0-3-3M3 12h15a3 3 0 1 1-3 3M3 16h8"/></svg>Vind</button><button data-t="perf"><svg viewBox="0 0 24 24"><path d="M4 18a8 8 0 1 1 16 0"/><path d="M12 18l4-6"/></svg>Prestanda</button><button data-t="cal"><svg viewBox="0 0 24 24"><path d="M4 6h10M18 6h2M4 12h4M12 12h8M4 18h12M20 18h0"/><circle cx="16" cy="6" r="2"/><circle cx="10" cy="12" r="2"/><circle cx="18" cy="18" r="2"/></svg>Kalibrering</button><button data-t="map"><svg viewBox="0 0 24 24"><path d="M9 4L3 6v14l6-2 6 2 6-2V4l-6 2-6-2zM9 4v14M15 6v14"/></svg>Karta</button><button data-t="ai"><svg viewBox="0 0 24 24"><path d="M4 5h16v11H9l-5 4z"/><path d="M8 10h8M8 13h5"/></svg>Fråga</button><button id="kolvBtn" data-t="kolv"><svg viewBox="0 0 24 24"><path d="M3 17c3 0 3-2 6-2s3 2 6 2 3-2 6-2M3 12c3 0 3-2 6-2s3 2 6 2 3-2 6-2"/></svg>Loggar</button></nav>
<div class="focus" id="focus" onclick="focusTile(null)"><div class="l" id="fL"></div><div class="v" id="fV"></div><div class="r" id="fR"></div></div>
<div class="sheet" id="recSheet" onclick="if(event.target===this)recClose()"><div>
 <h2>Loggning</h2>
 <div id="sdPart" style="display:none"><div class="hint" id="sdInfo"></div><div class="opts" id="sdBtns"></div></div>
 <div id="recNative">
 <div class="hint" id="recInfo"></div>
 <div class="opts" id="recNow"></div>
 <div class="hint">Logga en bestämd tid:</div>
 <div class="opts"><button onclick="recFor(1)">1 h</button><button onclick="recFor(2)">2 h</button><button onclick="recFor(4)">4 h</button><button onclick="recFor(8)">8 h</button></div>
 <label><input type="checkbox" id="recSched" onchange="recSchedSave()"> Logga varje dag mellan <input type="time" id="recFrom" value="09:00" onchange="recSchedSave()"> och <input type="time" id="recTo" value="18:00" onchange="recSchedSave()"></label>
 <div class="hint">Loggen sparas på surfplattan med både råa och kalibrerade värden, även med skärmen släckt. Öppna den i Kölvatten för analys och för att spara i molnet.</div>
 </div>
 <div class="opts"><button onclick="kolvOpen()">Öppna Kölvatten</button><button onclick="recClose()">Stäng</button></div>
</div></div>
<div class="toast" id="toast"></div>

<script>
const $=id=>document.getElementById(id);
let L={},S={},P=null,C=null,tab='sail',focusId=null,sndOn=false,actx=null;
const H=[];const MAXH=1200;
const f=(v,d)=>v===undefined||v===null||isNaN(v)?'–':(+v).toFixed(d);
const ang=v=>v===undefined||v===null?'–':Math.abs(v).toFixed(0)+'°'+(Math.abs(v)<0.5||Math.abs(v)>179.5?'':v<0?' B':' S');
const deg=v=>v===undefined||v===null?'–':(((+v)%360+360)%360).toFixed(0)+'°';
const sgn=v=>v===undefined||v===null||isNaN(v)?'–':(v>0?'+':'')+(+v).toFixed(0);
const g=(o,...k)=>k.reduce((a,b)=>a&&a[b]!==undefined?a[b]:undefined,o);

// ---- Rutor ----
const TILES=[
 {id:'tws',l:'TWS kn',big:1,v:()=>f(g(L,'tw','s'),1),r:()=>'rå '+f(g(L,'tw','sr'),1),ok:()=>!!L.tw},
 {id:'twa',l:'TWA',v:()=>ang(g(L,'tw','a')),r:()=>'rå '+ang(g(L,'tw','ar')),ok:()=>!!L.tw},
 {id:'stw',l:'STW kn',v:()=>f(g(L,'stw','c'),2),r:()=>'rå '+f(g(L,'stw','r'),2),ok:()=>fresh(L.stw)},
 {id:'vmg',l:'VMG kn',v:()=>f(g(L,'tw','vmgS'),2),r:()=>{const u=g(L,'tw','upS'),a=g(L,'tw','upA');return L.tw&&Math.abs(L.tw.aS)<90?(u?'mål '+f(u*Math.cos(a*Math.PI/180),2):''):(g(L,'tw','dnS')?'mål '+f(-L.tw.dnS*Math.cos(L.tw.dnA*Math.PI/180),2):'')},ok:()=>!!L.tw},
 {id:'perf',l:'% av bästa',v:()=>g(L,'tw','perf')!==undefined?L.tw.perf+'%':'–',r:()=>g(L,'tw','pol')?'polar '+f(L.tw.pol,2)+' kn':'polaren lär sig…',ok:()=>!!L.tw},
 {id:'aws',l:'AWS kn',v:()=>f(g(L,'aws','c'),1),r:()=>'rå '+f(g(L,'aws','r'),1),ok:()=>fresh(L.aws)},
 {id:'awa',l:'AWA',v:()=>ang(g(L,'awa','c')),r:()=>'rå '+ang(g(L,'awa','r')),ok:()=>fresh(L.awa)},
 {id:'hdg',l:'Kurs',v:()=>deg(g(L,'hdg','c')),r:()=>'rå '+deg(g(L,'hdg','r')),ok:()=>fresh(L.hdg)},
 {id:'dep',l:'Djup m',v:()=>f(g(L,'dep','c'),1),r:()=>'under givare '+f(g(L,'dep','r'),1)+(fresh(L.tmp,15000)?' · vatten '+f(L.tmp.c,1)+'°':''),ok:()=>fresh(L.dep,6000)},
 {id:'heel',l:'Krängning',v:()=>ang(g(L,'heel','c')),r:()=>L.heelF&&L.heelF!==1?'loggfaktor '+f(L.heelF,3):'',ok:()=>fresh(L.heel)},
 {id:'sog',l:'SOG kn',v:()=>f(g(L,'sog','c'),2),r:()=>'COG '+deg(g(L,'cog','c')),ok:()=>fresh(L.sog)},
 {id:'twd',l:'TWD',v:()=>deg(g(L,'tw','dS')),r:()=>{const s=g(L,'tw','shift');return s===undefined?'':'skift '+sgn(s)+'°'},ok:()=>!!L.tw&&L.tw.dS!==undefined},
 {id:'tgt',l:'Mål-TWA',v:()=>{const a=g(L,'tw','aS');if(a===undefined)return'–';const t=Math.abs(a)<90?g(L,'tw','upA'):g(L,'tw','dnA');return t?t+'°':'–'},
   r:()=>{const a=g(L,'tw','aS');if(a===undefined)return'';const t=Math.abs(a)<90?g(L,'tw','upA'):g(L,'tw','dnA');if(!t)return'polaren lär sig…';const d=Math.round(Math.abs(a)-t);return d===0?'på mål':d>0?'gå '+d+'° högre':(Math.abs(a)<90?'fall av '+(-d)+'°':'gå '+(-d)+'° djupare')},ok:()=>!!L.tw},
];
function fresh(v,ms){return v&&v.a>=0&&v.a<(ms||3000)}
$('tiles').innerHTML=TILES.map(t=>`<div class="tile${t.big?' big':''}" id="T${t.id}" onclick="focusTile('${t.id}')"><div class="l">${t.l}</div><div class="v">–</div><div class="r"></div></div>`).join('');
function drawTiles(){TILES.forEach(t=>{const e=$('T'+t.id);e.children[1].textContent=t.v();e.children[2].textContent=t.r();e.classList.toggle('stale',!t.ok())});
 if(focusId){const t=TILES.find(x=>x.id===focusId);$('fL').textContent=t.l;$('fV').textContent=t.v();$('fR').textContent=t.r()}}
function focusTile(id){focusId=id;$('focus').style.display=id?'flex':'none';drawTiles()}

// ---- Data ----
// ---------------- Demoläge: simulerad båt utanför Vinga, inga data från kalibratorn ----------------
const DEMO=/[?&]demo/.test(location.search)||!!window.KAL_DEMO;
if(DEMO){
 const DR=Math.PI/180;
 const T0=Date.now(),rnd=(v,d)=>Math.round(v*10**d)/10**d,nz=a=>(Math.random()-.5)*a,w180=a=>((a+540)%360)-180,w360=a=>(a%360+360)%360;
 const pol=(tws,twa)=>{const a=Math.abs(twa),k=Math.min(1,Math.sqrt(tws/12));if(a<30)return 0;const b=a<45?4.2+(a-30)*.12:a<100?6.0+(a-45)*.015:a<140?6.8:6.8-(a-140)*.02;return rnd(b*k*(tws<4?tws/4:1),2)};
 const B={lat:57.632,lon:11.712,t:Date.now(),leg:0,legT:0};
 const LEGS=[42,-42,42,-42,150,-150];
 const ais=[{m:265123450,n:'SKAGERACK',cl:'A',la:57.66,lo:11.62,c:200,s:13.5},{m:265777120,n:'STENA DANICA',cl:'A',la:57.60,lo:11.60,c:35,s:17.2},
  {m:265551230,n:'LADY B',cl:'B',la:57.625,lo:11.74,c:300,s:6.1},{m:265998812,n:'ZEPHYR',cl:'B',la:57.645,lo:11.70,c:250,s:5.4},{m:265400002,n:'',cl:'B',la:57.615,lo:11.68,c:80,s:4.2}];
 let live={},hdgS=0;
 const DST={run:false,gun:0,seq:300,learn:true,b:null,p:null,def:[90,90,75],holdMan:false};
 const step=()=>{const now=Date.now(),dt=Math.min(2,(now-B.t)/1000);B.t=now;const t=(now-T0)/1000;
  if(t-B.legT>200){B.legT=t;B.leg=(B.leg+1)%LEGS.length}
  const twd=w360(220+12*Math.sin(t/420)+nz(3)),tws=Math.max(3,12+3.5*Math.sin(t/260)+nz(1.2));
  const twa=LEGS[B.leg]+nz(4),hdg=w360(twd-twa);
  const stw=Math.max(0.5,pol(tws,twa)*0.97+nz(.15));
  const ar=twa*DR,ax=tws*Math.cos(ar)+stw,ay=tws*Math.sin(ar),aws=Math.hypot(ax,ay),awa=Math.atan2(ay,ax)/DR;
  const cs=0.45,cd=30,hr=hdg*DR,cr=cd*DR,vn=stw*Math.cos(hr)+cs*Math.cos(cr),ve=stw*Math.sin(hr)+cs*Math.sin(cr);
  const sog=Math.hypot(vn,ve),cog=w360(Math.atan2(ve,vn)/DR);
  B.lat+=vn*dt/3600/60;B.lon+=ve*dt/3600/60/Math.cos(B.lat*DR);
  if(GHD.on){const v=pol(tws,twa)*(GHD.mode===1?0.99:1.02);GHD.c=hdg;GHD.s=v;GHD.la+=v*Math.cos(hdg*DR)*dt/216000;GHD.lo+=v*Math.sin(hdg*DR)*dt/216000/Math.cos(GHD.la*DR)}
  for(const a of ais){a.la+=a.s*Math.cos(a.c*DR)*dt/216000;a.lo+=a.s*Math.sin(a.c*DR)*dt/216000/Math.cos(a.la*DR)}
  const heel=Math.abs(twa)<100?-Math.sign(twa)*Math.min(28,tws*1.5):-Math.sign(twa)*3;
  const dep=9+5*Math.sin(t/90)+nz(.3),vmg=stw*Math.cos(ar),tgt=pol(tws,twa);
  const V=(c,r,s)=>({r:rnd(r,2),c:rnd(c,2),s:s,a:100});
  live={awa:V(awa,awa-2.5,10),aws:V(aws,aws/0.92,10),stw:V(stw,stw/1.06,20),hdg:V(hdg,w360(hdg+1.5),30),dep:V(dep,dep-0.4,35),tmp:V(12.4,12.1,35),heel:V(heel,heel,20),
   sog:V(sog,sog,40),cog:V(cog,cog,40),var:6,
   tw:{sr:rnd(tws*1.04,1),ar:Math.round(twa+2),s:rnd(tws,1),a:Math.round(twa),d:Math.round(twd),dr:Math.round(w360(twd+2.2+nz(1.5))),lee:cfg.leeOn?rnd(-Math.sign(twa)*Math.min(10,(cfg.leeK||10)*Math.abs(heel)/Math.max(2,stw)**2),1):undefined,held:DST.holdMan||undefined,vmg:rnd(vmg,2),sS:rnd(tws,1),aS:Math.round(twa),dS:Math.round(twd),stwS:rnd(stw,2),vmgS:rnd(vmg,2),
    pol:tgt,perf:tgt?Math.round(100*stw/tgt):0,upA:42,upS:pol(tws,42),dnA:150,dnS:pol(tws,150),shift:Math.round(12*Math.sin(t/420)),lift:Math.round(12*Math.sin(t/420))*Math.sign(twa)},
   rsw:{s:rnd(tws*1.1,1),src:50,a:Math.round(twa)},sendTrue:cfg.sendTrue,enWind:true,awsF:0.92,heelF:1.0,alarm:{},swing:false,tx:Math.round(t*40),pass:Math.round(t*120),
   pos:[rnd(B.lat,6),rnd(B.lon,6)],feat:{lee:cfg.leeOn,hold:cfg.holdOn,strip:cfg.stripOn,polT:cfg.polTackOn,leeShow:cfg.leeShow},addr:'demo',fw:'demo',link:false,listenEff:false};
 };
 const polar=()=>{const tw=[4,6,8,10,12,14,16,18,20,22,24],ta=[30,40,50,60,70,80,90,100,110,120,130,140,150,160,170,180],v=tw.map(s=>ta.map(a=>pol(s,a)));
  return{tws:tw,twa:ta,v,vb:v.map(r=>r.map((x,j)=>rnd(x*(ta[j]<=60?0.975:0.995),2))),vs:v,tack:{up:{n:18,d:0.16},dn:{n:9,d:0.03}}}};
 // stripchart i demoläget: fylls var 2:a sekund ur den simulerade båten, med 20 min historik från början
 const DSTRIP=[];
 const dsPush=(tw,tws,stw,heel,lee,fl,tm)=>{DSTRIP.push([tm,Math.round(tw*10),Math.round((tw+2.2+nz(1.5))*10),Math.round(tws*10),Math.round(tws*10.4+nz(2)),Math.round(stw*100),Math.round(heel*10),Math.round(lee*10),fl]);if(DSTRIP.length>900)DSTRIP.shift()};
 const dsFill=()=>{if(DSTRIP.filled||!live.tw)return;DSTRIP.filled=1;const b0=live.tw.d,n0=Date.now()/1000;
  for(let k=600;k>0;k--){const tt=-k*2,ph=(tt+4000)%240,tk=Math.floor((tt+4000)/240)%2,sg=tk?1:-1,turn=ph<12,tws=live.tw.s+1.5*Math.sin(tt/500),st=6.2+nz(.15);
   dsPush(w360(b0+8*Math.sin(tt/420)+nz(1.2)+(turn?nz(4):0)),tws,turn?4.2:st,turn?3:-sg*18,turn?0:-sg*10*18/(st*st),turn?2:0,n0+tt)}};
 setInterval(()=>{const T=live.tw;if(!T)return;dsFill();dsPush(T.d,T.s,live.stw.c,live.heel.c,T.lee||0,(DST.holdMan?1:0),Date.now()/1000)},2000);
 const strip=sec=>{dsFill();const n=Date.now()/1000;return{dt:2,k:['twd','twdR','tws','twsR','stw','heel','lee','f'],r:DSTRIP.filter(r=>n-r[0]<=sec).map(r=>[Math.round(n-r[0]),...r.slice(1)])}};
 const cfg={enWind:true,enStw:true,enHdg:true,enDepth:true,awaOffset:2.5,awaCorr:[0,0,0,0,0,0,0],aws:[0.92,0.92,0.93,0.95,0.97,0.98,1],stwFactor:1.06,heelOn:false,heel:[1,1,1,1,1,1,1,1,1,1,1,1,1],
  hdgOffset:-1.5,gpsAft:0,gpsStb:0,gpsSrc1:3,gpsSrc2:255,gpsAft2:0,gpsStb2:0,gpsPick:0,gpsAlarm:0,humOn:false,humInst:9,humMode:0,dev:[0,0,0,0,0,0,0,0],depthSetOffset:true,depthOffset:0.4,enTemp:true,tempOffset:0,srcTemp:255,varMode:0,varManual:0,alarmDepth:0,alarmTws:0,sendTrue:false,
  twsBands:false,bandTws:[6,11,17],awaCorrB:[[0,0,0,0,0,0,0],[0,0,0,0,0,0,0],[0,0,0,0,0,0,0]],awsB:[[0.92,0.92,0.93,0.95,0.97,0.98,1],[0.92,0.92,0.93,0.95,0.97,0.98,1],[0.92,0.92,0.93,0.95,0.97,0.98,1]],
  srcWind:255,srcStw:255,srcHdg:255,srcDepth:255,srcHeel:255,staSsid:'',apDefault:false,leeOn:false,leeK:10,holdOn:true,holdKn:3.5,leeShow:1,stripOn:true,polTackOn:true,twistOn:true,twistP:0,twistS:0};
 const stats={"bins":[{"n":968,"r":13.3,"c":12,"awa":31},{"n":16,"r":12.5,"c":12.1,"awa":66},{"n":604,"r":12.2,"c":12,"awa":128}],"awsSug":0.913,"awsAt":31,"twa":{"nP":469,"nS":499,"dP":210,"dS":210,"jump":-0.5,"err":-0.3,"sug":-0.2,"leeK":9.5,"leeDeg":3.1,"leeOn":false,"leeCur":10},"twist":{"kP":0,"kS":0,"nP":469,"nS":499,"sP":-2.4,"sS":-0.9,"use":2,"twd":210,"osc":0.8,"refN":2,"ref":212,"refAge":6,"drift":3.1,"cause":0},"heel":[{"h":-30,"n":0,"sug":1.079,"cur":1.09},{"h":-25,"n":0,"sug":1.079,"cur":1.09},{"h":-20,"n":1969,"q":1.079,"sug":1.079,"cur":1.09},{"h":-15,"n":671,"q":1.074,"sug":1.074,"cur":1.085},{"h":-10,"n":0,"sug":1.049,"cur":1.057},{"h":-5,"n":0,"sug":1.025,"cur":1.028},{"h":0,"n":2616,"q":1,"sug":1,"cur":1},{"h":5,"n":0,"sug":0.978,"cur":0.982},{"h":10,"n":0,"sug":0.957,"cur":0.963},{"h":15,"n":458,"q":0.935,"sug":0.935,"cur":0.945},{"h":20,"n":1492,"q":0.932,"sug":0.932,"cur":0.942},{"h":25,"n":0,"sug":0.932,"cur":0.942},{"h":30,"n":0,"sug":0.932,"cur":0.942}],"heelOn":true,"swing":[{"n":0,"cur":0.1},{"n":0,"cur":-2.6},{"n":0,"cur":-3.9},{"n":0,"cur":-2.9},{"n":0,"cur":0.1},{"n":0,"cur":2.9},{"n":0,"cur":3.9},{"n":0,"cur":2.7}],"swingOn":false,"man":[{"ago":190,"g":true,"ang":60,"b":5.7,"min":5.1,"rec":4,"loss":2},{"ago":348,"g":true,"ang":61,"b":5.8,"min":5.2,"rec":4,"loss":4},{"ago":506,"g":true,"ang":60,"b":5.6,"min":5.1,"rec":4,"loss":2},{"ago":820,"g":false,"ang":83,"b":4.5,"min":4.2,"rec":4,"loss":0},{"ago":978,"g":false,"ang":83,"b":4.5,"min":4.2,"rec":4,"loss":0},{"ago":1136,"g":false,"ang":84,"b":4.5,"min":4.3,"rec":4,"loss":0},{"ago":1294,"g":false,"ang":83,"b":4.4,"min":4.3,"rec":4,"loss":0},{"ago":1452,"g":false,"ang":83,"b":4.4,"min":4.3,"rec":4,"loss":0},{"ago":2430,"g":true,"ang":60,"b":5.7,"min":5.1,"rec":4,"loss":3},{"ago":2588,"g":true,"ang":60,"b":5.8,"min":5.1,"rec":4,"loss":3},{"ago":2746,"g":true,"ang":60,"b":5.8,"min":5.1,"rec":4,"loss":4},{"ago":3060,"g":false,"ang":84,"b":4.4,"min":4.2,"rec":4,"loss":0}],"twdHist":[210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210,210],"sess":{"min":122,"sail":120,"dW":9.81,"dG":9.75,"maxStw":6.5,"maxSog":6.7,"maxTws":13.4,"tacks":23,"gybes":12},"rsw":{"bins":[{"n":968,"s":13},{"n":16,"s":12},{"n":604,"s":12}],"tdPct":8,"jump":3.4,"nP":469,"nS":499,"dTws":0.59,"dTwa":-1.2,"dN":1588},"calPct":-0.3,"polarCells":6,"logN":3600,"logCap":3600};
 // ---- Enheter, NMEA-flöde och testsidan (för demosidorna) ----
 const hx=n=>Array.from({length:n},()=>Math.floor(Math.random()*256).toString(16).padStart(2,'0')).join('').toUpperCase();
 // riktiga N2K-fält av den simulerade båten, så att Enheter och Flöde avkodar rimliga värden
 const H=a=>a.map(x=>(x&255).toString(16).padStart(2,'0')).join('').toUpperCase(),u16=v=>[v&255,(v>>8)&255],u32=v=>[v&255,(v>>8)&255,(v>>16)&255,(v>>>24)&255];
 const rad=d=>Math.round(((d%360+360)%360)*DR*1e4),ms=k=>Math.round(k/1.943844*100);
 const enc=(pg,raw)=>{const L2=live,f=raw?'r':'c';if(!L2.awa)return hx(8);switch(pg){
  case 130306:return H([1,...u16(ms(L2.aws[f])),...u16(rad(L2.awa[f])),0xFA,0xFF,0xFF]);
  case 128259:return H([1,...u16(ms(L2.stw[f])),0xFF,0xFF,0,0xFF,0xFF]);
  case 127250:return H([1,...u16(rad(L2.hdg[f])),0xFF,0x7F,0xFF,0x7F,0xFD]);
  case 128267:return H([1,...u32(Math.round(L2.dep[f]*100)),...u16(raw?400:0),0xFF]);
  case 127257:return H([1,0xFF,0x7F,0xFF,0x7F,...u16(Math.round(L2.heel.c*DR*1e4)),0xFF]);
  case 129025:return H([...u32(Math.round(L2.pos[0]*1e7)),...u32(Math.round(L2.pos[1]*1e7))]);
  case 129026:return H([1,0xFC,...u16(rad(L2.cog.c)),...u16(ms(L2.sog.c)),0xFF,0xFF]);
  case 130312:return H([1,1,0,...u16(Math.round((12.4+273.15)*100)),0xFF,0xFF,0xFF]);
  case 126992:{const n=Date.now();return H([1,0xF0,...u16(Math.floor(n/864e5)),...u32((n%864e5)*10)])}
  case 126993:return H([0x60,0xEA,0,0xFF,0xFF,0xFF,0xFF,0xFF]);
  default:return hx(8)}};
 const DEV=[{b:1,a:10,m:'RSW Smart Wind',sw:'1.04',p:[[130306,8],[127257,8]]},{b:1,a:20,m:'DST810',sw:'2.1',p:[[128259,8],[128267,8],[130312,8],[127257,8]]},
  {b:1,a:30,m:'EV-1 Course Computer',sw:'4.07',p:[[127250,8],[65379,8]]},{b:1,a:40,m:'Axiom 12',sw:'4.8',p:[[129025,8],[129026,8],[126992,8],[129029,43]]},
  {b:0,a:50,m:'Axiom 9',sw:'4.8',p:[[126993,8]]},{b:0,a:60,m:'Alpha 9',sw:'1.1',p:[[126993,8]]},{b:0,a:61,m:'Alpha 9',sw:'1.1',p:[[126993,8]]},
  {b:2,a:100,m:'Spruce Hill Calibrator',sw:'demo',p:[[130306,8],[128259,8],[127250,8],[128267,8]]}];
 const T0d=Date.now();let FSEQ=0,TEST={q:null,until:0};
 const QK=['awa','aws','stw','hdg','dep','tmp'],OFS={awa:10,aws:5,stw:1,hdg:10,dep:-1,tmp:2};
 const devices=()=>{const t=(Date.now()-T0d)/1000;return{split:true,dual:false,listen:false,own:100,devs:DEV.map(d=>({b:d.b===2?0:d.b,a:d.a,age:200,n:Math.round(t*(d.p.length*2)),m:d.m,sw:d.sw,sn:String(100000+d.a),
  p:d.p.map(q=>[q[0],Math.round(t*(q[0]===126993?0.02:2)),300,q[1],enc(q[0],d.b===1)])}))}};
 const flow=since=>{const now=Date.now(),n=8+Math.floor(Math.random()*6),m=[];for(let i=0;i<n;i++){const d=DEV[Math.floor(Math.random()*DEV.length)],q=d.p[Math.floor(Math.random()*d.p.length)];FSEQ++;
  m.push([FSEQ,Math.floor(Math.random()*900),d.b===2?0:d.b,d.a,255,q[0],q[1],enc(q[0],d.b===1)])}return{seq:FSEQ,lost:0,own:100,m}};
 const verify=()=>{const val={awa:live.awa,aws:live.aws,stw:live.stw,hdg:live.hdg,dep:live.dep,tmp:{r:12.4,c:12.4}};const left=Math.max(0,Math.ceil((TEST.until-Date.now())/1000));
  return{split:true,listen:false,own:100,test:left?QK.indexOf(TEST.q):-1,testLeft:left,q:QK.map(k=>{const v=val[k]||{};const c=v.c,o=c==null?null:c+(left&&TEST.q===k?OFS[k]:0);
   return{k,en:true,ofs:OFS[k],ra:100,src:{awa:10,aws:10,stw:20,hdg:30,dep:20,tmp:20}[k],r:v.r==null?null:rnd(v.r,2),c:c==null?null:rnd(c,2),o:o==null?null:rnd(o,2),oa:200,on:Math.round((Date.now()-T0d)/100),op:false,others:[]}})}};
 var GHD={on:false};
 setInterval(step,500);step();

 // start i demoläget: samma beräkning som kalibratorn (core.h startCalc), linjen läggs 300 m upp i vind första gången
 const dstJ=()=>{const now=Date.now(),o={run:DST.run,seq:DST.seq,learn:DST.learn,f:DST.def,n:[0,0,0],def:DST.def,acc:0.15,holdMan:DST.holdMan,held:DST.holdMan,holdOn:cfg.holdOn!==false,hD:live.tw?Math.round(live.tw.dS):undefined,hAge:DST.holdMan?Math.round((now-DST.hT)/1000):0};if(DST.run)o.t=(DST.gun-now)/1000;
  const twd=live.tw&&live.tw.dS;
  if(!DST.b&&twd!==undefined){const a=twd*DR,c=Math.cos(B.lat*DR)*111320,mx=B.lon+Math.sin(a)*300/c,my=B.lat+Math.cos(a)*300/111320,px=Math.cos(a)*110,py=-Math.sin(a)*110;DST.b=[my+py/111320,mx+px/c];DST.p=[my-py/111320,mx-px/c]}
  if(DST.b)o.b=DST.b;if(DST.p)o.p=DST.p;
  if(DST.b&&DST.p&&twd!==undefined){const c=Math.cos(DST.b[0]*DR)*111320,X=q=>[(q[1]-DST.b[1])*c,(q[0]-DST.b[0])*111320],P=X(DST.p),Q=X([B.lat,B.lon]),len=Math.hypot(P[0],P[1]);
   const ux=P[0]/len,uy=P[1]/len,wx=Math.sin(twd*DR),wy=Math.cos(twd*DR);let nx=-uy,ny=ux;if(nx*wx+ny*wy<0){nx=-nx;ny=-ny}
   const sd=Q[0]*nx+Q[1]*ny,t=(Q[0]*ux+Q[1]*uy)/len,out=t<0||t>1,d=out?(t<0?Math.hypot(Q[0],Q[1]):Math.hypot(Q[0]-P[0],Q[1]-P[1])):Math.abs(sd),up=P[0]*wx+P[1]*wy;
   const v=pol(live.tw.sS,42)*0.9,ttl=sd>0?0:d/Math.cos(10*DR)/(v*0.5144)+6;
   o.line={len:Math.round(len),dtl:Math.round((sd>0?-d:d)*10)/10,bias:Math.round(Math.asin(Math.min(1,Math.abs(up)/len))/DR),biasM:Math.round(Math.abs(up)),fav:Math.abs(up)<2?0:up>0?1:-1,over:sd>0,out,ttl:Math.round(ttl*10)/10,v:Math.round(v*10)/10,ch:true,up:42};
   if(DST.run&&DST.gun>now)o.line.burn=Math.round(((DST.gun-now)/1000-ttl)*10)/10}
  return o};
 const dstCmd=b=>{const now=Date.now();if(b.ping){if(b.ping==='pin')DST.p=[B.lat,B.lon];else DST.b=[B.lat,B.lon]}if(b.clear){DST.b=DST.p=null}if(b.seq)DST.seq=b.seq;if(b.learn!==undefined)DST.learn=b.learn;if(b.hold!==undefined){DST.holdMan=b.hold;DST.hT=now}if(b.def)DST.def=b.def;
  if(b.timer==='start'){DST.run=true;DST.gun=now+DST.seq*1000}else if(b.timer==='stop')DST.run=false;else if(b.timer==='gun'){DST.run=true;DST.gun=now}
  else if(b.timer==='sync'&&DST.run){const r=DST.gun-now;if(r>0)DST.gun=now+Math.round(r/60000)*60000}else if(b.timer==='plus')DST.gun+=60000;else if(b.timer==='minus')DST.gun-=60000};
 const realFetch=window.fetch.bind(window);
 window.fetch=(u,o)=>{const s=String(u);if(!/^\/(api\/|ota)/.test(s))return realFetch(u,o);
  let j={ok:true};
  if(s.startsWith('/api/live'))j=Object.assign({ghost:GHD.on?{on:true,mode:GHD.mode,m:999000001+GHD.mode,scan:false,fin:false,out:true,off:GHD.off,marks:0,mark:0,d:Math.round(Math.hypot((GHD.la-B.lat)*111320,(GHD.lo-B.lon)*111320*Math.cos(B.lat*DR)))}:undefined,sta:'192.168.1.57',wifi:{ssid:'VAGA',on:true,ip:'192.168.1.57',rssi:-63,ch:6,ap:'N2K-Calibrator',apIp:'192.168.4.1',apN:2},gps:[{s:3,a:0,hdop:0.8,sat:11,use:true,n:1},{s:22,a:0,hdop:1.3,sat:9,use:false}]},live);else if(s.startsWith('/api/ais')){j=ais.map(a=>({m:a.m,la:rnd(a.la,6),lo:rnd(a.lo,6),c:Math.round(a.c),s:a.s,h:Math.round(a.c),n:a.n||undefined,a:2,cl:a.cl}));if(GHD.on)j.push({m:999000001+GHD.mode,la:rnd(GHD.la,6),lo:rnd(GHD.lo,6),c:Math.round(GHD.c),s:rnd(GHD.s,1),h:Math.round(GHD.c),n:['SPOKE MALPOLAR','SPOKE VAR POLAR','SPOKE GAMMALT PASS'][GHD.mode],a:0,cl:2,g:1})}
  else if(s.startsWith('/api/helm')){const B2=[];for(let b=0;b<3;b++){const a=[];for(let hh=2;hh<14;hh++)for(let r=0;r<14;r++){const heel=hh*2+1,rud=r-5,opt=[16,20,23][b],p=100-0.12*(heel-opt)**2-0.6*(rud-4)**2+nz(1.5);const n=Math.round(200*Math.exp(-((heel-opt)**2)/60-((rud-3)**2)/12));if(n>2)a.push([hh,r,n,rnd(p,1)])}B2.push(a)}j={total:9000,rud:-3.5,heel:19,b:B2}}
  else if(s.startsWith('/api/ghost')){const b=JSON.parse(o.body||'{}');if(b.stop)GHD.on=false;else if(b.mode!=null){const d=(b.off||0)*live.sog.c*0.5144,h=live.cog.c*DR;GHD={on:true,mode:b.mode===2?1:b.mode,la:B.lat+d*Math.cos(h)/111320,lo:B.lon+d*Math.sin(h)/111320/Math.cos(B.lat*DR),c:live.cog.c,s:live.sog.c,off:b.off||0}}j={ok:true}}
  else if(s.startsWith('/api/start')){try{dstCmd(JSON.parse(o.body||'{}'))}catch(e){}j={start:dstJ()}}
  else if(s.startsWith('/api/stats'))j=stats;else if(s.startsWith('/api/polar'))j=polar();else if(s.startsWith('/api/strip'))j=strip(+((s.match(/s=(\d+)/)||[])[1]||1800));
  else if(s.startsWith('/api/config')){if(o&&o.method==='POST'){try{Object.assign(cfg,JSON.parse(o.body))}catch(e){}}j=cfg}
  else if(s.startsWith('/api/log.csv'))return Promise.resolve(new Response('demo\n'));
  else if(s.startsWith('/api/devices'))j=devices();else if(s.startsWith('/api/flow'))j=flow();else if(s.startsWith('/api/verify'))j=verify();
  else if(s.startsWith('/api/action')){const q=(s.match(/q=(\w+)/)||[])[1];if(/do=testStop/.test(s))TEST.until=0;else if(/do=test/.test(s)&&q){TEST.q=q;TEST.until=Date.now()+30000}}
  else if(s.startsWith('/api/apqr'))j={ssid:'N2K-Calibrator',pass:'sailing1234'};
  else if(s.startsWith('/api/info'))j={fw:'demo',tx:true,sent:0,dropped:0};
  if(s.startsWith('/api/live'))j.start=dstJ();
  return Promise.resolve(new Response(JSON.stringify(j),{status:200,headers:{'Content-Type':'application/json'}}))};
}
async function getJ(u){const r=await fetch(u,{cache:'no-store'});return r.json()}

// ================= Start: nedräkning, linje och startpolar (räknas i kalibratorn) =================
const ST={end:0,run:false,last:null,seq:300};
function stTone(f,ms){if(!sndOn||!actx)return;const o=actx.createOscillator(),gn=actx.createGain();o.frequency.value=f;gn.gain.value=.3;o.connect(gn);gn.connect(actx.destination);o.start();o.stop(actx.currentTime+ms/1000)}
async function stCmd(b){try{const r=await fetch('/api/start',{method:'POST',body:JSON.stringify(b)});const j=await r.json();if(j.err){$('stMsg').textContent=j.err+' – vänta på GPS och försök igen.';return}if(j.start){L.start=j.start;stUpd(true)}}catch(e){$('stMsg').textContent='Ingen kontakt med kalibratorn.'}}
function stGo(){if(!sndOn)sound();stCmd({timer:ST.run?'gun':'start'})}
function stDef(){const v=[0,1,2].map(i=>+$('stDef'+i).value);stCmd({def:v})}
const mmss=s=>{const a=Math.abs(s),m=Math.floor(a/60),x=Math.floor(a%60);return (s<0?'+':'')+m+':'+String(x).padStart(2,'0')};
function stUpd(force){const S2=L&&L.start;if(!S2)return;
 ST.seq=S2.seq;if(S2.run){const e=performance.now()+S2.t*1000;if(!ST.run||Math.abs(e-ST.end)>400)ST.end=e}ST.run=S2.run;
 $('stGo').textContent=S2.run?'Start nu':'Starta '+Math.round(S2.seq/60)+' min';$('stStop').disabled=!S2.run;
 if(force||document.activeElement!==$('stSeq'))$('stSeq').value=String(S2.seq);$('stLearn').checked=!!S2.learn;
 const ln=S2.line;
 if(ln){const ab=n=>n.toFixed(0);
  $('stDtl').textContent=ln.over?'ÖVER':ab(ln.dtl);$('stDtl').style.color=ln.over?'var(--bad)':'';
  $('stDtlL').textContent=ln.out?'till närmaste ände, m':'till linjen, m';
  $('stTtl').textContent=ln.over?'–':mmss(ln.ttl);
  const bu=ln.burn;$('stBurn').textContent=bu===undefined||ln.over?'–':(bu<0?'−':'')+mmss(Math.abs(bu));
  $('stBurn').style.color=bu===undefined?'':bu<-2?'var(--bad)':bu<5?'var(--ok)':'';$('stBurnL').textContent=bu!==undefined&&bu<0?'sent!':'tid att bränna';
  $('stBias').textContent=ln.fav===0?'rak':(ln.fav>0?'Pin':'Båt')+' '+ln.biasM+' m';
  $('stSub').textContent='linje '+ln.len+' m · bias '+ln.bias+'° · '+ln.v+' kn'+(ln.ch?' på kryss':'');
 }else{['stDtl','stTtl','stBurn','stBias'].forEach(i=>$(i).textContent='–');$('stSub').textContent=S2.b&&S2.p?'väntar på vind och GPS':S2.b?'pinna pinnen':S2.p?'pinga båtänden':'ingen linje'}
 {const hb=$('stHold');hb.className=S2.held?'pri':'';hb.textContent=S2.holdMan?'Släpp vinden':'Håll vinden';
  $('stHoldT').textContent=!S2.holdOn?'Stadig vind före start är avstängd under Inställningar.':S2.held?'Vinden hålls till plottern: TWD '+S2.hD+'° (stadig för '+mmss(S2.hAge)+' sedan). Släpps när ni seglar i fart igen.':
   (S2.holdMan||S2.run)&&S2.hD!==undefined?'Stadig TWD '+S2.hD+'°. Hålls när farten går under gränsen eller båten girar.':'Under startsekvensen hålls TWD och TWS stilla till plottern i låg fart, så SmartStart och laylines inte hoppar. Kräver Egen sann vind ut.'}
 const ty=['Kryss','Slör','Läns'];
 if(force||!$('stPol').contains(document.activeElement))$('stPol').innerHTML=ty.map((t,i)=>'<div><b>'+S2.f[i]+' %</b><span>'+t+(S2.n[i]>=120?' · lärt '+Math.round(S2.n[i]/60)+' min':'')+'</span><input id="stDef'+i+'" type="number" min="40" max="110" step="1" value="'+S2.def[i]+'" style="width:70px;margin-top:4px"></div>').join('')+'<div><b>'+S2.acc+'</b><span>acceleration, kn/s</span></div>';
 stDraw()}
function stClock(){const c=$('stClock');if(!c)return;
 if(!ST.run){c.textContent=mmss(ST.seq);c.className='stClock';ST.last=null;return}
 const t=(ST.end-performance.now())/1000,ti=Math.ceil(t);
 c.textContent=t>0?mmss(ti):mmss(-Math.floor(-t));c.className='stClock '+(t<=0?'race':t<=10?'ten':t<=60?'last':'run');
 if(ST.last!==ti&&t>-1){ST.last=ti;if(ti>0&&ti%60===0)stTone(660,700);else if(ti===30||ti===20)stTone(880,300);else if(ti<=10&&ti>0)stTone(1040,150);else if(ti===0)stTone(520,1200)}}
setInterval(stClock,100);
function stDraw(){const cv=$('stCv'),S2=L&&L.start;if(!cv||!S2)return;const W=cv.width=cv.clientWidth*devicePixelRatio,H=cv.height=150*devicePixelRatio,x=cv.getContext('2d');x.clearRect(0,0,W,H);
 if(!S2.b||!S2.p){cv.style.display='none';return}cv.style.display='';
 const la0=S2.b[0],k=Math.cos(la0*Math.PI/180)*111320,P=(a)=>[(a[1]-S2.b[1])*k,(a[0]-la0)*111320];
 const pts=[[0,0],P(S2.p)];if(L.pos)pts.push(P(L.pos));
 const xs=pts.map(p=>p[0]),ys=pts.map(p=>p[1]),cx=(Math.min(...xs)+Math.max(...xs))/2,cy=(Math.min(...ys)+Math.max(...ys))/2;
 const span=Math.max(80,Math.max(...xs)-Math.min(...xs),(Math.max(...ys)-Math.min(...ys))*W/H)*1.3,sc=W/span;
 const X=p=>W/2+(p[0]-cx)*sc,Y=p=>H/2-(p[1]-cy)*sc,cs=getComputedStyle(document.body),col=n=>cs.getPropertyValue(n).trim();
 const ln=S2.line||{},fav=ln.fav||0,b=[0,0],p=P(S2.p);
 x.lineWidth=3*devicePixelRatio;x.strokeStyle=col('--mut');x.beginPath();x.moveTo(X(b),Y(b));x.lineTo(X(p),Y(p));x.stroke();
 const end=(q,on,lab)=>{x.fillStyle=on?col('--ok'):col('--fg');x.beginPath();x.arc(X(q),Y(q),7*devicePixelRatio,0,7);x.fill();x.font=(13*devicePixelRatio)+'px sans-serif';x.fillText(lab,X(q)+10*devicePixelRatio,Y(q)-8*devicePixelRatio)};
 end(b,fav<0,'Båt');end(p,fav>0,'Pin');
 if(L.pos){const q=P(L.pos),h=(g(L,'hdg','c')??g(L,'cog','c')??0)*Math.PI/180,r=10*devicePixelRatio;x.save();x.translate(X(q),Y(q));x.rotate(h);x.fillStyle=col('--acc');x.beginPath();x.moveTo(0,-r*1.4);x.lineTo(r*.7,r);x.lineTo(-r*.7,r);x.closePath();x.fill();x.restore()}
 const twd=g(L,'tw','dS');if(twd!==undefined){const a=twd*Math.PI/180,cx2=W-26*devicePixelRatio,cy2=26*devicePixelRatio,r=16*devicePixelRatio;x.strokeStyle=col('--cal');x.lineWidth=2*devicePixelRatio;x.beginPath();x.moveTo(cx2+Math.sin(a)*r,cy2-Math.cos(a)*r);x.lineTo(cx2-Math.sin(a)*r,cy2+Math.cos(a)*r);x.stroke();const hx=cx2-Math.sin(a)*r,hy=cy2+Math.cos(a)*r,hl=8*devicePixelRatio;x.fillStyle=col('--cal');x.beginPath();x.moveTo(hx,hy);x.lineTo(hx+Math.sin(a+.5)*hl,hy-Math.cos(a+.5)*hl);x.lineTo(hx+Math.sin(a-.5)*hl,hy-Math.cos(a-.5)*hl);x.closePath();x.fill();x.font=(11*devicePixelRatio)+'px sans-serif';x.fillText('vind',cx2-14*devicePixelRatio,cy2+30*devicePixelRatio)}}
async function pollLive(){
 try{L=await getJ('/api/live')}catch(e){$('stat').textContent='ingen kontakt';return}
 drawTiles();
 const a=g(L,'tw','aS');$('mode').textContent=a===undefined?'–':Math.abs(a)<70?'Kryss':Math.abs(a)>120?'Läns':'Slör';
 const lf=g(L,'tw','lift'),lp=$('liftp');
 if(lf!==undefined&&Math.abs(lf)>=2){lp.style.display='';lp.className='pill '+(lf>0?'lift':'ras');lp.textContent=(lf>0?'Lyft ':'Ras ')+Math.abs(lf)+'°'}else lp.style.display='none';
 $('stat').textContent=(DEMO?'DEMO · simulerad båt · ':'')+(L.listenEff?'bara lyssna · ':'')+(L.link?'delad buss · ':'')+(L.sta?'WiFi '+(L.wifi&&L.wifi.ssid?L.wifi.ssid+' ':'')+L.sta+' · ':'')+(L.listenEff?'':'adr '+L.addr)+(L.man!==undefined?' · manöver '+L.man+' s':'');
 // larm
 const al=L.alarm||{},msgs=[];if(al.depOn)msgs.push('GRUNT '+f(L.dep.c,1)+' m');if(al.twsOn)msgs.push('HÅRD VIND '+f(L.tw.sS,1)+' kn');if(al.gpsOn)msgs.push('GPS 1 OCH 2 SKILJER '+f(L.gpsDiff,0)+' m');
 $('alarm').style.display=msgs.length?'block':'none';$('alarm').textContent=msgs.join(' · ');if(msgs.length)beep();
 if(L.tw){H.push([L.tw.sr,L.tw.s,Math.abs(L.tw.a)]);if(H.length>MAXH)H.shift()}
 if(tab==='sail')drawTws();
 {const fe=L.feat||{};$('scCard').style.display=fe.strip===false?'none':'';$('stHold').style.display=fe.hold===false?'none':'';$('stHoldT').style.display=fe.hold===false?'none':''}
 if(tab==='wind'||tab==='race'){drawInst();if(tab==='wind'){drawRsw();if((L.feat||{}).strip!==false)scPoll()}}
 if(tab==='perf'||tab==='race')drawPerfLive();
 if(L.start)stUpd();
 if(tab==='cal')drawCalLive();
 mapTick();if(tab==='map')drawMap();
}
async function pollStats(){try{S=await getJ('/api/stats')}catch(e){return}
 if(tab==='wind')drawTwd();if(tab==='perf'||tab==='race')drawPerf();if(tab==='cal')drawCal()}
async function pollPolar(){if(tab!=='perf'&&tab!=='race')return;try{P=await getJ('/api/polar');drawPolar()}catch(e){}}
async function getCfg(){C=await getJ('/api/config');return C}
async function act(a,ok){const r=await fetch('/api/action?do='+a,{method:'POST'});const j=await r.json().catch(()=>({}));toast(r.ok?ok:(j.msg||'Fel'));pollStats();getCfg()}
async function saveCfg(patch){const c=Object.assign(await getCfg(),patch);const r=await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(c)});return r.ok}
function toast(t){const e=$('toast');e.textContent=t;e.style.display='block';clearTimeout(e._t);e._t=setTimeout(()=>e.style.display='none',2600)}

// ---- Canvas-hjälp ----
function ctx(id){const cv=$(id),r=cv.getBoundingClientRect(),d=devicePixelRatio||1;cv.width=r.width*d;cv.height=r.height*d;const c=cv.getContext('2d');c.scale(d,d);return[c,r.width,r.height]}
const css=v=>getComputedStyle(document.body).getPropertyValue(v).trim();
function drawTws(){
 const[c,W,Hh]=ctx('cvTws');if(H.length<2)return;
 let mn=1e9,mx=-1e9;H.forEach(p=>{mn=Math.min(mn,p[0],p[1]);mx=Math.max(mx,p[0],p[1])});mn=Math.floor(mn-1);mx=Math.ceil(mx+1);
 const pad=30,off=MAXH-H.length,x=i=>pad+(i+off)/(MAXH-1)*(W-pad-6),y=v=>Hh-16-(v-mn)/(mx-mn)*(Hh-28);
 c.fillStyle='rgba(128,128,128,.13)';H.forEach((p,i)=>{if(p[2]>120)c.fillRect(x(i),4,(W-pad)/MAXH+1,Hh-20)});
 c.fillStyle=css('--mut');c.font='11px system-ui';const st=Math.max(1,Math.round((mx-mn)/4));
 for(let v=mn;v<=mx;v+=st){c.fillText(v,4,y(v)+4);c.fillRect(pad,y(v),W-pad-6,.5)}
 [[0,'--raw',1.5],[1,'--cal',2.5]].forEach(([k,col,w])=>{c.strokeStyle=css(col);c.lineWidth=w;c.beginPath();H.forEach((p,i)=>i?c.lineTo(x(i),y(p[k])):c.moveTo(x(i),y(p[k])));c.stroke()});
}

// ---- Vindinstrument ----
function drawInst(){
 const s=$('inst'),cx=200,cy=200,R=170,col=css('--cal'),mut=css('--mut'),raw=css('--raw'),ok=css('--ok'),bad=css('--bad'),fg=css('--fg');
 const pt=(a,r)=>[cx+r*Math.sin(a*Math.PI/180),cy-r*Math.cos(a*Math.PI/180)];
 let h=`<circle cx="${cx}" cy="${cy}" r="${R}" fill="none" stroke="${css('--line')}" stroke-width="2"/>`;
 for(let a=0;a<360;a+=10){const[x1,y1]=pt(a,R),[x2,y2]=pt(a,R-(a%30?8:16));h+=`<line x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}" stroke="${mut}" stroke-width="${a%30?1:2}"/>`}
 // kryss-sektorer
 const arc=(a1,a2,r,c)=>{const[x1,y1]=pt(a1,r),[x2,y2]=pt(a2,r);return`<path d="M${x1} ${y1} A${r} ${r} 0 0 1 ${x2} ${y2}" fill="none" stroke="${c}" stroke-width="10" stroke-linecap="round" opacity=".5"/>`};
 h+=arc(20,60,R-26,ok)+arc(300,340,R-26,bad);
 // båt
 h+=`<path d="M200 120 C230 160 232 230 222 280 L178 280 C168 230 170 160 200 120Z" fill="${css('--card2')}" stroke="${mut}"/>`;
 // mål-TWA
 const ua=g(L,'tw','upA'),da=g(L,'tw','dnA');
 [ua,ua&&-ua,da,da&&-da].forEach(a=>{if(!a)return;const[x1,y1]=pt(a,R+2),[x2,y2]=pt(a,R-22);h+=`<line x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}" stroke="${fg}" stroke-width="4" stroke-dasharray="3 3"/>`});
 const needle=(a,c,w,len,lbl)=>{if(a===undefined)return'';const[x,y]=pt(a,len),[tx,ty]=pt(a,len+28);return`<line x1="${cx}" y1="${cy}" x2="${x}" y2="${y}" stroke="${c}" stroke-width="${w}" stroke-linecap="round"/><circle cx="${x}" cy="${y}" r="${w+2}" fill="${c}"/><text x="${tx}" y="${ty+5}" fill="${c}" font-size="15" font-weight="700" text-anchor="middle">${lbl}</text>`};
 h+=needle(g(L,'awa','r'),raw,3,R-60,'')+needle(g(L,'tw','a'),fg,5,R-40,'T')+needle(g(L,'awa','c'),col,7,R-34,'A');
 h+=`<circle cx="${cx}" cy="${cy}" r="6" fill="${fg}"/>`;
 h+=`<text x="${cx}" y="${cy+78}" fill="${fg}" font-size="30" font-weight="700" text-anchor="middle">${f(g(L,'tw','s'),1)} kn</text><text x="${cx}" y="${cy+100}" fill="${mut}" font-size="14" text-anchor="middle">TWS · TWA ${ang(g(L,'tw','a'))}</text>`;
 s.innerHTML=h;
 $('wTwd').textContent=deg(g(L,'tw','dS'));$('wShift').textContent=sgn(g(L,'tw','shift'))+'°';
 const lf=g(L,'tw','lift');$('wLift').textContent=lf===undefined?'–':(lf>=0?'Lyft ':'Ras ')+Math.abs(lf)+'°';$('wLift').style.color=lf>0?css('--ok'):lf<0?css('--bad'):'';
}
function drawRsw(){
 const r=L.rsw,rs=S.rsw||{},tw=L.tw||{};
 $('rswNone').style.display=r?'none':'block';
 const dl=(a,b,d)=>a===undefined||b===undefined?'–':((a-b)>0?'+':'')+(a-b).toFixed(d);
 $('rswLive').innerHTML=`<tr><td>TWS kn</td><td>${f(r&&r.s,1)}</td><td>${f(tw.s,1)}</td><td>${dl(r&&r.s,tw.s,1)}</td></tr>
  <tr><td>TWA</td><td>${ang(r&&r.a)}</td><td>${ang(tw.a)}</td><td>${r&&r.a!==undefined&&tw.a!==undefined?dl(Math.abs(r.a),Math.abs(tw.a),0)+'°':'–'}</td></tr>
  <tr><td>TWD</td><td>${deg(r&&r.d)}</td><td>${deg(tw.d)}</td><td></td></tr>`;
 const kj=g(S,'twa','jump');
 $('rswStat').innerHTML=`<tr><td>TWS kryss mot läns</td><td>${rs.tdPct!==undefined?(rs.tdPct>0?'+':'')+f(rs.tdPct,1)+' %':'–'}</td><td>${S.calPct!==undefined?(S.calPct>0?'+':'')+f(S.calPct,1)+' %':'–'}</td><td>3 %</td></tr>
  <tr><td>TWD-hopp vid slag</td><td>${rs.jump!==undefined?(rs.jump>0?'+':'')+f(rs.jump,1)+'°':'–'}</td><td>${kj!==undefined?(kj>0?'+':'')+f(kj,1)+'°':'–'}</td><td>2°</td></tr>`;
 let v='',cls='';
 if(!r){v='';st('rswSt','ingen RSW-data')}
 else if(rs.tdPct===undefined){const b=rs.bins||[];v=`Samlar data: kryss ${((b[0]||{}).n/60||0).toFixed(1)} min, läns ${((b[2]||{}).n/60||0).toFixed(1)} min (minst 1 min vardera).`;st('rswSt','mäter','warn')}
 else{const okT=Math.abs(rs.tdPct)<3,okJ=rs.jump===undefined||Math.abs(rs.jump)<2;
  if(okT&&okJ){v='<b style="color:var(--ok)">RSW gör sitt jobb.</b> Vindstyrkan håller sig på alla kurser'+(rs.jump!==undefined?' och vindriktningen hoppar inte vid slag':'')+'.';st('rswSt','RSW ok','ok')}
  else{const p=[];if(!okT)p.push(`${rs.tdPct>0?'för mycket':'för lite'} vind på kryss (${rs.tdPct>0?'+':''}${f(rs.tdPct,1)} %)`);if(!okJ)p.push(`TWD hoppar ${f(Math.abs(rs.jump),1)}° vid slag (TWA ${rs.jump>0?'för smal':'för bred'})`);
   v='<b style="color:var(--warn)">RSW visar '+p.join(' och ')+'.</b>';
   const calOk=S.calPct!==undefined&&Math.abs(S.calPct)<3&&(kj===undefined||Math.abs(kj)<2);
   v+=calOk?' Kalibratorns vind håller måttet – slå på "Egen sann vind ut" och välj den som källa för sann vind i plottern.':' Kör kalibreringssteg 5 och 6 med vindkorrigeringen på, och jämför igen.';
   st('rswSt','RSW avviker','warn')}}
 $('rswVerd').innerHTML=v;
 $('bWind').textContent='Vindkorrigering: '+(L.enWind?'på':'av');$('bTrue').textContent='Egen sann vind ut: '+(L.sendTrue?'på':'av');
}
async function toggleCfg(k){const c=await getCfg();const nv=!c[k];
 if(k==='sendTrue'&&nv&&!confirm('Kalibratorn börjar skicka egen sann vind. Välj sedan "N2K Kalibrator" som källa för sann vind i plottern. Fortsätta?'))return;
 await saveCfg({[k]:nv});toast((k==='enWind'?'Vindkorrigering ':'Egen sann vind ')+(nv?'på':'av'))}
// ---- Stripchart: kalibrerat mot rått ur /api/strip ----
const SCG=[{n:'Vindriktning',k:[['twd','TWD','--cal'],['twdR','TWD rå','--cal',1]],circ:1,u:'°'},{n:'Vindstyrka',k:[['tws','TWS','--cal'],['twsR','TWS rå','--cal',1]],u:' kn'},
 {n:'Fart',k:[['stw','STW','--acc']],u:' kn',d:100},{n:'Krängning',k:[['heel','krängning','--ok']],u:'°'},{n:'Avdrift',k:[['lee','avdrift','--warn']],u:'°'}];
let SC={g:0,w:900,d:null,t:0};
function scSet(){$('scSet').innerHTML=SCG.map((x,i)=>`<button class="${i===SC.g?'sel':''}" onclick="SC.g=${i};scSet();drawSc()">${x.n}</button>`).join('')+
 [[300,'5 min'],[900,'15 min'],[1800,'30 min']].map(w=>`<button class="${w[0]===SC.w?'sel':''}" onclick="SC.w=${w[0]};scSet();scPoll(1)">${w[1]}</button>`).join('')}
async function scPoll(force){if(tab!=='wind')return;if(!force&&Date.now()-SC.t<4000)return;SC.t=Date.now();try{SC.d=await getJ('/api/strip?s='+SC.w);drawSc()}catch(e){}}
function drawSc(){if(!$('scSet').innerHTML)scSet();const D=SC.d;if(!D||!D.r)return;const[c,W,Hh]=ctx('cvSc'),G=SCG[SC.g],K=D.k,ix=k=>K.indexOf(k)+1,dv=G.d||10;   // rad: [sekunder sedan, ...D.k]
 const R=D.r,x0=44,x1=W-8,y0=10,y1=Hh-22,X=a=>x1-(a/SC.w)*(x1-x0),fi=ix('f');
 // rosa fält där vinden hålls, streck vid slag
 c.fillStyle=css('--acc');c.globalAlpha=.16;R.forEach(r=>{if(r[fi]&1)c.fillRect(X(r[0])-1.5,y0,3.2,y1-y0)});c.globalAlpha=1;
 c.strokeStyle=css('--mut');c.lineWidth=1;let pf=0;R.forEach(r=>{const m=r[fi]&2;if(m&&!pf){c.beginPath();c.moveTo(X(r[0]),y0);c.lineTo(X(r[0]),y1);c.stroke()}pf=m});
 // värden; vinkel kring medel för TWD
 let ref=0;if(G.circ){const a=[];R.forEach(r=>{const v=r[ix('twd')];if(v!=null)a.push(v/10)});if(!a.length)return;ref=circMean(a)}
 const val=(r,k)=>{const v=r[ix(k)];if(v==null)return null;let y=v/dv;if(G.circ)y=((y-ref+540)%360)-180;return y};
 let lo=1e9,hi=-1e9;G.k.forEach(q=>R.forEach(r=>{const v=val(r,q[0]);if(v!=null){lo=Math.min(lo,v);hi=Math.max(hi,v)}}));if(lo>hi)return;
 if(G.circ){const m=Math.max(5,Math.ceil(Math.max(Math.abs(lo),Math.abs(hi))/5)*5);lo=-m;hi=m}else{const pad=Math.max(.5,(hi-lo)*.1);lo=Math.floor(lo-pad);hi=Math.ceil(hi+pad)}
 const Y=v=>y1-(v-lo)/(hi-lo)*(y1-y0);
 c.fillStyle=css('--mut');c.font='11px system-ui';const lab=v=>G.circ?Math.round((ref+v+360)%360)+'°':(Math.round(v*10)/10)+'';
 for(let i=0;i<=4;i++){const v=lo+(hi-lo)*i/4;c.fillText(lab(v),2,Y(v)+4);c.globalAlpha=.25;c.fillRect(x0,Y(v),x1-x0,1);c.globalAlpha=1}
 for(let m=0;m<=SC.w;m+=SC.w>900?300:SC.w>300?180:60){c.fillText(m?'−'+m/60+' min':'nu',X(m)-(m?18:14),Hh-6)}
 G.k.forEach(q=>{c.strokeStyle=css(q[2]);c.lineWidth=q[3]?1.6:2.6;c.setLineDash(q[3]?[5,4]:[]);c.beginPath();let on=false,pa=null;
  R.forEach(r=>{const v=val(r,q[0]);if(v==null||(pa!=null&&pa-r[0]>8)){on=false;pa=r[0];return}const px=X(r[0]),py=Y(v);on?c.lineTo(px,py):c.moveTo(px,py);on=true;pa=r[0]});c.stroke()});c.setLineDash([]);
 // senaste värden och spridning (std) – den kalibrerade ska vara lugnare
 const last=R[R.length-1]||[],sd=k=>{const a=R.map(r=>val(r,k)).filter(v=>v!=null);if(a.length<5)return null;const m=a.reduce((s,v)=>s+v,0)/a.length;return Math.sqrt(a.reduce((s,v)=>s+(v-m)**2,0)/a.length)};
 $('scLeg').innerHTML=G.k.map(q=>{const v=last[ix(q[0])];return`<span style="color:${css(q[2])}">${q[3]?'┄':'━'} ${q[1]} ${v==null?'–':f(v/dv,G.circ||G.u==='°'?0:1)+G.u}</span>`}).join('')+
  (G.k.length>1&&G.circ?(()=>{const a=sd('twd'),b=sd('twdR');return a!=null&&b!=null?`<span class="hint">spridning ${f(a,1)}° kalibrerat mot ${f(b,1)}° rått</span>`:''})():'');
 const held=R.some(r=>r[fi]&1),n=R.length;$('scInfo').textContent=n?Math.round(n*D.dt/60)+' min'+(held?' · vinden hölls':''):'ingen data än'}
function drawTwd(){
 const hist=S.twdHist||[];const[c,W,Hh]=ctx('cvTwd');if(hist.length<2)return;
 const ref=circMean(hist);$('wRef').textContent=deg(ref);
 const d=hist.map(v=>((v-ref+540)%360)-180);let m=Math.max(5,...d.map(Math.abs));m=Math.ceil(m/5)*5;
 const x=i=>30+i/(89)*(W-36),y=v=>Hh/2-v/m*(Hh/2-14);
 c.fillStyle=css('--mut');c.font='11px system-ui';c.fillText('+'+m+'°',2,y(m)+4);c.fillText('−'+m+'°',2,y(-m)+4);c.fillRect(30,y(0),W-36,1);
 c.strokeStyle=css('--cal');c.lineWidth=2.5;c.beginPath();const off=90-d.length;d.forEach((v,i)=>i?c.lineTo(x(i+off),y(v)):c.moveTo(x(i+off),y(v)));c.stroke();
 c.fillText('medurs ↑',W-70,12);
}
function circMean(a){let s=0,co=0;a.forEach(v=>{s+=Math.sin(v*Math.PI/180);co+=Math.cos(v*Math.PI/180)});return(Math.atan2(s,co)*180/Math.PI+360)%360}

// ---- Prestanda ----
function drawPerfLive(){
 $('pPerf').textContent=g(L,'tw','perf')!==undefined?L.tw.perf:'–';$('pVmg').textContent=f(g(L,'tw','vmgS'),2);
 $('pUp').textContent=g(L,'tw','upA')?L.tw.upA+'° / '+f(L.tw.upS,1):'–';$('pDn').textContent=g(L,'tw','dnA')?L.tw.dnA+'° / '+f(L.tw.dnS,1):'–';
 $('manNow').textContent=L.man!==undefined?'mäter manöver… '+L.man+' s':'';
 if(P)drawPolar();
}
function drawPerf(){
 $('manT').innerHTML=(S.man||[]).map(m=>`<tr><td>${m.g?'Gipp':'Slag'}</td><td>${m.ago<120?m.ago+' s':Math.round(m.ago/60)+' min'}</td><td>${m.ang}°</td><td>${f(m.b,1)}</td><td>${f(m.min,1)}</td><td>${m.rec} s</td><td>${m.loss} m</td></tr>`).join('')||'<tr><td colspan="7" class="hint">Inga manövrar än</td></tr>';
 const s=S.sess||{};$('sessT').textContent=s.min!==undefined?s.min+' min, varav '+s.sail+' seglade':'';
 $('sess').innerHTML=[[f(s.dW,1),'nm genom vatten'],[f(s.dG,1),'nm över grund'],[f(s.maxStw,1),'max STW kn'],[f(s.maxSog,1),'max SOG kn'],[f(s.maxTws,1),'max TWS kn'],[(s.tacks??'–')+' / '+(s.gybes??'–'),'slag / gippar']].map(([b,t])=>`<div><b>${b}</b><span>${t}</span></div>`).join('')+`<div><b>${S.logN?Math.round(S.logN/60):0}</b><span>min i loggen (max ${S.logCap?Math.round(S.logCap/60):0})</span></div>`;
 $('polInfo').textContent=(S.polarCells||0)+' av 176 rutor ifyllda';
}
let POLTK=0;
function drawPolar(){
 const TK=['Båda bogarna','Babord','Styrbord'];const pTk=P.vb&&(L.feat||{}).polT!==false;if(!pTk)POLTK=0;$('polTkT').style.display=pTk?'':'none';$('polTk').innerHTML=pTk?TK.map((t,i)=>`<button class="${i===POLTK?'sel':''}" onclick="POLTK=${i};drawPolar()">${t}</button>`).join(''):'';
 const td=P.tack||{},ds=(x,n)=>x&&x.n?(Math.abs(x.d)<0.05?'lika på '+n:(x.d>0?'styrbord':'babord')+' '+f(Math.abs(x.d),2).replace('.',',')+' kn snabbare på '+n):'';
 $('polTkT').textContent=[ds(td.up,'kryss'),ds(td.dn,'läns')].filter(Boolean).join(' · ').replace(/^./,c=>c.toUpperCase());
 const PV=POLTK===1&&P.vb?P.vb:POLTK===2&&P.vs?P.vs:P.v;
 const s=$('pol'),cx=40,cy=210,R=180,mut=css('--mut'),fg=css('--fg'),line=css('--line');
 const tws=g(L,'tw','sS');let mx=8;P.v.forEach(r=>r.forEach(v=>mx=Math.max(mx,v)));mx=Math.ceil(mx);
 const pt=(a,v)=>[cx+v/mx*R*Math.sin(a*Math.PI/180),cy-v/mx*R*Math.cos(a*Math.PI/180)];
 let h='',leg=[];for(let v=2;v<=mx;v+=2){h+=`<path d="M${cx} ${cy-v/mx*R} A${v/mx*R} ${v/mx*R} 0 0 1 ${cx} ${cy+v/mx*R}" fill="none" stroke="${line}"/><text x="${cx-4}" y="${cy-v/mx*R+4}" fill="${mut}" font-size="11" text-anchor="end">${v}</text>`}
 for(let a=30;a<=150;a+=30){const[x,y]=pt(a,mx);h+=`<line x1="${cx}" y1="${cy}" x2="${x}" y2="${y}" stroke="${line}"/><text x="${x+6}" y="${y+4}" fill="${mut}" font-size="11">${a}°</text>`}
 const cols=P.tws.map((_,i)=>document.body.className==='red'?'#ff3b30':`hsl(${200+i*30},75%,${document.body.className==='day'?40:62}%)`);
 PV.forEach((row,i)=>{const pts=row.map((v,j)=>v>0?pt(P.twa[j],v):null).filter(Boolean);if(pts.length<1)return;
  const near=tws!==undefined&&Math.abs(P.tws[i]-tws)<1.01,c=cols[i%cols.length];
  if(pts.length>1)h+=`<polyline points="${pts.map(p=>p.join(',')).join(' ')}" fill="none" stroke="${c}" stroke-width="${near?4:1.5}" opacity="${near?1:.6}"/>`;
  pts.forEach(p=>h+=`<circle cx="${p[0]}" cy="${p[1]}" r="${near?4:2.5}" fill="${c}"/>`);
  leg.push(`<span style="color:${c};font-weight:${near?700:400}">● ${P.tws[i]} kn</span>`)});
 const a=g(L,'tw','aS'),v=g(L,'tw','stwS');if(a!==undefined&&v!==undefined){const[x,y]=pt(Math.abs(a),v);h+=`<circle cx="${x}" cy="${y}" r="8" fill="none" stroke="${fg}" stroke-width="3"/><text x="${x+11}" y="${y-8}" fill="${fg}" font-size="13" font-weight="700">du</text>`}
 s.innerHTML=h;$('polLeg').innerHTML=leg.join(' ');
}

// ---- Kalibrering ----
function st(id,txt,cls){const e=$(id);e.textContent=txt;e.className='status'+(cls?' '+cls:'')}
function drawCalLive(){$('zA').textContent=ang(g(L,'awa','r'));if(C)$('zO').textContent=f(C.awaOffset,1)+'°'}
const BN=['Lätt','Medel','Hård'];let BSEL=-1;   // vald vindstyrka i det avancerade läget
function bandArg(){return S.bands&&BSEL>=0?'&band='+BSEL:''}
function bandTxt(){return S.bands&&BSEL>=0?' ('+BN[BSEL].toLowerCase()+' vind)':''}
function drawCal(){
 if(!C)return;
 // 1 kompass
 const sw=S.swing||[];$('sect').innerHTML=sw.map((s,i)=>`<div class="${s.n>=10?'done':''}">${i*45}°<br>${s.n>=10?(s.d>0?'+':'')+s.d+'°':s.n?s.n+' s':'·'}<br><small>nu ${f(s.cur,1)}°</small></div>`).join('');
 $('swBtn').textContent=S.swingOn?'Stoppa ('+Math.round(S.swingLeft/60)+' min kvar)':'Starta varv';
 const nd=sw.filter(s=>s.n>=10).length;st('cs1',S.swingOn?'mäter '+nd+'/8':(C.dev.some(v=>v)?'gjord':'ej gjord'),S.swingOn?'warn':C.dev.some(v=>v)?'ok':'');
 // 2 logg
 $('lgF').textContent=f(C.stwFactor,3);st('cs2',C.stwFactor!==1?'gjord':'ej gjord',C.stwFactor!==1?'ok':'');
 // 3 krängning
 drawHeel();st('cs3',S.heelOn?'aktiv':'mäter',S.heelOn?'ok':'');
 // 4 AWA
 st('cs4',C.awaOffset?'gjord':'ej gjord',C.awaOffset?'ok':'');
 // Vindstyrka (avancerat läge): steg 5 och 6 visar vald vindstyrka
 if(S.bands&&S.bands.length===3){
  $('bandCard').style.display='';if(BSEL<0)BSEL=L.band!==undefined?L.band:1;
  $('bandSel').innerHTML=S.bands.map((x,i)=>`<button class="${i===BSEL?'sel':''}" onclick="BSEL=${i};drawCal()">${BN[i]} ${f(x.tws,0)} kn</button>`).join('');
  $('bandNow').textContent=L.band!==undefined?'nu: '+BN[L.band].toLowerCase():'–';
 }else{$('bandCard').style.display='none';BSEL=-1}
 const W=S.bands&&S.bands[BSEL]?S.bands[BSEL]:S;
 // 5 TWA
 const t=W.twa||{};$('twP').textContent=t.dP!==undefined?deg(t.dP):'–';$('twS').textContent=t.dS!==undefined?deg(t.dS):'–';
 $('twPl').textContent='TWD babords bog · '+Math.round((t.nP||0)/60)+' min';$('twSl').textContent='TWD styrbords bog · '+Math.round((t.nS||0)/60)+' min';
 $('twJ').textContent=t.jump!==undefined?sgn(t.jump)+'°':'–';
 $('twL').textContent=t.leeK!==undefined?'K '+f(t.leeK,1):t.leeOn?'K '+f(t.leeCur,1):'–';
 $('twLl').textContent=t.leeK!==undefined?'förslag avdrift, '+f(Math.abs(t.leeDeg),1)+'° på kryss':t.leeOn?'avdrift på':'förslag avdrift';$('twLo').style.display=t.leeOn?'':'none';$('twLb').disabled=t.leeK===undefined;$('twG').textContent=t.sug!==undefined?(t.sug>0?'+':'')+f(t.sug,1)+'°':'–';
 st('cs5',t.jump===undefined?'samlar data':Math.abs(t.jump)<2?'bra':'kan förbättras',t.jump===undefined?'':Math.abs(t.jump)<2?'ok':'warn');
 // 5b Masttvist: grader vid 20 kn skenbar vind
 const m=S.twist;$('mtCard').style.display=m?'':'none';
 if(m){
  const s1=v=>v===undefined?'–':(v>0?'+':'')+f(v,1)+'°',mi=n=>Math.round((n||0)/60)+' min',has=m.sP!==undefined;
  $('mtR').textContent=m.left!==undefined?m.left+' s kvar':m.ref!==undefined?deg(m.ref):'–';
  $('mtRl').textContent=m.left!==undefined?'håll rakt mot vinden':'vindriktning för motor'+(m.ref!==undefined?' · '+m.refAge+' min sedan':'');
  $('mtP').textContent=s1(has?m.sP:m.kP);$('mtS').textContent=s1(has?m.sS:m.kS);
  $('mtPl').textContent='vind från babord · '+(has?'förslag, nu '+s1(m.kP):'nu')+' · '+mi(m.nP);$('mtSl').textContent='vind från styrbord · '+(has?'förslag, nu '+s1(m.kS):'nu')+' · '+mi(m.nS);
  const big=has&&Math.max(Math.abs(m.sP),Math.abs(m.sS))>4;
  $('mtT').textContent='Graderna gäller vid 20 kn skenbar vind. '+(!has?'Segla kryss minst en minut på varje bog. De första 30 sekunderna efter varje slag räknas inte.':
   m.use===0?'Ingen giltig mätning för motor, så bogarna rättas lika.':
   m.use===3?'Skillnaden mellan bogarna är inte säkert större än vindens pendling'+(m.osc?' (±'+f(m.osc,1)+'°)':'')+', så de rättas lika. Fler slag i jämn vind ger säkrare svar.':
   m.use===2?'Räknat mot två mätningar för motor. Vinden vred '+s1(m.drift)+' emellan och det är borträknat.':
   'Räknat mot en mätning för motor. Ett vindskift efter den ser ut som olika tvist, så mät gärna en gång till.')+(big?' Ovanligt stort värde: kontrollera kompassen och AWA-nollan innan du använder det.':'');
  $('mtC').textContent={0:'Hoppet växer med lasten i riggen. Det tyder på masttvist.',1:'Hoppet följer krängning och fart. Det tyder på avdrift – prova Rätta med avdrift i steg 5 i stället.',2:'Hoppet är ungefär lika i all vind. Det tyder på AWA-felet i steg 5, inte tvist.','-1':'Det går inte att skilja tvist från avdrift eller AWA-fel i de här mätningarna.','-2':'För att se om det är tvist eller avdrift behövs kryss i både lätt och hård vind.','-3':'Inget tydligt hopp vid slag.'}[m.cause]||'';
  $('mtB').textContent=m.left!==undefined?'Stoppa':'Mät för motor';$('mtU').disabled=!has;
  const on=m.kP||m.kS;st('csMt',m.left!==undefined?'mäter':has?'förslag klart':on?'aktiv':'samlar data',m.left!==undefined?'warn':has||on?'ok':'');
 }
 // 6 TWS
 const b=W.bins||[];$('binT').innerHTML=['Kryss','Slör','Läns'].map((n,i)=>`<tr><td>${n}</td><td>${f(b[i]&&b[i].r,1)}</td><td>${f(b[i]&&b[i].c,1)}</td><td>${b[i]?(b[i].n/60).toFixed(1):'–'}</td></tr>`).join('');
 const u=b[0],d=b[2];if(u&&d&&u.n>=60&&d.n>=60){const pc=(u.c/d.c-1)*100;$('bD').textContent=(pc>0?'+':'')+pc.toFixed(1)+' %';$('bD').style.color=Math.abs(pc)<3?css('--ok'):css('--warn');st('cs6',Math.abs(pc)<3?'bra':'kan förbättras',Math.abs(pc)<3?'ok':'warn')}else{$('bD').textContent='–';st('cs6','samlar data')}
 $('bS').textContent=W.awsSug?f(W.awsSug,3):'–';$('bSl').textContent='förslag AWS-faktor kryss'+(W.awsAt?' (vid '+W.awsAt+'°)':'');
 // 7 djup
 const dR=g(L,'dep','r'),dC=g(L,'dep','c');$('dpR').textContent=dR!==undefined?f(dR,2)+' m':'–';$('dpC').textContent=dC!==undefined?f(dC,2)+' m':'–';
 $('dpO').textContent=C.depthSetOffset?(C.depthOffset>0?'+':'')+f(C.depthOffset,2)+' m':'givarens egen';
 if(!$('dpOff').dataset.ed&&document.activeElement!==$('dpOff'))$('dpOff').value=C.depthSetOffset?C.depthOffset:'';
 st('cs7',C.depthSetOffset?'gjord':'givarens offset',C.depthSetOffset?'ok':'');
 // 8 vattentemperatur
 const tR=g(L,'tmp','r'),tC=g(L,'tmp','c'),tO=C.tempOffset||0;$('tpR').textContent=tR!==undefined?f(tR,1)+' °C':'–';$('tpC').textContent=tC!==undefined?f(tC,1)+' °C':'–';
 $('tpO').textContent=(tO>0?'+':'')+f(tO,1)+' °C';
 if(!$('tpOff').dataset.ed&&document.activeElement!==$('tpOff'))$('tpOff').value=tO;
 st('cs8',tR===undefined?'ingen givare':tO?'gjord':'ej gjord',tO&&tR!==undefined?'ok':'');
}
function dpFromKnown(){const k=parseFloat($('dpKnown').value),r=g(L,'dep','r');if(!isNaN(k)&&r!==undefined){$('dpOff').value=(k-r).toFixed(2);$('dpOff').dataset.ed=1}}
function tpFromKnown(){const k=parseFloat($('tpKnown').value),r=g(L,'tmp','r');if(!isNaN(k)&&r!==undefined){$('tpOff').value=(k-r).toFixed(1);$('tpOff').dataset.ed=1}}
async function cfgSave(p,ok){const r=await saveCfg(p);await getCfg();toast(r?ok:'Kunde inte spara');['dpOff','tpOff'].forEach(i=>delete $(i).dataset.ed);['dpKnown','tpKnown'].forEach(i=>$(i).value='');pollStats()}
function depthUse(){const v=parseFloat($('dpOff').value);if(isNaN(v)||Math.abs(v)>10){toast('Skriv en offset mellan −10 och 10 m');return}cfgSave({enDepth:true,depthSetOffset:true,depthOffset:v},'Djupoffset sparad')}
function depthOwn(){cfgSave({depthSetOffset:false},'Givarens egen offset används')}
function tempUse(){const v=parseFloat($('tpOff').value);if(isNaN(v)||Math.abs(v)>10){toast('Skriv en offset mellan −10 och 10 °C');return}cfgSave({enTemp:true,tempOffset:v},'Temperaturoffset sparad')}
function tempReset(){cfgSave({tempOffset:0},'Temperaturoffset nollställd')}
function drawHeel(){
 const hb=S.heel||[],s=$('heelSvg'),W=1000,H0=220,mut=css('--mut'),col=css('--cal'),line=css('--line'),fg=css('--fg');
 const y=v=>110-(v-1)/0.15*90,bw=W/hb.length;
 let h=`<line x1="0" y1="${y(1)}" x2="${W}" y2="${y(1)}" stroke="${mut}" stroke-dasharray="4 4"/><text x="4" y="${y(1)-4}" fill="${mut}" font-size="11">1,00</text><text x="4" y="${y(1.15)+12}" fill="${mut}" font-size="11">1,15</text><text x="4" y="${y(0.85)-2}" fill="${mut}" font-size="11">0,85</text>`;
 hb.forEach((b,i)=>{const x=i*bw+bw*0.2,w=bw*0.6;
  if(b.q!==undefined&&b.n>=10){const v=Math.max(0.85,Math.min(1.15,b.q/(hb[6].q||1)));h+=`<rect x="${x}" y="${Math.min(y(v),y(1))}" width="${w}" height="${Math.abs(y(v)-y(1))+1}" fill="${col}" opacity="${b.n>=30?1:.4}"/>`}
  if(S.heelOn)h+=`<line x1="${x-2}" x2="${x+w+2}" y1="${y(b.cur)}" y2="${y(b.cur)}" stroke="${fg}" stroke-width="2"/>`;
  h+=`<text x="${x+w/2}" y="212" fill="${mut}" font-size="11" text-anchor="middle">${b.h===0?'0':Math.abs(b.h)+(b.h<0?'B':'S')}</text>`;
  if(b.n)h+=`<text x="${x+w/2}" y="196" fill="${mut}" font-size="10" text-anchor="middle">${Math.round(b.n/60)}m</text>`});
 h+=`<text x="${W-4}" y="14" fill="${mut}" font-size="11" text-anchor="end">stapel = uppmätt mot GPS · linje = aktiv tabell</text>`;
 s.innerHTML=h;
}
async function swing(){await act(S.swingOn?'swingStop':'swingStart',S.swingOn?'Varv stoppat':'Kör ett lugnt varv nu')}
const lg=[null,null];
function logMeas(k){
 const b=$(k?'lgBb':'lgBa');let n=0,s=0,w=0,t=30;b.disabled=true;
 const iv=setInterval(()=>{if(fresh(L.sog)&&fresh(L.stw)&&L.stw.r>0.5){s+=L.sog.c;w+=L.stw.r;n++}b.textContent='Mäter… '+(--t)+' s';
  if(t<=0){clearInterval(iv);b.disabled=false;b.textContent='Mät riktning '+(k+1);if(n<10){toast('För lite data – behöver fart och GPS');return}
   lg[k]=s/w;$(k?'lgB':'lgA').textContent=f(lg[k],3);const v=lg.filter(x=>x);$('lgS').textContent=f(v.reduce((a,b)=>a+b)/v.length,3)}},1000);
}
async function logApply(){const v=lg.filter(x=>x);if(!v.length){toast('Mät först');return}const fct=v.reduce((a,b)=>a+b)/v.length;
 if(!confirm('Sätt loggfaktor '+fct.toFixed(3)+'?'))return;await saveCfg({stwFactor:fct});toast('Loggfaktor sparad');getCfg().then(drawCal)}
async function zeroAwa(){const a=g(L,'awa','r');if(a===undefined){toast('Ingen vinddata');return}if(!confirm('Sätt AWA-offset till '+(-a).toFixed(1)+'°?'))return;await saveCfg({awaOffset:-a});toast('AWA nollad');getCfg()}

// ---- Tema, ljud, flikar ----
const THEMES=['','day','red'];let th=+(localStorage.getItem('th')||0);
function theme(t){th=t===undefined?(th+1)%3:t;document.body.className=THEMES[th];try{localStorage.setItem('th',th)}catch(e){};drawTiles()}
function sound(){sndOn=!sndOn;if($('snd'))$('snd').textContent=sndOn?'Ljud på':'Ljud av';if(sndOn){actx=actx||new(window.AudioContext||window.webkitAudioContext)();beep(true)}}
function beep(force){if(!sndOn||!actx)return;const now=Date.now();if(!force&&now-(beep.t||0)<1500)return;beep.t=now;const o=actx.createOscillator(),gn=actx.createGain();o.frequency.value=880;gn.gain.value=.25;o.connect(gn);gn.connect(actx.destination);o.start();o.stop(actx.currentTime+.25)}
document.querySelectorAll('nav button[data-t]').forEach(b=>b.onclick=()=>{if(b.dataset.t==='kolv')kolvLoad();tab=b.dataset.t;document.querySelectorAll('nav button[data-t]').forEach(x=>x.classList.toggle('on',x===b));
 document.querySelectorAll('.tab').forEach(x=>x.classList.toggle('on',x.id==='t-'+tab));document.querySelector('main').scrollTop=0;pollStats();pollPolar();if(tab==='cal')getCfg().then(drawCal);if(tab==='map'){drawMap();fcPoint();fcGrid();aisPoll()}});
window.addEventListener('resize',()=>{if(tab==='map')drawMap();if(tab==='sail')drawTws();if(tab==='wind')drawTwd()});
// ---- I Android-appen: internetanrop via appens mobildata ----
const NN=window.NativeNet?{p:{},n:0}:null;
window.__nn=(id,j)=>{if(!NN||!NN.p[id])return;const r=JSON.parse(j);NN.p[id](r);delete NN.p[id]};
async function netFetch(url,opt){opt=opt||{};if(!NN)return fetch(url,opt);const id='r'+(++NN.n);
 const r=await new Promise(res=>{NN.p[id]=res;NativeNet.request(id,opt.method||'GET',url,JSON.stringify(opt.headers||{}),opt.body||'')});
 if(r.status<0)throw new Error(r.body);return{ok:r.status>=200&&r.status<300,status:r.status,json:async()=>JSON.parse(r.body)}}


// ---- Karta med vind och ström ----
const MAP={z:14,c:null,follow:true,track:[],img:{},lastPt:0};
var VT={ok:false,meta:null,force:false,raw:{},img:{},maxz:14,minz:6};   // offline-kartan (se längre ner)
try{MAP.track=JSON.parse(localStorage.getItem('trk')||'[]')}catch(e){}
function mapSave(){try{localStorage.setItem('trk',JSON.stringify(MAP.track))}catch(e){}}
const D2R=Math.PI/180;
function ll2px(la,lo,z){const n=256*2**z,s=Math.sin(la*D2R);return[(lo+180)/360*n,(0.5-Math.log((1+s)/(1-s))/(4*Math.PI))*n]}
function px2ll(x,y,z){const n=256*2**z;return[Math.atan(Math.sinh(Math.PI*(1-2*y/n)))/D2R,x/n*360-180]}
let CUR=null;
function curCalc(){const s=L.stw,h=L.hdg,sg=L.sog,cg=L.cog;if(!(fresh(s)&&fresh(h)&&fresh(sg)&&fresh(cg))){CUR=null;return}
 const ht=(h.c+(L.var||0))*D2R,cr=cg.c*D2R,e=sg.c*Math.sin(cr)-s.c*Math.sin(ht),n=sg.c*Math.cos(cr)-s.c*Math.cos(ht);
 if(!CUR)CUR={e,n};else{CUR.e+=(e-CUR.e)*0.04;CUR.n+=(n-CUR.n)*0.04}
 CUR.d=Math.hypot(CUR.e,CUR.n);CUR.set=((Math.atan2(CUR.e,CUR.n)/D2R)+360)%360}
function mapTick(){curCalc();const p=L.pos;if(!p||(typeof ET!=='undefined'&&ET.ok))return;const now=Date.now();if(now-MAP.lastPt<5000)return;MAP.lastPt=now;
 const tw=L.tw;MAP.track.push([+p[0].toFixed(6),+p[1].toFixed(6),tw&&tw.dS!==undefined?tw.dS:null,tw?tw.sS:null,CUR?Math.round(CUR.set):null,CUR?Math.round(CUR.d*100)/100:null,now]);
 if(MAP.track.length>4320)MAP.track.shift();if(MAP.track.length%12===0)mapSave()}
function mapZoom(d){MAP.z=Math.max(3,Math.min(18,MAP.z+d));drawMap();fcGridSoon()}
function tileImg(u){let i=MAP.img[u];if(!i){i=new Image();i.onload=()=>{if(tab==='map')drawMap()};i.onerror=()=>{i.bad=1};i.src=u;MAP.img[u]=i;const k=Object.keys(MAP.img);if(k.length>400)delete MAP.img[k[0]]}return i}
function twsCol(v){return v==null?'#888':v<8?'#3a86ff':v<14?'#2bb673':v<20?'#f4a100':'#e63946'}
function arrow(x,c,y,dir,len,col,w){const a=dir*D2R,ex=y[0]+Math.sin(a)*len,ey=y[1]-Math.cos(a)*len;c.strokeStyle=col;c.fillStyle=col;c.lineWidth=w;c.beginPath();c.moveTo(y[0],y[1]);c.lineTo(ex,ey);c.stroke();
 const hs=Math.max(5,w*3);c.beginPath();c.moveTo(ex,ey);c.lineTo(ex-Math.sin(a-0.45)*hs,ey+Math.cos(a-0.45)*hs);c.lineTo(ex-Math.sin(a+0.45)*hs,ey+Math.cos(a+0.45)*hs);c.closePath();c.fill()}
function drawMap(){const cv=$('cvMap'),box=$('mapBox'),W=box.clientWidth,H2=box.clientHeight,dpr=devicePixelRatio||1;
 if(!W)return;if(cv.width!==W*dpr||cv.height!==H2*dpr){cv.width=W*dpr;cv.height=H2*dpr}const c=cv.getContext('2d');c.setTransform(dpr,0,0,dpr,0,0);c.clearRect(0,0,W,H2);
 const p=L.pos,last=MAP.track[MAP.track.length-1];
 if(MAP.follow&&p)MAP.c=[p[0],p[1]];if(!MAP.c&&last)MAP.c=[last[0],last[1]];
 $('mFol').style.outline=MAP.follow?'2px solid var(--cal)':'none';
 $('mTw').textContent=L.tw&&L.tw.dS!==undefined?deg(L.tw.dS)+' / '+f(L.tw.sS,1):'–';
 $('mCur').textContent=CUR?deg(CUR.set)+' / '+f(CUR.d,1)+' kn':'–';
 $('mPos').textContent=p?Math.abs(p[0]).toFixed(4)+(p[0]>=0?'N ':'S ')+Math.abs(p[1]).toFixed(4)+(p[1]>=0?'E':'W'):'ingen GPS';
 $('mTrk').textContent=MAP.track.length?Math.round(MAP.track.length*5/60)+' min':'–';
 if(!MAP.c){c.fillStyle='#888';c.font='16px system-ui';c.fillText('Väntar på position från GPS (PGN 129025)…',16,30);return}
 const z=MAP.z,[cx,cy]=ll2px(MAP.c[0],MAP.c[1],z),ox=cx-W/2,oy=cy-H2/2,P=(la,lo)=>{const q=ll2px(la,lo,z);return[q[0]-ox,q[1]-oy]};
 const n=2**z,tx0=Math.floor(ox/256),ty0=Math.floor(oy/256),tx1=Math.floor((ox+W)/256),ty1=Math.floor((oy+H2)/256);
 c.strokeStyle='rgba(128,128,128,.25)';c.lineWidth=1;
 for(let ty=ty0;ty<=ty1;ty++)for(let tx=tx0;tx<=tx1;tx++){if(ty<0||ty>=n)continue;const x=((tx%n)+n)%n,dx=tx*256-ox,dy=ty*256-oy;c.strokeRect(dx,dy,256,256);
  const osm=VT.force?null:tileImg('https://tile.openstreetmap.org/'+z+'/'+x+'/'+ty+'.png'),osmOk=osm&&osm.complete&&!osm.bad&&osm.naturalWidth;
  if(!osmOk&&VT.ok){const t=vtTile(z,x,ty);if(t)c.drawImage(t,dx,dy,256,256)}   // offline-kartan från kalibratorns SD-kort
  if(osmOk)c.drawImage(osm,dx,dy,256,256);
  if(!VT.force){const i=tileImg('https://tiles.openseamap.org/seamark/'+z+'/'+x+'/'+ty+'.png');if(osmOk&&i.complete&&!i.bad&&i.naturalWidth)c.drawImage(i,dx,dy,256,256)}}
 fcDraw(c,P);fcNowText();
 // spår
 const T=MAP.track;if(T.length>1){c.lineWidth=3;c.strokeStyle='rgba(20,20,20,.75)';c.beginPath();T.forEach((t,i)=>{const q=P(t[0],t[1]);i?c.lineTo(q[0],q[1]):c.moveTo(q[0],q[1])});c.stroke()}
 // pilar längs spåret, minst 55 px isär
 let lp=null;for(let i=T.length-1;i>=0;i--){const t=T[i],q=P(t[0],t[1]);if(q[0]<-40||q[1]<-40||q[0]>W+40||q[1]>H2+40)continue;if(lp&&Math.hypot(q[0]-lp[0],q[1]-lp[1])<55)continue;lp=q;
  if(t[2]!=null)arrow(0,c,q,(t[2]+180)%360,14+Math.min(t[3]||0,30)*1.2,twsCol(t[3]),2.5);
  if(t[4]!=null&&t[5]>0.1)arrow(0,c,q,t[4],8+Math.min(t[5],4)*14,'#c05cff',2)}
 rtDraw(c,P);crsDraw(c,P);aisDraw(c,P);
 // båten
 if(p){const q=P(p[0],p[1]);
  if(L.tw&&L.tw.dS!==undefined){const a=L.tw.dS*D2R,len=40+Math.min(L.tw.sS||0,30)*2,st=[q[0]+Math.sin(a)*len,q[1]-Math.cos(a)*len];arrow(0,c,st,(L.tw.dS+180)%360,len-10,twsCol(L.tw.sS),5);
   c.font='bold 14px system-ui';c.fillStyle=twsCol(L.tw.sS);c.fillText(f(L.tw.sS,1)+' kn',st[0]+6,st[1]-6)}
  if(CUR&&CUR.d>0.1){arrow(0,c,q,CUR.set,20+Math.min(CUR.d,4)*25,'#c05cff',4);const a=CUR.set*D2R,e=[q[0]+Math.sin(a)*(30+Math.min(CUR.d,4)*25),q[1]-Math.cos(a)*(30+Math.min(CUR.d,4)*25)];c.font='bold 13px system-ui';c.fillStyle='#c05cff';c.fillText(f(CUR.d,1)+' kn',e[0]+4,e[1])}
  const hd=fresh(L.hdg)?(L.hdg.c+(L.var||0)):fresh(L.cog)?L.cog.c:0;c.save();c.translate(q[0],q[1]);c.rotate(hd*D2R);c.fillStyle='#ffd60a';c.strokeStyle='#000';c.lineWidth=1.5;
  c.beginPath();c.moveTo(0,-14);c.lineTo(7,9);c.lineTo(0,5);c.lineTo(-7,9);c.closePath();c.fill();c.stroke();c.restore()}}
(function(){const b=$('mapBox');let d=null,moved=0;b.addEventListener('pointerdown',e=>{if(e.target.tagName==='BUTTON')return;d={x:e.clientX,y:e.clientY};moved=0;b.setPointerCapture(e.pointerId)});
 b.addEventListener('pointermove',e=>{if(!d||!MAP.c)return;const dx=e.clientX-d.x,dy=e.clientY-d.y;moved+=Math.abs(dx)+Math.abs(dy);if(moved<6)return;const z=MAP.z,q=ll2px(MAP.c[0],MAP.c[1],z);MAP.c=px2ll(q[0]-dx,q[1]-dy,z);d={x:e.clientX,y:e.clientY};MAP.follow=false;drawMap()});
 b.addEventListener('pointerup',e=>{if(d&&moved<6){const r=b.getBoundingClientRect();if(RT.pick)rtSetDest(e.clientX-r.left,e.clientY-r.top);else if(CRS.pick!==null)crsAddAt(e.clientX-r.left,e.clientY-r.top);else aisPick(e.clientX-r.left,e.clientY-r.top)}else fcGridSoon();d=null});b.addEventListener('wheel',e=>{e.preventDefault();mapZoom(e.deltaY<0?1:-1)},{passive:false})})();

// ---- AIS ----
const AIS={list:[],sel:null,t:0};
// Simulerat AIS-mål: bara i den här kartan, skickas aldrig ut på N2K. Gult och märkt TESTMÅL. Av/på med knappen AIS-test.
const SIM={on:true,la:null,lo:null,c:0,s:8,t:0};
try{SIM.on=localStorage.getItem('aisSim')!=='0'}catch(e){}
function simAisBtn(){const b=$('mSim');if(b){b.style.outline=SIM.on?'2px solid #ffd166':'';b.style.opacity=SIM.on?1:.6}}
function simAisToggle(){SIM.on=!SIM.on;SIM.la=null;try{localStorage.setItem('aisSim',SIM.on?'1':'0')}catch(e){}simAisBtn();if(!SIM.on&&AIS.sel==='TEST')AIS.sel=null;aisPoll()}
function simAisStep(){
 const p=L.pos||MAP.c;if(!SIM.on||!p)return null;const now=Date.now();
 const us=fresh(L.cog)?L.cog.c:0;
 if(SIM.la===null||nmBetween(p,[SIM.la,SIM.lo])>4){   // lägg målet 1,5 nm snett framför, på väg in mot kursen
  const b=(us+50)%360;SIM.la=p[0]+1.5/60*Math.cos(b*D2R);SIM.lo=p[1]+1.5/60*Math.sin(b*D2R)/Math.cos(p[0]*D2R);
  SIM.c=(b+180-35+360)%360;SIM.s=8;SIM.t=now}
 const dt=(now-SIM.t)/3600000;SIM.t=now;
 SIM.la+=SIM.s*dt/60*Math.cos(SIM.c*D2R);SIM.lo+=SIM.s*dt/60*Math.sin(SIM.c*D2R)/Math.cos(SIM.la*D2R);
 return{m:'TEST',n:'TESTMÅL (simulerat)',la:SIM.la,lo:SIM.lo,c:SIM.c,s:SIM.s,h:SIM.c,a:0,cl:1,sim:true}}
async function aisPoll(){if(tab!=='map'&&!Object.keys(RIVS).length&&Date.now()-(AIS.t||0)<9000)return;/* var 9:e s ändå, för AIS-polaren */let list=[];try{list=await getJ('/api/ais')}catch(e){list=AIS.list.filter(t=>!t.sim)}
 const st=simAisStep();if(st)list=list.concat(st);AIS.list=list;AIS.t=Date.now();rivTick();if(tab==='map'){aisCardDraw();drawMap()}}
simAisBtn();
setInterval(aisPoll,3000);
function nmBetween(a,b){const R=3440.065,la1=a[0]*D2R,la2=b[0]*D2R,dla=la2-la1,dlo=(b[1]-a[1])*D2R,h=Math.sin(dla/2)**2+Math.cos(la1)*Math.cos(la2)*Math.sin(dlo/2)**2;return 2*R*Math.asin(Math.sqrt(h))}
function brg(a,b){const la1=a[0]*D2R,la2=b[0]*D2R,dlo=(b[1]-a[1])*D2R,y=Math.sin(dlo)*Math.cos(la2),x=Math.cos(la1)*Math.sin(la2)-Math.sin(la1)*Math.cos(la2)*Math.cos(dlo);return((Math.atan2(y,x)/D2R)+360)%360}
function cpa(t){const p=L.pos;if(!p||!fresh(L.sog)||!fresh(L.cog)||t.s==null||t.c==null)return null;
 const k=Math.cos(p[0]*D2R),dx=(t.lo-p[1])*60*k,dy=(t.la-p[0])*60,
  vx=t.s*Math.sin(t.c*D2R)-L.sog.c*Math.sin(L.cog.c*D2R),vy=t.s*Math.cos(t.c*D2R)-L.sog.c*Math.cos(L.cog.c*D2R),v2=vx*vx+vy*vy;
 const tc=v2<1e-6?0:Math.max(0,-(dx*vx+dy*vy)/v2);return{d:Math.hypot(dx+vx*tc,dy+vy*tc),t:tc*60}}
function aisDraw(c,P){const now=Date.now();
 for(const t of AIS.list){const q=P(t.la,t.lo),sel=AIS.sel===t.m,dir=(t.h!=null&&t.h<360?t.h:(t.c??0));
  if(typeof RIVS!=='undefined'&&RIVS[t.m]){c.strokeStyle='#5ad1ff';c.lineWidth=3;c.beginPath();c.arc(q[0],q[1],16,0,7);c.stroke()}
  if(t.s>0.3&&t.c!=null){const nm=t.s*0.1,e=P(t.la+nm/60*Math.cos(t.c*D2R),t.lo+nm/60*Math.sin(t.c*D2R)/Math.cos(t.la*D2R));
   c.strokeStyle=t.sim?'#ffd166':'#ff6b9a';c.lineWidth=2;c.setLineDash([5,4]);c.beginPath();c.moveTo(q[0],q[1]);c.lineTo(e[0],e[1]);c.stroke();c.setLineDash([])}
  c.save();if(t.g)c.globalAlpha=0.7;c.translate(q[0],q[1]);c.rotate(dir*D2R);c.fillStyle=t.g?'#e8f0ff':t.sim?'#ffd166':t.cl===1?'#ff6b9a':'#ffb3c9';c.strokeStyle=sel?'#fff':t.sim?'#6b4e00':'#5a1030';c.lineWidth=sel?3:1.5;
  c.beginPath();c.moveTo(0,-11);c.lineTo(6,8);c.lineTo(-6,8);c.closePath();c.fill();c.stroke();c.restore();
  if(MAP.z>=13||sel||t.sim){c.font=(sel?'bold ':'')+'12px system-ui';c.fillStyle='#fff';c.fillText(t.n||t.m,q[0]+10,q[1]-7);c.fillStyle='#3a0a1c';c.fillText(t.n||t.m,q[0]+9,q[1]-8)}}}
function aisCardDraw(){const t=AIS.list.find(x=>x.m===AIS.sel);if(!t){$('aisCard').style.display='none';return}
 $('aisCard').style.display='';$('aisT').textContent=t.g?'SPÖKBÅT – finns bara på vår buss':t.sim?'TESTMÅL – simulerat, finns inte på riktigt':(t.n||'Okänt namn')+' · MMSI '+t.m+(t.cl===1?' · klass A':' · klass B');
 const p=L.pos,us={s:fresh(L.sog)?L.sog.c:null,c:fresh(L.cog)?L.cog.c:null};const rows=[];
 rows.push(['Fart över grund',t.s!=null?f(t.s,1)+' kn':'–',us.s!=null&&t.s!=null?'vi '+f(us.s,1)+' · '+(t.s-us.s>=0?'+':'')+f(t.s-us.s,1):'']);
 rows.push(['Kurs över grund',t.c!=null?deg(t.c):'–',us.c!=null&&t.c!=null?'vi '+deg(us.c)+' · '+(()=>{const d=((t.c-us.c+540)%360)-180;return(d>=0?'+':'')+Math.round(d)+'°'})():'']);
 if(p){const d=nmBetween(p,[t.la,t.lo]),b=brg(p,[t.la,t.lo]);rows.push(['Avstånd',f(d,2)+' nm','bäring '+deg(b)]);
  const k=cpa(t);if(k)rows.push(['Närmast (CPA)',f(k.d,2)+' nm',k.t>0.5?'om '+Math.round(k.t)+' min':'nu'])}
 if(t.h!=null&&t.h<360)rows.push(['Stäv',deg(t.h),'']);
 $('aisKv').innerHTML=rows.map(r=>`<div><b>${r[1]}</b><span>${r[0]}${r[2]?' – '+r[2]:''}</span></div>`).join('');
 $('aisRiv').textContent=RIVS[t.m]?'Avmarkera':'Markera för jämförelse';$('aisFol').textContent=FOL&&FOL.m===t.m?'Sluta följa':'Följ';
 $('aisH').textContent=t.sim?'Simulerat mål för att prova kartan och CPA. Det skickas inte till plottern. Stäng av med knappen AIS-test på kartan.':'Senast hörd för '+t.a+' s sedan. Fartjämförelsen är fart över grund för båda båtarna.'}
function aisPick(x,y){if(!MAP.c||!AIS.list.length)return false;const z=MAP.z,box=$('mapBox'),[cx,cy]=ll2px(MAP.c[0],MAP.c[1],z),ox=cx-box.clientWidth/2,oy=cy-box.clientHeight/2;
 let best=null,bd=28;for(const t of AIS.list){const q=ll2px(t.la,t.lo,z),d=Math.hypot(q[0]-ox-x,q[1]-oy-y);if(d<bd){bd=d;best=t}}
 AIS.sel=best?best.m:null;aisCardDraw();drawMap();return!!best}

// ---- Prognos: modellval efter verkligheten ----
const FC_MODELS=[['metno_nordic','MET Nordic','1 km'],['dmi_harmonie_arome_europe','DMI Harmonie','2 km'],['icon_d2','ICON D2','2 km'],['knmi_harmonie_arome_europe','KNMI Harmonie','5,5 km'],
 ['icon_eu','ICON EU','7 km'],['ecmwf_ifs','ECMWF IFS HRES','9 km'],['ukmo_global_deterministic_10km','UK Met Office','10 km'],['meteofrance_arpege_europe','ARPEGE Europa','11 km'],
 ['gfs_seamless','NOAA GFS','13 km'],['ecmwf_aifs025_single','ECMWF AIFS (AI)','25 km'],['gem_global','GEM Kanada','15 km']];
const FC={sel:'auto',on:FC_MODELS.map(m=>m[0]),long:{},cover:{},pt:{},ptT:0,ptPos:null,grid:null,gridKey:'',gridT:0,h:0,rank:[],best:null};
try{FC.sel=localStorage.getItem('fcSel')||'auto';const o=JSON.parse(localStorage.getItem('fcOn')||'null'),kn=JSON.parse(localStorage.getItem('fcKnown')||'null');if(o)FC.on=o.concat(kn?FC_MODELS.map(m=>m[0]).filter(id=>!kn.includes(id)&&!o.includes(id)):FC_MODELS.slice(4).map(m=>m[0]).filter(id=>!o.includes(id)));localStorage.setItem('fcKnown',JSON.stringify(FC_MODELS.map(m=>m[0])));FC.long=JSON.parse(localStorage.getItem('fcLong')||'{}')}catch(e){}
function fcSelFill(){$('fcSel').innerHTML='<option value="auto">Auto – bäst betyg just nu</option>'+FC_MODELS.filter(m=>FC.on.includes(m[0])).map(m=>`<option value="${m[0]}">${m[1]} ${m[2]}</option>`).join('');if(FC.sel!=='auto'&&!FC.on.includes(FC.sel))FC.sel='auto';$('fcSel').value=FC.sel}
function fcOnDraw(){$('fcOn').innerHTML=FC_MODELS.map(m=>`<button data-m="${m[0]}" style="${FC.on.includes(m[0])?'outline:2px solid var(--cal)':'opacity:.5'}">${m[1]} ${m[2]}${FC.cover[m[0]]===false?' · täcker ej här':''}</button>`).join('');
 $('fcOn').querySelectorAll('button').forEach(b=>b.onclick=()=>{const id=b.dataset.m;FC.on=FC.on.includes(id)?FC.on.filter(x=>x!==id):FC.on.concat(id);if(!FC.on.length)FC.on=[id];try{localStorage.setItem('fcOn',JSON.stringify(FC.on))}catch(e){}fcSelFill();fcOnDraw();fcScore();FC.gridKey='';fcGrid()})}
fcSelFill();fcOnDraw();
function fcSetSel(v){FC.sel=v;try{localStorage.setItem('fcSel',v)}catch(e){}FC.gridKey='';fcGrid();drawMap()}
function fcModel(){return FC.sel==='auto'?(FC.best||'metno_nordic'):FC.sel}
function fcName(id){const m=FC_MODELS.find(x=>x[0]===id);return m?m[1]+' '+m[2]:id}
function fcGrade(rel){return rel==null?'–':rel<0.15?'A':rel<0.25?'B':rel<0.35?'C':rel<0.5?'D':'E'}
function uv(d,s){return[-s*Math.sin(d*D2R),-s*Math.cos(d*D2R)]}
async function fcFetch(id,la,lo,past){const u='https://api.open-meteo.com/v1/forecast?latitude='+la+'&longitude='+lo+'&hourly=wind_speed_10m,wind_direction_10m&wind_speed_unit=kn&timeformat=unixtime&past_days='+past+'&forecast_days=2&models='+id;
 const r=await fetch(u);if(!r.ok)throw new Error(r.status);const j=await r.json();return(Array.isArray(j)?j:[j]).map(x=>x.hourly)}
function fcAt(h,t){if(!h||!h.time)return null;const T=h.time;if(t<T[0]||t>T[T.length-1])return null;const i=Math.min(T.length-2,Math.max(0,Math.floor((t-T[0])/3600))),w=(t-T[i])/(T[i+1]-T[i]);
 const s0=h.wind_speed_10m[i],s1=h.wind_speed_10m[i+1],d0=h.wind_direction_10m[i],d1=h.wind_direction_10m[i+1];if(s0==null||s1==null||d0==null||d1==null)return null;
 const a=uv(d0,s0),b=uv(d1,s1),u=a[0]+(b[0]-a[0])*w,v=a[1]+(b[1]-a[1])*w;return{s:Math.hypot(u,v),d:((Math.atan2(-u,-v)/D2R)+360)%360,u,v}}
async function fcPoint(){const p=L.pos;if(!p)return;const now=Date.now(),moved=FC.ptPos?Math.hypot(p[0]-FC.ptPos[0],(p[1]-FC.ptPos[1])*0.55):1;
 if(now-FC.ptT<15*60000&&moved<0.05)return;FC.ptT=now;FC.ptPos=[p[0],p[1]];const la=p[0].toFixed(3),lo=p[1].toFixed(3);
 await Promise.all(FC_MODELS.map(async m=>{try{const h=(await fcFetch(m[0],la,lo,1))[0];const ok=h&&h.wind_speed_10m&&h.wind_speed_10m.some(v=>v!=null);FC.cover[m[0]]=!!ok;if(ok)FC.pt[m[0]]=h;else delete FC.pt[m[0]]}catch(e){FC.cover[m[0]]=false;delete FC.pt[m[0]]}}));fcOnDraw();
 $('fcInfo').textContent=Object.keys(FC.pt).length?'uppdaterad '+new Date().toLocaleTimeString('sv-SE',{hour:'2-digit',minute:'2-digit'}):'ingen kontakt med prognostjänsten';fcScore()}
function fcScore(){const now=Date.now(),bins={};
 for(const t of MAP.track){if(t[2]==null||t[3]==null||!t[6]||now-t[6]>3*3600000)continue;const k=Math.floor(t[6]/600000),w=uv(t[2],t[3]/1.05);(bins[k]=bins[k]||[0,0,0]);bins[k][0]+=w[0];bins[k][1]+=w[1];bins[k][2]++}
 const B=Object.entries(bins).filter(b=>b[1][2]>=20).map(([k,b])=>({k:+k,t:(+k+0.5)*600,u:b[0]/b[2],v:b[1]/b[2]}));
 const curK=Math.floor(now/600000);FC.rank=[];let dirty=false;
 for(const m of FC_MODELS){const id=m[0],h=FC.pt[id];if(!h)continue;let se=0,ss=0,ds=0,dd=0,n=0;const L2=FC.long[id]=FC.long[id]||{};
  for(const b of B){const f=fcAt(h,b.t);if(!f)continue;const e2=(f.u-b.u)**2+(f.v-b.v)**2,ms=Math.hypot(b.u,b.v),md=((Math.atan2(-b.u,-b.v)/D2R)+360)%360,de=((md-f.d+540)%360)-180;
   se+=e2;ss+=ms;ds+=ms-f.s;dd+=de;n++;
   if(b.k<curK&&!L2[b.k]){L2[b.k]=[Math.round(Math.sqrt(e2)*10)/10,Math.round(ms*10)/10];dirty=true}}
  const ks=Object.keys(L2);if(ks.length>3000)ks.sort().slice(0,ks.length-3000).forEach(k=>delete L2[k]);
  let le=0,lm=0,ln=0;for(const k in L2){le+=L2[k][0]**2;lm+=L2[k][1];ln++}
  const r={id,n,ln,on:FC.on.includes(id)};
  if(n>=3){r.err=Math.sqrt(se/n);r.rel=r.err/Math.max(ss/n,3);r.ds=ds/n;r.dd=dd/n}
  if(ln>=3){r.lrel=Math.sqrt(le/ln)/Math.max(lm/ln,3);r.lh=Math.round(ln/6)}
  if(r.err!==undefined||r.lrel!==undefined)FC.rank.push(r)}
 if(dirty){try{localStorage.setItem('fcLong',JSON.stringify(FC.long))}catch(e){}if(typeof shFcSoon==='function')shFcSoon()}
 FC.rank.sort((a,b)=>(a.rel??a.lrel??9)-(b.rel??b.lrel??9));
 const best=FC.rank.find(r=>r.on&&r.rel!==undefined)||FC.rank.find(r=>r.on&&r.lrel!==undefined);const nb=best?best.id:null;
 if(nb!==FC.best){FC.best=nb;if(FC.sel==='auto'){FC.gridKey='';fcGrid()}}fcRankDraw()}
function fcRankDraw(){if(!FC.rank.length)return;const sel=fcModel();
 $('fcRank').innerHTML=FC.rank.map(r=>`<tr style="${r.id===sel?'color:var(--cal);font-weight:600':''}${r.on?'':';opacity:.45'}"><td>${r.id===FC.best?'★ ':''}${fcName(r.id)}</td><td><b style="font-size:20px">${fcGrade(r.rel)}</b> ${r.rel!==undefined?Math.round(r.rel*100)+' %':''}</td><td><b style="font-size:20px">${fcGrade(r.lrel)}</b> ${r.lh!==undefined?r.lh+' h':''}</td><td>${r.dd!==undefined?(r.dd>0?'+':'')+r.dd.toFixed(0)+'°':'–'}</td><td>${r.ds!==undefined?(r.ds>0?'+':'')+r.ds.toFixed(1)+' kn':'–'}</td></tr>`).join('')}
let fcGridTimer=null;function fcGridSoon(){clearTimeout(fcGridTimer);fcGridTimer=setTimeout(fcGrid,900)}
async function fcGrid(){if(tab!=='map'||!MAP.c)return;const box=$('mapBox'),W=box.clientWidth,H2=box.clientHeight,z=MAP.z,[cx,cy]=ll2px(MAP.c[0],MAP.c[1],z);
 const a=px2ll(cx-W/2,cy-H2/2,z),b=px2ll(cx+W/2,cy+H2/2,z),id=fcModel(),key=id+[a[0],a[1],b[0],b[1]].map(v=>v.toFixed(2)).join(',');
 if(key===FC.gridKey&&Date.now()-FC.gridT<30*60000)return;FC.gridKey=key;FC.gridT=Date.now();
 const nx=6,ny=Math.max(3,Math.round(6*H2/W)),la=[],lo=[];for(let j=0;j<ny;j++)for(let i=0;i<nx;i++){const q=px2ll(cx-W/2+(i+0.5)*W/nx,cy-H2/2+(j+0.5)*H2/ny,z);la.push(q[0].toFixed(3));lo.push(q[1].toFixed(3))}
 try{const hs=await fcFetch(id,la.join(','),lo.join(','),0);FC.grid={id,pts:hs.map((h,i)=>({la:+la[i],lo:+lo[i],h}))};drawMap()}catch(e){FC.grid=null}}
function fcDraw(c,P){if(!FC.grid)return;const t=Date.now()/1000+FC.h*3600;c.font='11px system-ui';
 for(const g of FC.grid.pts){const f=fcAt(g.h,t);if(!f)continue;const q=P(g.la,g.lo),len=12+Math.min(f.s,30)*1.6;
  arrow(0,c,q,(f.d+180)%360,len,'#fff',5);arrow(0,c,q,(f.d+180)%360,len,twsCol(f.s),2);c.fillStyle='#fff';c.fillText(f.s.toFixed(0),q[0]-14,q[1]+14);c.fillStyle='#222';c.fillText(f.s.toFixed(0),q[0]-15,q[1]+13)}}
function fcNowText(){const id=fcModel(),h=FC.pt[id],f=h&&fcAt(h,Date.now()/1000+FC.h*3600);const tw=L.tw;
 $('fcNow').textContent=f?fcName(id)+': '+deg(f.d)+' '+f.s.toFixed(1)+' kn'+(tw&&tw.dS!==undefined&&!FC.h?' · uppmätt '+deg(tw.dS)+' '+(tw.sS/1.05).toFixed(1)+' kn':''):''}
setInterval(()=>{fcPoint();fcScore();if(tab==='map')fcGrid()},60000);

// ---- Fråga AI ----
const AI_SYS=`Du är seglingsanalytiker i en NMEA 2000-kalibrator ombord på en segelbåt. Användaren läser på en surfplatta i sittbrunnen, ofta under segling.
Svara på svenska, kort och konkret: först svaret i en eller två meningar, sedan högst några punkter. Ingen markdown-rubrik, inga tabeller.
Bygg svaren på datan i <data>. Hitta inte på värden. Saknas data eller är den för tunn (få minuter, få slag, gammal data), säg det och säg vad som behöver seglas eller mätas.
Ordlista: tmp = vattentemperatur °C. c = kalibrerat värde, r = rått värde från givaren, a = ålder i ms (över 3000 = inaktuellt), suffix S = utjämnat. tw = sann vind (s/sr = TWS kal/rå, a/ar = TWA kal/rå, dS = TWD, vmgS = VMG, upA/upS och dnA/dnS = mål-TWA/fart kryss och läns från polaren, perf = % av polaren, shift = vindskift mot 15-minutersmedel, lift = lyft/ras på bogen). aws/awa = skenbar vind, stw = fart genom vattnet, hdg = kurs, dep = djup, heel = krängning, sog/cog = GPS. stats innehåller kalibreringsförslag (sug), statistik per kurs (bins), TWD per bog (dP/dS, jump), RSW-jämförelse (rsw: tdPct = TWS-skillnad kryss mot läns), bands = samma statistik och förslag per vindstyrka (lätt/medel/hård) när det avancerade läget med vindtabeller per vindstyrka är på, slag/gippar (man), passet (sess). cfg = sparade kalibreringar (awaOffset, awaCorr, aws-faktorer per vinkel, stwFactor, heel-tabell, hdgOffset, dev per 45°). prognos = högupplösta kustmodeller med betyg A–E (relativt vektorfel) för senaste 3 h och för alla sparade pass; riktnings- och styrkefel = uppmätt minus prognos. Vid kustsegling: tänk på sjöbris, landeffekter och att en modell kan vara bra i en vindriktning och sämre i en annan. current = beräknad ström (GPS minus fart genom vattnet, inkluderar avdrift). hist = senaste 10 min var 5:e sekund [TWS rå, TWS kal, |TWA|].
Kalibreringsmetod: sann vind ska inte ändras med kursen. Ordning: kompass, logg, krängning, AWA-nolla, TWA (TWD-hopp vid slag), TWS (kryss mot läns). Rekommendera nästa steg när det passar. Ge aldrig råd som äventyrar säkerheten.`;
let aiMsgs=[];
const AI_CHIPS=['Hur bra är kalibreringen nu?','Vad ska jag kalibrera härnäst?','Varför skiljer TWS mellan kryss och läns?','Litar jag på RSW:n?','Sammanfatta passet','Seglar jag på polaren?'];
$('aiChips').innerHTML=AI_CHIPS.map(c=>`<button>${c}</button>`).join('');
$('aiChips').querySelectorAll('button').forEach(b=>b.onclick=()=>{$('aiQ').value=b.textContent;aiAsk()});
try{$('aiKey').value=localStorage.getItem('aiKey')||'';const m=localStorage.getItem('aiModel');if(m)$('aiModel').value=m}catch(e){}
function aiSaveKey(){try{localStorage.setItem('aiKey',$('aiKey').value.trim());toast('Nyckel sparad i surfplattan')}catch(e){toast('Kunde inte spara')}}
function aiAdd(cls,txt){const d=document.createElement('div');d.className='msg '+cls;d.textContent=txt;$('aiLog').appendChild(d);$('aiLog').scrollTop=1e9;return d}
function aiClear(){aiMsgs=[];$('aiLog').innerHTML='';aiAdd('a','Ny konversation. Vad vill du veta?')}
function aiData(){const hist=H.filter((_,i)=>i%10===0).map(r=>r.map(v=>v===undefined?null:Math.round(v*10)/10));
 let d=JSON.stringify({tid:new Date().toLocaleString('sv-SE'),live:L,current:CUR?{satterMot:Math.round(CUR.set),kn:Math.round(CUR.d*100)/100}:null,ais:AIS.list.filter(t=>!t.sim).slice(0,30).map(t=>({namn:t.n,mmsi:t.m,lat:t.la,lon:t.lo,sog:t.s,cog:t.c,alderS:t.a})),prognos:{vald:fcName(fcModel()),betyg:FC.rank.map(r=>({modell:fcName(r.id),paslagen:r.on,betyg3h:fcGrade(r.rel),relFel3h:r.rel!==undefined?Math.round(r.rel*100):null,betygAllaPass:fcGrade(r.lrel),timmarAllaPass:r.lh??0,riktningsfel:r.dd!==undefined?Math.round(r.dd):null,styrkefel:r.ds!==undefined?Math.round(r.ds*10)/10:null}))},stats:S,polar:P,cfg:C,hist});
 if(d.length>60000)d=JSON.stringify({tid:new Date().toLocaleString('sv-SE'),live:L,stats:S,cfg:C,hist,polar:'utelämnad (för stor)'});return d}
async function aiAsk(){const q=$('aiQ').value.trim();if(!q)return;
 let key='';try{key=localStorage.getItem('aiKey')||''}catch(e){}
 if(!key){aiAdd('e','Lägg in en API-nyckel under AI-inställningar först.');$('aiCfg').style.display='block';return}
 if(!P){try{P=await getJ('/api/polar')}catch(e){}}
 aiAdd('u',q);$('aiQ').value='';const w=aiAdd('a','Tänker…');$('aiSend').disabled=true;
 const msgs=aiMsgs.concat([{role:'user',content:'<data>'+aiData()+'</data>\n\n'+q}]);
 try{const r=await netFetch('https://api.anthropic.com/v1/messages',{method:'POST',headers:{'content-type':'application/json','x-api-key':key,'anthropic-version':'2023-06-01','anthropic-dangerous-direct-browser-access':'true'},
   body:JSON.stringify({model:$('aiModel').value,max_tokens:900,system:AI_SYS,messages:msgs})});
  const j=await r.json().catch(()=>({}));
  if(!r.ok){w.className='msg e';w.textContent=r.status===401?'Fel API-nyckel.':r.status===429?'För många frågor, vänta en stund.':'Fel '+r.status+': '+(j.error&&j.error.message||'okänt');return}
  const txt=(j.content||[]).filter(b=>b.type==='text').map(b=>b.text).join('\n').trim()||'(tomt svar)';
  w.textContent=txt;
  aiMsgs.push({role:'user',content:q},{role:'assistant',content:txt});if(aiMsgs.length>12)aiMsgs=aiMsgs.slice(-12);
 }catch(e){w.className='msg e';w.textContent='Ingen kontakt med AI-tjänsten. Surfplattan behöver internet – anslut kalibratorn till båtens WiFi eller använd mobildata.'}
 finally{$('aiSend').disabled=false}}
$('aiQ').addEventListener('keydown',e=>{if(e.key==='Enter'&&!e.shiftKey){e.preventDefault();aiAsk()}});

// ---------------- Loggning (bara i Android-appen) ----------------
const REC=window.NativeNet&&NativeNet.recState?{s:{}}:null;
const hm=m=>String(Math.floor(m/60)).padStart(2,'0')+':'+String(m%60).padStart(2,'0');
const toMin=v=>{const[a,b]=(v||'0:0').split(':').map(Number);return a*60+b};
function recGet(){try{REC.s=JSON.parse(NativeNet.recState())}catch(e){}return REC.s}
function recSet(o){try{REC.s=JSON.parse(NativeNet.recSet(JSON.stringify(o)))}catch(e){}recShow()}
function recShow(){if(!REC)return;const s=REC.s,b=$('recBtn');const on=s.on||s.active;b.classList.toggle('on',!!s.active);
 $('recTxt').textContent=s.active?'Loggar '+(s.bytes>1048576?(s.bytes/1048576).toFixed(1)+' MB':Math.round(s.bytes/1024)+' kB'):s.on?'Väntar…':s.sched?'Schema '+hm(s.from)+'–'+hm(s.to):'Logga';
 if($('recSheet').style.display==='flex'){
  $('recInfo').innerHTML=(s.active?'<b>Loggar nu</b> till '+s.file+(s.until?' · slutar '+new Date(s.until).toLocaleTimeString('sv-SE',{hour:'2-digit',minute:'2-digit'}):''):s.on?'<b>Startad</b> – väntar på data från kalibratorn':'Loggning är avstängd')+' · '+s.files+' loggar, '+(s.total/1048576).toFixed(1)+' MB totalt';
  $('recNow').innerHTML=s.on?'<button class="pri" onclick="recSet({on:false,until:0})">Stoppa loggning</button>':'<button class="pri" onclick="recSet({on:true,until:0})">Starta loggning nu</button>';
  $('recSched').checked=!!s.sched;$('recFrom').value=hm(s.from);$('recTo').value=hm(s.to);}}
function recOpen(){recGet();$('recSheet').style.display='flex';recShow()}
function recClose(){$('recSheet').style.display='none'}
function recFor(h){recSet({on:true,until:Date.now()+h*3600000});toast('Loggar i '+h+' h')}
function recSchedSave(){recSet({sched:$('recSched').checked,from:toMin($('recFrom').value),to:toMin($('recTo').value)})}
if(REC&&!DEMO){$('recBtn').style.display='flex';recGet();recShow();setInterval(()=>{recGet();recShow()},3000)}
function kolvLoad(){sdList();const nat=!!(window.NativeNet&&NativeNet.kolv);$('kolvNat').style.display=nat?'':'none';$('kolvFr').style.display=nat?'none':'';if(nat)return;const fr=$('kolvFr'),u='https://affe304.github.io/kolvatten/'+(DEMO?'?demo=1':'');if(!fr.src)fr.src=u;$('kolvExt').href=u;
 if(DEMO)$('kolvHint').textContent='Demotur från kalibratorn med råa och kalibrerade värden. Växla Kalibrerad / Rå högst upp i Kölvatten.'}
function kolvOpen(){if(window.NativeNet&&NativeNet.kolv)NativeNet.kolv();else document.querySelector('nav button[data-t="kolv"]').click()}

// ================= Vinner eller tappar =================
// Avstånd längs en axel: mot vinden på kryss, med vinden på läns, eller mot ruttens mål.
var RIVS={};   // mmsi -> {name,h:[{t,v,b}]}
try{for(const o of JSON.parse(localStorage.getItem('rivs')||'[]'))RIVS[o.m]={name:o.name,h:[]}}catch(e){}
const RIV={get m(){return Object.keys(RIVS).length?1:null}};
function rivSave(){const l=Object.entries(RIVS).map(([m,o])=>({m:isNaN(+m)?m:+m,name:o.name}));try{localStorage.setItem('rivs',JSON.stringify(l))}catch(e){}if(typeof shPut==='function')shPut('rivs',l)}
function winAxis(){if(RT.dest&&L.pos)return{b:brg(L.pos,RT.dest),why:'mot ruttens mål',up:null};
 const tw=L.tw;if(!tw||tw.dS===undefined)return null;const up=Math.abs(tw.aS!==undefined?tw.aS:tw.a)<90;return{b:up?tw.dS:(tw.dS+180)%360,why:up?'mot vinden (kryss)':'med vinden (läns)',up}}
function projM(p,o,b){const dy=(p[0]-o[0])*1852*60,dx=(p[1]-o[1])*1852*60*Math.cos(o[0]*D2R);return dx*Math.sin(b*D2R)+dy*Math.cos(b*D2R)}
function slope(h,sec){const t0=Date.now()-sec*1000,a=h.filter(x=>x.t>=t0);if(a.length<3||a[a.length-1].t-a[0].t<sec*400)return null;
 let n=a.length,st=0,sv=0,stt=0,stv=0;for(const x of a){const t=(x.t-a[0].t)/60000;st+=t;sv+=x.v;stt+=t*t;stv+=t*x.v}const d=n*stt-st*st;return d?(n*stv-st*sv)/d:null}
function rivToggle(m){if(m==null)return;if(RIVS[m]){delete RIVS[m];toast('Avmarkerad')}else{const t=AIS.list.find(x=>x.m===m);if(!t)return;RIVS[m]={name:t.n||('MMSI '+m),h:[]};toast('Markerad – jämförs i Segling och under kartan')}
 rivSave();aisCardDraw();winDraw();drawMap()}
function rivStop(m){delete RIVS[m];rivSave();winDraw();drawMap()}
function tpos(t){const age=Math.max(0,t.a||0),d=(t.s||0)*age/3600,cr=(t.c||0)*D2R;return[t.la+d*Math.cos(cr)/60,t.lo+d*Math.sin(cr)/60/Math.cos(t.la*D2R)]}
function rivTick(){const ax=winAxis();if(!L.pos||!ax)return;
 for(const m in RIVS){const t=AIS.list.find(x=>String(x.m)===m);if(!t)continue;const R=RIVS[m],v=projM(L.pos,tpos(t),ax.b);
  if(R.h.length&&Math.abs(((R.h[R.h.length-1].b-ax.b+540)%360)-180)>60)R.h=[];R.h.push({t:Date.now(),v,b:ax.b});if(R.h.length>400)R.h.shift()}winDraw()}
const fm=v=>v==null?'–':(v>0?'+':'')+Math.round(v);
const col=v=>v==null?'':v>=0?'color:var(--ok)':'color:var(--bad)';
function angW(c,twd){return Math.abs(((c-twd+540)%360)-180)}
function winDraw(){const ax=winAxis();$('winSub').textContent=ax?ax.why:'väntar på sann vind';
 const tw=L.tw;let pv=null;if(tw&&tw.vmgS!==undefined){const up=Math.abs(tw.aS??tw.a)<90,tg=up?tw.upS*Math.cos((tw.upA||42)*D2R):-tw.dnS*Math.cos((tw.dnA||150)*D2R);if(tg>0)pv=(Math.abs(tw.vmgS)-tg)*1852/60}
 $('winPol').textContent=fm(pv);$('winPol').style.color=pv==null?'':pv>=0?'var(--ok)':'var(--bad)';
 const ms=Object.keys(RIVS);$('rivMapCard').style.display=ms.length?'':'none';
 const twd=tw&&tw.dS!==undefined?tw.dS:null,us={s:fresh(L.sog)?L.sog.c:null,c:fresh(L.cog)?L.cog.c:null};
 const ua=us.c!=null&&twd!=null?angW(us.c,twd):null,up=ua!=null?ua<90:true,uv=ua!=null&&us.s!=null?us.s*Math.abs(Math.cos(ua*D2R)):null;
 let h='';
 if(!ms.length)h='<p class="hint">Inga markerade båtar än.</p>';
 else{h='<div class="scroll"><table><thead><tr><th>Båt</th><th>Fart (SOG)</th><th>Kurs (COG)</th><th>Höjd mot vinden</th><th>VMG</th><th>m/min 3 min</th><th>10 min</th><th>Ledning</th><th></th></tr></thead><tbody>';
  if(uv!=null)h+=`<tr style="color:var(--cal)"><td>Vi</td><td>${f(us.s,1)} kn</td><td>${deg(us.c)}</td><td>${Math.round(ua)}°</td><td>${f(uv,2)} kn</td><td></td><td></td><td></td><td></td></tr>`;
  for(const m of ms){const R=RIVS[m],t=AIS.list.find(x=>String(x.m)===m),nm=esc(R.name);
   if(!t){h+=`<tr><td>${nm}</td><td colspan="7" class="hint">syns inte på AIS just nu</td><td><button onclick="rivStop('${m}')">✕</button></td></tr>`;continue}
   const ta=t.c!=null&&twd!=null?angW(t.c,twd):null,tv=ta!=null&&t.s!=null?t.s*Math.abs(Math.cos(ta*D2R)):null;
   const dh=ua!=null&&ta!=null?ta-ua:null,ds=us.s!=null&&t.s!=null?us.s-t.s:null,dv=uv!=null&&tv!=null?uv-tv:null;
   const hTxt=ta==null?'–':Math.round(ta)+'° '+(dh==null?'':`<span style="${col(up?dh:-dh)}">(${up?(dh>=0?'vi '+Math.round(dh)+'° högre':'de '+Math.round(-dh)+'° högre'):(dh<=0?'vi '+Math.round(-dh)+'° djupare':'de '+Math.round(dh)+'° djupare')})</span>`);
   const a3=slope(R.h,180),a10=slope(R.h,600),last=R.h[R.h.length-1];
   h+=`<tr><td>${nm}</td><td>${f(t.s,1)} kn <span style="${col(ds)}">${ds==null?'':'('+(ds>=0?'+':'')+f(ds,1)+')'}</span></td><td>${t.c!=null?deg(t.c):'–'}</td><td>${hTxt}</td>`+
    `<td>${tv!=null?f(tv,2):'–'} <span style="${col(dv)}">${dv==null?'':'('+(dv>=0?'+':'')+f(dv,2)+')'}</span></td><td style="${col(a3)}">${fm(a3)}</td><td style="${col(a10)}">${fm(a10)}</td>`+
    `<td style="${col(last&&last.v)}">${last?(last.v>=0?'+':'')+(Math.abs(last.v)>=1852?(last.v/1852).toFixed(2)+' nm':Math.round(last.v)+' m'):'–'}</td><td><button onclick="rivStop('${m}')">✕</button></td></tr>`}
  h+='</tbody></table></div><p class="hint">Grönt = vi vinner. Plus i fart och VMG = vi är snabbare. m/min och ledning räknas '+(ax?ax.why:'längs vinden')+'. Kurs och höjd är över grund för båda båtarna, så strömmen påverkar alla lika.</p>'}
 document.querySelectorAll('.rivbox').forEach(e=>e.innerHTML=h)}
function esc(x){return String(x).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]))}
setInterval(winDraw,2000);

// ================= Rutt med isokroner =================
const RT={dest:null,pick:false,route:null,busy:false,land:{},wind:null,msg:''};
try{RT.dest=JSON.parse(localStorage.getItem('rtDest')||'null')}catch(e){}
function rtPick(){if(tab!=='map'){document.querySelector('nav button[data-t="map"]').click()}RT.pick=true;$('rtInfo').textContent='tryck i kartan där du vill segla';$('mRt').style.outline='2px solid var(--cal)';toast('Tryck på målet i kartan')}
function rtSetDest(x,y){const z=MAP.z,box=$('mapBox'),[cx,cy]=ll2px(MAP.c[0],MAP.c[1],z);RT.dest=px2ll(cx-box.clientWidth/2+x,cy-box.clientHeight/2+y,z);RT.pick=false;$('mRt').style.outline='';
 try{localStorage.setItem('rtDest',JSON.stringify(RT.dest))}catch(e){}shPut('route',{dest:RT.dest});rtRun()}
function rtClear(){RT.dest=null;RT.route=null;RT.pick=false;shPut('route',{dest:null});$('mRt').style.outline='';try{localStorage.removeItem('rtDest')}catch(e){}$('rtKv').style.display='none';$('rtInfo').textContent='välj ett mål i kartan';drawMap()}
// standardpolar för en ~40 fots cruiser-racer när den lärda saknar värde
function polDef(tws,twa){const a=Math.abs(twa);if(a<34||tws<1)return 0;const k=Math.min(1,Math.sqrt(tws/12))*(tws<5?tws/5:1);
 const b=a<45?4.6+(a-34)*.14:a<100?6.1+(a-45)*.017:a<140?7.0:7.0-(a-140)*.025;return b*k*1.0}
function polV(tws,twa){const a=Math.abs(twa);let v=0;
 if(P&&P.v&&P.tws&&P.twa){const ix=x=>{const T=P.tws;if(x<=T[0])return[0,0,0];for(let i=0;i<T.length-1;i++)if(x<=T[i+1])return[i,i+1,(x-T[i])/(T[i+1]-T[i])];return[T.length-1,T.length-1,0]};
  const ja=x=>{const A=P.twa;if(x<=A[0])return[0,0,0];for(let j=0;j<A.length-1;j++)if(x<=A[j+1])return[j,j+1,(x-A[j])/(A[j+1]-A[j])];return[A.length-1,A.length-1,0]};
  const[i0,i1,wi]=ix(tws),[j0,j1,wj]=ja(a),q=(i,j)=>P.v[i]&&P.v[i][j]>0?P.v[i][j]:null,c=[q(i0,j0),q(i0,j1),q(i1,j0),q(i1,j1)];
  if(c.every(x=>x!=null))v=(c[0]*(1-wj)+c[1]*wj)*(1-wi)+(c[2]*(1-wj)+c[3]*wj)*wi}
 return v>0?v:(typeof TP!=='undefined'&&TP?tpV(tws,a):polDef(tws,a))}
// land ur OSM-rutor: vatten är #aad3df
function landTile(z,x,y){const k=z+'/'+x+'/'+y;let o=RT.land[k];if(o)return o;o=RT.land[k]={ok:false,bad:false,d:null};
 const i=new Image();i.crossOrigin='anonymous';i.onload=()=>{try{const c=document.createElement('canvas');c.width=c.height=256;const x2=c.getContext('2d',{willReadFrequently:true});x2.drawImage(i,0,0);o.d=x2.getImageData(0,0,256,256).data;o.ok=true}catch(e){o.bad=true}};
 i.onerror=()=>{o.bad=true};i.src='https://tile.openstreetmap.org/'+k+'.png';return o}
function isLand(la,lo,z){const[px,py]=ll2px(la,lo,z),tx=Math.floor(px/256),ty=Math.floor(py/256),o=RT.land[z+'/'+tx+'/'+ty];if(!o||!o.ok)return false;
 const i=((Math.floor(py)-ty*256)*256+(Math.floor(px)-tx*256))*4,r=o.d[i],g2=o.d[i+1],b=o.d[i+2];
 return Math.abs(r-170)+Math.abs(g2-211)+Math.abs(b-223)>40}
function segLand(a,b,z,stepM){const d=nmBetween(a,b)*1852,n=Math.max(1,Math.ceil(d/stepM));for(let k=1;k<=n;k++){const t=k/n;if(isLand(a[0]+(b[0]-a[0])*t,a[1]+(b[1]-a[1])*t,z))return true}return false}
async function landLoad(bb,z){const[x0,y0]=ll2px(bb[2],bb[1],z),[x1,y1]=ll2px(bb[0],bb[3],z),tx0=Math.floor(x0/256),tx1=Math.floor(x1/256),ty0=Math.floor(y0/256),ty1=Math.floor(y1/256);
 const all=[];for(let y=ty0;y<=ty1;y++)for(let x=tx0;x<=tx1;x++)all.push(landTile(z,x,y));
 for(let w=0;w<60&&all.some(o=>!o.ok&&!o.bad);w++){RT.msg='hämtar sjökort '+all.filter(o=>o.ok).length+'/'+all.length;$('rtInfo').textContent=RT.msg;await new Promise(r=>setTimeout(r,250))}
 return all.filter(o=>o.bad||!o.ok).length}
async function windLoad(bb,id){const nx=5,ny=5,la=[],lo=[];for(let j=0;j<ny;j++)for(let i=0;i<nx;i++){la.push((bb[0]+(bb[2]-bb[0])*j/(ny-1)).toFixed(3));lo.push((bb[1]+(bb[3]-bb[1])*i/(nx-1)).toFixed(3))}
 const hs=await fcFetch(id,la.join(','),lo.join(','),0);return hs.map((h,i)=>({la:+la[i],lo:+lo[i],h}))}
function windAt(W,la,lo,t){let su=0,sv=0,sw=0;for(const g2 of W){const f=fcAt(g2.h,t);if(!f)continue;const d=(g2.la-la)**2+((g2.lo-lo)*0.55)**2+1e-6,w=1/d;su+=f.u*w;sv+=f.v*w;sw+=w}
 if(!sw)return null;const u=su/sw,v=sv/sw;return{s:Math.hypot(u,v),d:((Math.atan2(-u,-v)/D2R)+360)%360}}
async function rtRun(){if(!RT.dest)return rtPick();if(RT.busy)return;const p=L.pos;if(!p){$('rtInfo').textContent='väntar på position från GPS';return}
 RT.busy=true;$('rtInfo').textContent='räknar…';
 try{const a=[p[0],p[1]],b=RT.dest,dnm=nmBetween(a,b);if(dnm<0.05){$('rtInfo').textContent='du är redan framme';return}
  const pad=Math.max(0.02,dnm/60*0.35),bb=[Math.min(a[0],b[0])-pad,Math.min(a[1],b[1])-pad/0.55,Math.max(a[0],b[0])+pad,Math.max(a[1],b[1])+pad/0.55];
  const id=fcModel();let W;try{W=await windLoad(bb,id)}catch(e){$('rtInfo').textContent='kunde inte hämta prognos – kräver internet';return}
  const z=dnm<6?14:dnm<15?13:12,miss=await landLoad(bb,z),stepM=z>=14?15:z===13?25:45;
  const t0=Date.now()/1000,dt=dnm<3?120:dnm<10?300:dnm<30?600:900,maxSteps=Math.min(400,Math.floor(46*3600/dt));
  let front=[{p:a,t:t0,par:null,h:null,tw:null,sp:0,man:0}],best=null,bestD=1e9;const bins=Math.round(Math.min(180,40+dnm*6));
  for(let st=0;st<maxSteps&&front.length;st++){const nxt=new Array(bins).fill(null),T=t0+st*dt;
   for(const n of front){const w=windAt(W,n.p[0],n.p[1],T);if(!w)continue;const toD=brg(n.p,b);
    for(let hd=0;hd<360;hd+=5){let twa=((hd-w.d+540)%360)-180;const v=polV(w.s,twa)*0.92;if(v<0.3)continue;
     let tl=dt;if(n.h!=null){const pt=((n.h-w.d+540)%360)-180;if(Math.sign(pt)!==Math.sign(twa)&&pt!==0)tl-=Math.abs(twa)<90?45:30}
     const dist=v*tl/3600,q=[n.p[0]+dist*Math.cos(hd*D2R)/60,n.p[1]+dist*Math.sin(hd*D2R)/60/Math.cos(n.p[0]*D2R)];
     if(q[0]<bb[0]||q[0]>bb[2]||q[1]<bb[1]||q[1]>bb[3])continue;if(segLand(n.p,q,z,stepM))continue;
     const man=n.man+(n.h!=null&&Math.sign((((n.h-w.d+540)%360)-180))!==Math.sign(twa)?1:0);
     const node={p:q,t:T+dt,par:n,h:hd,tw:twa,sp:v,man,ws:w.s};
     const dd=nmBetween(q,b);if(dd<v*dt/3600*0.6||dd<0.03){const tt=T+tl*Math.min(1,(nmBetween(n.p,b)/Math.max(v*tl/3600,1e-6)));const fin={p:b,t:Math.max(T,tt),par:node.par,h:hd,tw:twa,sp:v,man,ws:w.s};if(!best||fin.t<best.t)best=fin;continue}
     const bi=Math.floor(((brg(a,q)+360)%360)/360*bins),k=nmBetween(a,q)-dd*0.15;
     if(!nxt[bi]||k>nxt[bi].k){node.k=k;nxt[bi]=node}}}
   if(best)break;front=nxt.filter(Boolean);
   for(const n of front){const d=nmBetween(n.p,b);if(d<bestD)bestD=d}
   if(st%8===0){$('rtInfo').textContent='räknar… '+Math.round((st*dt)/3600*10)/10+' h framåt';await new Promise(r=>setTimeout(r,0))}}
  if(!best){$('rtInfo').textContent='hittade ingen väg inom 46 h'+(miss?' (sjökort saknas för '+miss+' rutor)':'');RT.route=null;drawMap();return}
  const pts=[];for(let n=best;n;n=n.par)pts.unshift(n);
  let dist=0;for(let i=1;i<pts.length;i++)dist+=nmBetween(pts[i-1].p,pts[i].p);
  RT.route={pts,eta:best.t,dist,man:best.man,id,t0,miss};rtShow();drawMap()}
 finally{RT.busy=false}}
function rtShow(){const r=RT.route;if(!r)return;$('rtKv').style.display='';const tt=r.eta-r.t0;
 $('rtEta').textContent=new Date(r.eta*1000).toLocaleString('sv-SE',{weekday:'short',hour:'2-digit',minute:'2-digit'});
 $('rtTime').textContent=Math.floor(tt/3600)+' h '+String(Math.round(tt%3600/60)).padStart(2,'0');$('rtDist').textContent=r.dist.toFixed(1);$('rtMan').textContent=r.man;
 const f=r.pts[1];$('rtHdg').textContent=f&&f.h!=null?Math.round(f.h)+'°':'–';$('rtTwa').textContent=f&&f.tw!=null?Math.abs(Math.round(f.tw))+'° '+(f.tw<0?'B':'S')+' / '+f.sp.toFixed(1):'–';
 $('rtInfo').textContent=fcName(r.id)+(r.miss?' · sjökort saknas för '+r.miss+' rutor – kontrollera':'')}
function rtDraw(c,P){if(RT.dest){const q=P(RT.dest[0],RT.dest[1]);c.strokeStyle='#fff';c.fillStyle='#2bb673';c.lineWidth=2;c.beginPath();c.arc(q[0],q[1],8,0,7);c.fill();c.stroke();c.fillStyle='#fff';c.font='bold 12px system-ui';c.fillText('MÅL',q[0]+11,q[1]+4)}
 const r=RT.route;if(!r)return;c.save();c.lineWidth=4;c.strokeStyle='#2bb673';c.setLineDash([10,6]);c.beginPath();r.pts.forEach((n,i)=>{const q=P(n.p[0],n.p[1]);i?c.lineTo(q[0],q[1]):c.moveTo(q[0],q[1])});c.stroke();c.setLineDash([]);
 let lastH=null;c.font='bold 11px system-ui';for(const n of r.pts){const hh=Math.floor((n.t-r.t0)/3600);if(hh!==lastH&&hh>0){lastH=hh;const q=P(n.p[0],n.p[1]);c.fillStyle='#2bb673';c.beginPath();c.arc(q[0],q[1],4,0,7);c.fill();c.fillStyle='#fff';c.fillText('+'+hh+' h',q[0]+6,q[1]-6)}}
 c.restore()}
if(RT.dest)setTimeout(()=>{if(L.pos)rtRun()},8000);

// ================= SD-kortet i kalibratorn =================
const SDX={list:null};
const mb=b=>b>1048576?(b/1048576).toFixed(1)+' MB':Math.round(b/1024)+' kB';
async function sdList(){if(DEMO)return;let j;try{const r=await fetch('/api/sd');if(!r.ok)throw 0;j=await r.json()}catch(e){$('sdCard').style.display='none';return}
 SDX.list=j;$('sdCard').style.display='';
 if(!j.ok){$('sdSum').textContent='inget SD-kort';$('sdList').innerHTML='<p class="hint">Inget SD-kort i kalibratorn'+(j.why?' ('+esc(j.why)+')':'')+'. Sätt i ett microSD-kort (FAT32, 4–32 GB) så börjar den logga av sig själv. Kalibratorn letar efter kortet var 15:e sekund.</p>';return}
 $('sdSum').textContent=(j.on?'loggar':'loggning av')+' · '+mb(j.total-j.used)+' ledigt';
 const fs=(j.files||[]).sort((a,b)=>b.n<a.n?-1:1);
 $('sdList').innerHTML=fs.length?'<div class="scroll"><table><thead><tr><th>Logg</th><th>Storlek</th><th>Senast</th><th></th></tr></thead><tbody>'+fs.map(x=>`<tr><td>${esc(x.n)}${x.n===j.cur?' <span style="color:var(--acc)">● loggar nu</span>':''}</td><td>${mb(x.size)}</td><td>${x.t>1e9?new Date(x.t*1000).toLocaleString('sv-SE',{day:'numeric',month:'short',hour:'2-digit',minute:'2-digit'}):'–'}</td>`+
  `<td style="white-space:nowrap"><button class="pri" onclick="sdOpen('${esc(x.n)}')">Öppna</button>${x.n===j.cur?'':` <button onclick="rpStart('${esc(x.n)}')">Spela upp</button>`} <a href="/api/sdfile?n=${encodeURIComponent(x.n)}" download><button>Ladda ner</button></a>${x.n===j.cur?'':` <button onclick="sdDel('${esc(x.n)}')">Ta bort</button>`}</td></tr>`).join('')+'</tbody></table></div>':'<p class="hint">Inga loggar än.</p>'}
async function sdDel(n){if(!confirm('Ta bort '+n+' från SD-kortet?'))return;try{await fetch('/api/sddel?n='+encodeURIComponent(n),{method:'POST'})}catch(e){}sdList()}
async function sdSet(on){try{await fetch('/api/sd',{method:'POST',body:JSON.stringify({on})})}catch(e){}sdList();setTimeout(sdShow,500)}
async function sdOpen(n){
 if(window.NativeNet&&NativeNet.sdOpen){toast('Hämtar '+n+' …');NativeNet.sdOpen(n);return}
 toast('Hämtar '+n+' …');let buf;try{const r=await fetch('/api/sdfile?n='+encodeURIComponent(n));if(!r.ok)throw 0;buf=await r.arrayBuffer()}catch(e){toast('Kunde inte hämta loggen');return}
 const fr=$('kolvFr');kolvLoad();
 const send=()=>{try{fr.contentWindow.postMessage({type:'kolv-open',name:n,buf},'*',[buf])}catch(e){toast('Kölvatten kunde inte ta emot loggen')}};
 if(KV.ready)send();else KV.queue=send}
const KV={ready:false,queue:null};
addEventListener('message',e=>{if(e.data&&e.data.type==='kolv-ready'){KV.ready=true;if(KV.queue){const q=KV.queue;KV.queue=null;q()}}});
function sdShow(){const sd=L.sd;const has=!!(sd&&sd.ok);$('sdPart').style.display=has?'':'none';$('recNative').style.display=REC?'':'none';
 if(!REC){$('recBtn').style.display=has?'flex':'none';if(has){$('recBtn').classList.toggle('on',!!sd.on&&!!sd.cur);$('recTxt').textContent=sd.on?(sd.cur?'SD '+mb(sd.bytes):'SD väntar'):'SD av'}}
 if(has){$('sdInfo').innerHTML=sd.on?(sd.cur?'<b>Kalibratorn loggar till SD-kortet</b> – '+esc(sd.cur)+', '+mb(sd.bytes):'<b>SD-loggning på</b> – väntar på NMEA-trafik'):'SD-loggning är avstängd';
  $('sdBtns').innerHTML=(sd.on?'<button class="pri" onclick="sdSet(false)">Stäng av SD-loggning</button>':'<button class="pri" onclick="sdSet(true)">Slå på SD-loggning</button>')+'<button onclick="recClose();kolvOpen()">Visa loggarna</button>'}}
if(!DEMO)setInterval(sdShow,3000);
if(!REC)$('recBtn').onclick=()=>{$('recSheet').style.display='flex';sdShow()};

// ================= Delat läge i kalibratorn: rutt, markerade båtar, prognosbetyg =================
const SH={ver:{},fcT:null};
async function shGet(k){try{const r=await fetch('/api/state?k='+k);if(!r.ok)return undefined;return await r.json()}catch(e){return undefined}}
function shPut(k,v){if(DEMO)return;fetch('/api/state?k='+k,{method:'POST',body:JSON.stringify(v)}).then(r=>r.json()).then(j=>{if(j&&j.ver)SH.ver[k]=j.ver}).catch(()=>{})}
function shFcSoon(){clearTimeout(SH.fcT);SH.fcT=setTimeout(()=>shPut('fcLong',FC.long),60000)}
const SHX={};   // fler delade nycklar: SHX[k]={apply(d),push()}
function shApply(k,d){
 if(SHX[k]){SHX[k].apply(d);return}
 if(k==='route'){if(d==null)return;const nd=d.dest||null;if(JSON.stringify(nd)===JSON.stringify(RT.dest))return;
  RT.dest=nd;try{nd?localStorage.setItem('rtDest',JSON.stringify(nd)):localStorage.removeItem('rtDest')}catch(e){}if(nd){if(L.pos)rtRun()}else{RT.route=null;$('rtKv').style.display='none';$('rtInfo').textContent='välj ett mål i kartan'}if(tab==='map')drawMap()}
 if(k==='rivs'){if(!Array.isArray(d))return;const keep={};for(const o of d)keep[o.m]=RIVS[o.m]||{name:o.name,h:[]};for(const m in RIVS)delete RIVS[m];Object.assign(RIVS,keep);try{localStorage.setItem('rivs',JSON.stringify(d))}catch(e){}winDraw()}
 if(k==='fcLong'){if(!d||typeof d!=='object')return;for(const id in d){FC.long[id]=Object.assign({},d[id],FC.long[id]||{})}try{localStorage.setItem('fcLong',JSON.stringify(FC.long))}catch(e){}fcScore()}}
async function shPoll(){if(DEMO)return;let v;try{const r=await fetch('/api/state');if(!r.ok)return;v=await r.json()}catch(e){return}if(!v||typeof v!=='object'||Array.isArray(v))return;
 for(const k of ['route','rivs','fcLong',...Object.keys(SHX)]){if(v[k]===undefined||v[k]===SH.ver[k])continue;const first=SH.ver[k]===undefined;SH.ver[k]=v[k];const d=await shGet(k);
  if(d==null&&first){ // kalibratorn har inget än: lämna det den här skärmen har
   if(k==='route'&&RT.dest)shPut('route',{dest:RT.dest});if(k==='rivs'&&Object.keys(RIVS).length)rivSave();if(k==='fcLong'&&Object.keys(FC.long).length)shPut('fcLong',FC.long);if(SHX[k]&&SHX[k].push)SHX[k].push();continue}
  shApply(k,d)}}
if(!DEMO){setTimeout(shPoll,1500);setInterval(shPoll,10000)}

// ================= Spåret från kalibratorn (samma för alla skärmar) =================
const ET={ok:null,t:0};
async function trkPoll(){if(DEMO)return;const now=Date.now(),since=ET.t?now-ET.t+15000:0;let a;
 try{const r=await fetch('/api/track'+(since?'?since='+since:''));if(!r.ok)throw 0;a=await r.json()}catch(e){ET.ok=false;return}
 if(!Array.isArray(a))return;ET.ok=true;
 const pts=a.map(p=>[p[0],p[1],p[2],p[3],p[4],p[5],Math.round(now-p[6])]);
 if(!ET.t){if(pts.length)MAP.track=pts}else{const last=MAP.track.length?MAP.track[MAP.track.length-1][6]:0;for(const p of pts)if(p[6]>last+3000)MAP.track.push(p)}
 if(MAP.track.length>4320)MAP.track.splice(0,MAP.track.length-4320);ET.t=now;mapSave()}
if(!DEMO){setTimeout(trkPoll,2000);setInterval(trkPoll,10000)}
theme(th);getCfg();pollLive();pollStats();setInterval(pollLive,500);setInterval(pollStats,2000);setInterval(pollPolar,10000);

// ================= Följd båt (prestanda till plottern som luftfuktighet) =================
var FOL=null;try{FOL=JSON.parse(localStorage.getItem('follow')||'null')}catch(e){}
function folSave(){try{localStorage.setItem('follow',JSON.stringify(FOL))}catch(e){}shPut('follow',FOL)}
function folToggle(m){if(m==null)return;const t=AIS.list.find(x=>x.m===m);
 if(FOL&&FOL.m===m){FOL=null;toast('Följer ingen båt')}else{FOL={m,name:t&&t.n||('MMSI '+m)};if(!RIVS[m])rivToggle(m);toast('Följer '+FOL.name+' – vår VMG i % av dess visas här och kan skickas till plottern')}
 folSave();aisCardDraw();folDraw()}
SHX.follow={apply(d){FOL=d&&d.m?d:null;try{localStorage.setItem('follow',JSON.stringify(FOL))}catch(e){}folDraw()},push(){if(FOL)shPut('follow',FOL)}};
function folDraw(){const k=$('folKv');if(!FOL){k.style.display='none';return}k.style.display='';
 $('folName').textContent='% av '+FOL.name+'s VMG'+(L.follow&&L.follow.hum?' · skickas till plottern':'');
 $('folPct').textContent=L.follow&&L.follow.m===FOL.m&&L.follow.pct!=null?L.follow.pct+' %':(DEMO?'i kalibratorn':'–')}
setInterval(folDraw,2000);

// ================= Målpolar (båtmodell eller egen fil) =================
// Xp 38: ORC International 2023, FIN-11448 "Xpress". Kryssvinkel och VMG ger kryssfarten; 165° och 180° uppskattade.
const ORC_XP38={tws:[6,8,10,12,14,16,20],beatA:[43.0,41.4,40.8,40.5,40.2,40.2,41.4],beatVmg:[3.63,4.34,4.73,4.90,4.98,5.02,4.97],
 a:[52,60,75,90,110,120,135,150],v:[[5.53,6.50,6.99,7.19,7.29,7.35,7.36],[5.83,6.79,7.27,7.47,7.57,7.63,7.66],[6.15,7.01,7.49,7.76,7.90,8.00,8.09],[6.39,7.30,7.72,7.92,8.10,8.30,8.55],
 [6.22,7.26,7.80,8.18,8.52,8.81,9.22],[5.91,7.04,7.70,8.15,8.55,8.88,9.61],[5.25,6.50,7.37,7.91,8.37,8.84,9.90],[4.43,5.62,6.61,7.31,7.75,8.09,8.80]]};
const TP_A=[0,30,33,36,38,40,42,44,46,48,52,60,75,90,110,120,135,150,165,180];
function orcGrid(o,name){const v=o.tws.map((w,i)=>{const pts=[[o.beatA[i],o.beatVmg[i]/Math.cos(o.beatA[i]*Math.PI/180)]];
  o.a.forEach((a,j)=>pts.push([a,o.v[j][i]]));const v150=o.v[o.a.length-1][i];pts.push([165,v150*0.9],[180,v150*0.82]);
  return TP_A.map(a=>{if(a<o.beatA[i]-8)return 0;if(a<o.beatA[i]){return pts[0][1]*(a-(o.beatA[i]-8))/8}
   for(let k=0;k<pts.length-1;k++)if(a>=pts[k][0]&&a<=pts[k+1][0]){const t=(a-pts[k][0])/(pts[k+1][0]-pts[k][0]);return pts[k][1]+(pts[k+1][1]-pts[k][1])*t}return pts[pts.length-1][1]})});
 return{name,src:'orc',tws:o.tws.slice(),twa:TP_A.slice(),v}}
var TP=null;try{TP=JSON.parse(localStorage.getItem('tpol')||'null')}catch(e){}
function tpV(tws,twa){if(!TP)return 0;const a=Math.abs(twa),T=TP.tws,A=TP.twa;
 const ix=(X,x)=>{if(x<=X[0])return[0,0,0];for(let i=0;i<X.length-1;i++)if(x<=X[i+1])return[i,i+1,(x-X[i])/(X[i+1]-X[i])];return[X.length-1,X.length-1,0]};
 const[i0,i1,wi]=ix(T,tws),[j0,j1,wj]=ix(A,a),q=(i,j)=>TP.v[i]&&TP.v[i][j]||0;
 let v=(q(i0,j0)*(1-wj)+q(i0,j1)*wj)*(1-wi)+(q(i1,j0)*(1-wj)+q(i1,j1)*wj)*wi;
 if(tws<T[0])v*=Math.max(0,tws/T[0]);return v}
function tpTargets(tws){if(!TP||!(tws>0))return null;let up=[0,0,0],dn=[0,0,0];
 for(let a=25;a<=180;a++){const v=tpV(tws,a),c=v*Math.cos(a*Math.PI/180);if(a<=90&&c>up[2])up=[a,v,c];if(a>=90&&-c>dn[2])dn=[a,v,-c]}
 return up[2]>0&&dn[2]>0?{up,dn}:null}
function tpSet(o,share){TP=o;try{o?localStorage.setItem('tpol',JSON.stringify(o)):localStorage.removeItem('tpol')}catch(e){}if(share)shPut('tpol',o);tpUi()}
SHX.tpol={apply(d){if(JSON.stringify(d||null)===JSON.stringify(TP))return;tpSet(d&&d.v?d:null,false)},push(){if(TP)shPut('tpol',TP)}};
function tpChoose(v){if(v==='file'){$('tpFile').click();$('tpSel').value=TP?(TP.src==='orc'?'xp38':'file'):'';return}
 if(v==='xp38')tpSet(orcGrid(ORC_XP38,'X-Yachts Xp 38 (ORC)'),true);else{if(TP&&!confirm('Ta bort målpolaren för alla skärmar?')){tpUi();return}tpSet(null,true)}}
function tpParse(txt){const rows=txt.split(/\r?\n/).map(l=>l.trim()).filter(l=>l&&!/^[#;!]/.test(l)).map(l=>l.split(/[\t;, ]+/));
 if(rows.length<3)throw'för få rader';
 const head=rows[0].slice(1).map(Number);if(head.some(isNaN)||!head.length)throw'första raden ska vara vindstyrkor';
 let body=rows.slice(1).map(r=>r.map(Number)).filter(r=>!isNaN(r[0]));
 let tws=head,twa=body.map(r=>r[0]),grid=tws.map((_,i)=>body.map(r=>r[i+1]>0?r[i+1]:0));
 if(Math.max(...head)>60&&Math.max(...twa)<=60){const t=tws;tws=twa;twa=t;grid=tws.map((_,i)=>twa.map((_,j)=>body[i][j+1]>0?body[i][j+1]:0))}   // TWS i raderna
 if(Math.max(...twa)>180||Math.max(...tws)>60)throw'kan inte läsa ut TWA och TWS';
 const ord=twa.map((a,j)=>j).sort((x,y)=>twa[x]-twa[y]);twa=ord.map(j=>twa[j]);grid=grid.map(r=>ord.map(j=>r[j]));
 if(twa[0]>0){twa.unshift(0);grid.forEach(r=>r.unshift(0))}
 const ot=tws.map((w,i)=>i).sort((x,y)=>tws[x]-tws[y]);return{tws:ot.map(i=>tws[i]),twa,v:ot.map(i=>grid[i])}}
function tpImport(file){if(!file)return;const r=new FileReader();r.onload=()=>{try{const o=tpParse(String(r.result));o.name=file.name.replace(/\.[^.]+$/,'');o.src='file';tpSet(o,true);toast('Målpolaren inläst')}catch(e){alert('Kunde inte läsa polarfilen: '+e)}$('tpFile').value=''};r.readAsText(file)}
const TP_COL=['#5B93E6','#6BCB93','#F0B35A','#D95A96','#B48CF2','#E4ECEF','#FF7A5A','#5AD1FF'];
function polSvg(el,curves,dots){const W=420,cx=40,cy=210,R=190;let mx=0;curves.forEach(c=>c.pts.forEach(p=>mx=Math.max(mx,p[1])));(dots||[]).forEach(p=>mx=Math.max(mx,p[1]));mx=Math.ceil((mx||8)+0.5);
 const xy=(a,v)=>[cx+R*v/mx*Math.sin(a*Math.PI/180),cy-R*v/mx*Math.cos(a*Math.PI/180)];let h='';
 for(let k=2;k<=mx;k+=2){h+=`<path d="M${cx} ${cy-R*k/mx} A${R*k/mx} ${R*k/mx} 0 0 1 ${cx} ${cy+R*k/mx}" fill="none" stroke="currentColor" stroke-opacity=".12"/><text x="${cx+3}" y="${cy-R*k/mx-2}" font-size="11" fill="currentColor" fill-opacity=".5">${k}</text>`}
 for(let a=0;a<=180;a+=30){const[x,y]=xy(a,mx);h+=`<line x1="${cx}" y1="${cy}" x2="${x}" y2="${y}" stroke="currentColor" stroke-opacity=".1"/><text x="${xy(a,mx*1.04)[0]}" y="${xy(a,mx*1.04)[1]+4}" font-size="11" fill="currentColor" fill-opacity=".5" text-anchor="middle">${a}°</text>`}
 curves.forEach(c=>{const p=c.pts.filter(q=>q[1]>0).map(q=>xy(q[0],q[1]));if(p.length>1)h+=`<polyline points="${p.map(q=>q.map(x=>x.toFixed(1)).join(',')).join(' ')}" fill="none" stroke="${c.col}" stroke-width="2.5"${c.dash?' stroke-dasharray="6 5"':''}/>`});
 (dots||[]).forEach(d=>{const[x,y]=xy(d[0],d[1]);h+=`<circle cx="${x}" cy="${y}" r="${4+Math.min(5,(d[2]||1)/3)}" fill="#D95A96" fill-opacity=".85"/>`});
 el.innerHTML=h}
function tpUi(){$('tpSvg').style.display=TP?'':'none';$('tpSel').value=TP?(TP.src==='orc'?'xp38':'file'):'';$('tpInfo').textContent=TP?TP.name:'ingen vald';
 if(TP){const cs=TP.tws.map((w,i)=>({col:TP_COL[i%TP_COL.length],pts:TP.twa.map((a,j)=>[a,TP.v[i][j]])}));polSvg($('tpSvg'),cs);
  $('tpLeg').innerHTML=TP.tws.map((w,i)=>`<span><b style="color:${TP_COL[i%TP_COL.length]}">●</b> ${w} kn</span>`).join('')}else{$('tpSvg').innerHTML='';$('tpLeg').innerHTML=''}
 tpTick()}
function tpTick(){const tws=g(L,'tw','sS'),twa=g(L,'tw','aS'),stw=g(L,'tw','stwS');
 const v=TP&&tws>0&&twa!=null?tpV(tws,twa):0;$('pTgtV').textContent=v>0.3?f(v,2):'–';$('pTgt').textContent=v>0.3&&stw!=null?Math.round(100*stw/v):'–';
 const t=tpTargets(tws);$('pTUp').textContent=t?Math.round(t.up[0])+'° / '+f(t.up[1],1):'–';$('pTDn').textContent=t?Math.round(t.dn[0])+'° / '+f(t.dn[1],1):'–'}
setInterval(tpTick,1000);setTimeout(tpUi,50);

// ================= AIS-båtarnas polar =================
const AP_TWS=[4,6,8,10,12,14,16,20,25];
var APS={d:{},last:{}};try{APS.d=JSON.parse(localStorage.getItem('aisPol')||'{}')}catch(e){}
function apBinW(w){let b=AP_TWS[0];for(const x of AP_TWS)if(Math.abs(x-w)<Math.abs(b-w))b=x;return b}
function apTick(){const twd=g(L,'tw','dS'),tws=g(L,'tw','sS');if(twd==null||!(tws>2)||!AIS||!AIS.list)return;const now=Date.now();let ch=false;
 for(const t of AIS.list){if(t.sim||t.s==null||t.c==null||t.a>30||t.s<0.8)continue;
  const p=APS.last[t.m];APS.last[t.m]={c:t.c,s:t.s,t:now};
  if(!p||now-p.t>40000||Math.abs(((t.c-p.c+540)%360)-180)>12||Math.abs(t.s-p.s)>1.5)continue;   // stadig kurs och fart
  const twa=Math.abs(((t.c-twd+540)%360)-180);if(twa<25)continue;
  const k=apBinW(tws)+'|'+Math.min(180,Math.round(twa/10)*10);
  const o=APS.d[t.m]=APS.d[t.m]||{n:t.n||'',b:{}};if(t.n)o.n=t.n;const a=o.b[k]=o.b[k]||[];
  a.push(Math.round(t.s*10)/10);a.sort((x,y)=>y-x);if(a.length>15)a.splice(10,a.length-10);   // behåll de bästa
  o.c=(o.c||0)+1;ch=true}
 if(ch){try{localStorage.setItem('aisPol',JSON.stringify(APS.d))}catch(e){}if(!APS.shT)APS.shT=setTimeout(()=>{APS.shT=null;shPut('aisPol',APS.d)},300000);if(tab==='perf')apDraw(true)}}
setInterval(apTick,10000);
SHX.aisPol={apply(d){if(!d||typeof d!=='object')return;for(const m in d){const o=APS.d[m];if(!o||(d[m].c||0)>(o.c||0))APS.d[m]=d[m]}try{localStorage.setItem('aisPol',JSON.stringify(APS.d))}catch(e){}apDraw(true)},push(){if(Object.keys(APS.d).length)shPut('aisPol',APS.d)}};
function apP80(a){if(!a||!a.length)return null;const s=a.slice().sort((x,y)=>x-y);return s[Math.min(s.length-1,Math.floor(s.length*0.8))]}
function apReset(){APS.d={};try{localStorage.removeItem('aisPol')}catch(e){}shPut('aisPol',{});apDraw(true)}
function apDraw(keep){const bs=$('apBoat'),ts=$('apTws');const ms=Object.keys(APS.d).sort((x,y)=>(RIVS[y]?1e6:0)+(APS.d[y].c||0)-((RIVS[x]?1e6:0)+(APS.d[x].c||0)));
 $('apInfo').textContent=ms.length?ms.length+' båtar':'samlar… (behöver sann vind och AIS-båtar i rörelse)';
 const cur=bs.value;bs.innerHTML=ms.map(m=>`<option value="${m}">${esc(APS.d[m].n||'MMSI '+m)}${RIVS[m]?' ★':''} (${APS.d[m].c||0})</option>`).join('');if(ms.includes(cur))bs.value=cur;
 const o=APS.d[bs.value];$('apSvg').style.display=o?'':'none';if(!o){$('apSvg').innerHTML='';$('apT').innerHTML='';return}
 const wset=[...new Set(Object.keys(o.b).map(k=>+k.split('|')[0]))].sort((a,b)=>a-b);const cw=ts.value;
 ts.innerHTML=wset.map(w=>`<option value="${w}">${w} kn (${Object.keys(o.b).filter(k=>+k.split('|')[0]===w).reduce((n,k)=>n+o.b[k].length,0)})</option>`).join('');
 if(wset.map(String).includes(cw))ts.value=cw;else if(!keep||!cw){const now=g(L,'tw','sS');if(now>0&&wset.length)ts.value=String(wset.reduce((b,x)=>Math.abs(x-now)<Math.abs(b-now)?x:b))}
 const w=+ts.value;const ang=[];for(let a=30;a<=180;a+=10)ang.push(a);
 const dots=ang.map(a=>{const x=o.b[w+'|'+a];return x?[a,apP80(x),x.length]:null}).filter(Boolean);
 const curves=[{col:'#5B93E6',pts:ang.map(a=>[a,polV(w,a)])}];if(TP)curves.push({col:'#6BCB93',dash:true,pts:ang.map(a=>[a,tpV(w,a)])});
 polSvg($('apSvg'),curves,dots);
 $('apT').innerHTML=dots.map(d=>{const us=polV(w,d[0]),tg=TP?tpV(w,d[0]):0;const df=us>0.3?Math.round(100*(d[1]/us-1)):null;
  return `<tr><td>${d[0]}°</td><td>${f(d[1],1)}</td><td>${us>0.3?f(us,1):'–'}</td><td>${tg>0.3?f(tg,1):'–'}</td><td style="color:${df==null?'':df>0?'var(--warn)':'var(--ok)'}">${df==null?'–':(df>0?'+':'')+df+' %'}</td><td>${d[2]}</td></tr>`}).join('')||'<tr><td colspan="6" class="hint">Inga mätningar vid den här vindstyrkan.</td></tr>'}
document.querySelectorAll('nav button[data-t="perf"],nav button[data-t="race"]').forEach(b=>b.addEventListener('click',()=>{setTimeout(()=>{apDraw(true);tpUi();crsUi();folDraw()},100)}));

// ================= Uppspelning av logg från SD-kortet =================
function rpStart(n){$('rpDlgN').textContent=n;$('rpDlg').dataset.n=n;$('rpDlg').style.display='flex'}
async function rpGo(hl){const n=$('rpDlg').dataset.n;$('rpDlg').style.display='none';
 try{const r=await fetch('/api/replay',{method:'POST',body:JSON.stringify({n,hl,speed:+$('rpDSpd').value||1,out:$('rpDOut').checked,repeat:$('rpDRep').checked})});const j=await r.json().catch(()=>({}));if(!r.ok)throw j.err||r.status;
  toast(hl?'Letar höjdpunkter i '+n+'…':'Spelar upp '+n);document.querySelector('nav button[data-t="sail"]')?.click()}catch(e){alert('Kunde inte spela upp: '+e)}}
async function rpCmd(o){try{await fetch('/api/replay',{method:'POST',body:JSON.stringify(o)})}catch(e){}}
const hms=t=>Math.floor(t/3600)+':'+String(Math.floor(t/60)%60).padStart(2,'0')+':'+String(t%60).padStart(2,'0');
function rpShow(){const r=L.replay,bar=$('rpBar');if(!r||!r.on){bar.style.display='none';if(r&&r.msg&&rpShow.was){toast('Uppspelning: '+r.msg)}rpShow.was=false;return}rpShow.was=true;
 bar.style.display='';
 let t;if(r.scan)t=r.n+' · letar höjdpunkter… '+(r.pct||0)+' %';
 else if(r.hl&&r.clips&&r.cur>=0){const c=r.clips[r.cur];t='Höjdpunkt '+(r.cur+1)+'/'+r.clips.length+': '+c.k+' '+c.v+' '+c.u+' · '+hms(r.t)+' in i passet'}
 else t=r.n+' · '+hms(r.t||0)+' in i loggen · '+(r.pct||0)+' %';
 if(r.loops)t+=' · repris '+r.loops;if(r.pause)t+=' · pausad';if(r.out&&r.sendOk===false)t+=' · kalibratorn är i bara-lyssna-läge, inget går ut';
 $('rpTxt').textContent=t;
 $('rpClips').innerHTML=r.hl&&r.clips?r.clips.map((c,i)=>`<span style="padding:4px 10px;border-radius:999px;background:${i===r.cur?'#ffd48a;color:#3a2a0a':'rgba(255,212,138,.15)'}">${c.k} ${c.v} ${c.u}</span>`).join(''):'';
 $('rpNx').style.display=r.hl&&!r.scan?'':'none';
 if(document.activeElement!==$('rpSpd'))$('rpSpd').value=String(r.speed>=20?20:r.speed>=10?10:r.speed>=5?5:r.speed>=2?2:1);$('rpOut').checked=!!r.out;$('rpRep').checked=!!r.rep;$('rpPz').textContent=r.pause?'Fortsätt':'Paus'}
setInterval(rpShow,1000);
setInterval(()=>{$('simBar').style.display=L.sim&&L.sim.on?'':'none'},1000);

// ================= Bana: märken från foto av plottern (AI), fil eller kartan =================
var crsRteName="";var CRS={name:'',marks:[],act:0,pick:null,near:false,minD:1e9};
try{const o=JSON.parse(localStorage.getItem('course')||'null');if(o&&Array.isArray(o.marks))Object.assign(CRS,{name:o.name||'',marks:o.marks,act:o.act||0})}catch(e){}
function crsSave(share=true){const o={name:CRS.name,marks:CRS.marks,act:CRS.act};try{localStorage.setItem('course',JSON.stringify(o))}catch(e){}if(share)shPut('course',o);crsUi();if(tab==='map')drawMap()}
SHX.course={apply(d){if(!d||!Array.isArray(d.marks))d={name:'',marks:[],act:0};if(JSON.stringify({name:d.name,marks:d.marks,act:d.act})===JSON.stringify({name:CRS.name,marks:CRS.marks,act:CRS.act}))return;
 Object.assign(CRS,{name:d.name||'',marks:d.marks,act:d.act||0});crsSave(false)},push(){if(CRS.marks.length)shPut('course',{name:CRS.name,marks:CRS.marks,act:CRS.act})}};
const hasPos=m=>m&&typeof m.la==='number'&&typeof m.lo==='number'&&isFinite(m.la)&&isFinite(m.lo);
function llTxt(la,lo){const g=(v,p,n)=>{const a=Math.abs(v),d=Math.floor(a);return d+'°'+((a-d)*60).toFixed(3)+"'"+(v>=0?p:n)};return g(la,'N','S')+' '+g(lo,'E','W')}
// läser 57.6876, 57 41.256, 57°41,256'N, 57°41'15"N
function parseCoord(t){if(t==null)return NaN;if(typeof t==='number')return t;t=String(t).trim().replace(/,/g,'.');const neg=/[SWsw]/.test(t)||/^-/.test(t);
 const n=(t.match(/\d+(\.\d+)?/g)||[]).map(Number);if(!n.length)return NaN;let v=n[0]+(n[1]||0)/60+(n[2]||0)/3600;if(n.length===1)v=n[0];return neg?-v:v}
function crsSet(name,marks){CRS.name=name||'Bana';CRS.marks=marks.map((m,i)=>({n:String(m.n||('Märke '+(i+1))).slice(0,24),la:hasPos(m)?+m.la.toFixed(6):null,lo:hasPos(m)?+m.lo.toFixed(6):null,s:m.s||''}));CRS.act=0;CRS.near=false;CRS.minD=1e9;
 const miss=CRS.marks.filter(m=>!hasPos(m)).length;crsSave();
 if(L.pos){const far=CRS.marks.filter(m=>hasPos(m)&&nmBetween(L.pos,[m.la,m.lo])>150).length;if(far)alert(far+' märken ligger mer än 150 nm härifrån – kontrollera positionerna.')}
 if(miss){toast(miss+' märken saknar position – tryck Placera och sedan i kartan');}
 document.querySelector('nav button[data-t="map"]')?.click()}
function crsUi(){const n=CRS.marks.length;$('crsInfo').textContent=n?(CRS.name||'Bana')+' · '+n+' märken':'ingen bana';
 $('crsList').innerHTML=n?'<div class="scroll"><table><tbody>'+CRS.marks.map((m,i)=>`<tr style="${i===CRS.act?'background:rgba(240,179,90,.15)':''}"><td>${i+1}</td><td style="text-align:left"><b>${esc(m.n)}</b>${m.s?' · runda '+(m.s==='B'?'babord':'styrbord'):''}<br><span class="hint">${hasPos(m)?llTxt(m.la,m.lo):'ingen position'}</span></td>
  <td style="white-space:nowrap">${hasPos(m)?'':`<button class="pri" onclick="crsPick(${i})">Placera</button> `}<button onclick="crsAct(${i})" title="Gör till nästa märke">▶</button> <button onclick="crsEdit(${i})" title="Byt namn och rundningssida">✎</button> <button onclick="crsMove(${i},-1)">↑</button> <button onclick="crsMove(${i},1)">↓</button> <button onclick="crsDel(${i})">✕</button></td></tr>`).join('')+'</tbody></table></div>':'';
 crsTick()}
function crsAct(i){CRS.act=i;CRS.near=false;CRS.minD=1e9;crsSave()}
function crsEdit(i){const m=CRS.marks[i];const n=prompt('Namn på märket',m.n);if(n==null)return;m.n=n.slice(0,24)||m.n;const sd=prompt('Rundas om: B = babord, S = styrbord, tomt = ingen',m.s||'');if(sd!=null)m.s=/^b/i.test(sd)?'B':/^s/i.test(sd)?'S':'';crsSave()}
function crsMove(i,d){const j=i+d;if(j<0||j>=CRS.marks.length)return;const a=CRS.marks;[a[i],a[j]]=[a[j],a[i]];if(CRS.act===i)CRS.act=j;else if(CRS.act===j)CRS.act=i;crsSave()}
function crsDel(i){if(!confirm('Ta bort '+CRS.marks[i].n+'?'))return;CRS.marks.splice(i,1);if(CRS.act>=CRS.marks.length)CRS.act=Math.max(0,CRS.marks.length-1);crsSave()}
function crsClear(){if(CRS.marks.length&&!confirm('Ta bort hela banan för alla skärmar?'))return;CRS.marks=[];CRS.name='';CRS.act=0;crsSave()}
function crsPick(i){if(tab!=='map')document.querySelector('nav button[data-t="map"]').click();CRS.pick=i;$('crsPickB').style.outline='2px solid var(--warn)';toast(i>=0?'Tryck i kartan där '+CRS.marks[i].n+' ligger':'Tryck i kartan där märket ligger')}
function crsAddAt(x,y){const z=MAP.z,box=$('mapBox'),[cx,cy]=ll2px(MAP.c[0],MAP.c[1],z),ll=px2ll(cx-box.clientWidth/2+x,cy-box.clientHeight/2+y,z);
 if(CRS.pick>=0&&CRS.marks[CRS.pick]){CRS.marks[CRS.pick].la=+ll[0].toFixed(6);CRS.marks[CRS.pick].lo=+ll[1].toFixed(6);const nx=CRS.marks.findIndex(m=>!hasPos(m));CRS.pick=null;$('crsPickB').style.outline='';crsSave();if(nx>=0)setTimeout(()=>crsPick(nx),300);return}
 const n=prompt('Namn på märket','Märke '+(CRS.marks.length+1));CRS.pick=null;$('crsPickB').style.outline='';if(n==null)return;
 CRS.marks.push({n:n.slice(0,24),la:+ll[0].toFixed(6),lo:+ll[1].toFixed(6),s:''});if(!CRS.name)CRS.name='Bana';crsSave()}
function crsDraw(c,P){const ms=CRS.marks;if(!ms.length)return;c.save();
 const pts=ms.map(m=>hasPos(m)?P(m.la,m.lo):null);
 c.lineWidth=2.5;c.strokeStyle='#F0B35A';c.setLineDash([8,6]);c.beginPath();let f0=true;pts.forEach(q=>{if(!q)return;f0?c.moveTo(q[0],q[1]):c.lineTo(q[0],q[1]);f0=false});c.stroke();c.setLineDash([]);
 const a=ms[CRS.act];if(a&&hasPos(a)&&L.pos){const b=P(L.pos[0],L.pos[1]),q=P(a.la,a.lo);c.strokeStyle='rgba(240,179,90,.8)';c.lineWidth=2;c.beginPath();c.moveTo(b[0],b[1]);c.lineTo(q[0],q[1]);c.stroke()}
 pts.forEach((q,i)=>{if(!q)return;const act=i===CRS.act;c.fillStyle=act?'#F0B35A':'#7a5a1e';c.strokeStyle='#fff';c.lineWidth=2;c.beginPath();c.arc(q[0],q[1],act?11:8,0,7);c.fill();c.stroke();
  if(act){c.strokeStyle='#F0B35A';c.beginPath();c.arc(q[0],q[1],17,0,7);c.stroke()}
  c.fillStyle='#000';c.font='bold 11px system-ui';c.textAlign='center';c.fillText(String(i+1),q[0],q[1]+4);c.textAlign='left';
  c.fillStyle='#fff';c.font='bold 12px system-ui';c.fillText(ms[i].n+(ms[i].s?' ('+ms[i].s+')':''),q[0]+14,q[1]-8)});
 c.restore()}
// bästa fart mot ett mål i given vindvinkel: kryssa/länsa om det lönar sig
function bestToward(tws,twa){let best=0;for(let a=30;a<=180;a+=2){const v=polV(tws,a)*Math.cos((a-Math.abs(twa))*D2R);if(v>best)best=v}return best}
function crsTick(){const a=CRS.marks[CRS.act];if(!a||!hasPos(a)||!L.pos){$('crsKv').style.display='none';return}$('crsKv').style.display='';
 const d=nmBetween(L.pos,[a.la,a.lo]),b=brg(L.pos,[a.la,a.lo]);$('crsNext').textContent=(CRS.act+1)+'. '+a.n;$('crsDist').textContent=f(d,2);$('crsBrg').textContent=deg(b);
 const twd=g(L,'tw','dS'),tws=g(L,'tw','sS');let twa=null;if(twd!=null){twa=((b-twd+540)%360)-180;$('crsTwa').textContent=Math.round(Math.abs(twa))+'° '+(twa<0?'B':'S')}else $('crsTwa').textContent='–';
 const v=twa!=null&&tws>0?bestToward(tws,twa):0;$('crsEta').textContent=v>0.3?Math.round(d/v*60)+' min':'–';
 let tot=d;for(let i=CRS.act;i<CRS.marks.length-1;i++){const p=CRS.marks[i],q=CRS.marks[i+1];if(hasPos(p)&&hasPos(q))tot+=nmBetween([p.la,p.lo],[q.la,q.lo])}$('crsTot').textContent=f(tot,2);
 // rundat: varit inom 60 m och avståndet ökar igen
 const m=d*1852;if(m<60){CRS.near=true}if(CRS.near){CRS.minD=Math.min(CRS.minD,m);if(m>CRS.minD+15){toast('Rundat '+a.n);beep&&beep();CRS.near=false;CRS.minD=1e9;if(CRS.act<CRS.marks.length-1){CRS.act++;crsSave()}else toast('Banan klar!')}}}
setInterval(crsTick,2000);setTimeout(crsUi,60);
function crsToRoute(){const a=CRS.marks[CRS.act];if(!a||!hasPos(a))return toast('Inget nästa märke med position');RT.dest=[a.la,a.lo];try{localStorage.setItem('rtDest',JSON.stringify(RT.dest))}catch(e){}shPut('route',{dest:RT.dest});rtRun();toast('Rutt till '+a.n)}
// ---- fil: GPX, KML eller CSV ----
function crsParseText(txt,fname){const t=txt.trim();crsRteName='';
 if(/<gpx|<kml/i.test(t)){const x=new DOMParser().parseFromString(t,'application/xml');const nm=e=>{const n=e.getElementsByTagName('name')[0];return n?n.textContent.trim():''};
  if(/<kml/i.test(t)){return[...x.getElementsByTagName('Placemark')].map(pm=>{const c=(pm.getElementsByTagName('coordinates')[0]||{}).textContent||'';const v=c.trim().split(/\s+/)[0].split(',');return{n:nm(pm),la:+v[1],lo:+v[0]}}).filter(hasPos)}
  let pts=[...x.getElementsByTagName('rtept')];if(!pts.length)pts=[...x.getElementsByTagName('wpt')];const rt=x.getElementsByTagName('rte')[0];crsRteName=rt?nm(rt):'';
  return pts.map(e=>({n:nm(e),la:+e.getAttribute('lat'),lo:+e.getAttribute('lon')})).filter(hasPos)}
 return t.split(/\r?\n/).map(l=>l.trim()).filter(l=>l&&!/^#/.test(l)).map(l=>{const c=(/[;\t]/.test(l)?l.split(/[;\t]/):l.split(',')).map(x=>x.trim());
   if(c.length>=3)return{n:c[0],la:parseCoord(c[1]),lo:parseCoord(c[2])};if(c.length===2)return{n:'',la:parseCoord(c[0]),lo:parseCoord(c[1])};return null}).filter(m=>m&&hasPos(m))}
function crsImportFile(file){if(!file)return;const r=new FileReader();r.onload=()=>{let ms=[];try{ms=crsParseText(String(r.result),file.name)}catch(e){}
 if(!ms.length)return alert('Hittade inga märken i filen. GPX (rutt eller waypoints), KML eller CSV med namn;lat;lon fungerar.');
 if(confirm('Lägga in '+ms.length+' märken från '+file.name+' som bana?'))crsSet(crsRteName||file.name.replace(/\.[^.]+$/,''),ms)};r.readAsText(file)}
// ---- foto av plottern: AI läser av rutten ----
async function crsPhoto(file){if(!file)return;let key='';try{key=localStorage.getItem('aiKey')||''}catch(e){}
 if(!key){alert('Lägg in en API-nyckel under Fråga → AI-inställningar först. Utan nyckel: lägg till märkena i kartan eller läs in en fil.');return}
 $('crsInfo').textContent='läser av bilden…';
 try{const img=await new Promise((res,rej)=>{const i=new Image();i.onload=()=>res(i);i.onerror=rej;i.src=URL.createObjectURL(file)});
  const k=Math.min(1,1568/Math.max(img.width,img.height)),cv=document.createElement('canvas');cv.width=Math.round(img.width*k);cv.height=Math.round(img.height*k);cv.getContext('2d').drawImage(img,0,0,cv.width,cv.height);
  const b64=cv.toDataURL('image/jpeg',0.88).split(',')[1];
  const here=L.pos?` Båten ligger nu vid ${L.pos[0].toFixed(3)}, ${L.pos[1].toFixed(3)} – banan ligger troligen i närheten.`:'';
  const prompt='Bilden är ett foto av en sjökortsplotter (t.ex. Raymarine Axiom, B&G, Garmin) som visar en rutt, en waypointlista eller ett sjökort med en rutt. Läs av alla waypoints/märken i ruttens ordning med namn och position. Omvandla grader och minuter till decimalgrader (S och W negativa). Gissa aldrig en position: om positionen för ett märke inte syns i bilden, sätt lat och lon till null. Svara ENDAST med JSON utan annan text: {"name":"ruttens namn eller tomt","marks":[{"n":"namn","lat":57.123456,"lon":11.123456}],"note":"kort anmärkning om något var svårläst"}.'+here;
  const r=await netFetch('https://api.anthropic.com/v1/messages',{method:'POST',headers:{'content-type':'application/json','x-api-key':key,'anthropic-version':'2023-06-01','anthropic-dangerous-direct-browser-access':'true'},
   body:JSON.stringify({model:'claude-sonnet-5-5',max_tokens:2000,messages:[{role:'user',content:[{type:'image',source:{type:'base64',media_type:'image/jpeg',data:b64}},{type:'text',text:prompt}]}]})});
  const j=await r.json().catch(()=>({}));if(!r.ok)throw(r.status===401?'fel API-nyckel':(j.error&&j.error.message)||('fel '+r.status));
  const txt=(j.content||[]).filter(b=>b.type==='text').map(b=>b.text).join('');const js=txt.slice(txt.indexOf('{'),txt.lastIndexOf('}')+1);const o=JSON.parse(js);
  const ms=(o.marks||[]).map(m=>({n:m.n,la:m.lat==null?null:parseCoord(m.lat),lo:m.lon==null?null:parseCoord(m.lon)}));
  if(!ms.length)throw'hittade inga märken i bilden';
  const withPos=ms.filter(hasPos).length;
  const sum=ms.map((m,i)=>(i+1)+'. '+(m.n||'?')+'  '+(hasPos(m)?llTxt(m.la,m.lo):'ingen position')).join('\n');
  if(confirm('AI läste av '+ms.length+' märken ('+withPos+' med position):\n\n'+sum+(o.note?'\n\nAnmärkning: '+o.note:'')+'\n\nKontrollera mot plottern. Lägga in som bana?'))crsSet(o.name||'Bana',ms);else crsUi()}
 catch(e){crsUi();alert('Kunde inte läsa av bilden: '+e)}}

// ================= Offline-karta: vektorrutor från kalibratorns SD-kort (OpenStreetMap + OpenSeaMap) =================
// Ritas när onlinekartan inte går att hämta, eller alltid med knappen SD i kartan.
try{VT.force=localStorage.getItem('vtForce')==='1'}catch(e){}
async function vtInit(){if(DEMO)return;try{const j=await getJ('/api/karta');if(j&&j.ok){VT.ok=true;VT.meta=j.meta||{};VT.maxz=VT.meta.maxzoom||14;VT.minz=VT.meta.minzoom||6;$('mOff').style.display='';vtBtn()}}catch(e){}}
function vtBtn(){$('mOff').style.outline=VT.force?'2px solid var(--cal)':'none'}
function vtToggle(){VT.force=!VT.force;try{localStorage.setItem('vtForce',VT.force?'1':'0')}catch(e){}vtBtn();toast(VT.force?'Offline-kartan från SD-kortet':'Onlinekartan när den finns, annars SD-kortet');drawMap()}
setTimeout(vtInit,1200);setInterval(()=>{if(!VT.ok)vtInit()},60000);
// --- Mapbox Vector Tile-avkodare ---
function mvt(buf){const b=new Uint8Array(buf);let p=0;
 const vi=()=>{let r=0,s=1,c;do{c=b[p++];r+=(c&127)*s;s*=128}while(c&128);return r};
 const skip=t=>{if(t===0)vi();else if(t===1)p+=8;else if(t===2){const l=vi();p+=l}else if(t===5)p+=4};
 const str=(e)=>{const d=new TextDecoder().decode(b.subarray(p,e));p=e;return d};
 const layers={};
 while(p<b.length){const k=vi(),f=k>>3,t=k&7;if(f===3&&t===2){const e=vi()+p;const L={name:'',keys:[],vals:[],feats:[],ext:4096};
   while(p<e){const k2=vi(),f2=k2>>3,t2=k2&7;
    if(f2===1){const l=vi();L.name=str(p+l)}
    else if(f2===3){const l=vi();L.keys.push(str(p+l))}
    else if(f2===4){const ve=vi()+p;let v=null;while(p<ve){const k3=vi(),f3=k3>>3,t3=k3&7;
      if(f3===1){const l=vi();v=str(p+l)}else if(f3===2){v=new DataView(b.buffer,b.byteOffset+p,4).getFloat32(0,true);p+=4}else if(f3===3){v=new DataView(b.buffer,b.byteOffset+p,8).getFloat64(0,true);p+=8}
      else if(f3===4||f3===5){v=vi()}else if(f3===6){const z=vi();v=(z%2)?-(z+1)/2:z/2}else if(f3===7){v=!!vi()}else skip(t3)}L.vals.push(v)}
    else if(f2===2){const fe=vi()+p;const F={tags:[],type:0,geom:[]};while(p<fe){const k3=vi(),f3=k3>>3,t3=k3&7;
      if(f3===2){const pe=vi()+p;while(p<pe)F.tags.push(vi())}else if(f3===3)F.type=vi();else if(f3===4){const pe=vi()+p;while(p<pe)F.geom.push(vi())}else skip(t3)}L.feats.push(F)}
    else if(f2===5)L.ext=vi();else skip(t2)}
   layers[L.name]=L}else skip(t)}
 return layers}
function mvtGeom(F){const rings=[];let r=null,x=0,y=0,i=0;const g=F.geom,zz=n=>(n%2)?-(n+1)/2:n/2;
 while(i<g.length){const ci=g[i++],cmd=ci&7,n=ci>>3;
  if(cmd===1||cmd===2){for(let k=0;k<n;k++){x+=zz(g[i++]);y+=zz(g[i++]);if(cmd===1){r=[[x,y]];rings.push(r)}else r.push([x,y])}}
  else if(cmd===7){if(r)r.closed=true}}
 return rings}
function mvtProps(L,F){const o={};for(let i=0;i<F.tags.length;i+=2)o[L.keys[F.tags[i]]]=L.vals[F.tags[i+1]];return o}
function vtRaw(z,x,y){const k=z+'/'+x+'/'+y;let o=VT.raw[k];if(o)return o;o=VT.raw[k]={st:0};
 fetch('/api/tile?z='+z+'&x='+x+'&y='+y).then(r=>r.status===204?null:r.ok?r.arrayBuffer():Promise.reject()).then(b=>{o.L=b?mvt(b):{};o.st=1;
  for(const kk in VT.img)if(VT.img[kk].src===k)delete VT.img[kk];if(tab==='map')drawMap()}).catch(()=>{o.st=-1;setTimeout(()=>{delete VT.raw[k]},30000)});
 const ks=Object.keys(VT.raw);if(ks.length>300)delete VT.raw[ks[0]];return o}
// sjömärken (IALA A): babord röd, styrbord grön, kardinal svart/gul
const SM_DIR={north:'N',south:'S',east:'Ö',west:'V'};
function vtMark(c,x,y,o,z){const t=o.t||'',cat=String(o.cat||''),col=String(o.col||'');c.lineWidth=1.2;c.strokeStyle='#222';
 const lat=/lateral/.test(t),card=/cardinal/.test(t),r=z>=14?6:4.5;
 if(lat){const port=/port/.test(cat)||(!cat&&/red/.test(col)),stb=/starboard/.test(cat)||(!cat&&/green/.test(col));c.fillStyle=port?'#d33':stb?'#1a9a3a':'#c80';
  c.beginPath();if(stb){c.moveTo(x,y-r*1.2);c.lineTo(x+r,y+r);c.lineTo(x-r,y+r)}else c.rect(x-r*0.8,y-r,r*1.6,r*2);c.closePath();c.fill();c.stroke()}
 else if(card){c.fillStyle='#f2c200';c.beginPath();c.moveTo(x,y-r*1.3);c.lineTo(x+r,y);c.lineTo(x,y+r*1.3);c.lineTo(x-r,y);c.closePath();c.fill();c.stroke();
  c.fillStyle='#111';c.font='bold 9px system-ui';c.textAlign='center';c.fillText(SM_DIR[cat]||'',x,y+3);c.textAlign='left'}
 else if(/isolated_danger/.test(t)){c.fillStyle='#111';c.beginPath();c.arc(x,y,r,0,7);c.fill();c.strokeStyle='#d33';c.lineWidth=2;c.stroke()}
 else if(/safe_water/.test(t)){c.fillStyle='#fff';c.beginPath();c.arc(x,y,r,0,7);c.fill();c.strokeStyle='#d33';c.lineWidth=2;c.stroke()}
 else if(/special_purpose/.test(t)){c.fillStyle='#f2c200';c.beginPath();c.arc(x,y,r*0.8,0,7);c.fill();c.stroke()}
 else if(/^light/.test(t)){c.fillStyle='#c0249b';c.beginPath();c.moveTo(x,y);c.arc(x,y,r*1.6,-2.2,-1.0);c.closePath();c.fill();c.beginPath();c.arc(x,y,2.2,0,7);c.fillStyle='#111';c.fill()}
 else if(/rock|wreck|obstruction/.test(t)){if(z<13)return false;c.strokeStyle='#123';c.lineWidth=1.5;c.beginPath();c.moveTo(x-r,y);c.lineTo(x+r,y);c.moveTo(x,y-r);c.lineTo(x,y+r);c.stroke();if(/wreck/.test(t)){c.beginPath();c.moveTo(x-r,y-r/2);c.lineTo(x+r,y+r/2);c.stroke()}}
 else if(/harbour|marina/.test(t)){c.fillStyle='#c0249b';c.font='bold 12px system-ui';c.fillText('⚓',x-5,y+5)}
 else return false;
 if(o.name&&z>=13){c.font='10px system-ui';c.fillStyle='#123';c.fillText(String(o.name).slice(0,22),x+r+3,y+3)}
 return true}
// ritar ruta z/x/y (även överzoomad från maxz) till en 256 px bild
function vtTile(z,x,y){if(z<VT.minz)return null;const k=z+'/'+x+'/'+y;let im=VT.img[k];if(im&&im.ok)return im.cv;
 const dz=Math.max(0,z-VT.maxz),f=2**dz,pz=z-dz,px=Math.floor(x/f),py=Math.floor(y/f),R=vtRaw(pz,px,py);if(R.st!==1)return null;
 const cv=document.createElement('canvas');cv.width=cv.height=256;const c=cv.getContext('2d');const L=R.L;
 const ext=(L.water||L.seamark||L.place||{ext:4096}).ext||4096,sc=256*f/ext,ox=(x-px*f)*256,oy=(y-py*f)*256;
 const T=(p)=>[p[0]*sc-ox,p[1]*sc-oy];
 c.fillStyle='#efe9dc';c.fillRect(0,0,256,256);   // land
 const poly=(lay,fill,stroke,lw)=>{const Ly=L[lay];if(!Ly)return;for(const F of Ly.feats){if(F.type!==3)continue;c.beginPath();for(const r of mvtGeom(F)){r.forEach((p,i)=>{const q=T(p);i?c.lineTo(q[0],q[1]):c.moveTo(q[0],q[1])});c.closePath()}
  if(fill){c.fillStyle=fill;c.fill('evenodd')}if(stroke){c.strokeStyle=stroke;c.lineWidth=lw||1;c.stroke()}}};
 poly('water','#aad3df');poly('shoal',null,'#4d7f99',1);
 const Lp=L.pier;if(Lp)for(const F of Lp.feats){c.strokeStyle='#6b6b6b';c.fillStyle='#bdbdbd';c.lineWidth=Math.max(1.5,z-11);c.beginPath();for(const r of mvtGeom(F)){r.forEach((p,i)=>{const q=T(p);i?c.lineTo(q[0],q[1]):c.moveTo(q[0],q[1])})}F.type===3?c.fill():c.stroke()}
 const pts=(lay,cb)=>{const Ly=L[lay];if(!Ly)return;for(const F of Ly.feats){if(F.type!==1)continue;const o=mvtProps(Ly,F);for(const r of mvtGeom(F))for(const p of r){if(p[0]<0||p[1]<0||p[0]>=ext||p[1]>=ext)continue;const q=T(p);if(q[0]<-20||q[1]<-20||q[0]>276||q[1]>276)continue;cb(q[0],q[1],o)}}};
 pts('place',(x2,y2,o)=>{if(!o.name)return;const big=/city|town/.test(o.p),isl=/island|islet/.test(o.p);if(o.p==='islet'&&z<13)return;if(o.p==='hamlet'&&z<12)return;
  c.font=(isl?'italic ':'')+(big?'bold 13px':'11px')+' system-ui';c.fillStyle=isl?'#5a4a2a':'#333';c.textAlign='center';c.fillText(o.name,x2,y2);c.textAlign='left'});
 pts('harbour',(x2,y2,o)=>{c.fillStyle='#c0249b';c.font='bold 13px system-ui';c.fillText('⚓',x2-6,y2+5);if(o.name&&z>=13){c.font='10px system-ui';c.fillText(String(o.name).slice(0,20),x2+8,y2+4)}});
 pts('seamark',(x2,y2,o)=>vtMark(c,x2,y2,o,z));
 VT.img[k]={ok:true,cv,src:pz+'/'+px+'/'+py};const ks=Object.keys(VT.img);if(ks.length>200)delete VT.img[ks[0]];return cv}

// ================= Kalibrering: stegen hopfällda, ett öppet i taget =================
(function(){const cards=[...document.querySelectorAll('#t-cal > .card')];let open=null;try{open=localStorage.getItem('calOpen')}catch(e){}
 cards.forEach((c,i)=>{c.classList.add('acc');if(c.querySelector('.step'))c.classList.add('hasStep');const h=c.querySelector('.step h3')||c.querySelector(':scope > h3');if(!h)return;const k=String(i);
  if(open===k)c.classList.add('open');
  h.addEventListener('click',e=>{if(e.target.closest('button,input,select,label'))return;const was=c.classList.contains('open');cards.forEach(x=>x.classList.remove('open'));if(!was){c.classList.add('open');try{localStorage.setItem('calOpen',k)}catch(e){}setTimeout(()=>c.scrollIntoView({block:'nearest',behavior:'smooth'}),50)}else try{localStorage.removeItem('calOpen')}catch(e){}})});
 if(open===null&&cards[0])cards[0].classList.add('open')})();

// ================= Spökbåt =================
var GH={on:false,mark:0};
function ghUi(){const m=$('ghMode').value;$('ghLog').style.display=m==='2'?'':'none';if(m==='2'&&!$('ghLog').options.length)ghLogs()}
async function ghLogs(){try{const j=await getJ('/api/sd');const fs=(j.files||[]).filter(x=>x.n!==j.cur).sort((a,b)=>b.n.localeCompare(a.n));
 $('ghLog').innerHTML=fs.map(x=>`<option>${esc(x.n)}</option>`).join('')||'<option value="">inga loggar</option>'}catch(e){$('ghLog').innerHTML='<option value="">inget SD-kort</option>'}}
async function ghCmd(o){try{const r=await fetch('/api/ghost',{method:'POST',body:JSON.stringify(o)});const j=await r.json().catch(()=>({}));if(!r.ok)throw j.err||r.status;return true}catch(e){alert('Spökbåten: '+e);return false}}
async function ghStart(){const mode=+$('ghMode').value,n=$('ghLog').value;if(mode===2&&!n)return alert('Välj en logg');
 if(mode===0&&typeof TP!=='undefined'&&!TP&&!confirm('Ingen målpolar är vald (Prestanda → Målpolar). Spöket seglar då vår polar. Fortsätta?'))return;
 if(await ghCmd({mode,off:+$('ghOff').value||0,out:$('ghOut').checked,n})){toast('Spöket startat');GH.mark=999000001+mode}}
const g2=(o,a,b)=>o&&o[a]&&o[a][b]!=null?o[a][b]:null;
function ghTick(){const g=L.ghost;GH.on=!!(g&&g.on);
 $('ghInfo').textContent=!g?'av':!g.on?(g.msg||'av'):g.scan?'letar upp platsen i loggen…':(['målpolaren','vår polar','gamla passet'][g.mode]+(g.mode===2?' · '+g.n:g.marks?' · märke '+Math.min(g.mark+1,g.marks)+'/'+g.marks:' · samma vindvinkel')+(g.fin?' · i mål':'')+(g.msg?' · '+g.msg:''));
 $('ghGo').textContent=GH.on?'Starta om':'Starta spöket';$('ghKv').style.display=GH.on&&!g.scan?'':'none';if(!GH.on)return;
 const t=AIS.list.find(x=>x.g);
 if(!t&&GH.mark)aisPoll();
 if(t&&GH.mark&&!RIVS[t.m]){rivToggle(t.m);GH.mark=0}   // spöket märks för jämförelse när det syns
 $('ghDist').textContent=g.d!=null?g.d:'–';$('ghSog').textContent=t&&t.s!=null?f(t.s,1):'–';
 const twd=t&&L.pos?g2(L,'tw','dS'):null;if(twd==null){$('ghLead').textContent='–';return}
 const twa=Math.abs(g2(L,'tw','aS')||0),ax=(twa<90?twd:twd+180)*D2R,dn=(L.pos[0]-t.la)*111320,de=(L.pos[1]-t.lo)*111320*Math.cos(t.la*D2R),lead=dn*Math.cos(ax)+de*Math.sin(ax);
 $('ghLead').textContent=(lead>=0?'+':'')+Math.round(lead);$('ghLeadL').textContent=(lead>=0?'vi leder':'spöket leder')+', m '+(twa<90?'mot vinden':'med vinden')}
setInterval(ghTick,2000);
document.querySelectorAll('nav button[data-t="race"]').forEach(b=>b.addEventListener('click',()=>{ghUi()}));

// ================= Kryss: VMG mot krängning och roder =================
var HM=null;try{$('hmFlip').checked=localStorage.getItem('hmFlip')==='1'}catch(e){}
async function hmLoad(){if(tab!=='perf')return;try{HM=await getJ('/api/helm');hmDraw()}catch(e){}}
setInterval(hmLoad,15000);document.querySelectorAll('nav button[data-t="perf"]').forEach(b=>b.addEventListener('click',()=>setTimeout(hmLoad,200)));
function hmCol(p,lo,hi){const t=hi>lo?Math.max(0,Math.min(1,(p-lo)/(hi-lo))):0.5;const r=Math.round(217-t*150),g=Math.round(80+t*120),b=Math.round(90-t*20);return`rgb(${r},${g},${b})`}
function hmDraw(){if(!HM)return;const b=+$('hmBand').value,flip=$('hmFlip').checked,cells=(HM.b[b]||[]).map(c=>({h:c[0],r:c[1]===20?20:(flip?(-(c[1]-5))+5:c[1]),n:c[2],p:c[3]})).filter(c=>c.r>=0&&c.r<=20);
 const tot=cells.reduce((a,c)=>a+c.n,0);$('hmInfo').textContent=tot?Math.round(tot/60)+' min kryss i den här vinden · '+Math.round(HM.total/60)+' min totalt':'ingen kryss insamlad ännu';
 const ok=cells.filter(c=>c.n>=10),ps=ok.map(c=>c.p).sort((a,b)=>a-b),lo=ps[Math.floor(ps.length*0.1)]||90,hi=ps[Math.floor(ps.length*0.9)]||100;
 // rutnät: krängning 0–32° (x), roder −5..+14° och okänt (y)
 const X0=58,Y0=8,CW=36,CH=14.5;let h='';
 for(let r=0;r<=20;r++){const y=Y0+(20-r)*CH;h+=`<text x="${X0-6}" y="${y+CH-3}" font-size="10" text-anchor="end" fill="currentColor" fill-opacity=".6">${r===20?'okänt':(r-5)+'°'}</text>`}
 for(let x=0;x<16;x++)h+=`<text x="${X0+x*CW+CW/2}" y="${Y0+21*CH+12}" font-size="10" text-anchor="middle" fill="currentColor" fill-opacity=".6">${x*2}</text>`;
 h+=`<text x="${X0+8*CW}" y="${Y0+21*CH+25}" font-size="11" text-anchor="middle" fill="currentColor" fill-opacity=".7">krängning, grader</text><text x="10" y="${Y0+10*CH}" font-size="11" fill="currentColor" fill-opacity=".7" transform="rotate(-90 10 ${Y0+10*CH})" text-anchor="middle">lovartsroder</text>`;
 for(const c of cells){const x=X0+c.h*CW,y=Y0+(20-c.r)*CH;h+=`<rect x="${x+1}" y="${y+1}" width="${CW-2}" height="${CH-2}" rx="2" fill="${hmCol(c.p,lo,hi)}" fill-opacity="${Math.min(1,0.25+c.n/60)}"><title>${c.h*2}–${c.h*2+2}° · ${c.r===20?'okänt roder':(c.r-5)+'°'} · ${c.p.toFixed(1)} % · ${c.n} s</title></rect>`;
  if(c.n>=10)h+=`<text x="${x+CW/2}" y="${y+CH-4}" font-size="8.5" text-anchor="middle" fill="#0c151a">${Math.round(c.p)}</text>`}
 // nu
 if(HM.heel!=null){const hb=Math.min(15,Math.floor(Math.abs(HM.heel)/2));let rb=20;const tw=g2(L,'tw','aS');if(HM.rud!=null&&tw!=null){let rw=-HM.rud*(tw>=0?1:-1);if(flip)rw=-rw;rb=Math.max(0,Math.min(19,Math.round(rw)+5))}
  h+=`<rect x="${X0+hb*CW}" y="${Y0+(20-rb)*CH}" width="${CW}" height="${CH}" fill="none" stroke="#fff" stroke-width="2.5"/>`}
 $('hmSvg').innerHTML=h;
 // marginaler
 const marg=(key,n,lab,el,known)=>{const a=[];for(let i=0;i<n;i++){const cs=cells.filter(c=>c[key]===i&&(!known||c.r!==20));const nn=cs.reduce((s,c)=>s+c.n,0);a.push(nn?{i,n:nn,p:cs.reduce((s,c)=>s+c.p*c.n,0)/nn}:null)}
  const v=a.filter(x=>x&&x.n>=30),mx=Math.max(...v.map(x=>x.p),100),mn=Math.min(...v.map(x=>x.p),mx-5);let g='';const W=300/n;
  a.forEach((x,i)=>{if(!x)return;const hh=Math.max(2,(x.p-mn+1)/(mx-mn+1)*100);g+=`<rect x="${10+i*W+1}" y="${120-hh}" width="${W-2}" height="${hh}" fill="${x.n>=30?hmCol(x.p,mn,mx):'#555'}"><title>${lab(i)} · ${x.p.toFixed(1)} % · ${x.n} s</title></rect>`;
   if(n<=16||i%2===0)g+=`<text x="${10+i*W+W/2}" y="134" font-size="9" text-anchor="middle" fill="currentColor" fill-opacity=".6">${lab(i)}</text>`});
  g+=`<text x="10" y="148" font-size="10" fill="currentColor" fill-opacity=".7">${key==='h'?'VMG % per krängning':'VMG % per lovartsroder'}</text>`;el.innerHTML=g;
  const best=v.sort((x,y)=>y.p-x.p)[0];return best?{best,a:v.filter(x=>x.p>=best.p-1)}:null};
 const H=marg('h',16,i=>i*2,$('hmHeel')),R=marg('r',20,i=>i-5,$('hmRud'),true);
 const rng=(o,f)=>{if(!o)return null;const is=o.a.map(x=>x.i);return f(Math.min(...is))+'–'+f(Math.max(...is)+1)+'°'};
 const hs=rng(H,i=>i*2),rs=rng(R,i=>i-5);
 $('hmBest').textContent=!H?'Segla kryss några minuter för att se vad som ger bäst VMG.':'Bäst VMG: krängning '+hs+' ('+H.best.p.toFixed(1)+' %)'+(rs?' · lovartsroder '+rs+' ('+R.best.p.toFixed(1)+' %)':' · ingen rodervinkel på bussen');
}
</script><script src="meny.js"></script>
</body></html>
)rawliteral";
