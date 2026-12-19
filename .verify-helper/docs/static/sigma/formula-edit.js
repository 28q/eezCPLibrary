(function (root) {
'use strict';

const definitions = {
  sum: {label:'総和', parts:['sum(', ['body','被加数','k'], ',', ['index','添字','k'], ',', ['lower','下限','1'], ',', ['upper','上限','n'], ')']},
  prod: {label:'総積', parts:['prod(', ['body','被乗数','k'], ',', ['index','添字','k'], ',', ['lower','下限','1'], ',', ['upper','上限','n'], ')']},
  fraction: {label:'分数', parts:['((', ['numerator','分子','n'], ')/(', ['denominator','分母','2'], '))']},
  power: {label:'累乗', parts:['((', ['base','底','n'], ')^(', ['exponent','指数','2'], '))']},
  binomial: {label:'二項係数', parts:['binomial(', ['n','上側の整数','n'], ',', ['k','下側の整数','2'], ')']},
  floor: {label:'床関数', parts:['floor(', ['arg','引数','n/2'], ')']},
  ceil: {label:'天井関数', parts:['ceil(', ['arg','引数','n/2'], ')']},
  absolute: {label:'絶対値', parts:['abs(', ['arg','引数','n-3'], ')']},
  min: {label:'最小値', parts:['min(', ['left','第1引数','n'], ',', ['right','第2引数','3'], ')']},
  max: {label:'最大値', parts:['max(', ['left','第1引数','n'], ',', ['right','第2引数','3'], ')']},
  'double-sum': {label:'二重和', parts:['sum(sum(', ['body','被加数','i+j'], ',',
    ['index-inner','内側の添字','j'], ',', ['lower-inner','内側の下限','1'], ',', ['upper-inner','内側の上限','m'],
    '),', ['index-outer','外側の添字','i'], ',', ['lower-outer','外側の下限','1'], ',', ['upper-outer','外側の上限','n'], ')']},
  'floor-sum': {label:'床和', parts:['sum(floor((', ['numerator','分子','3*k+2'], ')/(',
    ['divisor','分母','m'], ')),', ['index','添字','k'], ',', ['lower','下限','0'], ',', ['upper','上限','n-1'], ')']},
  'strided-sum': {label:'刻み付き和', parts:['sum(', ['body','被加数（添字 k）','k^2'], ' for k in range(',
    ['start','開始値（含む）','1'], ',', ['stop','終了値（含まない）','n+1'], ',', ['step','刻み（整数リテラル、0 < |d| ≤ 10¹²）','2'], '))']},
  'residue-sum': {label:'剰余で絞る和', parts:['sum(', ['body','被加数（添字 k）','k^2'], ' for k in range(',
    ['start','開始値（含む）','1'], ',', ['stop','終了値（含まない）','n+1'], ') if k%',
    ['modulus','法 M（1〜64の整数リテラル）','3'], '==', ['residue','剰余 R（0 ≤ R < M）','1'], ')']}
};
const contains = (range, start, end) => range.start <= start && end <= range.end;

// Use the browser's editing history for both templates and function insertion.
function replaceText(input, value, start, end) {
  const doc=input.ownerDocument, original=input.value;
  let notified=false;
  if (typeof doc.execCommand==='function') {
    input.focus();
    input.setSelectionRange(start,end);
    const note=()=>{notified=true;};
    input.addEventListener('input',note,{once:true});
    try { doc.execCommand('insertText',false,value); } catch {}
    finally { input.removeEventListener('input',note); }
  }
  if (input.value===original) input.setRangeText(value,start,end,'end');
  return notified;
}

function dispatchInput(input) {
  input.dispatchEvent(new input.ownerDocument.defaultView.Event('input',{bubbles:true}));
}

function insertText(input,value,start,end) {
  if(!replaceText(input,value,start,end))dispatchInput(input);
}

// A textarea stays the only source of truth. Slots are selections over its raw
// text, never extra parser tokens, and are discarded if a delimiter is edited.
function mount(input, toolbar) {
  if (!input || !toolbar) return;
  let frames = [], text = input.value, pending = null, composing = false;
  let lastFrame, lastIndex;
  const win = input.ownerDocument.defaultView;
  const active = () => frames[frames.length - 1];
  const announce = (offSlot = false) => {
    const frame = offSlot ? undefined : active(), slot = frame && frame.slots[frame.index];
    if (frame === lastFrame && frame?.index === lastIndex) return;
    lastFrame = frame;
    lastIndex = frame?.index;
    const detail = slot ? {
      template: frame.kind, templateLabel: definitions[frame.kind].label,
      slot: slot.key, label: slot.label, index: frame.index, total: frame.slots.length
    } : null;
    input.dispatchEvent(new win.CustomEvent('sigma-template-change', {bubbles:true, detail}));
  };
  const select = (frame, index) => {
    frame.index = index;
    const slot = frame.slots[index];
    input.focus();
    input.setSelectionRange(slot.start, slot.end);
    announce();
  };
  const finish = (caret) => {
    frames = [];
    if (caret !== undefined) input.setSelectionRange(caret, caret);
    announce();
  };

  function updateFrames(start, end, length) {
    const diff = length - (end - start);
    let keep = frames.length;
    for (let i = 0; i < frames.length; i++) {
      const frame = frames[i];
      const index = frame.slots.findIndex(slot => contains(slot, start, end));
      if (index >= 0) {
        frame.index = index;
        frame.end += diff;
        frame.slots[index].end += diff;
        for (let j = index + 1; j < frame.slots.length; j++) {
          frame.slots[j].start += diff;
          frame.slots[j].end += diff;
        }
      } else if (end <= frame.start) {
        frame.start += diff;
        frame.end += diff;
        for (const slot of frame.slots) { slot.start += diff; slot.end += diff; }
      } else if (start < frame.end) {
        keep = i;
        break;
      }
    }
    frames.length = keep;
  }

  // beforeinput disambiguates edits of repeated characters at slot boundaries.
  // A prefix/suffix diff also handles Undo, autocorrect and IME-driven input.
  function sync() {
    const next = input.value;
    if (next === text) { pending = null; return; }
    if (frames.length) {
      let start = 0, end = text.length, nextEnd = next.length;
      if (pending && pending.text === text &&
          next.startsWith(text.slice(0, pending.start)) && next.endsWith(text.slice(pending.end)) &&
          next.length >= pending.start + text.length - pending.end) {
        start = pending.start;
        end = pending.end;
        nextEnd = next.length - (text.length - end);
      } else {
        while (start < end && start < nextEnd && text[start] === next[start]) start++;
        while (end > start && nextEnd > start && text[end - 1] === next[nextEnd - 1]) { end--; nextEnd--; }
      }
      updateFrames(start, end, nextEnd - start);
      announce();
    }
    pending = null;
    text = next;
  }

  function locate(start,end) {
    for (let i = frames.length - 1; i >= 0; i--) {
      const index = frames[i].slots.findIndex(slot => contains(slot,start,end));
      if (index >= 0) { frames.length = i + 1; return index; }
    }
    return -1;
  }

  function insert(kind) {
    sync();
    const {selectionStart:start, selectionEnd:end} = input;
    const selected = input.value.slice(start,end);
    const slots = [];
    let value = '';
    for (const part of definitions[kind].parts) {
      if (typeof part === 'string') { value += part; continue; }
      const [key,label,fallback] = part;
      const slotStart = start + value.length;
      value += slots.length === 0 && selected ? selected : fallback;
      slots.push({key,label,start:slotStart,end:start+value.length});
    }
    if (locate(start,end) < 0) frames = [];
    const original=input.value, expected=original.slice(0,start)+value+original.slice(end);
    pending={text,start,end};
    const alreadyNotified=replaceText(input,value,start,end);
    sync();
    const frame = {kind,slots,start,end:start+value.length,index:0};
    if (input.value!==expected) finish();
    else if (selected && slots.length === 1) {
      // The selection already fills this unary template. Keep it verbatim
      // and move the caret after the wrapper instead of selecting a missing slot.
      input.focus();
      input.setSelectionRange(frame.end,frame.end);
      announce();
    } else {
      frames.push(frame);
      select(frame, selected ? 1 : 0);
    }
    if (!alreadyNotified) dispatchInput(input);
  }

  function click(event) {
    const button = event.target.closest('button[data-template]');
    if (!button || !toolbar.contains(button) || button.disabled ||
        !Object.hasOwn(definitions,button.dataset.template) ||
        input.disabled || input.readOnly || composing) return;
    event.preventDefault();
    insert(button.dataset.template);
  }
  function beforeInput() {
    pending = {text:input.value,start:input.selectionStart,end:input.selectionEnd};
  }
  function compositionStart() { composing = true; }
  function compositionEnd() { composing = false; sync(); }
  function trackSelection() {
    if (composing || !active()) return;
    sync();
    const index = locate(input.selectionStart,input.selectionEnd);
    // Hide guidance while the caret is on delimiters, without losing editable
    // slots if the user taps a field again.
    if (index < 0) { announce(true); return; }
    active().index = index;
    announce();
  }
  function move(direction=1) {
    if ((direction!==1&&direction!==-1)||composing||input.disabled||input.readOnly) return false;
    sync();
    if (!active()) return false;
    const index = locate(input.selectionStart,input.selectionEnd);
    if (index < 0) { finish(); return false; } // Normal Tab navigation outside a slot.
    const frame = active(), next = index + direction;
    if (next >= 0 && next < frame.slots.length) select(frame,next);
    else {
      const caret = direction < 0 ? frame.start : frame.end;
      frames.pop();
      input.focus();
      input.setSelectionRange(caret,caret);
      announce();
    }
    return true;
  }
  function keydown(event) {
    if (event.defaultPrevented || event.isComposing || event.keyCode === 229 || composing) return;
    if (event.key !== 'Tab' && event.key !== 'Escape') return;
    if (event.altKey || event.ctrlKey || event.metaKey) return;
    if (event.key === 'Tab') {
      if(move(event.shiftKey ? -1 : 1))event.preventDefault();
      return;
    }
    sync();
    if(!active())return;
    event.preventDefault();
    finish(input.selectionEnd);
  }

  const events = [
    [toolbar,'click',click], [input,'keydown',keydown],
    [input,'beforeinput',beforeInput], [input,'input',sync],
    [input,'selectionchange',trackSelection],
    [input,'compositionstart',compositionStart], [input,'compositionend',compositionEnd]
  ];
  for (const [target,type,handler] of events) target.addEventListener(type,handler);
  return {move,destroy() {
    for (const [target,type,handler] of events) target.removeEventListener(type,handler);
    finish();
  }};
}

const api = {mount,insertText};
if (typeof module !== 'undefined') module.exports = api;
root.SigmaFormulaEdit = api;
})(typeof globalThis !== 'undefined' ? globalThis : this);
