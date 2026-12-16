"use strict";
// ============================================================================
// tour.js: the parts every page of the code tour shares.
//   - the speed buttons and the animation player
//   - the boxes you write in: saving, copying out, resetting
//   - the coach ("Talk it over", online only)
//   - the saved copy kept with the page (online only)
// Each page sets window.TOUR (its name, storage keys and what the coach should
// know) in a small script, then loads pages.js and this file, then its own code.
// ============================================================================
const $ = id => document.getElementById(id);

// How much slower than real life the animations play (1, 2 or 4).
let slow = 4;
document.querySelectorAll(".pick button").forEach(b => b.onclick = function () {
  slow = +b.dataset.slow;
  document.querySelectorAll(".pick button").forEach(x => x.classList.toggle("on", +x.dataset.slow === slow));
});

// Play a simulated pull in real time. onStep gets each 10 ms step.
function play(sim, onStep, onDone) {
  let lastNow = performance.now(), simMs = 0, i = 0;
  function frame(now) {
    simMs += (now - lastNow) / slow; lastNow = now;      // the speed can change mid-pull
    const upTo = Math.min(sim.steps.length - 1, Math.floor(simMs / 10));
    while (i <= upTo) onStep(sim.steps[i++]);
    if (upTo < sim.steps.length - 1) requestAnimationFrame(frame); else onDone();
  }
  requestAnimationFrame(frame);
}

// ---------------------------------------------------------------------------
// The Simple / Real tabs (on pages that have them)
// ---------------------------------------------------------------------------
function tab(real) {
  $("paneReal").hidden = !real; $("paneSimple").hidden = real;
  $("tabReal").classList.toggle("on", real); $("tabSimple").classList.toggle("on", !real);
}
if ($("tabSimple")) { $("tabSimple").onclick = () => tab(false); $("tabReal").onclick = () => tab(true); }

// ---------------------------------------------------------------------------
// Links between pages. Offline the pages are files next to each other; online
// each page has its own address, listed in pages.js.
// ---------------------------------------------------------------------------
document.querySelectorAll("a[data-page]").forEach(a => {
  a.href = tourLink(a.dataset.page);
  if (a.getAttribute("href") === "#") a.hidden = true;   // that page has no address yet
});

// ---------------------------------------------------------------------------
// Notes: saved in this browser as you type, and downloadable as a file.
// ---------------------------------------------------------------------------
const PAGE = window.TOUR;          // each page describes itself in a small script before this file
const KEY = PAGE.notesKey, boxes = Array.from(document.querySelectorAll("textarea[data-q]"));
let store = {};
try { store = JSON.parse(localStorage.getItem(KEY) || "{}") || {}; } catch (e) { store = {}; }
// When each box was last changed (milliseconds), so the notes can say when, and so the
// newest copy wins when the same page is used on two devices.
let stamps = {};
try { stamps = JSON.parse(localStorage.getItem(KEY + "-t") || "{}") || {}; } catch (e) { stamps = {}; }
function keepLocal() {
  try { localStorage.setItem(KEY, JSON.stringify(store)); localStorage.setItem(KEY + "-t", JSON.stringify(stamps)); return true; }
  catch (e) { return false; }
}
function touch(id) { stamps[id] = Date.now(); keepLocal(); cloudSave(id); }
boxes.forEach(b => {
  if (store[b.dataset.q]) { b.value = store[b.dataset.q]; if (!stamps[b.id]) stamps[b.id] = 1; }   // 1 = written before times were kept
  b.addEventListener("input", () => {
    store[b.dataset.q] = b.value; stamps[b.id] = Date.now();
    $("saveState").textContent = keepLocal() ? "" : "Could not save here. Use " + $("btnSave").textContent + ".";
    cloudSave(b.id);
  });
});
function niceTime(ms) {
  return new Date(ms).toLocaleString(undefined, { weekday: "short", year: "numeric", month: "short", day: "numeric", hour: "numeric", minute: "2-digit" });
}
// On the published page (online) the browser blocks file downloads and printing,
// so there the button copies the notes instead.
const online = !!(window.claude && window.claude.use);
if (online) { $("btnSave").textContent = "Copy my notes"; $("btnPrint").hidden = true; }
$("btnSave").onclick = function () {
  const day = new Date().toISOString().slice(0, 10);
  // A header, so several copies can be pasted one after another into a single file.
  const answered = boxes.filter(b => b.value.trim()).length;
  const talks = boxes.filter(b => { const t = coachSaid[b.dataset.q]; return t && t.turns && t.turns.length; }).length;
  let text = "---\n\n# Code tour notes: " + PAGE.title + "\n\n" +
    "- Copied: " + niceTime(Date.now()) + "\n" +
    "- Page: " + PAGE.about + "\n" +
    "- Boxes answered: " + answered + " of " + boxes.length + "\n" +
    "- Conversations with the coach: " + talks + "\n";
  boxes.forEach(b => {
    text += "\n## " + b.dataset.q + "\n\n" + (stamps[b.id] > 1 && b.value.trim() ? "Last changed: " + niceTime(stamps[b.id]) + "\n\n" : "") +
      (b.value.trim() || "(nothing written yet)") + "\n";
    const talk = coachSaid[b.dataset.q];                 // the conversation about this box, if there was one
    if (talk && talk.turns && talk.turns.length) {
      text += "\n### Talking it over with the coach (Claude)\n\nMe: " + talk.first + "\n";
      talk.turns.forEach(t => { text += "\n" + (t.who === "coach" ? "Coach: " : "Me: ") + t.text + "\n"; });
    }
  });
  if (!online) {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(new Blob([text], { type: "text/markdown" }));
    a.download = PAGE.id + "-notes-" + day + ".md";
    document.body.appendChild(a); a.click(); a.remove();
    return;
  }
  $("notesOut").value = text; $("notesOut").style.display = "block";
  navigator.clipboard.writeText(text).then(
    () => { $("saveState").textContent = "Copied. Paste it into a document to keep it."; },
    () => { $("saveState").textContent = "Select the text below and copy it."; $("notesOut").select(); });
};
$("btnPrint").onclick = () => window.print();

