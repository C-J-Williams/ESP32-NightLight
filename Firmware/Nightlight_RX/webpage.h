#pragma once

// The setup webpage. Edit the HTML between the two "rawliteral" lines.
const char WEBPAGE[] = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Night Light setup</title>
<style>
  body { font-family: system-ui, sans-serif; background: #0b1026; color: #eef; margin: 0 auto; padding: 16px; max-width: 480px; }
  h1 { font-size: 1.6em; margin: 0.2em 0 0.6em; }
  label { display: block; margin: 18px 0 6px; font-weight: 600; }
  select, button { font-size: 1.05em; padding: 10px; border-radius: 10px; border: 0; }
  select { width: 100%; background: #e2e8f0; }
  .leds { display: grid; grid-template-columns: repeat(6, 1fr); gap: 8px; }
  .leds input { width: 100%; height: 56px; border: 2px solid #334; border-radius: 10px; padding: 0; background: none; cursor: pointer; }
  .leds.off input { opacity: 0.35; }
  input[type=range] { width: 100%; }
  .ends { display: flex; justify-content: space-between; font-size: 0.9em; opacity: 0.75; }
  .row { display: flex; gap: 8px; margin-top: 22px; }
  .row button { flex: 1; }
  #match { margin-top: 8px; width: 100%; background: #475569; color: #fff; font-size: 0.95em; }
  #save { background: #4ade80; font-weight: 700; }
  #undo { background: #cbd5e1; }
  #original { background: #fca5a5; }
  button:disabled { opacity: 0.4; }
  #status { margin-top: 14px; min-height: 1.4em; font-weight: 600; }
  .small { opacity: 0.7; font-size: 0.9em; }
</style>
</head>
<body>
<h1>&#127769; Night Light</h1>

<label for="preset">Preset</label>
<select id="preset"></select>

<label>LED colours</label>
<div class="leds" id="leds"></div>
<button id="match">Make every LED the same as the first</button>

<label for="anim">Animation</label>
<select id="anim"></select>

<label for="speed">Speed</label>
<input type="range" id="speed">
<div class="ends"><span>Slow</span><span>Fast</span></div>

<div class="row">
  <button id="save">Save</button>
  <button id="undo">Undo</button>
  <button id="original">Original</button>
</div>
<div id="status"></div>

<p class="small">Changes show on the night light straight away, but are only kept when you press Save.
<b>Undo</b> goes back to the last saved version. <b>Original</b> goes back to how the preset first came.</p>
<p class="small" id="timeout"></p>

<script>
const $ = id => document.getElementById(id);
let info = null;        // Sent by the night light: names, number of LEDs, speed range
let current = 1;        // Preset being edited
let timer = null;       // Waits a moment so dragging doesn't send hundreds of messages
let pending = false;

function setStatus(text) { $('status').textContent = text; }

async function ask(path) {
  const reply = await fetch(path);
  if (!reply.ok) throw new Error(await reply.text());
  return reply.json();
}

// The slider runs Slow -> Fast, but the night light stores time between steps
function sliderToSpeed(v) { return info.speedMin + info.speedMax - v; }

function show(p) {
  current = p.n;
  $('preset').value = p.n;
  p.colours.forEach((c, i) => $('c' + i).value = '#' + c.toLowerCase());
  $('anim').value = p.anim;
  $('speed').value = sliderToSpeed(p.speed);
  $('leds').classList.toggle('off', $('anim').selectedOptions[0].text.includes('ignores'));
  $('save').disabled = !p.changed;
  setStatus(p.changed ? 'Not saved yet' : 'Saved');
}

async function run(job) {
  try { show(await job()); }
  catch (e) { setStatus('Could not reach the night light. Is your phone still on its Wi-Fi?'); }
}

function sendNow() {
  clearTimeout(timer);
  pending = false;
  let colours = '';
  for (let i = 0; i < info.pixels; i++) colours += $('c' + i).value.slice(1);
  const speed = sliderToSpeed(Number($('speed').value));
  return run(() => ask(`/set?n=${current}&c=${colours}&a=${$('anim').value}&s=${speed}`));
}

function changed() {
  pending = true;
  setStatus('Not saved yet');
  $('save').disabled = false;
  clearTimeout(timer);
  timer = setTimeout(sendNow, 150);
}

async function finishPending() { if (pending) await sendNow(); }

async function start() {
  try { info = await ask('/info'); }
  catch (e) { setStatus('Could not reach the night light.'); return; }

  info.presets.forEach((name, i) => $('preset').add(new Option(name, i + 1)));
  info.animations.forEach((name, i) => $('anim').add(new Option(name, i)));
  for (let i = 0; i < info.pixels; i++) {
    const box = document.createElement('input');
    box.type = 'color';
    box.id = 'c' + i;
    box.title = 'LED ' + (i + 1);
    box.addEventListener('input', changed);
    $('leds').append(box);
  }
  $('speed').min = info.speedMin;
  $('speed').max = info.speedMax;
  $('timeout').textContent = `Setup mode turns itself off after ${info.timeoutMinutes} minutes without use. ` +
                             'Press the knob on the remote when you have finished.';

  $('speed').addEventListener('input', changed);
  $('anim').addEventListener('change', changed);
  $('match').onclick = () => {
    for (let i = 1; i < info.pixels; i++) $('c' + i).value = $('c0').value;
    changed();
  };
  $('preset').onchange = async () => {
    const next = $('preset').value;
    await finishPending();
    run(() => ask('/get?n=' + next));
  };
  $('save').onclick = async () => {
    await finishPending();
    await run(() => ask('/save?n=' + current));
  };
  $('undo').onclick = async () => {
    clearTimeout(timer); pending = false;
    run(() => ask('/undo?n=' + current));
  };
  $('original').onclick = async () => {
    clearTimeout(timer); pending = false;
    run(() => ask('/original?n=' + current));
  };

  run(() => ask('/get?n=' + info.first));
}

start();
</script>
</body>
</html>
)rawliteral";
