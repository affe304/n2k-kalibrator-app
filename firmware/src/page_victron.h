#pragma once
#include <pgmspace.h>

// Victron-enheter via Bluetooth (ESP RX): /victron. Lägg till, ändra och ta bort enheter, se deras värden
// och vad som skickas ut på NMEA 2000. Data från /api/victron (kalibratorn hämtar från ESP RX).
const char VICTRON_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="sv"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Victron – N2K Kalibrator</title>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Barlow+Semi+Condensed:wght@500;600;700&family=IBM+Plex+Sans:wght@400;500;600&display=swap">
<style>
:root{--bg:#0C151A;--card:#121F26;--card2:#18282F;--fg:#E4ECEF;--mut:#8599A2;--acc:#D95A96;--ok:#6BCB93;--warn:#F0B35A;--bad:#E5675F;--line:#24363F}
*{box-sizing:border-box}body{margin:0;font-family:"IBM Plex Sans",system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;background:var(--bg);color:var(--fg)}
header,h1,h2,h3,.pnav a{font-family:"Barlow Semi Condensed","Roboto Condensed","Arial Narrow",system-ui,sans-serif}
header{padding:14px 16px;font-weight:600;font-size:18px;display:flex;justify-content:space-between;align-items:center;gap:10px;flex-wrap:wrap}
header small{color:var(--mut);font-weight:400;font-size:12px}
.pnav{display:flex;gap:8px;flex-wrap:wrap;padding:0 16px 12px}.pnav a{flex:1;min-width:max-content;text-align:center;padding:12px 14px;border-radius:12px;background:var(--card);border:1px solid var(--line);color:var(--fg);text-decoration:none;font-weight:600;font-size:15px}.pnav a.on{background:var(--acc);border-color:var(--acc);color:#fff}
main{padding:0 12px 30px;max-width:900px}
h2{font-size:16px;color:var(--mut);font-weight:600;margin:18px 4px 8px}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:12px 14px;margin:8px 0}
.t{font-weight:600;font-size:17px;display:flex;justify-content:space-between;gap:8px;align-items:center;flex-wrap:wrap}
.s{font-size:12px;color:var(--mut);margin:2px 0 8px}
.badge{font-size:12px;font-weight:600;padding:3px 9px;border-radius:999px;background:var(--card2);border:1px solid var(--line);white-space:nowrap}
.badge.ok{color:var(--ok);border-color:color-mix(in srgb,var(--ok) 45%,var(--line))}.badge.warn{color:var(--warn)}.badge.bad{color:var(--bad)}
.vals{display:grid;grid-template-columns:repeat(auto-fill,minmax(110px,1fr));gap:8px;margin:8px 0}
.vals div{background:var(--card2);border-radius:10px;padding:8px 10px}.vals b{display:block;font-size:20px;font-variant-numeric:tabular-nums}.vals span{font-size:12px;color:var(--mut)}
.row{display:flex;gap:8px;flex-wrap:wrap;margin-top:8px}
button{font:inherit;font-size:15px;background:var(--card2);color:var(--fg);border:1px solid var(--line);border-radius:10px;padding:10px 14px}
button.pri{background:var(--acc);border-color:var(--acc);color:#fff}button.del{color:var(--bad)}
label{display:block;font-size:13px;color:var(--mut);margin:10px 0 4px}
input[type=text],input[type=number]{width:100%;font:inherit;font-size:16px;color:var(--fg);background:var(--card2);border:1px solid var(--line);border-radius:10px;padding:10px;font-variant-numeric:tabular-nums}
input.mono{font-family:ui-monospace,Menlo,Consolas,monospace;letter-spacing:.5px}
.chk{display:flex;align-items:center;gap:10px;color:var(--fg);font-size:15px;margin-top:12px}.chk input{width:22px;height:22px}
.hint{font-size:13px;color:var(--mut);margin:6px 4px;line-height:1.45}
.err{background:color-mix(in srgb,var(--bad) 18%,var(--card));border:1px solid color-mix(in srgb,var(--bad) 50%,var(--line));border-radius:12px;padding:10px 12px;margin:8px 0;font-size:14px}
.msg{background:color-mix(in srgb,var(--ok) 15%,var(--card));border:1px solid color-mix(in srgb,var(--ok) 45%,var(--line));border-radius:12px;padding:10px 12px;margin:8px 0;font-size:14px}
.sheet{position:fixed;inset:0;background:rgba(0,0,0,.5);display:none;align-items:flex-end;justify-content:center;z-index:5}
.sheet>div{width:min(640px,100%);max-height:92vh;overflow:auto;background:var(--card);border:1px solid var(--line);border-radius:22px 22px 0 0;padding:18px 18px calc(18px + env(safe-area-inset-bottom))}
.sheet h3{margin:0 0 6px;font-size:21px}
ol{margin:6px 0;padding-left:20px}li{margin:3px 0}
.stale{opacity:.5}
</style></head><body>
<header><span>Victron via Bluetooth <small id="stat">–</small></span></header>
<nav class="pnav"><a href="/">← Segling</a><a href="/installningar">Inställningar</a><a href="/enheter">Enheter och NMEA</a><a href="/test">Test in och ut</a><a href="/victron" class="on">Victron</a><a href="/ota">Uppdatera</a></nav>
<main>
 <div id="err"></div><div id="msg"></div>
 <div class="card" id="gw"><div class="s">Hämtar status…</div></div>
 <h2>Dina Victron-enheter</h2>
 <div id="list"></div>
 <div class="row"><button class="pri" onclick="edit(-1)">+ Lägg till Victron-enhet</button></div>
 <h2>Hittade i närheten</h2>
 <div id="seen"><p class="hint">Victron-enheter som hörs men inte är inlagda visas här.</p></div>
 <h2>Så hittar du MAC-adress och nyckel</h2>
 <div class="card"><ol class="hint" style="padding-left:20px">
  <li>Öppna enheten i <b>VictronConnect</b> och tryck på kugghjulet.</li>
  <li>Tryck på <b>⋮</b> uppe till höger och välj <b>Product info</b>.</li>
  <li>Slå på <b>Instant readout via Bluetooth</b>.</li>
  <li>Tryck <b>Show</b> vid <b>Instant readout details</b> (Encryption data). Där står MAC-adressen och nyckeln (32 tecken).</li>
 </ol>
 <p class="hint">Varje enhet sänder sina egna värden med sin egen nyckel, även i ett VE.Smart-nätverk. Lägg därför in varje enhet för sig. ESP RX lyssnar bara och ansluter aldrig till enheterna, så VictronConnect fungerar som vanligt.</p></div>
</main>

<div class="sheet" id="sh" onclick="if(event.target===this)closeEd()"><div>
 <h3 id="shT">Lägg till Victron-enhet</h3>
 <label for="fN">Namn (visas i appen)</label><input type="text" id="fN" maxlength="23" placeholder="t.ex. SmartShunt husbatteri">
 <label for="fM">MAC-adress</label><input type="text" id="fM" class="mono" placeholder="AA:BB:CC:DD:EE:FF" autocapitalize="characters" autocomplete="off" spellcheck="false">
 <label for="fK">Nyckel (32 tecken)</label><input type="text" id="fK" class="mono" placeholder="0123456789ABCDEF0123456789ABCDEF" autocapitalize="characters" autocomplete="off" spellcheck="false">
 <label for="fI">N2K-instans</label><input type="number" id="fI" min="0" max="252" value="0">
 <p class="hint">Instansen skiljer enheterna åt på plottern. Ge varje batteri och varje laddare ett eget nummer. 0 brukar vara huvudbatteriet. En laddare skickar sin utgång (spänning och ström) med samma nummer.</p>
 <label class="chk"><input type="checkbox" id="fE" checked> Aktiv (skickas ut på NMEA 2000)</label>
 <div id="fErr"></div>
 <div class="row"><button class="pri" onclick="saveEd()">Spara</button><button onclick="closeEd()">Avbryt</button><button class="del" id="fDel" onclick="delEd()">Ta bort</button></div>
 <p class="hint">När du sparar startar ESP RX om (ca 10 s). Första gången en Victron-enhet läggs till, eller när den sista tas bort, startar även kalibratorn om.</p>
</div></div>

<script>
const $=id=>document.getElementById(id);
const REC={1:'Laddare (MPPT)',2:'Batterimonitor',3:'Växelriktare',4:'DC/DC (Orion-Tr)',5:'Smart Lithium',6:'Växelriktare RS',8:'AC-laddare',9:'Smart BatteryProtect',10:'BMS (Lynx/Smart)',11:'Multi RS',12:'VE.Bus',13:'DC-energimätare',15:'Orion XS'};
const OK_REC=[1,2,4,10,15];
const STATE={0:'Av',1:'Lågeffekt',2:'Fel',3:'Bulk',4:'Absorption',5:'Float',6:'Lagring',7:'Utjämning',9:'Växelriktar',11:'Strömförsörjning',245:'Startar',246:'Upprepad absorption',247:'Auto-utjämning',248:'BatterySafe',252:'Extern styrning'};
const fx=(v,d)=>v===undefined||v===null||isNaN(v)?'–':Number(v).toFixed(d).replace('.',',');
const esc=s=>String(s??'').replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const macFmt=m=>m?m.match(/.{2}/g).join(':'):'';
const hexOnly=s=>s.replace(/[^0-9a-fA-F]/g,'').toUpperCase();
let J=null,cfg=null,edIdx=-1,saving=false;

function ttg(m){if(m===undefined)return'–';if(m>=1440*10)return'∞';const h=Math.floor(m/60);return h+' h '+(m%60)+' min'}
function badge(d){
 if(!d.en)return'<span class="badge">Avstängd</span>';
 if(d.age!==undefined&&d.age<5000)return'<span class="badge ok">Tar emot</span>';
 if(d.bad>0&&!d.n)return'<span class="badge bad">Fel nyckel</span>';
 if(d.rec!==undefined&&!OK_REC.includes(d.rec))return'<span class="badge warn">Typen stöds inte än</span>';
 if(d.n)return'<span class="badge warn">Tyst '+Math.round(d.age/1000)+' s</span>';
 return'<span class="badge warn">Hörs inte</span>';
}
function vals(d){
 const v=[];const add=(val,dec,unit,lab)=>{if(val!==undefined)v.push(`<div><b>${fx(val,dec)}${unit}</b><span>${lab}</span></div>`)};
 add(d.soc,1,' %','Laddning (SOC)');add(d.v,2,' V',d.rec==1||d.rec==4||d.rec==15?'Ut, spänning':'Spänning');
 add(d.a,1,' A',d.rec==1||d.rec==15?'Ut, ström':'Ström');
 if(d.v!==undefined&&d.a!==undefined)add(d.v*d.a,0,' W','Effekt');
 add(d.pv,0,' W','Solpanel');add(d.y,2,' kWh','Idag');add(d.vin,2,' V','In, spänning');add(d.ain,1,' A','In, ström');
 add(d.t,1,' °C','Temperatur');add(d.cah,1,' Ah','Förbrukat');
 if(d.ttg!==undefined)v.push(`<div><b>${ttg(d.ttg)}</b><span>Tid kvar</span></div>`);
 if(d.st!==undefined)v.push(`<div><b style="font-size:16px">${STATE[d.st]||'läge '+d.st}</b><span>Läge</span></div>`);
 if(d.err)v.push(`<div><b style="font-size:16px;color:var(--bad)">${d.err}</b><span>Felkod</span></div>`);
 return v.length?'<div class="vals">'+v.join('')+'</div>':'';
}
function pgns(d){
 if(d.rec==2||d.rec==10)return'127508 batteri och 127506 SOC/tid kvar';
 if(d.rec==1||d.rec==4||d.rec==15)return'127507 laddarstatus och 127508 utgång';
 return'inget (typen stöds inte än)';
}
function draw(){
 const j=J;if(!j)return;
 const g=j.gw||{};
 $('err').innerHTML=j.err?`<div class="err">${esc(j.err)}</div>`:'';
 const on=(j.devs||[]).filter(d=>d.en).length;
 $('stat').textContent=(j.err?'ESP RX svarar inte':(j.on?'lyssnar':'Bluetooth av'))+' · '+(j.devs?j.devs.length:0)+' inlagda';
 let gw='<div class="t">Victron BLE-gateway<span class="badge '+(g.on&&j.on?'ok':'')+'">'+(g.on&&j.on?'Aktiv':'Inte aktiv')+'</span></div>';
 gw+='<div class="s">';
 if(j.err)gw+='Victron-enheterna sparas på ESP RX (givarbussen), som lyssnar på Bluetooth.';
 else if(!on)gw+='Lägg till en Victron-enhet nedan. Då slås Bluetooth på i ESP RX och en egen enhet, "Victron BLE-gateway", dyker upp i plottrarnas enhetslistor.';
 else gw+='Syns som egen enhet i plotterns enhetslista: '+(g.addr>=0?'adress '+g.addr+' på plotterbussen':'inte på plotterbussen än')+(j.addr>=0?', adress '+j.addr+' på givarbussen':', inte på givarbussen (ESP RX får inte sända där)')+'. Skickat: '+(g.tx||0)+' meddelanden.';
 gw+='</div>';
 if(!j.err)gw+=`<div class="s">Bluetooth: ${j.adv||0} annonser hörda, varav ${j.vadv||0} från Victron.</div>`;
 $('gw').innerHTML=gw;
 const L=j.devs||[];
 $('list').innerHTML=L.length?L.map((d,i)=>`<div class="card ${d.en?'':'stale'}"><div class="t">${esc(d.name||REC[d.rec]||'Victron-enhet')}${badge(d)}</div>
  <div class="s">${REC[d.rec]?REC[d.rec]+' · ':''}MAC ${macFmt(d.mac)} · instans ${d.inst}${d.rssi!==undefined?' · signal '+d.rssi+' dBm':''}${d.pid?' · produkt 0x'+d.pid.toString(16).toUpperCase():''}</div>
  ${vals(d)}
  <div class="s">Ut på NMEA 2000: ${d.en?pgns(d):'inget (avstängd)'}${d.sent?' · '+d.sent+' skickade':''}</div>
  ${d.bad>0&&!d.n?'<div class="s" style="color:var(--bad)">Enheten hörs men nyckeln stämmer inte. Kontrollera nyckeln i VictronConnect.</div>':''}
  ${d.rec!==undefined&&!OK_REC.includes(d.rec)?'<div class="s" style="color:var(--warn)">Enheten skickar typ 0x'+d.rec.toString(16).toUpperCase()+', som kalibratorn inte kan avkoda än.</div>':''}
  <div class="row"><button onclick="edit(${i})">Ändra</button><button onclick="toggle(${i})">${d.en?'Stäng av':'Slå på'}</button></div></div>`).join('')
  :'<p class="hint">Inga Victron-enheter inlagda än.</p>';
 const S=(j.seen||[]).slice().sort((a,b)=>b.rssi-a.rssi);
 $('seen').innerHTML=S.length?S.map(s=>`<div class="card"><div class="t">${esc(REC[s.rec]||'Victron-enhet')}<span class="badge">${s.rssi} dBm</span></div>
  <div class="s">MAC ${macFmt(s.mac)} · produkt 0x${s.pid.toString(16).toUpperCase()} · hörd ${Math.round(s.age/1000)} s sedan${OK_REC.includes(s.rec)?'':' · typen stöds inte än'}</div>
  <div class="row"><button class="pri" onclick="addSeen('${s.mac}',${s.rec})">Lägg till</button></div></div>`).join('')
  :'<p class="hint">'+(j.err?'–':(on?'Inga andra Victron-enheter hörs just nu.':'Bluetooth slås på när den första enheten är inlagd. Därefter listas fler Victron-enheter i närheten här.'))+'</p>';
}
async function poll(){
 if(saving)return;
 try{const r=await fetch('/api/victron',{cache:'no-store'});J=await r.json();if(!cfg||!J.err)cfg=(J.devs||[]).map(d=>({name:d.name,mac:d.mac,key:d.key,inst:d.inst,en:d.en}));draw()}
 catch(e){$('stat').textContent='ingen kontakt med kalibratorn'}
}
function nextInst(){const used=(cfg||[]).map(c=>c.inst);let i=0;while(used.includes(i))i++;return i}
function edit(i){
 if(J&&J.err){alert(J.err);return}
 edIdx=i;const c=i>=0?cfg[i]:{name:'',mac:'',key:'',inst:nextInst(),en:true};
 $('shT').textContent=i>=0?'Ändra Victron-enhet':'Lägg till Victron-enhet';
 $('fN').value=c.name;$('fM').value=macFmt(c.mac);$('fK').value=c.key;$('fI').value=c.inst;$('fE').checked=c.en;
 $('fDel').style.display=i>=0?'':'none';$('fErr').innerHTML='';
 $('sh').style.display='flex';
}
function addSeen(mac,rec){edit(-1);$('fM').value=macFmt(mac);$('fN').value=REC[rec]||'';$('fK').focus()}
function closeEd(){$('sh').style.display='none'}
async function post(list,okText){
 saving=true;$('msg').innerHTML='<div class="msg">Sparar…</div>';
 try{
  const r=await fetch('/api/victron',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({devs:list})});
  const t=await r.text();
  if(!r.ok){saving=false;$('msg').innerHTML='';return t||'Kunde inte spara'}
  let j={};try{j=JSON.parse(t)}catch(e){}
  cfg=list;
  $('msg').innerHTML='<div class="msg">'+okText+' ESP RX startar om'+(j.restartA?', och kalibratorn också. Sidan laddas om om en stund.':'. Värdena kommer tillbaka om ca 10 s.')+'</div>';
  setTimeout(()=>{saving=false;if(j.restartA)location.reload();else poll()},j.restartA?15000:8000);
  setTimeout(()=>{$('msg').innerHTML=''},20000);
  return null;
 }catch(e){saving=false;$('msg').innerHTML='';return'Ingen kontakt med kalibratorn'}
}
async function saveEd(){
 const mac=hexOnly($('fM').value),key=hexOnly($('fK').value),inst=parseInt($('fI').value,10);
 const err=m=>{$('fErr').innerHTML='<div class="err">'+m+'</div>'};
 if(mac.length!==12)return err('MAC-adressen ska vara 12 tecken (0–9 och A–F). Kolon går bra.');
 if(key.length!==32)return err('Nyckeln ska vara 32 tecken (0–9 och A–F). Nu är den '+key.length+'.');
 if(isNaN(inst)||inst<0||inst>252)return err('Instansen ska vara 0–252.');
 const list=cfg.slice(),c={name:$('fN').value.trim().slice(0,23),mac,key,inst,en:$('fE').checked};
 if(list.some((x,k)=>k!==edIdx&&x.mac===mac))return err('Den här MAC-adressen finns redan i listan.');
 if(edIdx>=0)list[edIdx]=c;else{if(list.length>=8)return err('Högst 8 Victron-enheter.');list.push(c)}
 const e=await post(list,edIdx>=0?'Ändrat.':'Tillagt.');
 if(e)err(esc(e));else closeEd();
}
async function delEd(){
 if(edIdx<0||!confirm('Ta bort '+(cfg[edIdx].name||'enheten')+'?'))return;
 const list=cfg.filter((x,k)=>k!==edIdx);const e=await post(list,'Borttagen.');
 if(e)$('fErr').innerHTML='<div class="err">'+esc(e)+'</div>';else closeEd();
}
async function toggle(i){const list=cfg.map(x=>({...x}));list[i].en=!list[i].en;const e=await post(list,list[i].en?'Påslagen.':'Avstängd.');if(e)alert(e)}
poll();setInterval(poll,3000);
</script>
</body></html>
)rawliteral";
