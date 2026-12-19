(function (root) {
'use strict';

const PREFIX='#sigma=';
const MAX_ENCODED=2400;

function encode(source) {
  if(!source.trim())throw Error('数式を入力してください。');
  let value;
  try {value=encodeURIComponent(source);}catch {throw Error('数式にリンクへ変換できない文字があります。');}
  if(value.length>MAX_ENCODED)throw Error('数式が長いためリンクにできません。数式を直接コピーしてください。');
  return value;
}
function makeLink(page, source) {
  const url=new URL(page);
  if(!['https:','http:'].includes(url.protocol))throw Error('HTTPS または HTTP のページで共有リンクを作成してください。');
  url.username=''; url.password=''; url.search='';
  url.hash=PREFIX+encode(source);
  return url.href;
}
function readLink(fragment) {
  if(!fragment.startsWith(PREFIX))return {kind:'none'};
  const encoded=fragment.slice(PREFIX.length);
  if(encoded.length>MAX_ENCODED)return {kind:'invalid'};
  try {
    const source=decodeURIComponent(encoded);
    encode(source); // Check emptiness, Unicode well-formedness and canonical length.
    return {kind:'formula',source};
  }catch {return {kind:'invalid'};}
}

function mount(win,{expression,validate,apply}) {
  const el=id=>win.document.getElementById('sigma-share-'+id);
  const inbound=el('inbound'), outbound=el('outbound');
  let received=null, revision=0;
  function clearCopy() {
    ++revision;
    el('link-label').hidden=true;
    el('link').value='';
    el('status').textContent='';
  }
  function receive() {
    const state=readLink(win.location.hash);
    received=null;
    inbound.hidden=state.kind==='none';
    el('source').textContent='';
    el('source').hidden=el('use').hidden=true;
    if(state.kind==='none')return;
    if(state.kind==='formula'){
      try {validate(state.source);received=state.source;}catch{}
    }
    if(received===null){
      el('note').textContent='リンクの数式を読み込めません。入力欄は変更していません。';
      return;
    }
    el('source').textContent=received;
    el('source').hidden=el('use').hidden=false;
    el('note').textContent='読み込むと入力欄の数式が置き換わります。固定パラメータとクエリの列順は空に戻し、貼り付けたデータは変更しません。';
  }
  win.addEventListener('hashchange',receive);
  expression.addEventListener('input',clearCopy);
  el('dismiss').addEventListener('click',()=>{inbound.hidden=true;});
  el('use').addEventListener('click',()=>{
    if(received===null)return;
    inbound.hidden=true;
    apply(received);
  });
  if(['https:','http:'].includes(win.location.protocol)){
    outbound.hidden=false;
    el('copy').addEventListener('click',async ()=>{
      clearCopy();
      const current=revision;
      let link;
      try {link=makeLink(win.location.href,expression.value);}
      catch(e){el('status').textContent=e.message;return;}
      try {validate(expression.value);}
      catch{el('status').textContent='数式を確認してからリンクを作成してください。';return;}
      el('link').value=link;
      el('link-label').hidden=false;
      try {
        await win.navigator.clipboard.writeText(link);
        if(current===revision)el('status').textContent='数式リンクをコピーしました。';
      }catch {
        if(current!==revision)return;
        el('status').textContent='自動コピーできませんでした。表示中のリンクをコピーしてください。';
        el('link').focus(); el('link').select();
      }
    });
  }
  receive();
}

const api={makeLink,readLink};
if(typeof module!=='undefined')module.exports=api;
root.SigmaFormulaShare=api;

if(typeof document!=='undefined'){
  const field=document.getElementById('expression');
  const id=name=>document.getElementById(name);
  mount(root,{
    expression:field,
    validate:source=>SigmaEngine.parse(source,null),
    apply(source){
      // Change only the formula and its interpretation. Pasted datasets,
      // validation values and generated-code settings stay out of the link.
      root.SigmaFlow.setChoice('sequence');
      id('input-mode').value='sequence';
      id('parameters').value=''; id('query-variables').value='';
      field.value=source; id('error').hidden=true;
      modeChanged();
      field.dispatchEvent(new Event('input',{bubbles:true}));
      field.focus();
      field.setSelectionRange(source.length,source.length);
    }
  });
}
})(typeof globalThis!=='undefined'?globalThis:this);
