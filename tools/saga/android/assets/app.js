// Library and player. MainActivity.java offers window.Native and calls window.fromPhone(type, data).
const $ = id => document.getElementById(id);
const RATE = 65536, FPS = 59.7275, CHUNK = 2048, AUTO = 0, SLOTS = [1, 2, 3];
const id = new URLSearchParams(location.search).get("id");
const games = () => JSON.parse(Native.list());
const when = t => new Date(t).toLocaleString("pt-BR", { day: "2-digit", month: "2-digit", hour: "2-digit", minute: "2-digit" });
let toastTimer;
function toast(text) { $("toast").textContent = text; $("toast").hidden = false; clearTimeout(toastTimer); toastTimer = setTimeout(() => { $("toast").hidden = true; }, 3000); }

// ---- sheets: a title, a text and buttons; answers with the value of the button, or undefined when closed
let closeSheet = null;
function sheet(title, text, buttons) {
  closeSheet?.(); $("toast").hidden = true;
  return new Promise(done => {
    const box = $("sheet"), h = document.createElement("h2"); h.textContent = title; box.replaceChildren(h);
    if (text) { const p = document.createElement("p"); p.textContent = text; box.append(p); }
    const end = v => { closeSheet = null; $("veil").hidden = true; done(v); };
    for (const [label, value, note, off] of buttons) {
      const b = document.createElement("button"); b.textContent = label; b.disabled = !!off; if (box.querySelector("button") === null) b.className = "first";
      if (note) { const s = document.createElement("small"); s.textContent = note; b.append(s); }
      b.onclick = () => end(value); box.append(b);
    }
    closeSheet = () => end(undefined); $("veil").onclick = e => { if (e.target === $("veil")) end(undefined); };
    $("veil").hidden = false; box.scrollTop = 0;
  });
}

// ---- library
function showGames() {
  const list = games(); $("empty").hidden = list.length > 0;
  $("games").replaceChildren(...list.map(g => {
    const li = document.createElement("li"), go = document.createElement("button"), b = document.createElement("b"), s = document.createElement("span"), opt = document.createElement("button");
    go.className = "go"; b.textContent = g.name; s.textContent = !g.rom ? "Adicione o arquivo do jogo de novo; o save está guardado" : g.last ? "Jogado em " + when(g.last) : "Novo"; go.append(b, s);
    go.onclick = () => g.rom ? location.assign("index.html?id=" + g.id) : Native.pickRom();
    opt.className = "opt"; opt.textContent = "⋮"; opt.setAttribute("aria-label", "Opções de " + g.name); opt.onclick = () => options(g); li.append(go, opt); return li;
  }));
}
function showFolder() {
  const f = Native.folder();
  $("keepTitle").textContent = f ? "Saves copiados em “" + f + "”" : "Proteja seus saves";
  $("keepText").textContent = f ? "Cada save é copiado sozinho. Se trocar de celular ou reinstalar o app, escolha esta pasta de novo." : "Se o app for desinstalado, os saves vão junto. Escolha uma pasta do celular para guardar uma cópia automática.";
  $("folder").textContent = f ? "Trocar pasta" : "Escolher pasta";
}
async function conflict(ids) {
  for (const x of ids) {
    const g = games().find(g => g.id === x); if (!g) continue;
    const pick = await sheet("Dois saves de " + g.name, "A pasta tem um save diferente do que está no app. O que você não usar fica na pasta, com a data no nome.", [["Usar o save da pasta", 1], ["Manter o do app", 2]]);
    if (pick) Native.settle(x, pick === 1);
  }
}
async function options(g) {
  const pick = await sheet(g.name, "", [["Jogar", "play", "", !g.rom], ["Exportar save", "out", "", !g.files.sav], ["Importar save", "in"], ["Apagar jogo", "del"], ["Fechar"]]);
  if (pick === "play") location.assign("index.html?id=" + g.id);
  if (pick === "out") Native.exportSave(g.id, g.name);
  if (pick === "in" && await mayReplace(g)) Native.importSave(g.id);
  if (pick === "del" && await sheet("Apagar " + g.name + "?", "O save e os pontos salvos também são apagados. Exporte o save antes se quiser guardar.", [["Cancelar"], ["Apagar tudo", true]])) { Native.remove(g.id); showGames(); }
}
const mayReplace = async g => !g.files.sav || await sheet("Trocar o save?", "O save atual de " + g.name + " será substituído pelo arquivo que você escolher.", [["Escolher arquivo", true], ["Cancelar"]]);
async function incoming(rom) {
  const plain = s => s.toLowerCase().replace(/[^a-zà-ú]/g, ""), blank = !rom.header.slice(0, 12).trim(); let to = "";
  const same = games().filter(g => plain(g.name) === plain(rom.name) || !blank && g.header === rom.header), likely = same.some(g => plain(g.name) === plain(rom.name));
  if (same.length) {
    to = await sheet("É um jogo novo ou uma atualização?", `“${rom.name}” parece com um jogo da lista. Atualizar troca o jogo, mantém o save e apaga os pontos salvos.`,
      (b => [...(likely ? b : b.reverse()), ["Cancelar"]])([...same.map(g => ["Atualizar " + g.name, g.id]), ["Adicionar como outro jogo", ""]]));
    if (to === undefined) return Native.discard();
  }
  if (Native.commit(to)) { if (id) location.assign("index.html"); else showGames(); toast(to ? "Jogo atualizado." : "Jogo adicionado."); }
}