// Reset this page: empty its boxes and coach conversations. Asks twice.
// Online, what was there is first put away in the saved copy (an "archive" record with the
// date), so a reset never throws work away. Offline there is no saved copy, so it is gone.
let clearArmed = 0;
$("btnClear").onclick = async function () {
  if (Date.now() - clearArmed > 6000) {
    clearArmed = Date.now(); this.textContent = "Really reset? Press again";
    setTimeout(() => { if (clearArmed) { clearArmed = 0; $("btnClear").textContent = "Reset this page"; } }, 6000);
    return;
  }
  clearArmed = 0; this.textContent = "Reset this page";
  const kept = boxes.filter(b => b.value.trim() || coachSaid[b.dataset.q])
    .map(b => ({ id: b.id, q: b.dataset.q, answer: b.value, talk: coachSaid[b.dataset.q] || null, updated: stamps[b.id] || 0 }));
  let archived = false;
  if (cloud && kept.length) {
    try { await cloud.doc("archive/" + Date.now()).set({ page: PAGE.id, reset: Date.now(), boxes: JSON.parse(JSON.stringify(kept)) }); archived = true; }
    catch (e) {}
  }
  boxes.forEach(b => { b.value = ""; }); store = {};
  try { localStorage.removeItem(KEY); } catch (e) {}
  coachResets.forEach(f => f());
  coachSaid = {}; try { localStorage.removeItem(COACH_KEY); } catch (e) {}
  $("notesOut").value = ""; $("notesOut").style.display = "none";
  stamps = {}; boxes.forEach(b => { touch(b.id); cloudFlush(b.id); });   // the saved copy of the live page is emptied too, at once
  $("saveState").textContent = "";
  $("clearState").textContent = archived ? "This page is reset. What was here has been put away in the saved copy."
                                         : "This page is reset.";
};

// ---------------------------------------------------------------------------
// Talk it over (online only): a short conversation with a coach about one box.
// The coach asks, he answers, a couple of times; then the coach wraps up.
// The conversation is kept apart from the notes and is not in the notes file.
// ---------------------------------------------------------------------------
const COACH_TURNS = 3;            // coach messages in a normal conversation (the last one is the wrap-up)
const COACH_EXTRA = 1;            // extra coach messages allowed when the coach says it needs one
const COACH_KEY = PAGE.coachKey;
const COACH_RULES =
  "You are an engineering coach talking with an 11-year-old who built a VEX IQ robot with a catapult and is now " +
  "learning how its code works. This page is about " + PAGE.topic + ". He knows Scratch and a little Python. He is the expert on the robot's hardware; you cannot see it.\n" +
  "Background: " + PAGE.background + "\n" +
  "How to talk: plain words an 11-year-old uses, two or three short sentences, no lists, no headings, no code. " +
  "Treat him as a capable engineer. No praise for its own sake and no filler: never say things like 'great job' or 'good thinking', " +
  "and if something he said is right, say which part and why in a few words, then move on.\n" +
  "Your questions must be real ones. Do not ask anything he has already answered, anything with an obvious answer, or vague prompts " +
  "like 'what do you think?' or 'can you tell me more?'. Ask the kind of question an engineer would ask a colleague: why something " +
  "happens, what would break the idea, what happens at an extreme, how he would measure it on the robot while keeping everything " +
  "else the same, what the code cannot know, or what else on the robot this touches. Each question must build on his last message. " +
  "While the conversation is going, do not hand him the answer; if he is wrong, ask the question that exposes the problem.\n" +
  "Stay on " + PAGE.topic + ", the robot and its code. Do not ask for personal information.";

