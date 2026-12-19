(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine.js'):null);
const Q=root.SigmaQueries||(typeof require!=='undefined'?require('./queries.js'):null);
const NAME=/^[a-zA-Z_][\w]*$/;
const VALUE=/^-?\d+(?:\s*\/\s*\d+)?$/;

function inspect(source,raw){
  const ast=root.SigmaInput?.parsePreview?root.SigmaInput.parsePreview(source):E.parse(source,null);
  const names=E.freeVariables(ast);
  let bound;
  try{bound=Q.parameters(raw);}
  catch(e){return {error:e.message,names,free:[],fixed:[]};}
  return {names,free:names.filter(x=>!Object.hasOwn(bound,x)),
    fixed:names.filter(x=>Object.hasOwn(bound,x)).map(name=>({name,value:String(bound[name])}))};
}
function append(source,raw,name,entered){
  // Use the same free-name and binding rules as the worker, including binders.
  const state=inspect(source,raw);
  if(state.error)throw Error(state.error);
  if(!NAME.test(name)||!state.free.includes(name))throw Error('この変数は新しく固定できません。');
  const value=entered.trim();
  if(!VALUE.test(value))throw Error('固定値は整数または分数で入力してください（例: 2、-3/4）。');
  const delimiter=raw.trim()?(/[,;\n]\s*$/.test(raw)?' ':', '):'';
  const next=raw+delimiter+name+'='+value;
  Q.parameters(next);
  return next;
}
function valueRange(raw,name){
  for(const entry of raw.matchAll(/[^,;\n]+/g)){
    const m=/^\s*([a-zA-Z_][\w]*)\s*=\s*(-?\d+(?:\s*\/\s*\d+)?)\s*$/.exec(entry[0]);
    if(!m||m[1].toLowerCase()!==name)continue;
    // Skip the variable/equal prefix; the rest of the selected text is the
    // original, unreduced representation of the bound rational.
    const offset=entry[0].indexOf(m[2],entry[0].indexOf('=')+1)+entry.index;
    return [offset,offset+m[2].length];
  }
  return null;
}

function mount(doc){
  const id=x=>doc.getElementById(x),el=x=>id('sigma-binding-'+x);
  const params=id('parameters'),source=id('expression'),controls=el('controls');
  const draft=el('value'),status=el('status'),list=el('list');
  let oldSource,oldRaw,selected=null,state=null;
  function editing(){
    el('editor').hidden=!selected;
    if(selected)el('label').textContent=selected+' の固定値';
    for(const button of list.querySelectorAll('[data-binding-free]'))
      button.setAttribute('aria-expanded',String(button.dataset.bindingFree===selected));
  }
  function choose(name){
    if(selected===name){draft.focus();return;}
    selected=name;
    draft.value='';
    status.textContent='';
    editing();
    draft.focus();
  }
  function refresh(){
    if(oldSource===source.value&&oldRaw===params.value)return;
    oldSource=source.value;oldRaw=params.value;
    status.textContent='';
    state=null;
    try{if(source.value.trim())state=inspect(source.value,params.value);}catch{}
    controls.hidden=!state?.names.length;
    if(!state?.free.includes(selected)){selected=null;draft.value='';}
    list.replaceChildren();
    editing();
    if(controls.hidden)return;
    if(state.error){status.textContent=state.error;return;}
    for(const name of state.names){
      const bound=state.fixed.find(x=>x.name===name);
      const button=doc.createElement('button');
      button.type='button'; button.className='secondary';
      if(bound){
        button.textContent=name+' = '+bound.value;
        button.dataset.bindingFixed=name;
        button.title='固定パラメータ欄で '+name+' の値を編集';
        button.setAttribute('aria-label',button.textContent+'（固定済み・入力欄で編集）');
        button.addEventListener('click',()=>{
          params.focus();
          const range=valueRange(params.value,name);
          if(range)params.setSelectionRange(...range);
        });
      }else{
        button.textContent=name+' を固定';
        button.dataset.bindingFree=name;
        button.setAttribute('aria-controls','sigma-binding-editor');
        button.addEventListener('click',()=>choose(name));
      }
      list.append(button);
    }
    editing();
  }
  function commit(){
    if(!selected)return;
    const name=selected;
    try{
      const next=append(source.value,params.value,name,draft.value);
      params.value=next;
      selected=null; draft.value='';
      params.dispatchEvent(new Event('input',{bubbles:true}));
      refresh();
      status.textContent=name+' を固定しました。';
      list.querySelector('[data-binding-fixed="'+name+'"]')?.focus();
    }catch(e){status.textContent=e.message;draft.focus();}
  }
  function cancel(){
    const name=selected;
    selected=null;draft.value='';status.textContent='';
    editing();
    if(name)list.querySelector('[data-binding-free="'+name+'"]')?.focus();
  }
  el('apply').addEventListener('click',commit);
  el('cancel').addEventListener('click',cancel);
  draft.addEventListener('input',()=>{status.textContent='';});
  draft.addEventListener('keydown',e=>{
    if(e.isComposing||e.keyCode===229)return;
    if(e.key==='Enter'){e.preventDefault();commit();}
    if(e.key==='Escape'){e.preventDefault();cancel();}
  });
  refresh();
  return refresh;
}

const api={inspect,append,valueRange};
if(typeof module!=='undefined')module.exports=api;
root.SigmaBindings=api;
if(typeof document!=='undefined')api.refresh=mount(document);
})(typeof globalThis!=='undefined'?globalThis:this);
