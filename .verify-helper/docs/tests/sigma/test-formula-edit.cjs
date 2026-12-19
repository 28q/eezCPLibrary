'use strict';
const assert = require('node:assert/strict');
const {mount,insertText} = require('./formula-edit.js');
const E = require(process.argv[2] || './engine.js');

class CustomEvent extends Event {
  constructor(type,options){super(type,options);this.detail=options.detail;}
}
class Textarea extends EventTarget {
  value = '';
  selectionStart = 0;
  selectionEnd = 0;
  ownerDocument = {defaultView:{Event,CustomEvent}};
  focus() { this.focused = true; }
  setSelectionRange(start,end) { this.selectionStart=start;this.selectionEnd=end; }
  setRangeText(value,start,end) {
    this.value=this.value.slice(0,start)+value+this.value.slice(end);
    this.setSelectionRange(start+value.length,start+value.length);
  }
}
// Native insertion notifies once. A rejected or missing command still updates
// the editor and notifies the calculation/preview flow once.
for (const kind of ['native','missing','rejected']) {
  const input=new Textarea();
  input.value='n+1';
  let states=[];
  input.addEventListener('input',()=>states.push(input.value));
  if(kind==='native')input.ownerDocument.execCommand=(command,ui,value)=>{
    assert.equal(command,'insertText');
    input.setRangeText(value,input.selectionStart,input.selectionEnd,'end');
    input.dispatchEvent(new Event('input',{bubbles:true}));
  };
  if(kind==='rejected')input.ownerDocument.execCommand=()=>{throw Error('unsupported');};
  insertText(input,'floor((n+1)/2)',0,3);
  assert.deepEqual(states,['floor((n+1)/2)']);
}
function rig(source='',start=source.length,end=start) {
  const input = new Textarea(), toolbar=new EventTarget();
  toolbar.contains=()=>true;
  let status=null,changes=0;
  input.value=source;
  input.setSelectionRange(start,end);
  input.addEventListener('sigma-template-change',event=>status=event.detail);
  input.addEventListener('input',()=>changes++);
  const editor=mount(input,toolbar);
  return {
    input,editor,
    get status(){return status;},
    get changes(){return changes;},
    get selected(){return input.value.slice(input.selectionStart,input.selectionEnd);},
    get position(){return input.selectionStart;},
    click(template){
      const event=new Event('click',{cancelable:true});
      Object.defineProperty(event,'target',{value:{closest:()=>({dataset:{template}})}});
      toolbar.dispatchEvent(event);
      return event.defaultPrevented;
    },
    key(key,options={}){
      const event=Object.assign(new Event('keydown',{cancelable:true}),{key,...options});
      input.dispatchEvent(event);
      return event.defaultPrevented;
    },
    type(value){
      input.dispatchEvent(new Event('beforeinput'));
      input.setRangeText(value,input.selectionStart,input.selectionEnd);
      input.dispatchEvent(new Event('input'));
    }
  };
}