let coachSaid = {};
try { coachSaid = JSON.parse(localStorage.getItem(COACH_KEY) || "{}") || {}; } catch (e) { coachSaid = {}; }
function keepCoach() { try { localStorage.setItem(COACH_KEY, JSON.stringify(coachSaid)); } catch (e) {} }

// What to tell the coach about where it is in the conversation.
function turnNote(coachCount, extraUsed, limit) {
  const left = limit - coachCount;                       // coach messages left, counting this one
  if (left > 1) return "This is not your last message. End with one real question.";
  if (!extraUsed && COACH_EXTRA > 0)
    return "This is meant to be your LAST message: wrap up. Only if he is one step away from working out something important " +
      "and one more question would get him there, start your reply with the word MORE: and ask that single question instead. " +
      "Otherwise write the wrap-up: say in the first sentence that this is the end of this conversation, say what he worked out " +
      "using his own ideas, correct anything still wrong plainly and kindly, and name one thing worth testing on the robot or " +
      "writing in his notes. Do not end with a question. Up to four short sentences.";
  return "This is your LAST message: wrap up. Say in the first sentence that this is the end of this conversation, say what he " +
    "worked out using his own ideas, correct anything still wrong plainly and kindly, and name one thing worth testing on the " +
    "robot or writing in his notes. Do not end with a question. Up to four short sentences.";
}

const coachResets = [];           // one "start over" function per box
const coachLoads = {};            // one "show the saved conversation" function per box
function addCoach(sample) {
  $("coachNote").hidden = false;
  boxes.forEach(b => {
    const q = b.dataset.q;
    const row = document.createElement("div"), thread = document.createElement("div"), reply = document.createElement("textarea"),
          btn = document.createElement("button"), note = document.createElement("span");
    row.className = "talk"; thread.className = "thread"; reply.className = "reply"; note.className = "note";
    reply.placeholder = "Your reply to the coach"; reply.setAttribute("aria-label", "Your reply to the coach");
    const over = document.createElement("button");
    btn.type = "button"; over.type = "button"; over.className = "over"; over.textContent = "Start over";
    row.append(thread, reply, btn, over, note); b.after(row);
    let state = coachSaid[q] || { first: "", turns: [], extra: false, done: false };   // turns: [{who:"coach"|"me", text}]

    function say(who, text) {
      const m = document.createElement("div"); m.className = "msg " + who;
      const label = document.createElement("b"); label.textContent = who === "coach" ? "Coach" : "You";
      const body = document.createElement("span"); body.textContent = text;            // always as plain text
      m.append(label, body); thread.appendChild(m);
    }
    function refresh() {
      const started = state.turns.length > 0;
      reply.hidden = !started || state.done;
      btn.hidden = state.done; over.hidden = !started;
      btn.textContent = started ? "Send" : "Talk it over";
      if (state.done) note.textContent = "End of this conversation.";
    }
    // Start over: forget this box's conversation (what he wrote in the box stays).
    function startOver() {
      state = { first: "", turns: [], extra: false, done: false };
      delete coachSaid[q]; keepCoach(); touch(b.id);
      thread.textContent = ""; reply.value = ""; note.textContent = ""; btn.disabled = false; refresh();
    }
    over.onclick = startOver; coachResets.push(startOver);
    // Show this box's conversation again from what is saved (used when a newer copy arrives from another device).
    coachLoads[q] = function () {
      state = coachSaid[q] || { first: "", turns: [], extra: false, done: false };
      thread.textContent = ""; note.textContent = ""; state.turns.forEach(t => say(t.who, t.text)); refresh();
    };
    state.turns.forEach(t => say(t.who, t.text));
    refresh();

    btn.onclick = async function () {
      const started = state.turns.length > 0;
      const mine = (started ? reply.value : b.value).trim();
      if (mine.length < 2) { note.textContent = started ? "Write your reply first." : "Write your own idea first, then ask."; return; }
      if (started) { state.turns.push({ who: "me", text: mine }); say("me", mine); reply.value = ""; }
      else state.first = mine;
      btn.disabled = true; note.textContent = "Thinking...";
      const coachCount = state.turns.filter(t => t.who === "coach").length;
      const limit = COACH_TURNS + (state.extra ? COACH_EXTRA : 0);
      const messages = [{ role: "user", content: COACH_RULES + "\n\nNotes for you only (never repeat them word for word): " +
        b.dataset.hint + "\n\nThe question he was asked: " + q + "\n\nWhat he wrote: " + state.first.slice(0, 1500) }];
      state.turns.forEach(t => messages.push({ role: t.who === "coach" ? "assistant" : "user", content: t.text.slice(0, 1500) }));
      messages[messages.length - 1].content += "\n\n[Instruction for the coach, not from him: " + turnNote(coachCount, state.extra, limit) + "]";
      try {
        const out = await sample(messages, { cache: false });
        let said = (out.text || "").trim();
        if (!said) throw { code: "empty" };
        let last = coachCount + 1 >= limit;
        if (/^\W*MORE\W/i.test(said)) {                  // the coach asked for one more turn
          said = said.replace(/^\W*MORE\W+/i, "").trim();
          if (last && !state.extra) { state.extra = true; last = false; }
        }
        state.turns.push({ who: "coach", text: said }); say("coach", said);
        state.done = last; note.textContent = "";
        coachSaid[q] = state; keepCoach(); touch(b.id);
      } catch (e) {
        if (started) { state.turns.pop(); thread.lastChild.remove(); reply.value = mine; }   // let him send it again
        if (e && e.code === "not_granted") { row.remove(); return; }
        note.textContent = e && e.code === "rate_limited" ? "The coach is busy. Try again in a few minutes."
                                                          : "The coach could not answer just now.";
      }
      btn.disabled = false; refresh();
    };
  });
}
if (online) window.claude.use("sample").then(s => { if (s) addCoach(s); }).catch(() => {});