// ---- player
let emu, me, scratch, running = false, paused = false, speed = 1, sound = true, audio, gain, playAt = 0, stored = "", timer, last = 0, owed = 0, frames = 0;
const g2d = $("screen").getContext("2d", { alpha: false }), frame = g2d.createImageData(240, 160);
const digest = a => { let h = 2166136261; for (const b of a) h = Math.imul(h ^ b, 16777619); return h + ":" + a.length; };
function base64(a) { let s = ""; for (let i = 0; i < a.length; i += 32768) s += String.fromCharCode.apply(null, a.subarray(i, i + 32768)); return btoa(s); }
const load = async kind => { const r = await fetch(`game/${id}/${kind}`); return r.ok ? new Uint8Array(await r.arrayBuffer()) : null; };
const statePath = n => emu.filePaths().saveStatePath + "/game.ss" + n;

async function play() {
  me = games().find(g => g.id === id); if (!me?.rom) return location.replace("index.html");
  $("game").hidden = false;
  const [{ default: mGBA }, wasm, rom, save] = await Promise.all([import("./mgba.js"), fetch("mgba.wasm").then(r => r.arrayBuffer()), load("rom"), me.files.sav ? load("sav") : null]);
  emu = await mGBA({ canvas: null, wasmBinary: wasm, print() {}, printErr() {} });
  const p = emu.filePaths(); for (const d of Object.values(p)) { try { emu.FS.mkdirTree(d); } catch {} }
  emu.FS.writeFile(p.gamePath + "/game.gba", rom);
  if (save) { emu.FS.writeFile(p.savePath + "/game.sav", save); stored = digest(save); }
  for (const n of [AUTO, ...SLOTS]) if (me.files["ss" + n]) { const s = await load("ss" + n); if (s) emu.FS.writeFile(statePath(n), s); }
  scratch = emu._malloc(CHUNK * 4);
  try { emu.setCoreSettings({ autoSaveStateEnable: false, restoreAutoSaveStateOnLoad: false, rewindEnable: false, allowOpposingDirections: false }); } catch {}
  if (!emu.loadGame(p.gamePath + "/game.gba")) { await sheet("O jogo não abriu", "O arquivo pode estar incompleto. Adicione-o de novo.", [["Voltar"]]); return location.replace("index.html"); }
  emu.addCoreCallbacks({ saveDataUpdatedCallback: () => { clearTimeout(timer); timer = setTimeout(keep, 1000); }, coreCrashedCallback: () => { running = false; toast("O jogo travou. Volte e abra de novo."); } });
  try { audio = new AudioContext({ latencyHint: "interactive" }); gain = audio.createGain(); gain.connect(audio.destination); } catch {}
  Native.played(id);
  if (me.files["ss" + AUTO] && await sheet(me.name, "", [["Continuar de onde parei", 1, when(me.files["ss" + AUTO])], ["Começar pela abertura", 0]]) !== 0) emu.loadState(AUTO);
  running = true; last = performance.now(); requestAnimationFrame(tick);
}

function keep() { // the game writes its save in many steps; this runs once it stops
  clearTimeout(timer); const data = emu?.getSave(); if (!data?.length) return;
  const d = digest(data); if (d === stored) return;
  if (Native.write(id, "sav", base64(data))) { stored = d; if (!paused) toast("Save guardado."); } else toast("O celular não guardou o save. Libere espaço e salve de novo.");
}
function saveState(n) {
  if (!emu.saveState(n)) return false;
  return Native.write(id, "ss" + n, base64(emu.FS.readFile(statePath(n))));
}
function leave() { if (!running) return; releaseAll(); keep(); saveState(AUTO); }

