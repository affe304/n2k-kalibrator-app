#pragma once
#include <pgmspace.h>

// Testsidan /test: in från givaren, ut till plottern, och ett testvärde i 30 s för att se det på plottern.
const char TEST_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="sv"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Test in och ut – N2K Kalibrator</title>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Semi+Condensed:wght@500;600;700&family=IBM+Plex+Sans:wght@400;500;600&display=swap">
<style>
:root{--bg:#0d1b2a;--card:#1b263b;--fg:#e0e6ed;--mut:#8a9bb0;--acc:#4cc9f0;--ok:#80ed99;--warn:#ffb703;--bad:#ff6b6b}
*{box-sizing:border-box}body{margin:0;font-family:system-ui,sans-serif;background:var(--bg);color:var(--fg)}
header{padding:14px 16px;font-weight:600;font-size:18px;display:flex;justify-content:space-between;align-items:center;gap:10px;flex-wrap:wrap}
header small{color:var(--mut);font-weight:400;font-size:12px}
a{color:var(--acc);font-size:14px;margin-left:14px}
main{padding:0 10px 20px}
.hint{font-size:13px;color:var(--mut);margin:6px 4px 10px;line-height:1.45}
.banner{background:var(--warn);color:#000;border-radius:12px;padding:12px 14px;margin:8px 0;font-weight:600;display:none;justify-content:space-between;align-items:center;gap:10px}
.card{background:var(--card);border-radius:12px;padding:12px 14px;margin:8px 0}
.card h3{margin:0 0 8px;font-size:16px;display:flex;justify-content:space-between;gap:8px}
.card h3 span{font-weight:400;font-size:12px;color:var(--mut)}
.nums{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;font-variant-numeric:tabular-nums}
.nums div{background:var(--bg);border-radius:8px;padding:6px 8px}
.nums b{display:block;font-size:22px}.nums span{font-size:11px;color:var(--mut)}
.out b{color:var(--ok)}
.v{margin:8px 0 0;font-size:14px}.v.ok{color:var(--ok)}.v.bad{color:var(--bad)}.v.mut{color:var(--mut)}
.oth{font-size:13px;color:var(--warn);margin:6px 0 0}
button{background:var(--card2);color:var(--fg);border:0;border-radius:8px;padding:9px 12px;font-size:14px;margin-top:8px}
button[disabled]{opacity:.4}
@media (max-width:520px){.nums{grid-template-columns:repeat(2,1fr)}}
.pnav{display:flex;gap:8px;flex-wrap:wrap;padding:0 16px 12px}.pnav a{flex:1;min-width:max-content;text-align:center;padding:12px 14px;border-radius:12px;background:var(--card,#1b263b);border:1px solid var(--line,#2b3a55);color:var(--fg,#e0e6ed);text-decoration:none;font-weight:600;font-size:15px}.pnav a.on{background:var(--acc,#4cc9f0);border-color:var(--acc,#4cc9f0);color:#000}

/* Appens färger och teman */:root{--bg:#0C151A;--card:#121F26;--card2:#18282F;--fg:#E4ECEF;--mut:#8599A2;--line:#24363F;--acc:#D95A96;--ok:#6BCB93;--warn:#F0B35A;--bad:#F08A80}body.day{--bg:#F3F6F7;--card:#FFFFFF;--card2:#EEF2F4;--fg:#14232B;--mut:#66777F;--line:#D5DEE2;--acc:#B8246E;--ok:#1D7A4A;--warn:#A15C00;--bad:#B3261E}body.red{--bg:#000;--card:#120000;--card2:#1e0000;--fg:#ff3b30;--mut:#a3261f;--acc:#ff3b30;--ok:#ff3b30;--warn:#ff3b30;--bad:#ff3b30;--line:#2a0000}body{font-family:"IBM Plex Sans",system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}h1,h2,h3{font-family:"Barlow Semi Condensed","Roboto Condensed","Arial Narrow",system-ui,sans-serif}input,td,.v,b{font-variant-numeric:tabular-nums}button.pri,.pri{background:var(--acc);color:#fff}body.red button.pri{color:#000}
</style></head><body>
<div id="tbar" data-title="Test och simulator"><small id="stat">–</small></div><script src="meny.js"></script>
<main>
 <div class="card" id="simCard" style="border:1px solid var(--line)"><h3>Simulator<span id="simSt">av</span></h3>
  <p class="hint" style="margin:0 0 8px">En påhittad segling direkt i kalibratorn, utan givare och utan logg: vind med skift och byar, fart efter polaren, kurs, krängning, roder, djup, vattentemperatur, GPS med lite ström och tre AIS-båtar (Godiva följer våra slag). Värdena går genom kalibreringen som vanligt och kan gå ut till plottern. Riktiga givare används inte under tiden och ESP RX slutar skicka.</p>
  <div style="display:flex;flex-wrap:wrap;gap:8px;align-items:center">
   <select id="simMode" style="padding:9px;border-radius:8px;border:1px solid var(--line);background:var(--bg);color:var(--fg);font-size:14px"><option value="0">Kryss (slår var 3:e min)</option><option value="1">Slör</option><option value="2">Läns (gippar var 4:e min)</option><option value="3">Banan i appen</option><option value="4">Till Shetland (Lerwick) med prognosen</option></select>
   <label>TWS <input type="number" id="simTws" value="10" min="2" max="35" step="1" style="padding:9px;border-radius:8px;border:1px solid var(--line);background:var(--bg);color:var(--fg);font-size:14px" style="width:70px"> kn</label>
   <label>Tid <select id="simK" style="padding:9px;border-radius:8px;border:1px solid var(--line);background:var(--bg);color:var(--fg);font-size:14px" onchange="if(simOn)simCmd({k:+this.value})"><option value="1">verklig</option><option value="10">10×</option><option value="30">30×</option><option value="60">60× (1 h per min)</option><option value="120">120×</option></select></label>
   <label>TWD <input type="number" id="simTwd" value="225" min="0" max="359" step="5" style="padding:9px;border-radius:8px;border:1px solid var(--line);background:var(--bg);color:var(--fg);font-size:14px" style="width:80px"> °</label>
  </div>
  <label style="display:flex;gap:8px;align-items:center;margin-top:8px"><input type="checkbox" id="simErr" checked> Lägg in givarfel att kalibrera bort (vindvinkel +4°, logg 6 % låg, kompass +3°)</label>
  <label style="display:flex;gap:8px;align-items:center"><input type="checkbox" id="simOut" checked> Skicka till plottern</label>
  <label style="display:flex;gap:8px;align-items:center"><input type="checkbox" id="simHum" checked onchange="if(simOn)simCmd({hum:this.checked})"> Prestanda mot följd båt (Godiva om ingen följs) som luftfuktighet till plottern</label>
  <p class="hint" style="margin:4px 0 8px">Till Shetland: båten seglar från där den är ut ur Skagerrak, söder om Norge och över Nordsjön till Lerwick, med vinden från den kommande prognosen (Open-Meteo) för den plats och tid den har kommit till. Prognosen hämtas av kalibratorn över båtens WiFi – utan internet används vinden ovan. Välj fortare tid för att se resan på några timmar (60× = ett dygn på 24 minuter). Rutten seglas efter målpolaren om den finns.</p>
  <div><button id="simGo" onclick="simStart()" style="background:var(--acc)">Starta simulatorn</button> <button onclick="simCmd({stop:true})">Stoppa</button></div>
 </div>
 <p class="hint">Här syns vad givaren skickar, vad kalibratorn räknar fram och vad som faktiskt går ut till plottern. För att se att plottern verkligen använder kalibratorns värde: tryck <b>Testa i plottern</b>. Kalibratorn lägger då på en tydlig avvikelse i 30 sekunder, och samma ändring ska synas på plottern. Testa i lugnt läge, inte nära grund, och inte med autopiloten inkopplad.</p>
 <div class="banner" id="ban"><span id="banT"></span><button onclick="stopTest()">Avbryt test</button></div>
 <div id="list"><p class="hint">Väntar på data…</p></div>
</main>
<script>
const $=id=>document.getElementById(id);
const Q={awa:['Skenbar vindvinkel (AWA)','°',1,true],aws:['Skenbar vindstyrka (AWS)','kn',1,false],stw:['Fart genom vattnet','kn',2,false],
 hdg:['Kurs','°',1,true],dep:['Djup','m',2,false],tmp:['Vattentemperatur','°C',1,false]};
const TOL={awa:0.6,aws:0.1,stw:0.05,hdg:0.6,dep:0.05,tmp:0.1};
const fx=(v,d)=>v===undefined||v===null||isNaN(v)?'–':(+v).toFixed(d).replace('.',',');
const sg=(v,d)=>v===undefined||isNaN(v)?'–':(v>0?'+':'')+fx(v,d);
const wrap=a=>((a%360)+540)%360-180;
let D=null;
function verdict(q){
 const fr=q.ra!==undefined&&q.ra<5000,fo=q.oa!==undefined&&q.oa<5000,test=D.test>=0&&D.q[D.test]===q;
 if(D.listen)return['mut','Bara lyssna är på. Kalibratorn skickar inget till plottern.'];
 if(!fr)return['mut','Ingen data från givaren just nu.'];
 if(!q.en){if(fo&&q.op)return['ok','Korrigeringen är av. Värdet skickas vidare oförändrat.'];
  return D.split?['bad','Korrigeringen är av och värdet skickas inte vidare till plotterbussen.']:['mut','Korrigeringen är av. Plottern läser givaren direkt.']}
 if(!fo)return['bad','Det kalibrerade värdet skickas inte ut. Kontrollera kalibratorns anslutning till plotterbussen.'];
 const exp=q.c+(test?q.ofs:0),diff=Q[q.k][3]?wrap(q.o-exp):q.o-exp;
 if(Math.abs(diff)<=TOL[q.k])return['ok',test?'✓ Testvärdet går ut. Plottern ska nu visa '+sg(q.ofs,Q[q.k][2])+' '+Q[q.k][1]+' mot nyss.':'✓ Det kalibrerade värdet går ut till plottern.'];
 return['bad','✗ Det skickade värdet avviker från kalibreringen med '+sg(diff,2)+' '+Q[q.k][1]+'.'];
}
function draw(){
 if(!D)return;
 const h=D.q.map((q,i)=>{const [name,u,dec,isAng]=Q[q.k],chg=q.o!==undefined&&q.r!==undefined?(isAng?wrap(q.o-q.r):q.o-q.r):undefined,[cls,txt]=verdict(q);
  const oth=(q.others||[]).map(x=>(x.m||'enhet')+' (adress '+x.a+')').join(', ');
  const othTxt=oth?(D.split?'Plottern får samma värde även från: '+oth+'. Välj N2K Kalibrator som källa i plottern.':'Plottern ser också givaren direkt: '+oth+'. Välj N2K Kalibrator som källa i plottern för det här värdet.'):'';
  const canTest=q.en&&!D.listen&&D.test<0;
  const tt=(q.k==='dep'?'1 m grundare':sg(q.ofs,q.k==='stw'?1:0)+(u==='°'?'':' ')+u);
  return `<div class="card"><h3>${name}<span>${q.src!==undefined&&q.src!==255?'givare adress '+q.src:''}${q.on?' · skickat '+q.on+' ggr':''}</span></h3>
   <div class="nums"><div><span>Från givaren</span><b>${fx(q.r,dec)}</b><span>${u}</span></div><div><span>Kalibrerat</span><b>${fx(q.c,dec)}</b><span>${u}</span></div>
   <div class="out"><span>Ut till plottern</span><b>${fx(q.o,dec)}</b><span>${q.oa!==undefined?(q.oa<5000?'nyss':Math.round(q.oa/1000)+' s sedan'):'inget skickat'}${q.op?' · oförändrat':''}</span></div>
   <div><span>Ändring</span><b>${sg(chg,dec)}</b><span>${u}</span></div></div>
   <p class="v ${cls}">${txt}</p>${othTxt?`<p class="oth">${othTxt}</p>`:''}
   <button ${canTest?'':'disabled'} onclick="startTest('${q.k}')">Testa i plottern: ${tt} i 30 s</button></div>`}).join('');
 $('list').innerHTML=h;
 const t=D.test>=0?D.q[D.test]:null;
 $('ban').style.display=t?'flex':'none';
 if(t)$('banT').textContent='Test pågår: '+Q[t.k][0]+' '+(t.k==='dep'?'1 m grundare':sg(t.ofs,t.k==='stw'?1:0)+' '+Q[t.k][1])+' i '+D.testLeft+' s till. Titta på plottern.';
 $('stat').textContent=(D.listen?'bara lyssna':D.split?'två bussar':'en buss')+' · kalibratorn adress '+D.own;
}
async function poll(){try{D=await (await fetch('/api/verify')).json();draw()}catch(e){$('stat').textContent='ingen kontakt'}}
async function simCmd(o){try{await fetch('/api/sim',{method:'POST',body:JSON.stringify(o)})}catch(e){}simPoll()}
function simStart(){if(!$('simOut').checked||confirm('Skicka påhittade värden till plottern? Plottern visar då simulerad vind, fart och position. Bara för test – inte under segling.'))
 simCmd({start:true,mode:+$('simMode').value,tws:+$('simTws').value||10,twd:+$('simTwd').value||225,err:$('simErr').checked,out:$('simOut').checked,k:+$('simK').value||1,hum:$('simHum').checked})}
let simOn=false;
async function simPoll(){try{const L=await (await fetch('/api/live')).json(),m=L.sim;simOn=!!(m&&m.on);
 $('simSt').textContent=simOn?(['kryss','slör','läns','banan','till Shetland'][m.mode]+(m.mode===4?(m.left!=null?' · '+m.left+' nm kvar':'')+(m.t?' · '+new Date(m.t*1000).toLocaleString('sv-SE',{weekday:'short',hour:'2-digit',minute:'2-digit'}):'')+(m.ftws!=null?' · vind '+m.ftws+' kn från '+m.ftwd+'°':'')+(m.fc?' · '+m.fc:''):' · '+m.tws+' kn från '+Math.round(m.twd)+'°')+(m.k>1?' · '+m.k+'× tid':'')+(m.out?(m.sendOk===false?' · bara lyssna-läge, inget går ut':' · går ut till plottern'):' · bara i appen')):'av';
 $('simSt').style.color=simOn?'var(--warn)':'';$('simGo').textContent=simOn?'Starta om':'Starta simulatorn'}catch(e){}}
setInterval(simPoll,3000);simPoll();
async function startTest(k){
 const [name,u]=Q[k],q=D.q.find(x=>x.k===k);
 const what=k==='dep'?'djupet 1 m grundare':name.toLowerCase()+' '+sg(q.ofs,k==='stw'?1:0)+' '+u;
 const warn=k==='dep'?'':' Ha inte autopiloten inkopplad under testet.';
 if(!confirm('Kalibratorn skickar '+what+' till plottern i 30 sekunder och går sedan tillbaka av sig själv. Titta på plottern: värdet ska ändras lika mycket.'+warn+' Starta testet?'))return;
 await fetch('/api/action?do=test&q='+k,{method:'POST'}).catch(()=>{});poll();
}
async function stopTest(){await fetch('/api/action?do=testStop',{method:'POST'}).catch(()=>{});poll()}
poll();setInterval(poll,1000);
</script>
</body></html>
)rawliteral";