// ---------------------------------------------------------------------------
// Saved storage (online only): each box, with its conversation, is also kept
// with the page itself, one small record per box. That way the notes follow
// the Claude account to another device, and can be read back later.
// Offline, everything stays in this browser as before.
// ---------------------------------------------------------------------------
let cloud = null, cloudReady = false;
const cloudPending = {}, cloudTimers = {}, cloudChains = {};
function cloudNote(ok) {
  $("cloudState").textContent = ok ? "Saved to your Claude account." : "Could not reach the saved copy. Your answers are still kept in this browser.";
}
function cloudSave(id) {
  if (!cloud) return;
  if (!cloudReady) { cloudPending[id] = 1; return; }       // wait until the saved copy has been read once
  clearTimeout(cloudTimers[id]); cloudTimers[id] = setTimeout(() => { cloudTimers[id] = 0; cloudPush(id); }, 1500);
}
// Send a waiting change now (used on reset, and when the page is being left).
function cloudFlush(id) { if (cloud && cloudReady && cloudTimers[id]) { clearTimeout(cloudTimers[id]); cloudTimers[id] = 0; cloudPush(id); } }
addEventListener("pagehide", () => boxes.forEach(b => cloudFlush(b.id)));
document.addEventListener("visibilitychange", () => { if (document.hidden) boxes.forEach(b => cloudFlush(b.id)); });
function cloudPush(id) {
  const b = $(id); if (!b) return;
  const q = b.dataset.q;
  const record = { id, page: PAGE.id, q, answer: b.value, talk: coachSaid[q] || null, updated: stamps[id] || Date.now() };
  cloudChains[id] = (cloudChains[id] || Promise.resolve())   // one write at a time for each box
    .then(() => cloud.doc("boxes/" + id).set(record)).then(() => cloudNote(true), () => cloudNote(false));
}
async function cloudStart(db) {
  cloud = db;
  const seen = {};
  try {
    const snap = await Promise.race([db.collection("boxes").get(),
      new Promise((ok, fail) => setTimeout(() => fail(new Error("slow")), 10000))]);
    (snap.docs || []).forEach(d => {
      const v = d.data(); if (!v || !v.id) return;
      const b = $(v.id); if (!b || !b.dataset.q) return;
      seen[v.id] = 1;
      const q = b.dataset.q, mine = stamps[v.id] || 0, theirs = v.updated || 0;
      if (theirs > mine) {                                 // the saved copy is newer: show it here
        if (document.activeElement !== b) b.value = v.answer || "";
        store[q] = b.value; stamps[v.id] = theirs;
        if (v.talk && v.talk.turns) coachSaid[q] = JSON.parse(JSON.stringify(v.talk)); else delete coachSaid[q];
        if (coachLoads[q]) coachLoads[q]();
      } else if (mine > theirs) cloudPending[v.id] = 1;    // this browser is newer: send it
    });
    keepLocal(); keepCoach();
    boxes.forEach(b => { if (stamps[b.id] && !seen[b.id] && (b.value.trim() || coachSaid[b.dataset.q])) cloudPending[b.id] = 1; });
    cloudNote(true);
  } catch (e) { cloudNote(false); }
  cloudReady = true;
  Object.keys(cloudPending).forEach(cloudPush);
}
if (online) window.claude.use("db").then(db => { if (db) cloudStart(db); }).catch(() => {});

