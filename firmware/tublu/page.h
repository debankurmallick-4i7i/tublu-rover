// GENERATED from web/index.html by tools/build_page.py - do not edit.
#pragma once
#include <Arduino.h>

const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover">
<meta name="theme-color" content="#070b14">
<title>TUBLU Control Deck</title>
<style>
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
:root{--bg:#070b14;--card:#0f1829cc;--line:#22324f;--cyan:#41e8ff;--lime:#b7ff5a;
  --amber:#ffb35c;--red:#ff4668;--muted:#8ba0bd;--text:#f2f7ff}
html{background:var(--bg)}
body{margin:0;min-height:100vh;padding:18px 14px 32px;color:var(--text);
  font-family:system-ui,-apple-system,"Segoe UI",sans-serif;
  background:radial-gradient(ellipse at 50% -10%,#173a5e 0,#0b1424 40%,var(--bg) 75%) no-repeat}
.shell{max-width:920px;margin:auto;display:grid;gap:12px;grid-template-columns:minmax(0,1fr)}
header{display:flex;align-items:center;justify-content:space-between;gap:10px}
h1{margin:0;font-size:25px;letter-spacing:.16em;font-weight:900;
  background:linear-gradient(90deg,var(--cyan),var(--lime));-webkit-background-clip:text;background-clip:text;color:transparent}
.sub{font-size:10px;letter-spacing:.24em;color:var(--muted);font-weight:700}
.pill{border:1px solid var(--line);border-radius:99px;padding:8px 12px;font-size:10px;
  font-weight:800;letter-spacing:.13em;color:var(--muted);background:#0c1626;white-space:nowrap}
.pill:before{content:"";display:inline-block;width:7px;height:7px;border-radius:50%;
  background:currentColor;margin-right:7px;box-shadow:0 0 10px currentColor}
.pill.on{color:var(--lime)}.pill.off{color:var(--red)}.pill.demo{color:var(--amber)}
.card{background:var(--card);border:1px solid var(--line);border-radius:22px;padding:16px;
  box-shadow:0 16px 40px #0005,inset 0 1px #ffffff0a}
h2{margin:0 0 12px;font-size:11px;letter-spacing:.2em;color:#c5d7f0;
  display:flex;justify-content:space-between;gap:8px}
h2 span{color:var(--muted);font-weight:600;letter-spacing:.08em;text-align:right}
.dpad{display:grid;grid-template-columns:repeat(3,1fr);gap:9px;max-width:290px;margin:0 auto 16px;touch-action:none}
.dpad button{aspect-ratio:1;border-radius:20px;border:1px solid #304a6e;font-size:26px;color:#dcecff;
  background:linear-gradient(145deg,#1d304c,#0f1a2d);box-shadow:0 5px 0 #060b14;cursor:pointer;
  touch-action:none;user-select:none;-webkit-user-select:none;transition:transform .08s,box-shadow .08s}
.dpad .arc{color:var(--lime);border-color:#40603f;font-size:22px}
.dpad button.active{transform:translateY(4px);border-color:var(--cyan);color:var(--cyan);
  box-shadow:0 1px 0 #060b14,0 0 24px #41e8ff55}
.dpad .stop{background:radial-gradient(circle at 50% 30%,#7a2c47,#321628);border-color:#ff466899;
  font-size:11px;font-weight:900;letter-spacing:.15em;color:#fff}
.dpad .stop:active{transform:translateY(4px);background:#b02d4f}
.speed{display:flex;gap:12px;align-items:center;font-size:10px;letter-spacing:.16em;font-weight:800;color:#afc1da}
input[type=range]{flex:1;min-width:0;accent-color:var(--cyan)}
output{font-size:17px;color:var(--lime);font-variant-numeric:tabular-nums;min-width:30px;text-align:right}
.meters{display:grid;grid-template-columns:1fr 1fr;gap:9px}
.sensor{border:1px solid var(--line);border-radius:15px;padding:12px;background:#09111f}
.sensor small{font-size:9px;letter-spacing:.18em;color:var(--muted);font-weight:800}
.sensor strong{display:block;font-size:22px;margin:5px 0 9px;font-variant-numeric:tabular-nums}
.bar{height:5px;border-radius:9px;background:#18263d;overflow:hidden}
.bar i{display:block;height:100%;width:0;background:var(--lime);transition:width .2s}
.sensor.blocked{border-color:var(--amber)}
.sensor.blocked strong{color:var(--amber)}.sensor.blocked i{background:var(--amber)}
.row{display:flex;gap:9px}
input[type=text]{flex:1;min-width:0;border:1px solid #293c58;border-radius:13px;background:#081120;
  padding:12px;color:var(--text);font:inherit}
input[type=text]:focus{outline:2px solid #41e8ff88}
.btn{border:1px solid #2a4568;border-radius:13px;background:#162841;color:var(--cyan);
  padding:11px 16px;font-weight:800;font-size:12px;cursor:pointer}
.btn:disabled{opacity:.45;cursor:default}
.primary{background:linear-gradient(135deg,#41e8ff,#1b8fd6);color:#03121e;border:0}
.mic{width:100%;margin-top:9px;padding:14px}
.mic.on{background:#62243a;color:#fff;border-color:var(--red)}
.tools{display:flex;flex-wrap:wrap;gap:9px;align-items:center;margin-top:10px;font-size:11px;color:var(--muted)}
select{background:#162841;color:var(--text);border:1px solid #2a4568;border-radius:9px;padding:7px}
.tools .btn{margin-left:auto;padding:8px 12px;font-size:11px}
#err{font-size:12px;line-height:1.5;color:var(--amber)}
#err:not(:empty){margin-top:9px}
#log{height:96px;overflow:auto;margin-top:11px;padding:9px 12px;border-radius:13px;background:#060d19;
  border:1px solid #1b2b45;font:12px/1.65 ui-monospace,Consolas,monospace;color:#a9bdd8;word-break:break-word}
#log .cmd{color:var(--lime)}#log .no{color:var(--amber)}#log .int{opacity:.6;font-style:italic}
footer{text-align:center;color:#647a9c;font-size:10px;letter-spacing:.1em}
@media(min-width:760px){
  .shell{grid-template-columns:1fr 1fr;align-items:start}
  header,footer{grid-column:1/-1}
  .drive{grid-row:span 2}
}
</style>
</head>
<body>
<main class="shell">
<header>
  <div><h1>TUBLU</h1><div class="sub">4WD CONTROL DECK</div></div>
  <div class="pill" id="link" role="status">CONNECTING</div>
</header>

<section class="card drive">
  <h2>DRIVE <span>HOLD TO MOVE · WASD / ARROWS</span></h2>
  <div class="dpad">
    <button class="arc" data-c="sfl" aria-label="Smooth forward left">↖</button>
    <button data-c="forward" aria-label="Forward">▲</button>
    <button class="arc" data-c="sfr" aria-label="Smooth forward right">↗</button>
    <button data-c="left" aria-label="Pivot left">◀</button>
    <button class="stop" id="stop">STOP</button>
    <button data-c="right" aria-label="Pivot right">▶</button>
    <button class="arc" data-c="sbl" aria-label="Smooth backward left">↙</button>
    <button data-c="back" aria-label="Backward">▼</button>
    <button class="arc" data-c="sbr" aria-label="Smooth backward right">↘</button>
  </div>
  <label class="speed">POWER
    <input type="range" id="spd" min="120" max="255" value="200">
    <output id="spdv">200</output>
  </label>
</section>

<section class="card">
  <h2>RANGE <span>LIVE TELEMETRY</span></h2>
  <div class="meters">
    <div class="sensor" id="front"><small>FRONT</small><strong>--</strong><div class="bar"><i></i></div></div>
    <div class="sensor" id="rear"><small>REAR</small><strong>--</strong><div class="bar"><i></i></div></div>
  </div>
</section>

<section class="card">
  <h2>VOICE &amp; TEXT <span>ENGLISH · বাংলা</span></h2>
  <form class="row" id="form">
    <input type="text" id="txt" placeholder="Try: go back, left, stop" aria-label="Command"
      autocomplete="off" autocapitalize="off">
    <button class="btn primary">SEND</button>
  </form>
  <button class="btn mic" id="mic">● TAP TO SPEAK</button>
  <div class="tools">
    <label>Language <select id="lang"><option value="en-US">English</option><option value="bn-BD">Bangla</option></select></label>
    <label><input type="checkbox" id="offline"> Offline voice</label>
    <button class="btn" id="diag">Diagnose</button>
  </div>
  <div id="err"></div>
  <div id="log"></div>
</section>

<footer>ESP32 · L298N · 2 × HC-SR04</footer>
</main>

<script>
const $ = id => document.getElementById(id);
// Opened as a local file (or with ?demo) there is no rover: simulate one.
const DEMO = location.protocol === "file:" || location.search.includes("demo");

// Order matters: stop wins, and "go back" must mean back, not forward.
const WORDS = [
  ["stop",    ["stop","halt","thamo","tham","থামো","থাম","থামুন","বন্ধ"]],
  ["back",    ["back","backward","backwards","reverse","pichone","piche","peche","পিছনে","পেছনে","পিছে"]],
  ["left",    ["left","bame","bam","বামে","বাম","বাঁয়ে"]],
  ["right",   ["right","dane","dan","ডানে","ডান"]],
  ["forward", ["forward","forwards","front","go","aage","age","samne","shamne","সামনে","আগে","যাও"]]
];
const NEGATIONS = ["don't","dont","not","no","না"];

function parseCommand(text){
  const words = (text || "").toLowerCase().replace(/’/g,"'")
    .split(/[\s.,!?;:।"-]+/).filter(Boolean);
  const hit = WORDS.find(([, list]) => list.some(w => words.includes(w)));
  if (!hit) return null;
  return words.some(w => NEGATIONS.includes(w)) ? "stop" : hit[0];
}

function log(text, cls){
  clearInterim();
  const d = document.createElement("div");
  d.className = cls || "";
  d.textContent = text;
  const box = $("log");
  box.appendChild(d);
  while (box.children.length > 40) box.firstChild.remove();
  box.scrollTop = box.scrollHeight;
}
function clearInterim(){ const i = $("log").querySelector(".int"); if (i) i.remove(); }
function showInterim(text){
  clearInterim();
  if (!text) return;
  const d = document.createElement("div");
  d.className = "int"; d.textContent = text;
  $("log").appendChild(d);
  $("log").scrollTop = $("log").scrollHeight;
}

// fetch with a timeout, so a weak link cannot pile up requests
function api(path){
  if (DEMO) return Promise.resolve(null);
  const ctl = new AbortController();
  const t = setTimeout(()=>ctl.abort(), 1200);
  return fetch(path, {signal: ctl.signal, cache: "no-store"})
    .then(r => { if (!r.ok) throw new Error(r.status); return r; })
    .finally(()=>clearTimeout(t));
}
function request(c, hold){
  return api("/cmd?c=" + c + (hold ? "&hold=1" : "")).catch(()=>{});
}
function send(c){ request(c); log("→ " + c.toUpperCase(), "cmd"); }

// ---- hold to drive (touch, mouse, keyboard)
let held = null, holdTimer = null;
function press(c){
  if (held === c) return;
  endHold();
  held = c;
  document.querySelector(`[data-c="${c}"]`).classList.add("active");
  if (navigator.vibrate) navigator.vibrate(12);
  log("→ " + c.toUpperCase(), "cmd");
  request(c, true);
  holdTimer = setInterval(()=>request(c, true), 200);
}
function endHold(){
  clearInterval(holdTimer);
  document.querySelectorAll(".dpad .active").forEach(b => b.classList.remove("active"));
  held = null;
}
function release(c){ if (held && (!c || held === c)) { endHold(); send("stop"); } }
function stopAll(){ endHold(); send("stop"); }

document.querySelectorAll("[data-c]").forEach(b=>{
  const c = b.dataset.c;
  b.addEventListener("pointerdown", e=>{
    e.preventDefault();
    b.setPointerCapture(e.pointerId);
    press(c);
  });
  ["pointerup","pointercancel","lostpointercapture"].forEach(ev =>
    b.addEventListener(ev, ()=>release(c)));
  b.addEventListener("contextmenu", e=>e.preventDefault());
});
$("stop").onclick = stopAll;

const KEYS = {w:"forward", s:"back", a:"left", d:"right", q:"sfl", e:"sfr", z:"sbl", c:"sbr",
  arrowup:"forward", arrowdown:"back", arrowleft:"left", arrowright:"right"};
const typing = e => e.target.matches("input,select");
addEventListener("keydown", e=>{
  if (typing(e) || e.ctrlKey || e.metaKey || e.altKey) return;
  const k = e.key.toLowerCase();
  if (k === " " || k === "escape") { e.preventDefault(); stopAll(); }
  else if (KEYS[k]) { e.preventDefault(); if (!e.repeat) press(KEYS[k]); }
});
addEventListener("keyup", e=>{ const c = KEYS[e.key.toLowerCase()]; if (c) release(c); });
addEventListener("blur", ()=>release());
document.addEventListener("visibilitychange", ()=>{ if (document.hidden) { stopRec(); stopAll(); } });

// ---- text
$("form").onsubmit = e=>{
  e.preventDefault();
  const v = $("txt").value.trim();
  if (!v) return;
  log(v);
  const c = parseCommand(v);
  if (c) { endHold(); send(c); } else log("no command word in that", "no");
  $("txt").value = "";
};

// ---- speed
let spdTimer = null;
$("spd").oninput = ()=>{
  $("spdv").textContent = $("spd").value;
  clearTimeout(spdTimer);
  spdTimer = setTimeout(()=>api("/speed?v=" + $("spd").value).catch(()=>{}), 120);
};

// ---- telemetry (also the link heartbeat)
function setLink(cls, text){ $("link").className = "pill " + cls; $("link").textContent = text; }
function setSensor(id, cm, blocked){
  const el = $(id);
  el.classList.toggle("blocked", !!blocked);
  el.querySelector("strong").textContent = (cm > 900 ? "clear" : cm + " cm") + (blocked ? " ⚠" : "");
  el.querySelector("i").style.width = Math.min(cm, 100) + "%";
}
let misses = 0, tick = 0;
async function poll(){
  try {
    let d;
    if (DEMO) {
      tick += .12;
      const f = Math.round(65 + 55 * Math.sin(tick));
      d = {f, r: 82, bf: f < 25, br: false};
    } else d = await (await api("/status")).json();
    misses = 0;
    setLink(DEMO ? "demo" : "on", DEMO ? "DEMO MODE" : "LINK ACTIVE");
    setSensor("front", d.f, d.bf);
    setSensor("rear", d.r, d.br);
  } catch(_) {
    if (++misses >= 3) {
      setLink("off", "LINK LOST");
      ["front","rear"].forEach(id => $(id).querySelector("strong").textContent = "--");
    }
  }
  setTimeout(poll, 300);
}
poll();

// ---- speech
const SR = window.SpeechRecognition || window.webkitSpeechRecognition;
let rec = null, listening = false;

if (!SR) {
  $("err").textContent = "This browser has no speech recognition. Use the buttons, or open the page in Chrome.";
  $("mic").disabled = true;
}
$("mic").onclick = ()=>listening ? stopRec() : startRec();

async function ensureLocal(lang){
  const avail = SR.available || SR.availableOnDevice;
  const inst  = SR.install || SR.installOnDevice;
  if (!avail || !inst) { log("this browser has no on-device speech, using cloud", "no"); return false; }
  let st;
  try { st = await avail.call(SR, {langs:[lang], processLocally:true}); }
  catch(_) { log("on-device check failed, using cloud", "no"); return false; }
  if (st === "unavailable") { log("no offline model for " + lang, "no"); return false; }
  if (st !== "available") {
    log("downloading offline model (needs internet once)...", "no");
    let ok = false;
    try { ok = await inst.call(SR, {langs:[lang], processLocally:true}); } catch(_){}
    if (!ok) { log("model download failed, using cloud", "no"); return false; }
    log("offline model installed", "cmd");
  }
  return true;
}

function micUI(on){
  $("mic").textContent = on ? "■ LISTENING — TAP TO STOP" : "● TAP TO SPEAK";
  $("mic").classList.toggle("on", on);
}

async function startRec(){
  listening = true;
  micUI(true);
  $("err").textContent = "";
  const r = new SR();
  r.lang = $("lang").value;
  if ($("offline").checked && await ensureLocal(r.lang)) {
    r.processLocally = true;
    log("offline mode on", "cmd");
  }
  if (!listening || rec) return;          // cancelled while preparing
  rec = r;
  r.continuous = true;
  r.interimResults = true;
  r.onresult = e=>{
    let interim = "";
    for (let i = e.resultIndex; i < e.results.length; i++) {
      const t = e.results[i][0].transcript;
      if (e.results[i].isFinal) {
        log(t.trim());
        const c = parseCommand(t);
        if (c) { endHold(); send(c); } else log("no command word in that", "no");
      } else {
        interim += t;
        // do not wait for the final result to stop
        if (parseCommand(t) === "stop") request("stop");
      }
    }
    showInterim(interim.trim());
  };
  r.onerror = e=>{
    if (e.error === "not-allowed" || e.error === "service-not-allowed") {
      $("err").textContent = "Mic blocked. Voice needs a secure origin (see README). Buttons still work.";
      stopRec();
    } else if (e.error === "network") {
      $("err").textContent = "Speech server unreachable. Check the phone's internet.";
    } else if (e.error !== "no-speech") {
      $("err").textContent = "Speech error: " + e.error;
    }
  };
  r.onend = ()=>{ if (listening && rec === r) { try { r.start(); } catch(_){} } };
  try { r.start(); } catch(_){}
}

function stopRec(){
  listening = false;
  if (rec) { const r = rec; rec = null; try { r.stop(); } catch(_){} }
  micUI(false);
}

$("diag").onclick = async ()=>{
  const m = navigator.userAgent.match(/Chrom(e|ium)\/([0-9.]+)/);
  log("browser: " + (m ? m[0] : "not Chrome/Chromium"));
  log("secure context: " + window.isSecureContext);
  if (!SR) return log("SpeechRecognition: missing", "no");
  const avail = SR.available || SR.availableOnDevice;
  if (!avail) return log("on-device API: not present in this version", "no");
  for (const lg of ["en-US","en-GB","bn-BD"]) {
    let r;
    try { r = await avail.call(SR, {langs:[lg], processLocally:true}); }
    catch(e) { r = "threw " + e.name; }
    log("on-device " + lg + ": " + r, r === "available" ? "cmd" : "no");
  }
};
</script>
</body>
</html>
)HTML";
