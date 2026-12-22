#pragma once
static const char PAGE[] PROGMEM = R"LUMI(<!doctype html>
<html lang="en"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0c0c11"><title>LumiStrip · Light controller</title>
<style>
*{box-sizing:border-box} :root{color-scheme:dark;--bg:#0c0c11;--card:#16161e;--edge:#2b2b35;--muted:#acacbf;--purple:#b9a3ff;--a:#c3b2ff}
body{background:var(--bg);color:#f8f7ff;margin:0;font:16px/1.45 "Inter","Segoe UI",Arial,sans-serif;-webkit-font-smoothing:antialiased}
button,input,select{font:inherit;color:inherit} button{display:inline-flex;align-items:center;justify-content:center;gap:9px;border:1px solid transparent;cursor:pointer;background:#272732;border-radius:14px;padding:12px 17px;font-weight:600;transition:filter .18s,transform .14s;touch-action:manipulation}
button:hover{filter:brightness(1.16)}button:active{transform:scale(.976)}button:disabled{cursor:auto;opacity:.5}button:focus-visible,input:focus-visible,select:focus-visible{outline:3px solid #bcabff;outline-offset:3px}
svg{flex:none;display:inline-block;width:21px;height:21px;vertical-align:middle;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linejoin:round;stroke-linecap:round}
[hidden]{display:none!important}h1,h2,h3,p{margin:0}p{color:var(--muted);line-height:1.52}a{color:#cbbbff;overflow-wrap:anywhere}
.wrap{max-width:1150px;padding:0 34px 38px;margin:auto}
header,.row,.brand,.actions,.line,.value,.tab,.picked{display:flex;align-items:center}
header,.row,.line{justify-content:space-between}
header{height:103px;gap:10px;margin-bottom:16px}
.brand{font-size:25px;letter-spacing:-1px;gap:11px;font-weight:700}.logo{width:36px;height:36px;stroke:none}
.actions{gap:12px}.status{color:#c1c0cd;font-weight:500;display:flex;align-items:center;gap:8px;font-size:14px;margin-right:8px}
.status:before{content:"";background:#aaa7bd;width:7px;height:7px;border-radius:50%}.status.live:before{background:#56dfb0;box-shadow:0 0 10px #56dfb04f}
.small,.gear{border-radius:24px;height:44px;font-size:14px;background:#202029;border:1px solid #363641}
.gear{width:44px;padding:0}.small{background:#e5deff;color:#211c31;padding:0 19px;border:0}.small svg{width:18px}
main{display:grid;grid-template-columns:1fr 1fr;align-items:stretch;gap:30px}
.panel{border-radius:26px;background:var(--card);border:1px solid var(--edge);overflow:hidden;isolation:isolate;position:relative;display:flex;flex-direction:column}
.stage{min-height:335px;flex:1;position:relative;background:#111119;overflow:hidden}
#strip{width:100%;height:100%;position:absolute;inset:0}
.stripTitle{position:absolute;left:30px;top:27px;right:28px}
#label{font-size:14px;color:#c5c2d4;font-weight:500;margin-bottom:2px}
h1{font-size:34px;letter-spacing:-1.3px;line-height:1.15;font-weight:630}
#switch{border-radius:50%;width:54px;height:54px;padding:0;color:#ddddec;background:#2e2b3e;border:1px solid #ffffff18}
#switch[aria-pressed=true]{background:#f5f2ff;color:#171124;box-shadow:0 0 24px #bfabff25}#switch svg{width:25px;height:25px;stroke-width:2.2}
.sliders{padding:24px 30px 27px;background:#191921;display:grid;gap:23px;border-top:1px solid var(--edge)}
.line{font-weight:500;gap:10px}.line label{display:flex;align-items:center;gap:10px}
.line svg{color:#bebccc}.value{font-size:15px;color:#d4c8ff;font-weight:600;font-variant-numeric:tabular-nums}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:22px;background:transparent;cursor:pointer;margin:9px 0 0;display:block}
input[type=range]::-webkit-slider-runnable-track{height:7px;border-radius:5px;background:linear-gradient(90deg,#8162f5 0%,#c7acff var(--v),#383844 var(--v))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:18px;height:18px;background:white;border-radius:50%;margin-top:-5.5px;box-shadow:0 1px 6px #09081280}
input[type=range]::-moz-range-track{height:7px;background:#383844;border-radius:5px}input[type=range]::-moz-range-progress{background:#b195ff;height:7px;border-radius:5px}input[type=range]::-moz-range-thumb{background:#fff;width:18px;height:18px;border:0;border-radius:50%}
#speedWrap.disabled{opacity:.42}
nav{border:1px solid var(--edge);background:var(--card);padding:5px;display:grid;grid-template-columns:repeat(3,1fr);border-radius:18px;margin-bottom:20px;gap:3px}
.tab{background:transparent;color:#b0afbf;padding:11px 5px;font-weight:550;font-size:16px;border-radius:13px}.tab[aria-pressed=true]{color:#171328;background:var(--a)}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:14px}
.tile{border:0;position:relative;isolation:isolate;border-radius:18px;overflow:hidden;background:#191921;height:clamp(122px,15.2vh,152px);justify-content:flex-start;align-items:flex-end;padding:0 18px 14px;text-shadow:0 1px 6px #0006;font-size:18px;letter-spacing:-.3px;text-align:left}
.tile canvas{position:absolute;inset:0;width:100%;height:100%;z-index:-1}
.tile:after{content:"";position:absolute;inset:0;border:1px solid #ffffff12;border-radius:inherit;pointer-events:none}
.tile[aria-pressed=true]:after{border:2px solid white;box-shadow:inset 0 0 0 2px #130e1e66}.picked{position:absolute;right:13px;top:13px;border-radius:50%;background:white;color:#171220;width:23px;height:23px;justify-content:center;display:none}
.picked svg{width:16px;height:16px;stroke-width:3}.tile[aria-pressed=true] .picked{display:flex}
#custom{margin-top:16px;width:100%;background:#191921;border:1px solid var(--edge);border-radius:17px;min-height:65px;justify-content:flex-start;gap:13px;font-size:16px}
.wheel{display:inline-block;width:30px;height:30px;border-radius:50%;background:conic-gradient(#ff869b,#ffce61,#89eb86,#3bdfee,#6a7fff,#bd75ff,#ff869b);box-shadow:inset 0 0 0 1px #ffffff33}
#custom[aria-pressed=true]{border-color:var(--a)}#swatch{width:28px;height:28px;border:1px solid #ffffff45;border-radius:9px;margin-left:auto}
.box,dialog{border:1px solid #383843;border-radius:23px;padding:25px;background:#191920;color:#fafafa}
dialog{max-width:min(430px,94vw);max-height:90dvh}dialog::backdrop{background:#050509bc;backdrop-filter:blur(6px)}
dialog h2,.box h2{font-size:24px;letter-spacing:-.6px}.stack{display:grid;gap:17px}
.x{background:#2a2a35;border-radius:50%;height:36px;width:36px;padding:0}.x svg{width:18px}
.primary{background:var(--a);color:#191625}.full{width:100%}.field{display:grid;gap:6px}input:not([type=range],[type=checkbox]),select{padding:11px;width:100%;border-radius:12px;border:1px solid #424251;background:#111118}select{appearance:none;padding-right:34px;background:#111118 url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='16' height='16'%3E%3Cpath d='M3 6l5 5 5-5' stroke='white' fill='none' stroke-width='2'/%3E%3C/svg%3E") no-repeat right 14px center}
input[type=checkbox]{accent-color:var(--a);width:18px;height:18px;vertical-align:middle}
#color{height:80px;cursor:pointer}.swatches{display:flex;gap:10px;flex-wrap:wrap}.swatches button{border-radius:100%;height:36px;width:36px;padding:0;border:2px solid #ffffff3b}
#notice{position:fixed;bottom:20px;left:50%;transform:translateX(-50%);background:#ece8ff;color:#231d35;border-radius:16px;padding:13px 20px;max-width:92vw;width:max-content;z-index:8;box-shadow:0 10px 24px #0006}
#meter{height:65px;display:flex;gap:4px;align-items:center}#meter i{flex:1;height:100%;border-radius:4px;transition:opacity .08s}
.modes{display:flex;gap:10px}.modes button{flex:1;padding:13px 8px}.modes button[aria-pressed=true]{border-color:var(--a);color:#e2d7ff;background:#372e4b}
#hit{width:100%;height:152px;font-size:24px;flex-direction:column;background:linear-gradient(145deg,#544095,#3b2a55);touch-action:none;user-select:none;-webkit-user-select:none}
#hit svg{width:38px;height:38px}#hit.go{color:#0a3427;background:#5ae0af}#hit.wait{background:#522830}#score{font-weight:600;color:var(--a)}.hint{font-size:14px}.info{background:#24242f;padding:16px;border-radius:15px}.info p{margin-top:6px}
#pairErr,#joinErr{color:#ffac9a}.ip{color:#d5c8ff;overflow-wrap:anywhere}#onboard{margin-bottom:22px;background:#271f3d;border-color:#594981}
@media(min-width:1400px){.wrap{padding-top:2.5vh}}
@media(max-width:900px){.wrap{padding:0 23px 33px}main{gap:18px}.grid{gap:11px}.stage{min-height:288px}.stripTitle{left:22px;right:22px}.tile{height:122px}.sliders{padding:22px}.tile{padding:0 13px 12px}}
@media(max-width:735px){.wrap{padding:0 16px 26px;max-width:550px}header{height:76px;margin:0}.brand{font-size:21px;gap:7px}.logo{width:29px;height:29px}.actions{gap:8px}.small,.gear{height:38px}.small{font-size:14px;padding:0 13px;gap:5px}.gear{width:38px}.status{display:none}.panel{border-radius:21px}main{grid-template-columns:1fr;gap:18px}.stripTitle{left:18px;right:18px;top:15px}h1{font-size:26px}#label{font-size:13px}#switch{width:43px;height:43px}#switch svg{width:22px}.stage{min-height:0;height:clamp(206px,58vw,264px);flex:auto}.sliders{grid-template-columns:1fr 1fr;padding:15px 16px 14px;gap:20px}.line{font-size:14px;gap:5px}.line label{gap:6px}.line svg{width:17px}.value{font-size:14px}.tab{font-size:15px;gap:6px;padding:9px 4px}.tab svg{width:18px}nav{margin-bottom:15px;border-radius:16px}.tile{height:clamp(97px,27.5vw,128px);border-radius:15px;font-size:16px}.grid{gap:11px}.box,dialog{padding:18px}#custom{min-height:56px;margin-top:12px}.picked{right:10px;top:10px;width:20px;height:20px}.stack{gap:14px}#hit{height:122px}.panel:has(+section #sword:not([hidden])) .sliders{display:none}}
@media(max-width:355px){.small svg,.line svg{display:none}.wrap{padding-left:10px;padding-right:10px}}
</style></head>
<body><div class="wrap">
<header><div class="brand"><svg class="logo" viewBox="0 0 36 36" aria-hidden="true"><g transform="rotate(27 18 18)"><rect fill="#b099ff" x="3" y="10" width="8" height="23" rx="4"/><rect fill="#eb99f1" x="14" y="2" width="8" height="32" rx="4"/><rect fill="#ffab8d" x="25" y="3" width="8" height="23" rx="4"/></g></svg>LumiStrip</div>
<div class="actions"><span class="status" id="status">Preview mode</span><button class="small" id="connect"><span data-i="link"></span><span id="linkText">Connect</span></button><button class="gear" id="settings" aria-label="Strip settings" data-i="gear"></button></div></header>
<section class="box row" id="onboard" hidden><b>Set up home Wi-Fi</b><button class="primary" id="joinBtn">Set up</button></section>
<main>
<section class="panel" aria-label="Light controls">
<div class="stage"><canvas id="strip" aria-label="Animated strip preview"></canvas>
<div class="row stripTitle"><div><p id="label">Active mood</p><h1 id="title">Sunset</h1></div><button id="switch" aria-label="Power" aria-pressed="true" data-i="power"></button></div>
</div>
<div class="sliders">
<div><div class="line"><label for="bright"><span data-i="sun"></span>Brightness</label><output class="value" id="brightOut"></output></div><input id="bright" type="range" min="0" max="100"></div>
<div id="speedWrap"><div class="line"><label for="speed"><span data-i="speed"></span>Speed</label><output class="value" id="speedOut"></output></div><input id="speed" type="range" min="0" max="100"></div>
</div></section>
<section>
<nav aria-label="Controls">
<button class="tab" data-tab="moods" aria-pressed="true"><span data-i="mood"></span>Moods</button>
<button class="tab" data-tab="music"><span data-i="music"></span>Music</button>
<button class="tab" data-tab="sword"><span data-i="sword"></span>Sword</button>
</nav>
<div id="moods"><div id="tiles" class="grid"></div><button id="custom"><span class="wheel"></span>Custom colour<span id="swatch"></span></button></div>
<div id="music" class="box stack" hidden>
<div class="row"><h2>Wi-Fi music</h2><span data-i="wifi"></span></div>
<p id="source">Play Spotify Desktop and open LumiVU on the same network.</p>
<div id="meter" aria-label="Volume meter"></div>
<div class="modes"><button id="vu">VU meter</button><button id="mirror">Mirror</button></div>
<p id="meterType">Green, amber and red follow the volume. The white dot holds the peak.</p>
<div class="info"><b>Windows setup</b><p class="hint">Open LumiVU.exe from the kit. Leave it running while Spotify plays on this PC. Pick a meter here. Adjust gain in LumiVU if the bar stays too low or too high.</p></div>
</div>
<div id="sword" class="box stack" hidden><div class="row"><h2>Quick draw</h2><span id="score">0 / 5 hits</span></div>
<p id="gameText" aria-live="polite">Swipe or tap for a slash. In a round, strike as soon as the strip turns green.</p>
<button id="hit"><span data-i="sword"></span><span id="signal">Slash</span></button>
<div class="modes"><button id="play" class="primary">Start round</button><button id="motion">Enable motion</button></div>
<p class="hint" id="motionHint">Use a small wrist tilt with a firm grip. Leave the strip mounted and the power cable still.</p></div>
</section></main></div>
<dialog id="pair"><div class="stack"><div class="row"><h2>Connect your strip</h2><button class="x" aria-label="Close" data-i="x"></button></div>
<p id="linkInfo">This page previews the lights. For Wi-Fi control, open the page served by your ESP32.</p>
<div class="info"><b>Home Wi-Fi</b><p>On the same network, open <a href="http://lumistrip.local/" target="_blank" rel="noopener">lumistrip.local</a> or use the IP shown in LumiVU.</p><p class="hint">First use? Join the LumiStrip-Setup hotspot and open <a href="http://192.168.4.1/" target="_blank" rel="noopener">192.168.4.1</a> to enter your home Wi-Fi details.</p></div>
<p id="btHow">For phone motion control, tap BOOT once on the running board. Connect over Bluetooth within 90 seconds using Chrome on Android. Music still runs over Wi-Fi.</p>
<button id="ble" class="primary">Connect Bluetooth</button><p hidden id="pairErr"></p></div></dialog>
<dialog id="setup"><form class="stack" id="configure"><div class="row"><h2>Strip settings</h2><button type="button" class="x" aria-label="Close" data-i="x"></button></div>
<p class="hint" id="configHint"></p>
<label class="field">Addressable groups<input type="number" id="count" min="1" max="300" required></label>
<p class="hint">Count driver ICs. With 60 LEDs per metre and three LEDs per IC, enter 20 per metre. If every LED has its own driver, enter 60 per metre.</p>
<label class="field">Colour order<select id="order"><option>RGB</option><option>GRB</option><option>BGR</option><option>RBG</option><option>GBR</option><option>BRG</option></select></label>
<label><input id="reverse" type="checkbox"> Reverse direction</label><button class="primary">Apply settings</button>
</form></dialog>
<dialog id="picker"><div class="stack"><div class="row"><h2>Custom colour</h2><button class="x" aria-label="Close" data-i="x"></button></div><label for="color">Choose a solid light or blade colour</label><input id="color" type="color"><div class="swatches" id="swatches"></div><button class="primary" id="applyColor">Use colour</button></div></dialog>
<dialog id="join"><form id="network" class="stack"><div class="row"><h2>Join home Wi-Fi</h2><button type="button" class="x" aria-label="Close" data-i="x"></button></div>
<p>Use a private 2.4 GHz network. The board saves these details locally and restarts.</p>
<label class="field">Wi-Fi name<input name="ssid" required maxlength="32" autocomplete="off" autocapitalize="none" spellcheck="false"></label>
<label class="field">Password<input type="password" name="key" required minlength="8" maxlength="63" autocomplete="new-password"></label>
<button class="primary" id="joinGo">Save and restart</button><p hidden id="joinErr"></p></form></dialog>
<div id="notice" role="status" hidden></div>
<script>
'use strict';
const $=id=>document.getElementById(id);
const icons={
link:'M9 15l6-6M10 7l2-2a5 5 0 0 1 7 7l-2 2M14 17l-2 2a5 5 0 0 1-7-7l2-2',
power:'M12 2v9M6.3 5.8a9 9 0 1 0 11.4 0',
gear:'M9 4l1-2h4l1 2 2 1 2-.2 2 3.4-1.5 2v3.6l1.5 2-2 3.4-2-.2-2 1-1 2h-4l-1-2-2-1-2 .2-2-3.4 1.5-2v-3.6l-1.5-2 2-3.4 2 .2z M15.4 12a3.4 3.4 0 1 1-6.8 0 3.4 3.4 0 0 1 6.8 0',
sun:'M17 12a5 5 0 1 1-10 0 5 5 0 0 1 10 0M12 1.5v2M12 20.5v2M1.5 12h2M20.5 12h2M4.5 4.5 6 6m12 12 1.5 1.5M4.5 19.5 6 18M18 6l1.5-1.5',
speed:'M3 18a10 10 0 1 1 18 0H3M12 14l5-6M5 11h1M12 5v1M18 13h1M8 7l.8.8',
mood:'M10 4H4v6h6zM20 4h-6v6h6zM10 14H4v6h6zM20 14h-6v6h6z',
music:'M3 10v4M7.5 6v12M12 2v20M16.5 7v10M21 9v6',
sword:'M7 14 17 3l4-.5-.5 4L10 17M4 12l8 8M7 17l-4 4M15 9l5-5',
wifi:'M2 8a16 16 0 0 1 20 0M5 12a11 11 0 0 1 14 0M8 16a6 6 0 0 1 8 0M12 20h.01',
check:'M5 12l4.5 4.5L19 7',x:'M6 6l12 12M18 6 6 18'};
const icon=n=>'<svg viewBox="0 0 24 24" aria-hidden="true"><path d="'+icons[n]+'"/></svg>';
document.querySelectorAll('[data-i]').forEach(b=>b.innerHTML=icon(b.dataset.i));
const names=['Sunset','Aurora','Ocean','Ember','Moonlight','Daylight','Custom colour','VU meter','Mirror','Quick draw'];
const pal=[['#6922ff','#ff326c','#ff941b'],['#153eff','#00efac','#8744ff'],['#0822ad','#008aff','#2df5ff'],['#920600','#f42b02','#ffae23'],['#231082','#7252ff','#82aaff'],['#ff7523','#ffb951','#ffe7b7']];
const toRGB=h=>h.slice(1).match(/../g).map(c=>parseInt(c,16)), rgb=a=>'rgb('+a.join(',')+')',hex=x=>x.toString(16).padStart(2,'0');
const sat=x=>Math.min(1,Math.max(0,x)),mix=(a,b,x)=>a.map((c,i)=>Math.round(c+(b[i]-c)*sat(x)));
let s=[1,0,68,42,1,20,0,0,161,98,255,0],level=0,peak=0,live=false;
const ramps=pal.map(a=>a.map(toRGB));
function palette(m,x){let [a,b,c]=ramps[m];return x<.5?mix(a,b,x*2):mix(b,c,x*2-1)}
// Original little landscape illustrations are drawn once and stored by the canvas.
function landscape(canvas,k){
  const g=canvas.getContext('2d');canvas.width=600;canvas.height=320;g.scale(2,2);
  let seed=100+k;function rand(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/4294967296}
  function grad(y,end,cs){let f=g.createLinearGradient(0,y,0,end);cs.forEach((c,i)=>f.addColorStop(i/(cs.length-1),c));return f}
  function rect(x,y,w,h,c){g.fillStyle=c;g.fillRect(x,y,w,h)}
  function circle(x,y,r,c){g.fillStyle=c;g.beginPath();g.arc(x,y,r,0,Math.PI*2);g.fill()}
  function glow(x,y,r,c){let f=g.createRadialGradient(x,y,0,x,y,r);f.addColorStop(0,c);f.addColorStop(1,'#00000000');rect(x-r,y-r,2*r,2*r,f)}
  function shape(d,c){g.fillStyle=c;g.fill(new Path2D(d))}
  function ridge(y,h,c,offset=0,trees=0){
    let pts=[],noise=0;
    for(let i=0;i<=300;i+=2){
      noise=.8*noise+rand()*2-1;
      let a=i/300, j=y+h*(.52*Math.sin(9*a+offset)+.26*Math.cos(24*a+offset)+.19*Math.sin(39*a+2*offset))+noise*h*.09;
      pts.push([i,j]);if(trees)pine(i,j+2,(rand()*.86+.2)*trees,c);
    }
    g.fillStyle=c;g.beginPath();g.moveTo(0,165);pts.forEach(([x,y])=>g.lineTo(x,y));g.lineTo(300,165);g.fill()
  }
  function pine(x,y,h,c){
    g.fillStyle=c;g.beginPath();g.moveTo(x,y-h);
    for(let side of [-1,1]){g.moveTo(x,y-h);for(let i=1;i<=6;i++){let w=h*(.018+i*.02)*side;g.lineTo(x+w,y-h+i*h*.16);g.lineTo(x+w*.45,y-h+(i-.4)*h*.16)}g.lineTo(x,y);g.closePath()}g.fill()
  }
  const skies=[['#5a2c9b','#ed536e','#ffa55a','#fe7248'],['#05143d','#12486d','#3cadb2','#4b3690'],['#07408f','#0fa6e0','#7de7e5','#046995'],['#410e2c','#a9291b','#f75219','#f88723'],['#100a41','#382681','#9061e4','#b275df'],['#f18c45','#f9be64','#ffe59d','#ffcd70']];
  rect(0,0,300,145,grad(0,119,skies[k]));
  if([1,4,0].includes(k))for(let i=0;i<95;i++)circle(rand()*300,rand()*85,rand()*.83,'#ffffff95');
  if(k===0){
    glow(189,77,99,'#ffae30e6');circle(189,74,29,'#ffecaf');
    for(let i=0;i<36;i++)rect(110+rand()*150,61+rand()*26,rand()*29,.7,'#ffac7266');
    ridge(91,15,'#d54961',1);ridge(103,19,'#982d59',3);
    rect(0,103,300,60,grad(103,162,['#fc8673','#943674','#5e234d']));
    for(let i=0;i<95;i++)rect(170+rand()*34,104+rand()*35,rand()*13,.85,'#ffd39490');
    shape('M0 77Q43 80 85 108L160 125L86 135L0 137Z M300 86Q249 103 237 111L213 115L300 119Z','#5f2256');
    shape('M0 96Q64 131 155 143L265 139L300 114V160H0Z','#28163a');
    for(let i=0;i<28;i++)pine(rand()*76,138,rand()*51,'#261536');
  }
  if(k===1){
    for(let n=0;n<3;n++)for(let i=0;i<330;i++){
      let y=31+n*13+15*Math.sin(i*.021+n*.8)-i*.048,h=45+22*Math.cos(i*.03);
      g.save();g.translate(i,y);g.transform(1,0,-.47,1,0,0);
      rect(0,-h,1.6,h,grad(-h,0,['#17efad00','#04fba32c',n===2?'#36edd28a':'#61ffae64']));g.restore()
    }
    ridge(88,30,'#225481',4);ridge(97,24,'#132c58',1);rect(0,104,300,57,grad(104,160,['#58cbb9','#214169','#272551']));
    for(let i=0;i<120;i++)rect(rand()*300,105+rand()*44,rand()*24,1,'#63f4c54d');
    shape('M0 100L65 107L124 123L0 151ZM300 91L215 116L300 118Z','#111a39');
    for(let i=0;i<55;i++){let x=rand()*98;pine(x,129,rand()*41+16,'#09112a');pine(300-x*.45,124,rand()*54,'#061634')}
    ridge(149,9,'#080f2b',2,9)
  }
  if(k===2){
    glow(85,47,95,'#8af4faaa');
    for(let i=0;i<36;i++){let x=rand()*300,y=20+rand()*32;rect(x,y,rand()*31,1,'#f4ffff38')}
    for(let j=0;j<4;j++){let x=83+rand()*46,y=25+rand()*25;g.beginPath();g.moveTo(x-5,y);g.lineTo(x,y+2);g.lineTo(x+5,y-1);g.strokeStyle='#123e6c';g.stroke()}
    ridge(73,9,'#2b7eb9',.5);rect(0,76,300,84,grad(76,160,['#37cbd7','#039ccc','#033384']));
    for(let j=0;j<110;j++)rect(rand()*300,76+rand()*22,rand()*24,1,'#aeffff9a');
    shape('M0 102 Q56 73 120 94 C187 119 193 23 269 56 Q215 56 235 94L300 98V160H0Z',grad(50,134,['#c1ffff','#15d2e8','#0062ae','#041957']));
    shape('M94 99 C176 127 218 12 267 56 Q225 48 209 93 Q217 68 192 77 Q167 95 140 101 Z','#c2ffffad');
    shape('M0 87 Q62 124 122 113 T222 103 Q257 110 300 79V160H0Z',grad(88,160,['#30cfe8','#0074cb','#011349']));
    shape('M0 129Q45 100 136 127T300 103V160H0Z','#043b8f');
    for(let i=0;i<136;i++)circle(215+rand()*56,50+rand()*19-8*Math.sin(i),rand()*1.3,'#f0ffffaa')
  }
  if(k===3){
    glow(158,74,117,'#ff7511ae');ridge(80,23,'#a5291c',3);ridge(101,20,'#63142a',2,13);ridge(117,9,'#391025',1,24);
    for(let j=0;j<25;j++){pine(j*4,135,rand()*65+27,'#240d21');pine(300-j*3,136,rand()*76+32,'#250d20')}
    rect(0,127,300,33,'#230b1d');glow(163,102,88,'#ff5e03e6');
    shape('M145 112Q125 89 149 67Q141 86 157 84 Q145 54 176 31Q163 60 183 73Q192 83 192 65Q207 91 182 113Z','#ff7018');
    shape('M151 113 Q139 98 157 84Q150 97 165 97Q159 82 173 62Q169 81 184 88Q194 105 177 114Z','#ffc345');
    shape('M157 112 Q154 103 170 89 Q169 99 178 112Z','#fff3a0');
    shape('M129 103L203 118L196 126L126 112ZM139 118L191 104L198 111L140 127Z','#431121');
    for(let i=0;i<43;i++)circle(111+rand()*93,16+rand()*78,rand()*1.3,'#ffba48')
  }
  if(k===4){
    glow(199,46,63,'#938aff81');circle(199,46,22,'#f8eaff');
    g.save();g.globalCompositeOperation='source-atop';circle(208,38,20,'#453191');g.restore();
    ridge(87,26,'#5745b2',3);ridge(107,26,'#332373',1.9,8);ridge(130,20,'#1d164a',.3,21);
    for(let i=0;i<18;i++)pine(300-rand()*64,151,rand()*76+30,'#100e2d');
    ridge(152,12,'#0c0b20',3,10);
  }
  if(k===5){
    glow(112,55,95,'#fff293b8');circle(112,55,26,'#fffbd8');
    shape('M0 84Q51 43 137 77T300 60V160H0Z','#ed9d48');
    shape('M0 67Q65 120 171 82T300 73V160H0Z','#ffc56c');
    shape('M0 124Q61 96 134 98T300 83V160H0Z','#d67737');
    shape('M0 92Q44 87 150 127Q225 149 300 96V160H0Z','#aa5029');
    shape('M0 135Q116 146 180 120T300 106V160H0Z','#773427');
    for(let i=0;i<16;i++)rect(rand()*300,rand()*37+8,rand()*46,.9,'#fff7cf65')
  }
  rect(0,0,300,160,grad(74,160,['#07051600','#08061724','#070519af']));
  let im=g.getImageData(0,0,600,320);for(let i=0;i<im.data.length;i+=4){let n=rand()*10-5;for(let j=0;j<3;j++)im.data[i+j]+=n}g.putImageData(im,0,0)
}
for(let i=0;i<6;i++){
  let b=document.createElement('button');b.className='tile';b.innerHTML='<canvas aria-hidden="true"></canvas>'+names[i]+'<span class="picked">'+icon('check')+'</span>';b.onclick=()=>choose(i);$('tiles').appendChild(b);landscape(b.firstChild,i)
}
// Render a continuous flexible ribbon. Equal arc-length sampling keeps chip spacing even.
const view=$('strip'),g=view.getContext('2d'), paths=[
  [[1.12,.21],[.82,.29],[.12,.28],[.17,.48]],
  [[.17,.48],[.205,.625],[.84,.425],[.85,.615]],
  [[.85,.615],[.863,.76],[.49,.75],[-.09,.94]] ];
let w,h,dpr,curve=[],lamps=[];
function resize(){
  w=view.clientWidth;h=view.clientHeight;dpr=Math.min(devicePixelRatio||1,2);
  view.width=w*dpr;view.height=h*dpr;g.setTransform(dpr,0,0,dpr,0,0);
  curve=[];lamps=[];let dist=0,last;
  for(let seg of paths)for(let j=0;j<=220;j++){
    let t=j/220,k=1-t,u=[k*k*k,3*k*k*t,3*k*t*t,t*t*t];
    let x=w*seg.reduce((v,p,i)=>v+p[0]*u[i],0),y=h*seg.reduce((v,p,i)=>v+p[1]*u[i],0); if(h<294)y=.88*y+.10*h;
    if(last)dist+=Math.hypot(x-last.x,y-last.y);
    let point={x,y,dist};curve.push(point);
    last=curve[curve.length-1];
  }
  lamps=[];let at=0;
  for(let p of curve){p.t=p.dist/dist;if(p.dist>=at){lamps.push(p);at+=w*.051}}
}
new ResizeObserver(resize).observe(view);resize();
let phase=0,prev=0,action=0,when=0,currentTab='moods',game='idle',round=0,hits=0,timeoutId,goAt=0;
function pixel(t,now){
  if(!s[4]||s[2]==0)return [9,10,18];
  let m=s[1],n=s[5]+256*s[6],x=n>1?Math.round(t*(n-1))/(n-1):.5;
  if(s[11])x=1-x;
  if(m<6){
    let j=x+.14*Math.sin(phase+4*x);
    if(m===3)j=.49+.3*Math.sin(5*phase+13*x)+.2*Math.sin(11*phase-32*x);
    if(m===5)j=.67;
    let c=palette(m,sat(j));return m===4?mix([0,0,0],c,.6+.2*Math.sin(phase)):c
  }
  if(m===7||m===8){
    if(!live&&connected)return mix([0,0,0],palette(1,x),.15);
    let u=m===7?x:Math.abs(x*2-1);
    if(peak>.03 && Math.abs(peak-u)<.023)return [255,255,255];
    return u<=level&&level>.01?(m===7?(u<.6?[0,238,131]:u<.84?[255,171,19]:[255,29,60]):palette(1,u)):[12,14,23]
  }
  let c=s.slice(8,11);
  if(m===9){
    let age=(now-when)*.001;
    if(action===1)return [78,5,3];if(action===2)return [10,255,130];
    if(action===5)return mix([255,14,3],c,age*2);
    if(action===3||action===4)return mix(c,action===4?[60,255,160]:[255,255,255],1-Math.abs(x-age*3+.2)*4)
  }
  return c
}
function draw(now){
 requestAnimationFrame(draw);
 if(now-prev<38 || !w)return;
 phase+=Math.min(80,now-prev)*s[3]*.000022;prev=now;
 if(!connected && (s[1]===7||s[1]===8||currentTab==='music'))level=.16+.69*Math.pow(Math.abs(Math.sin(now*.0055)),5)+.11*Math.sin(now*.017);
 peak=Math.max(peak-.028,level);
 if(currentTab==='music')meterView();
 const amp=s[4]&&s[2] ? .25+.75*Math.sqrt(s[2]/100):0;
 const thick=w*.032;
 g.fillStyle='#101018';g.fillRect(0,0,w,h);
 let light=lamps.map(p=>pixel(p.t,now));
 function glow(p,r,c,a,core){
   const f=g.createRadialGradient(p.x,p.y,0,p.x,p.y,r);
   f.addColorStop(0,'rgba('+c.join(',')+','+a+')');
   f.addColorStop(core||.38,'rgba('+c.join(',')+','+a*.39+')');
   f.addColorStop(1,'rgba('+c.join(',')+',0)');g.fillStyle=f;g.fillRect(p.x-r,p.y-r,r*2,r*2)
 }
 g.globalCompositeOperation='lighter';
 if(amp)lamps.forEach((p,i)=>{if(i%3===0)glow(p,w*.42,light[i],.24*amp)});
 g.globalCompositeOperation='source-over';
 function stroke(y,weight,c,first,end){
   g.beginPath();for(let j=first;j<=end;j++){let p=curve[j];g.lineTo(p.x,p.y+y)}
   g.lineWidth=weight;g.lineCap='round';g.lineJoin='round';g.strokeStyle=c;g.stroke()
 }
 {
   const a=0,b=curve.length-1;
   stroke(thick*.68,thick*1.08,'#060611',a,b);
   stroke(thick*.5,thick*1.06,'#353141',a,b);
   stroke(thick*.36,thick*1.14,'#17141f',a,b);
   stroke(0,thick*1.11,'#524958',a,b);
   stroke(0,thick,'#16141e',a,b);
   stroke(0,thick*.52,'#292433',a,b);
   g.globalCompositeOperation='lighter';
   for(let i=0;i<lamps.length;i++){
     let p=lamps[i];if(p.dist<curve[a].dist||p.dist>curve[b].dist)continue;
     let c=light[i];
     if(amp){glow(p,w*.134,c,.46*amp,.26);glow(p,w*.046,c,.88*amp,.20)}
     g.save();g.translate(p.x,p.y);let l=lamps[i-1]||p,r=lamps[i+1]||p;
     g.rotate(Math.atan2(r.y-l.y,r.x-l.x));
     g.fillStyle='#ffffff16';g.fillRect(-thick*.46,-thick*.4,thick*.92,thick*.8);
     g.fillStyle=rgb(mix([15,15,15],c,amp));g.fillRect(-thick*.39,-thick*.29,thick*.78,thick*.58);
     if(amp){g.fillStyle='rgba(255,244,239,'+amp*sat(Math.max(...c)/150)+')';
     g.fillRect(-thick*.30,-thick*.22,thick*.60,thick*.44)}
     g.restore()
   }
   g.globalCompositeOperation='source-over';
 }
}
// The installed page uses same-origin Wi-Fi. The private HTTPS version can also use BLE.
const onBoard=true;
const uuid=n=>'849da10'+n+'-e5af-40be-bc15-16420e27adb1';
let connected=false,device,command,statusChar,busy=false,pending=[],lastChange=0,toastTimer,failures=0,blockPoll=false;
function toast(m){$('notice').textContent=m;$('notice').hidden=false;clearTimeout(toastTimer);toastTimer=setTimeout(()=>$('notice').hidden=true,3700)}
function press(el,b){el.setAttribute('aria-pressed',!!b)}
function refresh(){
  let m=s[1];
  $('title').textContent=s[4]?names[m]:'Lights off';
  $('label').textContent=(connected?'':'Preview · ')+(m<6?'Mood':m===6?'Solid colour':m<9?'Wi-Fi music':'Sword');
  $('status').textContent=connected?(onBoard?'Wi-Fi connected':'Bluetooth connected'):'Preview mode';
  $('status').classList.toggle('live',connected);
  $('linkText').textContent=connected?(onBoard?'Wi-Fi':'Disconnect'):'Connect';
  $('linkInfo').textContent=onBoard?'This controller runs on your ESP32 at '+location.hostname+'.':'This page previews the lights. For Wi-Fi control, open the page served by your ESP32.';
  $('ble').hidden=$('btHow').hidden=onBoard;
  press($('switch'),s[4]);
  document.querySelectorAll('.tile').forEach((b,i)=>press(b,m===i));
  press($('custom'),m===6);press($('vu'),m===7);press($('mirror'),m===8);
  $('swatch').style.background=rgb(s.slice(8,11));
  for(let [id,v] of [['bright',s[2]],['speed',s[3]]]){
    $(id).value=v;$(id).style.setProperty('--v',v+'%');$(id+'Out').value=v+'%'
  }
  $('speed').disabled=m===5||m===6||m===7||m===8;
  $('speedWrap').classList.toggle('disabled',$('speed').disabled);
  $('source').textContent=connected?(live?'Receiving levels from LumiVU over Wi-Fi.':'Waiting for LumiVU on your Windows PC.'):'Demo levels · Connect your strip to see live music.';
  $('meterType').textContent=m===8?'A coloured bar expands from the centre with each pulse.':'Green, amber and red follow the volume. The white dot holds the peak.';
}
function lost(){
  connected=false;command=statusChar=null;pending.length=0;level=peak=0;live=false;
  if(device&&device.gatt.connected)device.gatt.disconnect();refresh();
  toast(onBoard?'Wi-Fi unavailable. Reconnecting…':'Disconnected. Controls now affect the preview.')
}
async function request(path,init={}){
  let ac=new AbortController(),id=setTimeout(()=>ac.abort(),3200);
  try{
    let r=await fetch(path,{...init,cache:'no-store',signal:ac.signal});
    if(!r.ok)throw Error('Controller rejected the request');return r
  }finally{clearTimeout(id)}
}
async function poll(){
 if(blockPoll||busy||pending.length||(!onBoard&&!statusChar)||performance.now()-lastChange<360)return;
 busy=true;let before=lastChange;
 try{
   let a=new Uint8Array(onBoard?await (await request('/state')).arrayBuffer():(await statusChar.readValue()).buffer);
   if(a.length!==14||a[0]!==1)throw Error('Unknown firmware');
   if(before===lastChange&&!pending.length){
     let first=!connected;connected=true;failures=0;s=Array.from(a.slice(0,12));live=!!a[13];level=a[12]/255;
     if(first && s[1]>=7 && s[1]<=8)tab('music');refresh();
   }
 }catch(e){if(++failures>=3 && connected)lost()}
 finally{busy=false;drain()}
}
function send(a){
  if(!connected){if(onBoard)toast('Waiting for the strip to reconnect.');return}
  const b=Uint8Array.from(a);lastChange=performance.now();
  if(b[0]===1 && pending.length && pending[pending.length-1][0]===1)pending.pop();
  pending.push(b);drain()
}
async function drain(){
  if(busy||!pending.length||!connected)return;
  busy=true;let b=pending.shift();
  try{
    if(onBoard)await request('/write',{method:'POST',headers:{'X-Lumi':'1','Content-Type':'text/plain'},body:Array.from(b,hex).join('')});
    else await command.writeValueWithResponse(b);
    failures=0;lastChange=performance.now()
  }catch(e){lost()}
  finally{busy=false;drain()}
}
$('connect').onclick=()=>{
  if(connected&&!onBoard){device.gatt.disconnect();return}
  $('pairErr').hidden=true;$('pair').showModal()
};
$('ble').onclick=async()=>{
  let msg=$('pairErr');msg.hidden=true;
  if(!navigator.bluetooth){msg.hidden=false;msg.textContent='This browser does not offer Web Bluetooth. Use the Wi-Fi address above or Chrome on Android.';return}
  try{
    $('ble').disabled=true;
    device=await navigator.bluetooth.requestDevice({filters:[{services:[uuid(0)]}],optionalServices:[uuid(0)]});
    let srv=await device.gatt.connect(),svc=await srv.getPrimaryService(uuid(0));
    command=await svc.getCharacteristic(uuid(1));statusChar=await svc.getCharacteristic(uuid(2));
    device.addEventListener('gattserverdisconnected',lost,{once:true});
    await poll();if(!connected)throw Error('No controller response');
    $('pair').close();toast('Connected to LumiStrip')
  }catch(e){
    if(device?.gatt?.connected)device.gatt.disconnect();
    msg.textContent='Could not connect. Tap BOOT after startup, stay nearby and select LumiStrip within 90 seconds.';msg.hidden=false
  }finally{$('ble').disabled=false}
};
document.querySelectorAll('.x').forEach(b=>b.onclick=()=>b.closest('dialog').close());
$('settings').onclick=()=>{
  $('count').value=s[5]+s[6]*256;$('order').selectedIndex=s[7];$('reverse').checked=!!s[11];
  $('configHint').textContent=(connected?'Applies to the connected strip.':'Preview settings only.')+' Brightness is capped at one third of full channel output.';$('setup').showModal()
};
$('configure').onsubmit=e=>{
  e.preventDefault();let n=+$('count').value;s[5]=n&255;s[6]=n>>8;s[7]=$('order').selectedIndex;s[11]=+$('reverse').checked;
  send(s);$('setup').close();toast(n+' groups · '+$('order').value+(s[11]?' · Reversed':''))
};
if(onBoard&&location.hostname==='192.168.4.1'){
  $('onboard').hidden=false;
  $('joinBtn').onclick=()=>$('join').showModal();
  $('network').onsubmit=async e=>{
    e.preventDefault();let btn=$('joinGo'),err=$('joinErr');btn.disabled=true;blockPoll=true;
    try{
      await request('/join',{method:'POST',headers:{'X-Lumi':'1'},body:new URLSearchParams(new FormData(e.target))});
      e.target.reset();e.target.innerHTML='<h2>Reconnect your phone</h2><p>Join your home Wi-Fi. Wait about 20 seconds, then open <a href="http://lumistrip.local/">lumistrip.local</a> or use the address in LumiVU.</p><p>If the hotspot returns, reconnect to it and check the network name and password.</p>'
    }catch(ex){btn.disabled=false;blockPoll=false;err.hidden=false;err.textContent='Could not save. Rejoin the LumiStrip-Setup hotspot and retry.'}
  };
}
function choose(m){
  if(m!==9 && game!=='idle')endGame();
  if(m!==s[1]){action=0;when=performance.now()}
  s[1]=m;s[4]=1;if(!s[2])s[2]=20;send(s);refresh()
}
$('switch').onclick=()=>{s[4]=+!s[4];if(!s[4])endGame();else if(!s[2])s[2]=20;send(s);refresh()};
for(const [id,n] of [['bright',2],['speed',3]])$(id).oninput=()=>{s[n]=+$(id).value;send(s);refresh()};
$('custom').onclick=()=>{$('color').value='#'+s.slice(8,11).map(hex).join('');$('picker').showModal()};
for(let col of ['#ff1515','#00ff00','#0051ff','#ffb361','#fff3e9','#c448ff','#15ffc9']){
  let b=document.createElement('button');b.style.background=col;b.setAttribute('aria-label',col);
  b.onclick=()=>$('color').value=col;$('swatches').append(b)
}
$('applyColor').onclick=()=>{s.splice(8,3,...toRGB($('color').value));choose(6);$('picker').close()};
function tab(t){
  if(currentTab==='sword'&&t!=='sword'){endGame();disableMotion()}
  currentTab=t;document.querySelectorAll('.tab').forEach(b=>{let on=b.dataset.tab===t;press(b,on);$(b.dataset.tab).hidden=!on});
  if(t==='sword' && s[1]!==9)choose(9)
}
document.querySelectorAll('.tab').forEach(b=>b.onclick=()=>tab(b.dataset.tab));
$('vu').onclick=()=>choose(7);$('mirror').onclick=()=>choose(8);
for(let i=0;i<30;i++)$('meter').appendChild(document.createElement('i'));
function meterView(){
  let mirror=s[1]===8;
  Array.from($('meter').children).forEach((bar,i)=>{
    let d=mirror?Math.abs(i-14.5)/15:i/30;
    bar.style.background=peak>.035&&Math.abs(peak-d)<.019?'white':mirror?rgb(palette(1,d)):d<.6?'#53e5ac':d<.84?'#ffbc50':'#ff587e';
    bar.style.opacity=level>d||peak>.035&&Math.abs(peak-d)<.019?'1':'.13'
  })
}
function cue(code){
  action=code;when=performance.now();if(s[1]===9)send([3,code]);
  $('hit').classList.toggle('go',code===2);$('hit').classList.toggle('wait',code===1)
}
function endGame(){
  clearTimeout(timeoutId);game='idle';$('signal').textContent='Slash';$('play').textContent='Start round';
  $('gameText').textContent='Swipe or tap for a slash. In a round, strike as soon as the strip turns green.';cue(0)
}
function attempt(){
  game='wait';round++;$('signal').textContent='Wait…';$('gameText').textContent='Strike '+round+' of 5. Wait for green.';cue(1);
  timeoutId=setTimeout(()=>{
    game='go';goAt=performance.now();$('signal').textContent='Strike now!';cue(2);timeoutId=setTimeout(()=>result(false,'Too slow'),1100)
  },950+Math.random()*1770)
}
function result(success,msg){
  clearTimeout(timeoutId);game='feedback';$('gameText').textContent=success?'Hit! Get ready for the next strike.':'Miss. Wait for green, then strike.';if(success)hits++;
  cue(success?4:5);$('score').textContent=hits+' / 5 hits';$('signal').textContent=msg;
  timeoutId=setTimeout(()=>{
    if(round<5)attempt();
    else{endGame();$('gameText').textContent='Round complete. You hit '+hits+' out of 5.'}
  },1050)
}
$('play').onclick=()=>{
  if(game!=='idle'){endGame();return}
  choose(9);hits=round=0;$('score').textContent='0 / 5 hits';$('play').textContent='End round';attempt()
};
function strike(){
  if(currentTab!=='sword'||game==='feedback')return;
  if(!s[4]||s[1]!==9)choose(9);
  if(game==='wait')result(false,'Too soon');
  else if(game==='go')result(true,Math.round(performance.now()-goAt)+' ms');
  else cue(3)
}
$('hit').onpointerdown=e=>{if(e.isPrimary)strike()};$('hit').onclick=e=>{if(!e.detail)strike()};
let motionOn=false,lastTilt=0;
function tilted(e){
  let r=e.rotationRate;if(!r)return;
  if(Math.max(Math.abs(r.beta||0),Math.abs(r.gamma||0))>125 && performance.now()-lastTilt>540){
    lastTilt=performance.now();strike()
  }
}
function disableMotion(){
  window.removeEventListener('devicemotion',tilted);motionOn=false;$('motion').textContent='Enable motion'
}
$('motion').onclick=async()=>{
  if(motionOn){disableMotion();return}
  if(!window.isSecureContext||!window.DeviceMotionEvent){
    $('motionHint').textContent='Use touch here. For wrist control, use the private HTTPS app in Android Chrome and connect over Bluetooth.';return
  }
  try{
    if(DeviceMotionEvent.requestPermission && await DeviceMotionEvent.requestPermission()!=='granted')throw Error();
    window.addEventListener('devicemotion',tilted);motionOn=true;$('motion').textContent='Stop motion';
    $('motionHint').textContent='Tilt your wrist gently. If your phone has no gyroscope, tap the pad.'
  }catch(e){toast('Motion unavailable. Tap or swipe the pad.')}
};
document.addEventListener('visibilitychange',()=>{if(document.hidden && currentTab==='sword'){endGame();disableMotion()}});
refresh();poll();setInterval(()=>{if(!document.hidden)poll()},320);requestAnimationFrame(draw);
</script></body></html>
)LUMI";