{
  const r=rig();
  assert(r.click('sum'));
  assert.equal(r.input.value,'sum(k,k,1,n)');
  assert.equal(r.selected,'k');assert.equal(r.status.slot,'body');assert.equal(r.changes,1);
  r.type('k²');
  assert(r.key('Tab'));assert.equal(r.selected,'k');assert.equal(r.status.slot,'index');
  assert(r.key('Tab'));assert.equal(r.selected,'1');assert.equal(r.status.index,2);
  r.type('0');
  assert(r.key('Tab'));assert.equal(r.selected,'n');
  assert(r.key('Tab'));assert.equal(r.position,r.input.value.length);
  assert.equal(r.status,null);
  assert(!r.key('Tab'));
  assert.equal(String(E.evaluate(E.parse(r.input.value),4)),'30');
}
{
  const r=rig('8+n+1',2,5);
  r.click('power');
  assert.equal(r.input.value,'8+((n+1)^(2))');
  assert.equal(r.selected,'2');assert.equal(r.status.slot,'exponent');
  assert(r.key('Tab',{shiftKey:true}));assert.equal(r.selected,'n+1');
  assert(r.key('Tab',{shiftKey:true}));assert.equal(r.position,2);assert.equal(r.status,null);
  assert(!r.key('Tab',{shiftKey:true}));
  assert.equal(String(E.evaluate(E.parse(r.input.value),3)),'24');
}
{
  const r=rig();
  r.click('prod');
  r.click('fraction');
  assert.equal(r.input.value,'prod(((k)/(2)),k,1,n)');
  r.type('k+1');
  assert(r.key('Tab'));assert.equal(r.status.slot,'body');
  assert(r.key('Tab'));assert.equal(r.status.slot,'index');
  assert(r.key('Escape'));assert(!r.key('Escape'));
  assert.equal(r.status,null);assert.equal(r.selected,'');
  assert.equal(String(E.evaluate(E.parse(r.input.value),3)),'1/4');
}
{
  const r=rig();
  r.click('sum');
  r.input.dispatchEvent(new Event('compositionstart'));
  assert(!r.key('Tab'));assert(!r.key('Escape'));assert(!r.click('power'));
  r.type('ｋ');
  r.input.dispatchEvent(new Event('compositionend'));
  assert(!r.key('Tab',{isComposing:true}));
  assert(!r.key('Tab',{keyCode:229}));
  assert(r.key('Tab'));assert.equal(r.selected,'k');
  assert.equal(String(E.evaluate(E.parse(r.input.value),4)),'10');
}
{
  const r=rig('10+1',3,4);
  assert(!r.click('constructor'));
  r.click('fraction');
  r.input.setSelectionRange(0,0);
  assert(!r.key('Tab'));assert.equal(r.status,null);
  assert.equal(String(E.evaluate(E.parse(r.input.value),0)),'21/2');
  r.editor.destroy();
  assert(!r.click('sum'));
}
{
  const r=rig();
  r.click('sum');
  r.input.setSelectionRange(0,r.input.value.length);
  r.type('n^2');
  assert(!r.key('Tab'));assert.equal(r.status,null);
  assert.equal(r.input.value,'n^2');
}
{
  const r=rig('3.75+k');
  // The default atomic template retains precedence when pasted inside an expression.
  r.input.setSelectionRange(0,4);
  r.click('fraction');
  assert.equal(r.input.value,'((3.75)/(2))+k');
  assert.equal(r.selected,'2');
  r.type('4');
  assert.equal(E.format(E.parse(r.input.value,null)),'(((15/4)/4)+k)');
  assert(!r.key('Tab',{ctrlKey:true}));
}
{
  const cases=[
    ['binomial','binomial(n,2)','n',10],
    ['floor','floor(n/2)','n/2',2],
    ['ceil','ceil(n/2)','n/2',3],
    ['absolute','abs(n-3)','n-3',2],
    ['min','min(n,3)','n',3],
    ['max','max(n,3)','n',5]
  ];
  for(const [template,raw,first,value] of cases){
    const r=rig();
    assert(r.click(template));
    assert.equal(r.input.value,raw);
    assert.equal(r.selected,first);
    assert.equal(String(E.evaluate(E.parse(raw),5)),String(value));
  }
}
{
  const r=rig('1+n/3',2,5);
  assert(r.click('ceil'));
  assert.equal(r.input.value,'1+ceil(n/3)');
  assert.equal(r.status,null);
  assert.equal(r.position,r.input.value.length);
  assert(!r.key('Tab'));
}
{
  const r=rig();
  assert(r.click('double-sum'));
  assert.deepEqual(E.freeVariables(E.parse(r.input.value,null)),['n','m']);
  for(const slot of ['body','index-inner','lower-inner','upper-inner','index-outer','lower-outer','upper-outer']){
    assert.equal(r.status.slot,slot);
    assert(r.key('Tab'));
  }
  assert.equal(r.status,null);
  assert.equal(String(E.evaluate(E.parse(r.input.value,null),0,{steps:0},{n:E.q(2),m:E.q(3)})),'21');
}
{
  const r=rig();
  assert(r.click('floor-sum'));
  assert.equal(r.selected,'3*k+2');
  assert(r.key('Tab'));
  assert.equal(r.selected,'m');
  assert.equal(String(E.evaluate(E.parse(r.input.value,null),0,{steps:0},{n:E.q(5),m:E.q(4)})),'8');
}
{
  const r=rig('2+k*k',2,5);
  assert(r.click('strided-sum'));
  assert.equal(r.input.value,'2+sum(k*k for k in range(1,n+1,2))');
  assert.equal(r.selected,'1');
  assert.equal(r.status.slot,'start');
  r.type('n');
  assert(r.editor.move(1));assert.equal(r.selected,'n+1');
  r.type('0');
  assert(r.key('Tab'));assert.equal(r.selected,'2');
  r.type('-2');
  assert(r.editor.move(1));assert.equal(r.status,null);
  assert(!r.editor.move(1));assert.equal(r.changes,4);
  assert.equal(String(E.evaluate(E.parse(r.input.value),5)),'37');
}
{
  const r=rig();
  assert(r.click('residue-sum'));
  assert.equal(r.input.value,'sum(k^2 for k in range(1,n+1) if k%3==1)');
  assert.equal(r.selected,'k^2');
  assert(r.editor.move(1));assert.equal(r.status.slot,'start');
  r.type('-4');
  assert(r.editor.move(1));assert.equal(r.status.slot,'stop');
  assert(r.editor.move(1));assert.equal(r.status.slot,'modulus');
  r.type('2');
  assert(r.editor.move(1));assert.equal(r.selected,'1');
  assert(r.editor.move(1));assert.equal(r.status,null);assert.equal(r.changes,3);
  assert.equal(String(E.evaluate(E.parse(r.input.value),5)),'45');
}
{
  const r=rig();
  assert(r.click('residue-sum'));
  const raw=r.input.value, mod=raw.indexOf('%')+1;
  const seek=(pos)=>{
    r.input.setSelectionRange(pos,pos);
    r.input.dispatchEvent(new Event('selectionchange'));
  };
  seek(mod);assert.equal(r.status.slot,'modulus');
  seek(0);assert.equal(r.status,null);
  seek(mod);assert.equal(r.status.slot,'modulus');
  assert(r.editor.move(1));assert.equal(r.status.slot,'residue');
  assert.equal(r.input.value,raw);assert.equal(r.changes,1);
}
{
  const r=rig('n+2',0,1);
  r.input.ownerDocument.execCommand=(action,showUI,value)=>{
    assert.equal(action,'insertText');assert.equal(showUI,false);assert.equal(r.selected,'n');
    r.type(value); // Native insertion emits a real input event (mocked here).
  };
  assert(r.click('fraction'));
  assert.equal(r.input.value,'((n)/(2))+2');assert.equal(r.selected,'2');
  assert.equal(r.status.slot,'denominator');assert.equal(r.changes,1);
}
console.log('PASS formula editor: insertion, selection wrap, slots, nesting, escape, IME, precedence, lifecycle');
