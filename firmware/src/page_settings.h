#pragma once
#include <pgmspace.h>

const char SETTINGS_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="sv"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>N2K Kalibrator</title>
<style>
:root{--bg:#0d1b2a;--card:#1b263b;--fg:#e0e6ed;--mut:#8a9bb0;--acc:#4cc9f0;--ok:#80ed99;--warn:#ffb703}
*{box-sizing:border-box}body{margin:0;font-family:system-ui,sans-serif;background:var(--bg);color:var(--fg)}
header{padding:14px 16px;gap:10px;font-weight:600;font-size:18px;display:flex;justify-content:space-between;align-items:center}
header small{color:var(--mut);font-weight:400;font-size:12px}
.card{background:var(--card);margin:10px;border-radius:12px;padding:14px}
h2{margin:0 0 10px;font-size:15px;display:flex;justify-content:space-between;align-items:center}
.live{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;font-variant-numeric:tabular-nums;margin-bottom:10px}
.live div{background:#0d1b2a;border-radius:8px;padding:6px 8px}
.live b{display:block;font-size:20px}.live span{font-size:11px;color:var(--mut)}
.cal b{color:var(--ok)}
label{display:flex;justify-content:space-between;align-items:center;margin:6px 0;font-size:14px;gap:10px}
input[type=number]{width:90px;padding:6px;border-radius:6px;border:1px solid #415a77;background:#0d1b2a;color:var(--fg);font-size:15px}
.dev{display:grid;grid-template-columns:repeat(4,1fr);gap:6px}
.dev label{flex-direction:column;align-items:stretch;margin:0;font-size:12px;color:var(--mut)}
.dev input{width:100%}
button{background:#415a77;color:var(--fg);border:0;border-radius:8px;padding:8px 12px;font-size:14px;margin:4px 4px 0 0}
button.pri{background:var(--acc);color:#000;font-weight:600}
.save{position:sticky;bottom:0;background:var(--bg);padding:10px;text-align:center}
.save button{width:100%;padding:14px;font-size:16px}
.hint{font-size:12px;color:var(--mut);margin:6px 0 0}
#msg{color:var(--ok);font-size:13px;height:16px}
.stale{opacity:.35}
</style></head><body>
<header><span>N2K Kalibrator <small id="stat">–</small></span><span><a href="/enheter" style="color:var(--acc);font-size:14px;margin-right:14px">Enheter och NMEA</a><a href="/test" style="color:var(--acc);font-size:14px;margin-right:14px">Test</a><a href="/ota" style="color:var(--acc);font-size:14px;margin-right:14px">Uppdatera</a><a href="/" style="color:var(--acc);font-size:14px">← Segling</a></span></header>

<div class="card"><h2>Vind (skenbar) <label><input type="checkbox" id="enWind">på</label></h2>
 <div class="live" id="l-wind"></div>
 <label>AWA-offset (°)<input type="number" step="0.5" id="awaOffset"></label>
 <p class="hint">AWS-faktor per skenbar vindvinkel (interpoleras). Kryss brukar behöva lägre värde än läns:</p>
 <div class="dev" id="awsT"></div>
 <p class="hint">AWA-korrektion (°) som läggs till |AWA| per vinkel. Fylls i av steg 5 i appens kalibrering:</p>
 <div class="dev" id="awaT"></div>
 <label>Källadress (255 = alla)<input type="number" id="srcWind"></label>
 <button onclick="zeroAWA()">Nolla AWA nu (rakt mot vinden)</button>
 <p class="hint">Motora rakt mot vinden och tryck. Kontrollera sedan att AWA blir lika på babord och styrbord bog.</p>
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
 <label><input type="checkbox" id="listenOnly"> Bara lyssna – skickar inget på bussen</label>
 <p class="hint">För en ensam kalibrator på den vanliga, odelade bussen. Den syns inte för plottern och påverkar inget, men du ser kalibrerade värden, statistik och kalibreringsförslag i appen. När ESP RX på givarbussen är ansluten gäller inte läget: då är plottern beroende av kalibratorn, så den skickar alltid.</p>
 <p class="hint" id="linkSt"></p>
 <button onclick="saveMode()">Spara och starta om</button>
</div>

<div class="card"><h2>Kalibratorns WiFi-lösenord</h2>
 <p id="apInfo" style="margin:4px 0 8px;opacity:.8"></p>
 <label>Nytt lösenord (8–63 tecken)<input type="password" id="apPass" style="width:160px;padding:6px;border-radius:6px;border:1px solid #415a77;background:#0d1b2a;color:var(--fg)"></label>
 <button onclick="saveApPass()">Byt och starta om</button>
 <p style="margin:8px 0 0;opacity:.8">Gäller nätet N2K-Kalibrator och uppdatering via VS Code. ESP RX får det nya lösenordet automatiskt. Anslut sedan telefon och platta på nytt.</p>
</div>
<div class="card"><h2>Båtens WiFi</h2>
 <label>Nätverksnamn<input type="text" id="staSsid" style="width:160px;padding:6px;border-radius:6px;border:1px solid #415a77;background:#0d1b2a;color:var(--fg)"></label>
 <label>Lösenord<input type="password" id="staPass" style="width:160px;padding:6px;border-radius:6px;border:1px solid #415a77;background:#0d1b2a;color:var(--fg)"></label>
 <button onclick="saveWifi()">Spara och starta om</button>
 <p class="hint">Valfritt. Eget nät "N2K-Kalibrator" finns alltid kvar. På båtens nät: http://kalibrator.local eller IP-adressen som visas överst.</p>
</div>

<div class="save"><div id="msg"></div><button class="pri" onclick="save()">Spara</button></div>

<script>
const $=id=>document.getElementById(id);
const nums=['awaOffset','stwFactor','hdgOffset','depthOffset','srcWind','srcStw','srcHdg','srcDepth','srcHeel','varMode','varManual','alarmDepth','alarmTws','tempOffset','srcTemp'];
const bools=['enWind','enStw','enHdg','enDepth','depthSetOffset','heelOn','sendTrue','enTemp'];
let L={};
const dv=$('dev');for(let i=0;i<8;i++)dv.innerHTML+=`<label>${i*45}°<input type="number" step="0.5" id="dev${i}"></label>`;
const AWSA=[30,45,60,90,120,150,180],at=$('awsT'),ac=$('awaT'),ht=$('heelT');AWSA.forEach((a,i)=>{at.innerHTML+=`<label>${a}°<input type="number" step="0.01" id="aws${i}"></label>`;ac.innerHTML+=`<label>${a}°<input type="number" step="0.5" id="awc${i}"></label>`});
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
  $('stat').textContent=(L.sta?L.sta+' · ':'')+`adr ${L.addr} · ${L.dual?'två bussar':'en bus'} · skickat ${L.tx}`+(L.dual?` · genomsläppt ${L.pass}`:'');
 }catch(e){$('stat').textContent='ingen kontakt'}
}

async function load(){
 const c=await (await fetch('/api/config')).json();
 nums.forEach(k=>$(k).value=c[k]);bools.forEach(k=>$(k).checked=c[k]);
 c.dev.forEach((v,i)=>$('dev'+i).value=v);
 c.aws.forEach((v,i)=>$('aws'+i).value=v);
 c.awaCorr.forEach((v,i)=>$('awc'+i).value=v);
 c.heel.forEach((v,i)=>$('hl'+i).value=v);
 $('staSsid').value=c.staSsid||'';
 $('apInfo').textContent=c.apDefault?'Fabrikslösenordet används – byt det innan du är i gästhamn.':'Eget lösenord är satt.';
}
async function save(){
 const c={};nums.forEach(k=>c[k]=parseFloat($(k).value));bools.forEach(k=>c[k]=$(k).checked);
 c.dev=[...Array(8)].map((_,i)=>parseFloat($('dev'+i).value)||0);
 c.aws=AWSA.map((_,i)=>parseFloat($('aws'+i).value)||1);
 c.awaCorr=AWSA.map((_,i)=>parseFloat($('awc'+i).value)||0);
 c.heel=[...Array(13)].map((_,i)=>parseFloat($('hl'+i).value)||1);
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
 await fetch('/api/mode',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({listen:$('listenOnly').checked})}).catch(()=>{});
 $('msg').textContent='Startar om…';setTimeout(()=>location.reload(),6000);
}
async function loadMode(){try{const l=await (await fetch('/api/live')).json();$('listenOnly').checked=!!l.listen;
 $('linkSt').textContent=l.dual?'Delad buss via MCP2515.':l.link?'ESP RX (givarbussen) är ansluten – delad buss aktiv, '+l.linkMsgs+' meddelanden mottagna.'+(l.listen?' Bara lyssna gäller inte nu.':''):'Ingen ESP RX ansluten – kör på en buss.'}catch(e){}}
async function saveApPass(){
 const p=$('apPass').value;
 if(p.length<8||p.length>63){alert('Lösenordet måste ha 8–63 tecken');return;}
 if(!confirm('Byta lösenord på N2K-Kalibrator? Kalibratorn startar om och du måste ansluta igen med det nya lösenordet.'))return;
 const r=await fetch('/api/appass',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({pass:p})}).then(r=>r.json()).catch(()=>null);
 alert(r&&r.ok?('Bytt. '+(r.b?'ESP RX fick också det nya lösenordet.':'ESP RX var inte ansluten – den provar då både gamla fabrikslösenordet och det nya.')+' Anslut igen till N2K-Kalibrator.'):'Kalibratorn startar om – anslut igen med det nya lösenordet.');
}
async function saveWifi(){
 if(!confirm('Spara WiFi och starta om kalibratorn?'))return;
 await fetch('/api/wifi',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({ssid:$('staSsid').value,pass:$('staPass').value})}).catch(()=>{});
 $('msg').textContent='Startar om…';setTimeout(()=>location.reload(),6000);
}
load();loadMode();poll();setInterval(poll,1000);
</script></body></html>)rawliteral";
