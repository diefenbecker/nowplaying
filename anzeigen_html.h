#ifndef anzeigen_html_h
#define anzeigen_html_h

// Ende jeder Seite (steht hier, weil auch ota.ino sie braucht)
static const char SEITEN_ENDE[] PROGMEM = "</main></body></html>";

//********************************************************
// Gemeinsames Stylesheet für alle Seiten (/style.css)
//********************************************************
static const char STYLE_CSS[] PROGMEM = R"rawliteral(
:root{--bg:#eef3f8;--card:#fff;--text:#1c2430;--muted:#6b7785;--line:#dde4ec;--accent:#2e86c1;--field:#f6f8fb;--ok:#239a55;--err:#d64545;--led:#ff3b2f;--shadow:0 1px 3px rgba(20,40,60,.06),0 6px 18px rgba(20,40,60,.06)}
@media(prefers-color-scheme:dark){:root{--bg:#11151b;--card:#1a2028;--text:#e6ebf1;--muted:#8e9aa7;--line:#2a323d;--accent:#4aa3df;--field:#141a21;--ok:#4cc27e;--err:#ef6b6b;--shadow:none}}
*{box-sizing:border-box}
body{margin:0;font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,Ubuntu,sans-serif;background:var(--bg);color:var(--text)}
header.top{display:flex;align-items:center;flex-wrap:wrap;gap:12px;padding:12px 18px;background:linear-gradient(135deg,#17577f,#2e86c1 55%,#4aa8e0);color:#fff}
.logo{width:38px;height:38px;border-radius:50%;flex:none;background:radial-gradient(circle,#ff3b2f 0 5px,#0d0d0d 6px 9px,#2b2b2b 10px 10.6px,#0d0d0d 11.5px 13px,#2b2b2b 14px 14.6px,#0d0d0d 15.5px);box-shadow:0 0 0 2px rgba(255,255,255,.3)}
header.top h1{font-size:20px;margin:0;font-weight:650;letter-spacing:.3px}
.ver{font-size:11px;background:rgba(255,255,255,.2);padding:2px 8px;border-radius:10px}
header nav{margin-left:auto;display:flex;gap:4px}
header nav a{color:#fff;text-decoration:none;padding:7px 12px;border-radius:8px;font-size:14px;font-weight:500}
header nav a:hover{background:rgba(255,255,255,.14)}
header nav a.akt{background:rgba(255,255,255,.24)}
main{max-width:980px;margin:0 auto;padding:18px 14px 30px}
h2{font-size:22px;margin:4px 0 16px;font-weight:650}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;box-shadow:var(--shadow);padding:16px;margin-bottom:14px}
.card h3{margin:0 0 12px;font-size:12px;text-transform:uppercase;letter-spacing:.9px;color:var(--muted);font-weight:650}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(140px,1fr));gap:10px}
.tile{background:var(--field);border:1px solid var(--line);border-radius:11px;padding:10px 12px}
.tile small{display:block;color:var(--muted);font-size:12px;margin-bottom:2px}
.tile b{font-size:19px;font-weight:600}
.reihe{display:flex;flex-wrap:wrap;gap:8px;align-items:center}
label.f{display:flex;flex-direction:column;gap:5px;font-size:12px;color:var(--muted);font-weight:550}
input[type=text],input[type=number],input[type=password],select{font:inherit;color:var(--text);background:var(--field);border:1px solid var(--line);border-radius:9px;padding:8px 10px;width:100%;transition:border-color .15s,box-shadow .15s}
input:focus,select:focus{outline:none;border-color:var(--accent);box-shadow:0 0 0 3px rgba(46,134,193,.22)}
.btn{display:inline-flex;align-items:center;justify-content:center;gap:6px;font:inherit;font-weight:600;font-size:14px;border-radius:9px;padding:9px 16px;cursor:pointer;text-decoration:none;background:var(--card);color:var(--text);border:1px solid var(--line);transition:filter .15s,transform .05s}
.btn:hover{filter:brightness(.96)}
.btn:active{transform:translateY(1px)}
.btn.prim{background:var(--accent);border-color:var(--accent);color:#fff}
.btn.gefahr{color:var(--err)}
.btn.ico{padding:6px 9px;font-size:13px;line-height:1;min-width:32px}
.btn:disabled{opacity:.35;cursor:default}
.led{background:#090909 radial-gradient(circle,#1c1c1c 1px,transparent 1.6px) 0 0/5px 5px;color:var(--led);font-family:"DejaVu Sans Mono",Menlo,Consolas,monospace;font-weight:700;letter-spacing:1px;text-shadow:0 0 6px rgba(255,59,47,.85);border-radius:8px;padding:5px 10px;white-space:pre;overflow:hidden;text-overflow:ellipsis}
.led.gross{font-size:28px;padding:18px;text-align:center;letter-spacing:4px;min-height:74px}
.pill{display:inline-flex;align-items:center;gap:6px;font-size:13px;font-weight:600;padding:3px 10px;border-radius:20px;background:var(--field);border:1px solid var(--line)}
.pill::before{content:"";width:8px;height:8px;border-radius:50%;background:currentColor}
.ok{color:var(--ok)}.err{color:var(--err)}
code{background:var(--field);border:1px solid var(--line);border-radius:5px;padding:1px 5px;font-size:13px}
table.cmd{width:100%;border-collapse:collapse;font-size:14px}
table.cmd td{padding:9px 4px;border-top:1px solid var(--line);vertical-align:top}
table.cmd tr:first-child td{border-top:none}
table.cmd td:first-child{width:45%;white-space:nowrap;padding-right:12px}
.sw{position:relative;display:inline-flex;align-items:center;gap:8px;cursor:pointer;font-size:14px;user-select:none}
.sw input{position:absolute;opacity:0;width:0;height:0}
.sw span{width:38px;height:22px;border-radius:11px;background:#b5c0cb;position:relative;transition:background .2s;flex:none}
.sw span::after{content:"";position:absolute;top:3px;left:3px;width:16px;height:16px;border-radius:50%;background:#fff;transition:transform .2s;box-shadow:0 1px 2px rgba(0,0,0,.3)}
.sw input:checked+span{background:var(--accent)}
.sw input:checked+span::after{transform:translateX(16px)}
.sw input:focus-visible+span{box-shadow:0 0 0 3px rgba(46,134,193,.35)}
.hinweis{background:var(--field);border-left:4px solid var(--accent);border-radius:8px;padding:10px 12px;font-size:14px}
ul.netze{list-style:none;padding:0;margin:0 0 6px;display:grid;gap:6px}
ul.netze li{background:var(--field);border:1px solid var(--line);border-radius:9px;padding:8px 10px;cursor:pointer;display:flex;justify-content:space-between}
ul.netze li:hover{border-color:var(--accent)}
@media(max-width:600px){header nav{margin-left:0;width:100%}h2{font-size:19px}}
)rawliteral";


//********************************************************
// Seite zum Konfigurieren der Anzeigen (/anzeigen)
//********************************************************
static const char ANZEIGEN_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="de"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Now Playing - Anzeigen</title>
<link rel="stylesheet" href="/style.css">
<style>
.karte{background:var(--card);border:1px solid var(--line);border-radius:14px;box-shadow:var(--shadow);margin-bottom:10px;overflow:hidden;transition:opacity .2s,border-color .2s}
.karte.offen{border-color:var(--accent)}
.karte.aus .k-kopf>*:not(.k-aktionen):not(.sw){opacity:.5}
.k-kopf{display:flex;align-items:center;gap:10px;padding:10px 12px;cursor:pointer}
.nr{width:28px;height:28px;border-radius:50%;background:var(--accent);color:#fff;display:grid;place-items:center;font-size:13px;font-weight:700;flex:none}
.karte.aus .nr{background:#97a3af}
.k-titel{flex:1;min-width:0}
.k-titel b{display:block;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;font-weight:600}
.k-titel small{display:block;color:var(--muted);font-size:12px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.k-kopf .led{font-size:13px;width:170px;flex:none}
.k-aktionen{display:flex;gap:4px;flex:none}
.pfeil{color:var(--muted);transition:transform .2s;flex:none;font-size:13px}
.karte.offen .pfeil{transform:rotate(90deg)}
.k-body{display:none;padding:2px 14px 14px;border-top:1px solid var(--line)}
.karte.offen .k-body{display:block}
.k-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:10px;margin-top:12px}
.k-opts{display:flex;flex-wrap:wrap;gap:18px;align-items:center;margin-top:14px}
.k-vorschau{display:flex;flex-wrap:wrap;gap:10px;align-items:center;margin-top:14px;font-size:13px;color:var(--muted)}
.k-vorschau .led{font-size:15px;min-width:160px}
.leiste{position:sticky;bottom:0;margin:0 -14px;padding:12px 14px;display:flex;gap:8px;flex-wrap:wrap;align-items:center;background:color-mix(in srgb,var(--bg) 85%,transparent);backdrop-filter:blur(8px);border-top:1px solid var(--line);z-index:5}
.leiste .rechts{margin-left:auto}
#meldung{font-size:14px;font-weight:600}
details.card summary{cursor:pointer;font-weight:600;list-style:none}
details.card summary::before{content:"▸ ";color:var(--muted)}
details.card[open] summary::before{content:"▾ "}
.hilfe{font-size:14px;line-height:1.7;margin-top:10px}
.leer{text-align:center;color:var(--muted);padding:30px}
.symbole{display:flex;flex-wrap:wrap;gap:4px;align-items:center;font-weight:400}
.symbole .btn{font-size:12px;padding:3px 8px}
@media(max-width:700px){.k-kopf .led{display:none}.leiste .rechts{margin-left:0}.leiste .btn{padding:8px 12px}}
</style></head><body>
<header class="top"><div class="logo"></div><h1>Now Playing</h1><span class="ver" id="version"></span>
<nav><a href="/">Start</a><a href="/anzeigen" class="akt">Anzeigen</a><a href="/wlan">WLAN</a><a href="/system">System</a></nav></header>
<main>
<h2>Anzeigen konfigurieren</h2>

<div class="card">
<div class="reihe" style="justify-content:space-between;margin-bottom:10px"><h3 style="margin:0">Display gerade</h3><span id="mqttStatus" class="pill"></span></div>
<div class="led gross" id="aktuell">&nbsp;</div>
</div>

<div class="card"><h3>Allgemein</h3>
<div class="grid" style="grid-template-columns:repeat(auto-fit,minmax(180px,1fr))">
<label class="f" style="grid-column:span 2">MQTT-Server<input type="text" id="mqttServer" maxlength="63"></label>
<label class="f">Port<input type="number" id="mqttPort" min="1" max="65535"></label>
<label class="f">Helligkeit (0-15)<input type="number" id="helligkeit" min="0" max="15"></label>
<label class="f">Wechselzeit (ms)<input type="number" id="wechselzeit" min="1000" max="10000" step="500"></label>
<label class="f">Lauftext-Tempo (ms/Schritt)<input type="number" id="scrollSpeed" min="10" max="200"></label>
</div></div>

<div class="reihe" style="justify-content:space-between;margin:20px 2px 10px">
<h3 style="margin:0;font-size:12px;text-transform:uppercase;letter-spacing:.9px;color:var(--muted)">Anzeigen <span id="zaehler"></span></h3>
<div class="reihe"><button class="btn ico" type="button" onclick="alle(true)">alle aufklappen</button><button class="btn ico" type="button" onclick="alle(false)">alle zuklappen</button></div>
</div>
<div id="liste"></div>

<details class="card"><summary>Hilfe</summary><div class="hilfe">
<b>Vorlage:</b> <code>{1}</code> wird durch den Wert von Topic 1 ersetzt, <code>{2}</code> durch Topic 2 &ndash; z.B. <code>Akku {1}%</code> oder <code>{oben} {1}  {unten} {2}</code>. Leere Vorlage = nur der Wert.<br>
<b>Sonderzeichen:</b> <code>{oben}</code> = Strich in der obersten Reihe, <code>{unten}</code> = Strich in der untersten Reihe, <code>{grad}</code> (oder direkt <code>°</code>) = Gradzeichen &ndash; z.B. <code>&lt; {1} {grad}C</code>. In der Vorschau erscheinen sie als &oline; _ &deg;.<br>
<b>Uhrzeit:</b> <code>{1}</code> = HH:MM, <code>{2}</code> = Wochentag &middot; <b>Datum:</b> <code>{1}</code> = TT.MM., <code>{2}</code> = Wochentag<br>
<b>Innentemperatur / -luftfeuchte:</b> <code>{1}</code> = Wert vom BME280 &middot; <b>Fester Text:</b> nur die Vorlage<br>
Fehlt ein Wert (noch nichts per MQTT empfangen), erscheint <code>--</code>.<br>
<b>Format</b> rechnet um, z.B. <i>Leistung</i>: 850 &rarr; <code>850W</code>, 2345 &rarr; <code>2.35kW</code>. <b>Betrag</b> entfernt das Minus.<br>
Auf das Display passen ca. 10 Zeichen &ndash; l&auml;ngere Texte am besten als <b>Lauftext</b>.<br>
Umlaute kann die Display-Schrift nicht &ndash; besser ae/oe/ue.<br>
Nur exakte Topics (keine Platzhalter <code>+</code>/<code>#</code>) und einfache Werte (kein JSON).
</div></details>

<div class="leiste">
<button class="btn" type="button" onclick="neu()">＋ Neue Anzeige</button>
<button class="btn prim" type="button" onclick="speichern()">Speichern</button>
<span id="meldung"></span>
<button class="btn gefahr rechts" type="button" onclick="standard()">Standard wiederherstellen</button>
</div>
</main>

<script>
const TYPEN=['MQTT-Wert','Uhrzeit','Datum','Innentemperatur','Innenluftfeuchte','Fester Text'];
const FORMATE=['unverändert','Ganzzahl','1 Nachkommastelle','2 Nachkommastellen','Leistung (W/kW)'];
const BEISPIEL=['Akku {1}%','{1} Uhr','{2} {1}','> {1} {grad}C','> {1} %','Hallo!'];
const SYMBOLE=[['‾ oben','{oben}'],['_ unten','{unten}'],['° Grad','{grad}']];
let d=null,geaendert=false;
const $=id=>document.getElementById(id);

function el(tag,attrs,kinder){
 const e=document.createElement(tag);
 if(attrs)for(const k in attrs){
  if(k==='text')e.textContent=attrs[k];
  else if(k.startsWith('on'))e[k]=attrs[k];
  else e.setAttribute(k,attrs[k]);
 }
 (kinder||[]).forEach(c=>e.appendChild(typeof c==='string'?document.createTextNode(c):c));
 return e;
}
function meldung(t,ok){const m=$('meldung');m.textContent=t;m.className=ok?'ok':'err';}
function markiere(){geaendert=true;meldung('● Ungespeicherte Änderungen',false);}

function feld(beschr,a,key,max,platzhalter,beiAenderung){
 const i=el('input',{type:'text',maxlength:max});
 if(platzhalter)i.placeholder=platzhalter;
 i.value=a[key]||'';
 i.oninput=()=>{a[key]=i.value;markiere();if(beiAenderung)beiAenderung();};
 return el('label',{class:'f'},[beschr,i]);
}
function schalter(beschr,a,key,beiAenderung){
 const i=el('input',{type:'checkbox'});
 i.checked=!!a[key];
 i.onchange=()=>{a[key]=i.checked;markiere();if(beiAenderung)beiAenderung();};
 const l=el('label',{class:'sw'},[i,el('span')]);
 if(beschr)l.appendChild(document.createTextNode(beschr));
 l.onclick=e=>e.stopPropagation();
 return l;
}
function auswahl(beschr,a,key,opts){
 const s=el('select');
 opts.forEach((o,n)=>s.appendChild(el('option',{value:n,text:o})));
 s.value=a[key];
 s.onchange=()=>{a[key]=parseInt(s.value);markiere();zeichne();};
 return el('label',{class:'f'},[beschr,s]);
}
function knopf(text,titel,fn,aus){
 const b=el('button',{type:'button',class:'btn ico',title:titel,text:text});
 b.onclick=e=>{e.stopPropagation();fn();};
 if(aus)b.disabled=true;
 return b;
}
function vorlageFeld(a){
 const l=feld('Vorlage',a,'vorlage',60,'z.B. '+BEISPIEL[a.typ]);
 const i=l.querySelector('input');
 const r=el('div',{class:'symbole'},['Einfügen:']);
 SYMBOLE.forEach(([text,code])=>{
  const b=el('button',{type:'button',class:'btn ico',title:code,text:text});
  b.onclick=()=>{
   const p=i.selectionStart??i.value.length,q=i.selectionEnd??p;
   i.value=i.value.slice(0,p)+code+i.value.slice(q);
   i.focus();i.setSelectionRange(p+code.length,p+code.length);
   a.vorlage=i.value;markiere();
  };
  r.appendChild(b);
 });
 l.appendChild(r);
 return l;
}
function untertitel(a){
 if(a.typ===0)return [a.topic1,a.topic2].filter(x=>x).join(' + ')||'MQTT – noch kein Topic';
 return TYPEN[a.typ];
}
function roh(a){
 if(a.wert1===undefined)return '';
 return 'MQTT-Rohwert: '+(a.wert1||'–')+(a.topic2?' / '+(a.wert2||'–'):'');
}
function vorschauText(a){return a.vorschau!==undefined?a.vorschau:'(nach Speichern)';}

function zeichne(){
 const L=$('liste');L.innerHTML='';
 const n=d.anzeigen.length;
 $('zaehler').textContent='('+d.anzeigen.filter(a=>a.aktiv).length+' aktiv von '+n+')';
 d.anzeigen.forEach((a,i)=>{
  const k=el('div',{class:'karte'+(a.aktiv?'':' aus')+(a._offen?' offen':'')});
  const titel=el('b',{text:a.name||'(ohne Namen)'});
  const unter=el('small',{text:untertitel(a)});
  const kopf=el('div',{class:'k-kopf'},[
   el('span',{class:'pfeil',text:'▶'}),
   el('span',{class:'nr',text:i+1}),
   el('div',{class:'k-titel'},[titel,unter]),
   el('div',{class:'led',id:'vk'+i,text:vorschauText(a)}),
   schalter('',a,'aktiv',zeichne),
   el('div',{class:'k-aktionen'},[
    knopf('▲','nach oben',()=>schiebe(i,-1),i===0),
    knopf('▼','nach unten',()=>schiebe(i,1),i===n-1),
    knopf('✕','löschen',()=>loeschen(i))
   ])
  ]);
  kopf.onclick=()=>{a._offen=!a._offen;k.classList.toggle('offen',a._offen);};
  k.appendChild(kopf);

  const body=el('div',{class:'k-body'});
  const g=el('div',{class:'k-grid'},[
   feld('Bezeichnung',a,'name',30,'z.B. PV-Leistung',()=>titel.textContent=a.name||'(ohne Namen)'),
   auswahl('Typ',a,'typ',TYPEN)
  ]);
  if(a.typ===0){
   const neuerUntertitel=()=>unter.textContent=untertitel(a);
   g.appendChild(feld('Topic 1 → {1}',a,'topic1',100,'z.B. heizung/aussentemp',neuerUntertitel));
   g.appendChild(feld('Topic 2 → {2} (optional)',a,'topic2',100,'',neuerUntertitel));
  }
  g.appendChild(vorlageFeld(a));
  if(a.typ===0||a.typ===3||a.typ===4)g.appendChild(auswahl('Format',a,'format',FORMATE));
  body.appendChild(g);

  const o=el('div',{class:'k-opts'});
  if(a.typ===0||a.typ===3||a.typ===4)o.appendChild(schalter('Betrag (ohne Minus)',a,'betrag'));
  o.appendChild(schalter('Lauftext',a,'lauftext'));
  body.appendChild(o);

  const v=el('div',{class:'k-vorschau'},['Vorschau',el('div',{class:'led',id:'vs'+i,text:vorschauText(a)})]);
  if(a.typ===0)v.appendChild(el('span',{id:'roh'+i,text:roh(a)}));
  body.appendChild(v);
  k.appendChild(body);
  L.appendChild(k);
 });
 if(!n)L.appendChild(el('div',{class:'card leer',text:'Noch keine Anzeigen – mit „＋ Neue Anzeige“ loslegen.'}));
}

function alle(offen){d.anzeigen.forEach(a=>a._offen=offen);zeichne();}
function schiebe(i,r){
 const j=i+r;if(j<0||j>=d.anzeigen.length)return;
 [d.anzeigen[i],d.anzeigen[j]]=[d.anzeigen[j],d.anzeigen[i]];
 markiere();zeichne();
}
function loeschen(i){
 if(!confirm('Anzeige "'+(d.anzeigen[i].name||('Nr. '+(i+1)))+'" löschen?'))return;
 d.anzeigen.splice(i,1);markiere();zeichne();
}
function neu(){
 if(d.anzeigen.length>=d.max){alert('Maximal '+d.max+' Anzeigen möglich');return;}
 d.anzeigen.push({aktiv:true,typ:0,name:'',topic1:'',topic2:'',vorlage:'',format:0,betrag:false,lauftext:false,_offen:true});
 markiere();zeichne();
 const karten=document.querySelectorAll('.karte');
 const letzte=karten[karten.length-1];
 letzte.scrollIntoView({behavior:'smooth',block:'center'});
 letzte.querySelector('input[type=text]').focus();
}
function status(n){
 const s=$('mqttStatus');
 s.textContent=n.mqttVerbunden?'MQTT verbunden':'MQTT getrennt';
 s.className='pill '+(n.mqttVerbunden?'ok':'err');
 $('aktuell').textContent=n.aktuell||' ';
}

async function laden(){
 const offen=new Set(d?d.anzeigen.filter(a=>a._offen).map(a=>a.name+'|'+a.topic1):[]);
 try{const r=await fetch('/api/konfig');d=await r.json();}
 catch(e){meldung('Laden fehlgeschlagen',false);return;}
 d.anzeigen.forEach(a=>a._offen=offen.has(a.name+'|'+a.topic1));
 $('version').textContent='v'+d.version;
 $('mqttServer').value=d.mqtt.server;
 $('mqttPort').value=d.mqtt.port;
 $('helligkeit').value=d.helligkeit;
 $('wechselzeit').value=d.wechselzeit;
 $('scrollSpeed').value=d.scrollSpeed;
 status(d);zeichne();geaendert=false;
}

async function speichern(){
 const body={
  mqtt:{server:$('mqttServer').value.trim(),port:parseInt($('mqttPort').value)||1883},
  helligkeit:parseInt($('helligkeit').value),
  wechselzeit:parseInt($('wechselzeit').value),
  scrollSpeed:parseInt($('scrollSpeed').value),
  anzeigen:d.anzeigen.map(a=>({aktiv:a.aktiv,typ:a.typ,name:a.name,topic1:a.topic1,topic2:a.topic2,
   vorlage:a.vorlage,format:a.format,betrag:a.betrag,lauftext:a.lauftext}))
 };
 meldung('Speichere …',true);
 try{
  const r=await fetch('/api/konfig',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
  const j=await r.json();
  if(j.ok){await laden();meldung('✓ Gespeichert',true);setTimeout(()=>{if(!geaendert)meldung('',true);},3000);}
  else meldung('Fehler: '+j.fehler,false);
 }catch(e){meldung('Speichern fehlgeschlagen',false);}
}

async function standard(){
 if(!confirm('Alle Anzeigen auf die ursprünglichen Standardwerte zurücksetzen?'))return;
 try{
  await fetch('/api/standard',{method:'POST'});
  await laden();meldung('✓ Standard wiederhergestellt',true);
 }catch(e){meldung('Zurücksetzen fehlgeschlagen',false);}
}

['mqttServer','mqttPort','helligkeit','wechselzeit','scrollSpeed'].forEach(id=>$(id).oninput=markiere);

// Live-Werte regelmäßig holen. Eingaben werden dabei nie überschrieben.
setInterval(async()=>{
 if(!d)return;
 try{
  const r=await fetch('/api/konfig');const n=await r.json();
  status(n);
  if(geaendert||n.anzeigen.length!==d.anzeigen.length)return;
  n.anzeigen.forEach((a,i)=>{
   const x=d.anzeigen[i];x.vorschau=a.vorschau;x.wert1=a.wert1;x.wert2=a.wert2;
   ['vs','vk'].forEach(p=>{const v=$(p+i);if(v)v.textContent=a.vorschau;});
   const ro=$('roh'+i);if(ro)ro.textContent=roh(x);
  });
 }catch(e){}
},3000);

window.onbeforeunload=()=>geaendert?'Ungespeicherte Änderungen':undefined;
laden();
</script>
</body></html>
)rawliteral";

#endif
