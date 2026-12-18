#pragma once
#include <pgmspace.h>
// GENERERAD från meny.js av tools/embed.py – ändra i meny.js
const char MENU_JS[] PROGMEM = R"rawliteral(// meny.js – samma topprad och samma ☰ Meny på alla kalibratorns sidor.
// Startsidan har egen topprad och anropar menuOpen(). Undersidor har <div id="tbar" data-title="..."></div>
// och får en topprad med ‹ Tillbaka, rubrik, statusrad (id="stat") och ☰ Meny.
// Byggs in i firmwaren av tools/embed.py (page_menu.h) och följer med appen och demosidan som meny.js.
(function () {
  var TH = ['', 'day', 'red'], TN = ['Mörkt', 'Ljust', 'Natt'];
  function thGet() { try { return +(localStorage.getItem('th') || 0) % 3; } catch (e) { return 0; } }
  var main = !!document.getElementById('menuMain');   // startsidan
  if (!main) { var t0 = TH[thGet()]; if (t0) document.body.classList.add(t0); }
  var NN = window.NativeNet && NativeNet.openMenu;
  var FILE = location.protocol === 'file:';            // appens demoläge: undersidorna finns inte
  var DEMO = window.KAL_DEMO;                           // demosidan på webben
  var MAP = {'/': 'index.html', '/installningar': 'installningar.html', '/enheter': 'enheter.html', '/test': 'test.html'};
  function url(p) { return DEMO ? MAP[p] || 'index.html' : p; }
  function here(p) {
    var a = location.pathname.replace(/\/+$/, '') || '/';
    if (DEMO) { var f = a.split('/').pop() || 'index.html'; return MAP[p] === f || (p === '/' && f === ''); }
    return a === p || (p === '/' && /\/app\.html$/.test(a));
  }
  var css = '' +
    '#tbar{display:flex;align-items:center;gap:10px;padding:10px 12px;position:sticky;top:0;z-index:20;background:var(--bg)}' +
    '#tbar .tb-t{flex:1;min-width:0;font:700 22px/1.1 "Barlow Semi Condensed","Roboto Condensed","Arial Narrow",system-ui,sans-serif}' +
    '#tbar .tb-t small{display:block;font:400 12px system-ui,sans-serif;color:var(--mut);white-space:nowrap;overflow:hidden;text-overflow:ellipsis;margin-top:3px}' +
    '#tbar button,.msh button{font:inherit;color:var(--fg);background:var(--card2,var(--card));border:0;border-radius:10px;padding:10px 14px;min-height:44px;cursor:pointer;margin:0}' +
    '#tbar .tb-b{font-size:20px;padding:8px 14px}' +
    '.msh{position:fixed;inset:0;background:rgba(0,0,0,.5);display:none;align-items:flex-end;justify-content:center;z-index:50}' +
    '.msh.on{display:flex}' +
    '.msh .mbox{width:min(640px,100%);max-height:92vh;overflow:auto;background:var(--bg);border:1px solid var(--line,#22384f);border-bottom:0;border-radius:22px 22px 0 0;padding:10px 14px calc(16px + env(safe-area-inset-bottom));font-family:"IBM Plex Sans",system-ui,sans-serif}' +
    '.msh .grip{width:44px;height:5px;border-radius:3px;background:var(--line,#22384f);margin:2px auto 10px}' +
    '.msh h2{font:700 24px/1.1 "Barlow Semi Condensed","Roboto Condensed",system-ui,sans-serif;margin:4px 4px 12px}' +
    '.msh .mr{display:flex;align-items:center;gap:12px;background:var(--card);border-radius:14px;padding:13px 16px;margin-bottom:8px;min-height:58px;cursor:pointer;color:var(--fg);text-decoration:none}' +
    '.msh .mr.on{outline:2px solid var(--acc,#D95A96)}' +
    '.msh .mr .t{flex:1;font-size:17px}.msh .mr .s{display:block;font-size:13px;color:var(--mut);margin-top:2px}' +
    '.msh .mr .go{color:var(--mut);font-size:20px}' +
    '.msh .seg{display:flex;gap:6px;flex:1}.msh .seg button{flex:1;padding:10px 6px}.msh .seg button.on{background:var(--acc,#D95A96);color:#fff;font-weight:600}body.red .msh .seg button.on{color:#000}' +
    '.msh .lbl{font-size:13px;color:var(--mut);margin:14px 6px 6px}';
  var st = document.createElement('style'); st.textContent = css; document.head.appendChild(st);

  var items = [
    ['/', 'Segling', 'Instrument, race, karta och loggar'],
    ['/installningar', 'Inställningar', 'Kalibrering, källor, GPS och WiFi'],
    ['/enheter', 'Enheter och NMEA', 'Vem skickar vad på bussen'],
    ['/test', 'Test och simulator', 'Prova in- och utdata, simulerad segling'],
    ['upd', 'Uppdateringar', 'Appen och kalibratorn'],
    ['app', 'App och anslutning', 'Adress, nät, larm, Kölvatten och demo']
  ];
  var h = '<div class="mbox"><div class="grip"></div><h2>Meny</h2>';
  items.forEach(function (it) {
    var p = it[0];
    if (p === 'app' && !NN) return;
    if (FILE && p !== '/' && p !== 'app' && p !== 'upd') return;
    if (p === 'upd' && (FILE || DEMO) && !NN) return;
    h += '<a class="mr' + (here(p) ? ' on' : '') + '" data-p="' + p + '"><div class="t">' + it[1] + '<span class="s">' + it[2] + '</span></div><span class="go">›</span></a>';
  });
  h += '<div class="lbl">Tema</div><div style="display:flex;gap:8px"><div class="seg" id="mTheme">' +
    TN.map(function (n, i) { return '<button data-i="' + i + '">' + n + '</button>'; }).join('') + '</div></div>';
  if (main && window.sound) h += '<div class="lbl">Ljud</div><button id="snd" style="width:100%">' + (window.sndOn ? 'Ljud på' : 'Ljud av') + '</button>';
  h += '<button style="width:100%;margin-top:14px" id="mClose">Stäng</button></div>';
  var sh = document.createElement('div'); sh.className = 'msh'; sh.id = 'msh'; sh.innerHTML = h; document.body.appendChild(sh);

  function thMark() { var i = thGet(); [].forEach.call(sh.querySelectorAll('#mTheme button'), function (b) { b.classList.toggle('on', +b.dataset.i === i); }); }
  function close() { sh.classList.remove('on'); }
  window.menuOpen = function () { thMark(); sh.classList.add('on'); };
  sh.addEventListener('click', function (e) {
    if (e.target === sh || e.target.id === 'mClose') return close();
    if (e.target.id === 'snd') { if (window.sound) window.sound(); return; }
    var tb = e.target.closest('#mTheme button');
    if (tb) {
      var i = +tb.dataset.i;
      if (main && window.theme) window.theme(i);
      else { TH.forEach(function (c) { if (c) document.body.classList.remove(c); }); if (TH[i]) document.body.classList.add(TH[i]); try { localStorage.setItem('th', i); } catch (er) {} }
      return thMark();
    }
    var a = e.target.closest('.mr'); if (!a) return;
    var p = a.dataset.p; close();
    if (p === 'app') return NativeNet.openMenu('', document.body.className);
    if (p === 'upd') { if (NN) return NativeNet.openMenu('upd', document.body.className); location.href = '/ota'; return; }
    if (!here(p)) location.href = url(p);
  });

  // Undersidornas topprad
  var tb = document.getElementById('tbar');
  if (tb) {
    var stat = document.getElementById('stat');
    tb.innerHTML = '<button class="tb-b" aria-label="Tillbaka">‹</button><div class="tb-t">' + (tb.dataset.title || '') + '<small id="stat">' + (stat ? stat.innerHTML : '') + '</small></div><button class="tb-m">☰ Meny</button>';
    if (stat && stat.parentNode && !tb.contains(stat)) stat.parentNode.removeChild(stat);
    tb.querySelector('.tb-b').onclick = function () {
      var same = document.referrer && document.referrer.indexOf(location.origin) === 0;
      if (same && history.length > 1) history.back(); else location.href = url('/');
    };
    tb.querySelector('.tb-m').onclick = window.menuOpen;
  }
})();
)rawliteral";
