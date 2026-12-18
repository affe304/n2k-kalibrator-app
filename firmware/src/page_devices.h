#pragma once
#include <pgmspace.h>

// Enheter och NMEA-flöde: /enheter. Data från /api/devices och /api/flow, avkodas här i sidan.
const char DEVICES_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="sv"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Enheter och NMEA – N2K Kalibrator</title>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Semi+Condensed:wght@500;600;700&family=IBM+Plex+Sans:wght@400;500;600&display=swap">
<style>
:root{--bg:#0d1b2a;--card:#1b263b;--card2:#0d1b2a;--fg:#e0e6ed;--mut:#8a9bb0;--acc:#4cc9f0;--ok:#80ed99;--warn:#ffb703;--line:#2b3a55}
*{box-sizing:border-box}body{margin:0;font-family:system-ui,sans-serif;background:var(--bg);color:var(--fg)}
header{padding:14px 16px;font-weight:600;font-size:18px;display:flex;justify-content:space-between;align-items:center;gap:10px;flex-wrap:wrap}
header small{color:var(--mut);font-weight:400;font-size:12px}
a{color:var(--acc);font-size:14px;margin-left:14px}
.tabs{display:flex;gap:6px;padding:0 10px}
.tabs button{flex:1;padding:12px;font-size:15px;border-radius:10px 10px 0 0;background:var(--card);opacity:.55}
.tabs button.on{opacity:1;font-weight:600}
button{background:var(--card2);color:var(--fg);border:0;border-radius:8px;padding:8px 12px;font-size:14px}
.view{display:none;padding:0 10px 20px}.view.on{display:block}
h2{font-size:14px;color:var(--mut);font-weight:600;margin:16px 4px 6px;text-transform:none}
.dev{background:var(--card);border-radius:12px;padding:12px 14px;margin:8px 0}
.dev .t{font-weight:600;font-size:16px;display:flex;justify-content:space-between;gap:8px}
.dev .t span{font-weight:400;font-size:12px;color:var(--mut);white-space:nowrap}
.dev .s{font-size:12px;color:var(--mut);margin:2px 0 8px}
table{width:100%;border-collapse:collapse;font-variant-numeric:tabular-nums}
td{padding:5px 4px;border-top:1px solid var(--line);font-size:13px;vertical-align:top}
td.n{color:var(--mut);white-space:nowrap;width:1%}
td.v{color:var(--ok)}
td.r{text-align:right;color:var(--mut);white-space:nowrap;width:1%}
.stale{opacity:.4}
.hint{font-size:12px;color:var(--mut);margin:6px 4px}
.ctl{display:flex;gap:6px;flex-wrap:wrap;align-items:center;margin:10px 0}
.ctl input,.ctl select{font:inherit;font-size:14px;color:var(--fg);background:var(--card);border:1px solid var(--line);border-radius:8px;padding:8px}
.ctl input{flex:1;min-width:140px}
#flow td{font-size:12px}
#flow td.hx{font-family:ui-monospace,monospace;color:var(--mut);word-break:break-all}
.b0{color:var(--acc)}.b1{color:#c77dff}.b2{color:var(--warn)}
.pnav{display:flex;gap:8px;flex-wrap:wrap;padding:0 16px 12px}.pnav a{flex:1;min-width:max-content;text-align:center;padding:12px 14px;border-radius:12px;background:var(--card,#1b263b);border:1px solid var(--line,#2b3a55);color:var(--fg,#e0e6ed);text-decoration:none;font-weight:600;font-size:15px}.pnav a.on{background:var(--acc,#4cc9f0);border-color:var(--acc,#4cc9f0);color:#000}

/* Appens färger och teman */:root{--bg:#0C151A;--card:#121F26;--card2:#18282F;--fg:#E4ECEF;--mut:#8599A2;--line:#24363F;--acc:#D95A96;--ok:#6BCB93;--warn:#F0B35A;--bad:#F08A80}body.day{--bg:#F3F6F7;--card:#FFFFFF;--card2:#EEF2F4;--fg:#14232B;--mut:#66777F;--line:#D5DEE2;--acc:#B8246E;--ok:#1D7A4A;--warn:#A15C00;--bad:#B3261E}body.red{--bg:#000;--card:#120000;--card2:#1e0000;--fg:#ff3b30;--mut:#a3261f;--acc:#ff3b30;--ok:#ff3b30;--warn:#ff3b30;--bad:#ff3b30;--line:#2a0000}body{font-family:"IBM Plex Sans",system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}h1,h2,h3{font-family:"Barlow Semi Condensed","Roboto Condensed","Arial Narrow",system-ui,sans-serif}input,td,.v,b{font-variant-numeric:tabular-nums}button.pri,.pri{background:var(--acc);color:#fff}body.red button.pri{color:#000}
table.src{width:100%;border-collapse:collapse}table.src td,table.src th{padding:8px 6px;border-bottom:1px solid var(--line,#24363F);text-align:left;vertical-align:top}
</style></head><body>
<div id="tbar" data-title="Enheter och NMEA"><small id="stat">–</small></div><script src="meny.js"></script>
<div class="tabs"><button id="tbD" class="on" onclick="tab('D')">Enheter</button><button id="tbF" onclick="tab('F')">Flöde</button></div>

<div class="view on" id="vD">
 <div class="ctl"><select id="grp" onchange="try{localStorage.setItem('devGrp',this.value)}catch(e){};drawDevs()"><option value="bus">Per buss</option><option value="cls">Per typ</option><option value="src">Vem skickar vad</option></select>
  <label style="display:flex;gap:6px;align-items:center"><input type="checkbox" id="cmp" onchange="try{localStorage.setItem('devCmp',this.checked?1:0)}catch(e){};drawDevs()">Kompakt</label></div>
 <div id="devs"><p class="hint">Väntar på data…</p></div>
 <p class="hint" id="devHint"></p>
</div>

<div class="view" id="vF">
 <div class="ctl">
  <button id="pz" onclick="pause()">Paus</button>
  <input id="flt" placeholder="Filter: PGN, adress eller namn" oninput="drawFlow()">
  <select id="bus" onchange="drawFlow()"><option value="">Alla</option><option value="0">Plotterbuss</option><option value="1">Givarbuss</option><option value="2">Skickat av kalibratorn</option></select>
  <button onclick="rows=[];drawFlow()">Rensa</button>
 </div>
 <p class="hint" id="flowSt"></p>
 <table id="flow"><tbody></tbody></table>
</div>

<script>
const $=id=>document.getElementById(id);
const R2D=180/Math.PI,KN=1.943844;
const PGN={59392:'Kvittens',59904:'Begäran',60160:'Transport, data',60416:'Transport',60928:'Adressanspråk',65240:'Adresskommando',
126208:'Gruppfunktion',126464:'PGN-lista',126720:'Tillverkarspecifik',126983:'Larm',126984:'Larmsvar',126985:'Larmtext',126992:'Systemtid',126993:'Hjärtslag',126996:'Produktinfo',126998:'Konfigurationsinfo',
127233:'Man överbord',127237:'Autopilot, kurs/spår',127245:'Roder',127250:'Kurs',127251:'Girhastighet',127257:'Kräng och stamp',127258:'Missvisning',
127488:'Motor, snabb',127489:'Motor, dynamisk',127493:'Växellåda',127505:'Vätskenivå',127506:'DC-status',127508:'Batteri',
128259:'Fart',128267:'Djup',128275:'Distanslogg',129025:'Position',129026:'COG och SOG',129029:'GNSS-position',129033:'Tid och datum',
129038:'AIS A, position',129039:'AIS B, position',129040:'AIS B, utökad',129041:'AIS, navigationshjälp',129044:'Datum (geodetiskt)',
129283:'Kursavvikelse (XTE)',129284:'Navigationsdata',129285:'Rutt och waypoints',129291:'Drift',129539:'GNSS DOP',129540:'GNSS satelliter',
129794:'AIS A, statisk',129809:'AIS B, statisk A',129810:'AIS B, statisk B',130306:'Vind',130310:'Miljö ute',130311:'Miljö',130312:'Temperatur',
130313:'Luftfuktighet',130314:'Lufttryck',130316:'Temperatur (utökad)',130577:'Riktningsdata',130578:'Fartkomponenter'};
const MFR={135:'Airmar',137:'Maretron',140:'Lowrance',229:'Garmin',273:'Actisense',275:'Navico',358:'Victron',381:'B&G',419:'Fusion',717:'Yacht Devices',
1851:'Raymarine',1855:'Furuno',1857:'Simrad',2046:'Egen tillverkare'};
const CLS={10:'Systemverktyg',20:'Säkerhet',25:'Nätverksbrygga',30:'Elfördelning',35:'Elproduktion',40:'Styrning',50:'Framdrivning',60:'Navigation',
70:'Kommunikation',75:'Givargränssnitt',80:'Instrument',85:'Yttre miljö',90:'Inre miljö',100:'Däck och last',110:'Användargränssnitt',120:'Display',125:'Underhållning'};
const TSRC=['hav','ute','inne','maskinrum','kabin','levande brunn','betesbrunn','kyl','värme'];
const WREF=['sann (nord)','magnetisk','skenbar','sann (båt)','sann (vatten)'];
const LEVEL=['bränsle','färskvatten','gråvatten','levande brunn','olja','svartvatten'];
const isProp=p=>p==61184||(p>=65280&&p<=65535)||p==126720||(p>=130816&&p<=131071);
const pgnName=p=>PGN[p]||(isProp(p)?'Tillverkarspecifik':'PGN '+p);
const mfrName=c=>c===undefined?'':(MFR[c]||'tillverkare '+c);
const fx=(v,d)=>v===undefined||isNaN(v)?'–':v.toFixed(d).replace('.',',');

function bytes(hex){const b=new Uint8Array(hex.length/2);for(let i=0;i<b.length;i++)b[i]=parseInt(hex.substr(i*2,2),16);return b}
function rd(b){const dv=new DataView(b.buffer),ok=(i,n)=>i+n<=b.length;
 return{u8:i=>ok(i,1)&&b[i]!==255?b[i]:undefined,u16:i=>{if(!ok(i,2))return;const v=dv.getUint16(i,true);return v>=0xFFFD?undefined:v},
  i16:i=>{if(!ok(i,2))return;const v=dv.getInt16(i,true);return v>=0x7FFD?undefined:v},u24:i=>{if(!ok(i,3))return;const v=b[i]|b[i+1]<<8|b[i+2]<<16;return v>=0xFFFFFD?undefined:v},
  u32:i=>{if(!ok(i,4))return;const v=dv.getUint32(i,true);return v>=0xFFFFFFFD?undefined:v},i32:i=>{if(!ok(i,4))return;const v=dv.getInt32(i,true);return v>=0x7FFFFFFD?undefined:v},
  i64:i=>{if(!ok(i,8))return;const v=dv.getBigInt64(i,true);return v>=0x7FFFFFFFFFFFFFFDn?undefined:Number(v)}}}
const ang=(v,s)=>v===undefined?undefined:v*(s||1e-4)*R2D;
function pos(v,ns){if(v===undefined)return'–';const a=Math.abs(v),d=Math.floor(a);return d+'°'+fx((a-d)*60,3)+"'"+(v<0?ns[1]:ns[0])}
function nameFields(hex){const n=BigInt('0x'+hex);return{mfr:Number((n>>21n)&0x7FFn),inst:Number((n>>32n)&0xFFn),func:Number((n>>40n)&0xFFn),cls:Number((n>>49n)&0x7Fn)}}

function decode(p,hex,len){
 const b=bytes(hex),r=rd(b);
 try{switch(p){
  case 60928:{if(b.length<8)return'';let h='';for(let i=7;i>=0;i--)h+=hex.substr(i*2,2);const f=nameFields(h);return mfrName(f.mfr)+', '+(CLS[f.cls]||'klass '+f.cls)+', funktion '+f.func}
  case 59904:{const q=r.u24(0);return q===undefined?'':'ber om '+q+' '+pgnName(q)}
  case 126992:{const d=r.u16(2),t=r.u32(4);if(d===undefined)return'';const dt=new Date(d*864e5+(t||0)/10);return dt.toISOString().replace('T',' ').substr(0,19)+' UTC'}
  case 126993:{const t=r.u16(0);return t===undefined?'':'var '+fx(t*0.01,1)+' s'}
  case 126996:{let s='';for(let i=4;i<b.length;i++){if(b[i]===0||b[i]===255)break;s+=String.fromCharCode(b[i])}return s.trim()}
  case 127245:{const a=ang(r.i16(4));return a===undefined?'':'roder '+fx(a,1)+'°'}
  case 127250:{const h=ang(r.u16(1)),v=ang(r.i16(5)),ref=r.u8(7)&3;return h===undefined?'':fx(h,1)+'° '+(ref===0?'sann':'magn.')+(v!==undefined?', missv. '+fx(v,1)+'°':'')}
  case 127251:{const v=r.i32(1);return v===undefined?'':fx(v*3.125e-8*R2D*60,1)+'°/min'}
  case 127257:{const pi=ang(r.i16(3)),ro=ang(r.i16(5));return 'kräng '+fx(ro,1)+'°, stamp '+fx(pi,1)+'°'}
  case 127258:{const v=ang(r.i16(4));return v===undefined?'':fx(v,1)+'°'}
  case 127488:{const v=r.u16(1);return v===undefined?'':Math.round(v*0.25)+' varv/min (motor '+b[0]+')'}
  case 127505:{const l=r.i16(1);return l===undefined?'':(LEVEL[b[0]>>4]||'tank')+' '+(b[0]&15)+': '+fx(l*0.004,0)+' %'}
  case 127508:{const v=r.i16(1),a=r.i16(3);return (v===undefined?'':fx(v*0.01,2)+' V')+(a===undefined?'':', '+fx(a*0.1,1)+' A')+' (batteri '+b[0]+')'}
  case 128259:{const s=r.u16(1),g=r.u16(3);return (s===undefined?'':fx(s*0.01*KN,2)+' kn')+(g===undefined?'':', SOG '+fx(g*0.01*KN,2)+' kn')}
  case 128267:{const d=r.u32(1),o=r.i16(5);return d===undefined?'':fx(d*0.01,1)+' m'+(o===undefined?'':' (offset '+fx(o*0.001,2)+' m)')}
  case 128275:{const l=r.u32(6),t=r.u32(10);return (l===undefined?'':'logg '+fx(l/1852,1)+' nm')+(t===undefined?'':', tripp '+fx(t/1852,1)+' nm')}
  case 129025:return pos(r.i32(0)===undefined?undefined:r.i32(0)*1e-7,'NS')+' '+pos(r.i32(4)===undefined?undefined:r.i32(4)*1e-7,'EW');
  case 129026:{const c=ang(r.u16(2)),s=r.u16(4);return 'COG '+fx(c,0)+'°, SOG '+(s===undefined?'–':fx(s*0.01*KN,1))+' kn'}
  case 129029:{const la=r.i64(7),lo=r.i64(15);return la===undefined?'':pos(la*1e-16,'NS')+' '+pos(lo===undefined?undefined:lo*1e-16,'EW')}
  case 129283:{const x=r.i32(2);return x===undefined?'':fx(x*0.01,0)+' m'}
  case 129284:{const d=r.u32(1);return d===undefined?'':'till waypoint '+fx(d*0.01/1852,2)+' nm'}
  case 129539:{const h=r.i16(2);return h===undefined?'':'HDOP '+fx(h*0.01,1)}
  case 129540:{const n=r.u8(2);return n===undefined?'':n+' satelliter'}
  case 129038:case 129039:case 129040:case 129041:case 129794:case 129809:case 129810:{const m=r.u32(1);return m===undefined?'':'MMSI '+m}
  case 130306:{const s=r.u16(1),a=ang(r.u16(3)),ref=r.u8(5)&7;return (WREF[ref]||'')+' '+(s===undefined?'–':fx(s*0.01*KN,1))+' kn, '+fx(a>180&&ref===2?a-360:a,0)+'°'}
  case 130310:{const w=r.u16(1),a=r.u16(3);return (w===undefined?'':'vatten '+fx(w*0.01-273.15,1)+' °C')+(a===undefined?'':', luft '+fx(a*0.01-273.15,1)+' °C')}
  case 130311:{const t=r.u16(2);return t===undefined?'':(TSRC[b[1]&63]||'källa '+(b[1]&63))+' '+fx(t*0.01-273.15,1)+' °C'}
  case 130312:{const t=r.u16(3);return t===undefined?'':(TSRC[b[2]]||'källa '+b[2])+' '+fx(t*0.01-273.15,1)+' °C'}
  case 130314:{const v=r.i32(3);return v===undefined?'':fx(v*0.001,1)+' hPa'}
  case 130316:{const t=r.u24(3);return t===undefined?'':(TSRC[b[2]]||'källa '+b[2])+' '+fx(t*0.001-273.15,1)+' °C'}
 }}catch(e){return''}
 if(isProp(p)&&b.length>=2)return mfrName((b[0]|b[1]<<8)&0x7FF);
 return'';
}

function guess(ps){const h=p=>ps.some(x=>x[0]==p);
 if(h(127237)||h(65379)||h(65360))return'Autopilot';if(h(130306))return'Vindgivare';
 if(h(128267)&&h(128259))return'Djup- och fartgivare';if(h(128267))return'Ekolod';if(h(128259))return'Logg';
 if(h(129029)||h(129025))return'GPS';if(h(129038)||h(129039))return'AIS';if(h(127250))return'Kompass';
 if(h(127488))return'Motor';if(h(127508))return'Batteriövervakning';return'';}

let D={devs:[]},prev={},prevT=0,titles={},split=false;
try{const g=localStorage.getItem('devGrp');if(g)$('grp').value=g;$('cmp').checked=localStorage.getItem('devCmp')==='1'}catch(e){}
function devTitle(d){
 const f=d.nm?nameFields(d.nm):null,g=guess(d.p);
 return d.m||g||(f?(CLS[f.cls]||'Enhet'):'Okänd enhet');
}
function busName(b){return b==2?'Skickat':split?(b==1?'Givarbuss':'Plotterbuss'):'Bussen'}
async function pollDevs(){
 try{
  const j=await (await fetch('/api/devices')).json(),now=Date.now();
  split=j.split||j.dual;D=j;titles={};
  const cur={};
  j.devs.forEach(d=>{titles[d.b+':'+d.a]=devTitle(d);d.p.forEach(p=>{const k=d.b+':'+d.a+':'+p[0];cur[k]=p[1];
   p.rate=prev[k]!==undefined&&prevT?(p[1]-prev[k])/((now-prevT)/1000):undefined})});
  prev=cur;prevT=now;
  titles['2:'+j.own]='Kalibratorn';
  drawDevs();
  $('stat').textContent=(split?'två bussar':'en buss')+' · '+j.devs.length+' enheter'+(j.listen?' · bara lyssna':'');
 }catch(e){$('stat').textContent='ingen kontakt'}
}
// Storheter och vilka PGN som ger dem (för "Vem skickar vad")
const QTY=[['Vind',[130306]],['Fart genom vattnet',[128259]],['Kurs',[127250]],['Position',[129025,129029]],['COG/SOG',[129026]],['Djup',[128267]],['Vattentemp',[130310,130311,130312,130316]],['Krängning/attityd',[127257]],['Variation',[127258]],['Rodervinkel',[127245]],['Autopilot',[65360,65379,127237]],['AIS',[129038,129039,129794,129809,129810]],['Luftfuktighet',[130313]],['Tid',[126992]]];
function devCard(d,cmp){
 const f=d.nm?nameFields(d.nm):null;
 const sub=[f?mfrName(f.mfr):'',f?(CLS[f.cls]||''):'',d.sw?'program '+esc(d.sw):'',d.sn?'serienr '+esc(d.sn):''].filter(Boolean).join(' · ');
 const bn=split?' · '+(d.b===1?'givarbussen':'plotterbussen'):'';
 if(cmp)return `<div class="dev ${d.age>30000?'stale':''}"><div class="t">${esc(devTitle(d))}<span>adress ${d.a}${bn} · ${d.p.length} PGN${d.age>5000?' · hörd '+Math.round(d.age/1000)+' s sedan':''}</span></div><div class="s">${sub||'Ingen produktinfo än'}</div></div>`;
 const rows=d.p.slice().sort((x,y)=>x[0]-y[0]).map(p=>{const v=decode(p[0],p[4],p[3]);
  return `<tr class="${p[2]>10000?'stale':''}"><td class="n">${p[0]}</td><td>${pgnName(p[0])}${v?'<br>':''}<span class="v" style="color:var(--ok)">${esc(v)}</span></td><td class="r">${p.rate!==undefined?fx(p.rate,1)+' /s':''}${p[2]>10000?'<br>'+Math.round(p[2]/1000)+' s sedan':''}</td></tr>`}).join('');
 return `<div class="dev ${d.age>30000?'stale':''}"><div class="t">${esc(devTitle(d))}<span>adress ${d.a}${bn}${d.age>5000?' · hörd '+Math.round(d.age/1000)+' s sedan':''}</span></div>
  <div class="s">${sub||'Ingen produktinfo än'}</div><table>${rows}</table></div>`;
}
function drawDevs(){
 const mode=$('grp').value,cmp=$('cmp').checked;
 if(mode==='cls'){
  const by={};for(const d of D.devs){const f=d.nm?nameFields(d.nm):null,k=f?(CLS[f.cls]||'Klass '+f.cls):'Okänd typ';(by[k]=by[k]||[]).push(d)}
  let h='';for(const k of Object.keys(by).sort()){const ds=by[k].sort((x,y)=>x.b-y.b||x.a-y.a);h+=`<h2>${esc(k)} · ${ds.length} st</h2>`+ds.map(d=>devCard(d,cmp)).join('')}
  $('devs').innerHTML=h||'<p class="hint">Inga enheter hörda ännu.</p>';$('devHint').textContent='';return}
 if(mode==='src'){
  let h='<table class="src"><thead><tr><th>Storhet</th><th>Skickas av</th></tr></thead><tbody>';
  for(const [q,pg] of QTY){
   const who=D.devs.filter(d=>d.p.some(p=>pg.includes(p[0])&&p[2]<15000));
   const own=q==='Luftfuktighet'||['Vind','Fart genom vattnet','Kurs','Djup','Vattentemp'].includes(q);
   const txt=who.map(d=>`${esc(devTitle(d))} <span class="hint">(${d.a}${split?', '+(d.b===1?'givare':'plotter'):''})</span>`).join('<br>');
   const warn=who.filter(d=>d.b===0).length>1?' <b style="color:var(--warn)">flera källor på samma buss</b>':'';
   h+=`<tr><td>${q}</td><td>${txt||'<span class="hint">ingen</span>'}${warn}</td></tr>`}
  h+='</tbody></table>';$('devs').innerHTML=h;
  $('devHint').textContent='Visar vilka enheter som skickat respektive storhet de senaste 15 sekunderna. Flera källor på samma buss gör att plottern måste välja – välj kalibratorn där du vill ha kalibrerade värden.';return}
 const groups=split?[[0,'Plotterbussen (kalibratorn skickar hit)'],[1,'Givarbussen (hörs via ESP RX)']]:[[0,'N2K-bussen']];
 let h='';
 for(const [b,label] of groups){
  const ds=D.devs.filter(d=>d.b===b).sort((x,y)=>x.a-y.a);
  h+=`<h2>${label} · ${ds.length} st</h2>`;
  if(b===0&&!D.listen)h+=`<p class="hint">Kalibratorn själv har adress ${D.own} på den här bussen.</p>`;
  if(!ds.length){h+='<p class="hint">Inga enheter hörda ännu.</p>';continue}
  h+=ds.map(d=>devCard(d,cmp)).join('');
 }
 $('devs').innerHTML=h;
 $('devHint').textContent=split?'Givarbussen hörs bara. ESP RX skickar ingen data där, den syns bara som enhet i plotterns enhetslista. Modellnamn för enheterna där syns när plottern på givarbussen frågar efter dem, till exempel när den startar. Utan namn gissas typen av datan.':'';
}
function esc(s){return String(s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]))}

let seq=0,rows=[],paused=false,lost=0,rateT=0,rateN=0,rate=0;
async function pollFlow(){
 if(paused||!$('vF').classList.contains('on'))return;
 try{
  const j=await (await fetch('/api/flow?since='+seq)).json();
  if(j.seq<seq){seq=0;rows=[]}
  lost+=j.lost;const now=Date.now();
  for(const m of j.m)rows.push({seq:m[0],t:now-m[1],b:m[2],s:m[3],d:m[4],p:m[5],len:m[6],hx:m[7]});
  if(rows.length>400)rows.splice(0,rows.length-400);
  if(rateT){rateN+=j.seq-seq}else rateT=now;
  if(now-rateT>=3000){rate=rateN/((now-rateT)/1000);rateN=0;rateT=now}
  seq=j.seq;drawFlow();
 }catch(e){}
}
function drawFlow(){
 const q=$('flt').value.trim().toLowerCase(),bf=$('bus').value,now=Date.now();
 const out=[];
 for(let i=rows.length-1;i>=0&&out.length<200;i--){const r=rows[i];
  if(bf!==''&&String(r.b)!==bf)continue;
  const who=titles[r.b+':'+r.s]||titles[(r.b==2?0:r.b)+':'+r.s]||'';
  if(q&&!(String(r.p).includes(q)||pgnName(r.p).toLowerCase().includes(q)||String(r.s)===q||who.toLowerCase().includes(q)))continue;
  const v=decode(r.p,r.hx,r.len);
  out.push(`<tr><td class="n">${fx((now-r.t)/1000,1)} s</td><td class="n b${r.b}">${busName(r.b)}</td><td class="n">${r.s}${who?'<br>'+esc(who):''}${r.d!==255?'<br>→ '+r.d:''}</td><td>${r.p} ${pgnName(r.p)}${v?'<br><span style="color:var(--ok)">'+esc(v)+'</span>':''}</td><td class="hx">${r.hx}${r.len>24?'…':''}</td></tr>`);
 }
 $('flow').tBodies[0].innerHTML=out.join('');
 $('flowSt').textContent=(paused?'Pausat · ':'')+fx(rate,0)+' meddelanden/s'+(lost?' · '+lost+' hann inte visas':'')+' · nyast överst';
}
function pause(){paused=!paused;$('pz').textContent=paused?'Fortsätt':'Paus';drawFlow()}
function tab(t){if(t==='F')lost=0;['D','F'].forEach(x=>{$('v'+x).classList.toggle('on',x===t);$('tb'+x).classList.toggle('on',x===t)})}
pollDevs();setInterval(pollDevs,2000);
setInterval(pollFlow,600);
</script>
</body></html>
)rawliteral";