function hear() {
  let n;
  while ((n = emu._getAudioSamples(scratch, CHUNK)) > 0) {
    if (audio?.state === "running" && speed === 1 && playAt < audio.currentTime + 0.2) {
      const at = scratch / 2, pcm = emu.HEAP16, buf = audio.createBuffer(2, n, RATE), l = buf.getChannelData(0), r = buf.getChannelData(1);
      for (let i = 0; i < n; i++) { l[i] = pcm[at + 2 * i] / 32768; r[i] = pcm[at + 2 * i + 1] / 32768; }
      const s = audio.createBufferSource(); s.buffer = buf; s.connect(gain);
      if (playAt < audio.currentTime) playAt = audio.currentTime + 0.05;
      s.start(playAt); playAt += n / RATE;
    }
    if (n < CHUNK) break;
  }
}
function tick(now) {
  if (!running) return;
  requestAnimationFrame(tick); if (paused) { last = now; return; }
  pads();
  owed = Math.min(owed + (now - last) / 1000 * FPS * speed, 5 * speed); last = now;
  if (owed < 1) return;
  const until = performance.now() + 24; // a slow phone skips time instead of freezing
  while (owed >= 1) { emu._runFrame(); owed--; frames++; for (const b of ups) if (frames - downAt[b] >= 3) { emu.buttonUnpress(b); ups.delete(b); } if (performance.now() > until) { owed = 0; break; } }
  hear();
  const px = emu.getPixelBuffer(); if (px) { frame.data.set(px.subarray(0, frame.data.length)); for (let i = 3; i < frame.data.length; i += 4) frame.data[i] = 255; g2d.putImageData(frame, 0, 0); }
}
function pause(on) { if (!running || paused === on) return; if (on) { paused = true; releaseAll(); keep(); audio?.suspend(); } else { paused = false; audio?.resume(); } }

async function menu() {
  if (!running || closeSheet) return; pause(true);
  for (;;) {
    const files = games().find(g => g.id === id).files;
    const pick = await sheet(me.name, "", [["Voltar ao jogo"], ["Guardar ponto", "save"], ["Voltar a um ponto", "load", "", !SLOTS.some(n => files["ss" + n])], ["Velocidade", "speed", speed + "x"], ["Som", "sound", sound ? "Ligado" : "Desligado"],
      ["Exportar save", "out", "", !files.sav], ["Importar save", "in"], ["Sair para a lista", "exit"]]);
    if (pick === "speed") { speed = speed === 4 ? 1 : speed * 2; continue; }
    if (pick === "sound") { sound = !sound; if (gain) gain.gain.value = sound ? 1 : 0; continue; }
    if (pick === "save" || pick === "load") {
      const n = await sheet(pick === "save" ? "Guardar em qual ponto?" : "Voltar a qual ponto?", pick === "load" ? "O que você jogou depois desse ponto se perde." : "",
        SLOTS.map(n => ["Ponto " + n, n, files["ss" + n] ? when(files["ss" + n]) : "vazio", pick === "load" && !files["ss" + n]]));
      if (!n) continue;
      toast(pick === "save" ? saveState(n) ? "Ponto guardado." : "O celular não guardou o ponto." : emu.loadState(n) ? "De volta ao ponto " + n + "." : "Este ponto não abriu.");
    }
    if (pick === "out") Native.exportSave(id, me.name);
    if (pick === "in" && await mayReplace({ name: me.name, files })) Native.importSave(id);
    if (pick === "exit") { leave(); running = false; return location.replace("index.html"); }
    return pause(false);
  }
}

// ---- input: every source holds a button on its own, so releasing one does not drop the other
const held = {}, downAt = {}, ups = new Set(); // ups: buttons released before the game could see them
function hold(source, b, on) {
  const set = held[b] ??= new Set(), was = set.size > 0; on ? set.add(source) : set.delete(source);
  if (set.size > 0 === was) return;
  for (const e of document.querySelectorAll(`[data-b=${b}],[data-d=${b}]`)) e.classList.toggle("on", on);
  if (running) on ? (emu.buttonPress(b), downAt[b] = frames, ups.delete(b)) : frames - downAt[b] >= 3 ? emu.buttonUnpress(b) : ups.add(b);
  if (on && typeof source === "number") navigator.vibrate?.(12);
}
const releaseAll = () => { for (const b in held) for (const s of [...held[b]]) hold(s, b, false); };
const touches = new Map();
function under(e) { // which buttons a finger covers; the pad also takes diagonals and fingers a little outside it
  const r = $("cross").getBoundingClientRect(), x = (e.clientX - r.x) / r.width - .5, y = (e.clientY - r.y) / r.height - .5;
  if (Math.abs(x) < .68 && Math.abs(y) < .68) {
    if (Math.hypot(x, y) < .1) return [];
    const a = Math.round(Math.atan2(y, x) / (Math.PI / 4)) & 7;
    return [["Right"], ["Right", "Down"], ["Down"], ["Down", "Left"], ["Left"], ["Left", "Up"], ["Up"], ["Up", "Right"]][a];
  }
  const b = document.elementFromPoint(e.clientX, e.clientY)?.closest?.("[data-b]")?.dataset.b; return b ? [b] : [];
}
function move(e, now) { const old = touches.get(e.pointerId) ?? []; for (const b of old) if (!now.includes(b)) hold(e.pointerId, b, false); for (const b of now) if (!old.includes(b)) hold(e.pointerId, b, true); touches.set(e.pointerId, now); }
$("game").addEventListener("pointerdown", e => { audio?.state === "suspended" && !paused && audio.resume(); if (e.target.closest("#menu")) return; e.preventDefault(); try { $("game").setPointerCapture(e.pointerId); } catch {} move(e, under(e)); });
$("game").addEventListener("pointermove", e => { if (touches.has(e.pointerId)) move(e, under(e)); });
for (const t of ["pointerup", "pointercancel"]) $("game").addEventListener(t, e => { if (touches.has(e.pointerId)) { move(e, []); touches.delete(e.pointerId); } });
addEventListener("contextmenu", e => e.preventDefault());
const KEYS = { ArrowUp: "Up", ArrowDown: "Down", ArrowLeft: "Left", ArrowRight: "Right", KeyX: "A", KeyZ: "B", KeyA: "L", KeyS: "R", Enter: "Start", Backspace: "Select" };
addEventListener("keydown", e => { const b = KEYS[e.code]; if (!b || !running || paused) return; e.preventDefault(); hold("key", b, true); });
addEventListener("keyup", e => { const b = KEYS[e.code]; if (b) hold("key", b, false); });
const PAD = { 0: "B", 1: "A", 4: "L", 5: "R", 8: "Select", 9: "Start", 12: "Up", 13: "Down", 14: "Left", 15: "Right" };
let padOn = {};
function pads() {
  const p = [...navigator.getGamepads?.() ?? []].find(x => x?.connected); if (!p) return;
  const now = {}; for (const i in PAD) if (p.buttons[i]?.pressed) now[PAD[i]] = 1;
  if (p.axes[0] < -.5) now.Left = 1; if (p.axes[0] > .5) now.Right = 1; if (p.axes[1] < -.5) now.Up = 1; if (p.axes[1] > .5) now.Down = 1;
  for (const b of Object.values(PAD)) if (!!now[b] !== !!padOn[b]) hold("pad", b, !!now[b]);
  padOn = now;
}

// ---- the phone
window.fromPhone = (type, data) => {
  if (type === "pause") { leave(); pause(true); }
  if (type === "resume" && !closeSheet) pause(false);
  if (type === "back") { if (closeSheet) closeSheet(); else if (id) menu(); else Native.leave(); }
  if (type === "copying") toast("Copiando o jogo…");
  if (type === "incoming") { pause(true); incoming(data).then(() => { if (!closeSheet) pause(false); }); }
  if (type === "error") { toast(data); }
  if (type === "folder") { showFolder(); toast("Pasta escolhida."); }
  if (type === "conflict") conflict(data);
  if (type === "restored") { if (id === data) { running = false; location.reload(); } else if (!id) { showGames(); toast("Save recuperado da pasta."); } }
  if (type === "exported") toast("Save exportado.");
  if (type === "imported") { running = false; if (id) location.reload(); else { showGames(); toast("Save importado."); } }
};
$("menu").onclick = menu; $("add").onclick = () => Native.pickRom(); $("folder").onclick = () => Native.pickFolder();
window.appStarted = true;
if (id) play().catch(e => sheet("O jogo não abriu", String(e.message ?? e), [["Voltar", 1]]).then(() => location.replace("index.html")));
else { $("home").hidden = false; showGames(); showFolder(); }
Native.ready();
