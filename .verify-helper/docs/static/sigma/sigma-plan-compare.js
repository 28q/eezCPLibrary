(function(root){
'use strict';
const CPP=root.SigmaQueryCPP||(typeof require!=='undefined'?require('./query-cpp.js'):null);

function rows(result){
 const plans=result?.choices||[],auto=CPP.resolvePlan(result||{},'auto');
 if(!auto)return [];
 const selected=plans.find(x=>x.id===auto.id);
 const reason=selected
  ? (selected===plans[0]?'適用できる実装の既定順で選びます。':'この式の形に対応する既定の手法を優先します。')
  : '生成 C++ は入力の大きさに応じて、記載の条件で手法を切り替えます。';
 const make=(id,plan,why='')=>({id,name:plan.name,cost:plan.cost,conditions:plan.condition,grid:CPP.supportsGrid(plan),reason:why});
 return [make('auto',auto,reason),...plans.map(x=>make(x.id,x))];
}

function mount(doc){
 const el=id=>doc.getElementById('query-plan-comparison'+(id?'-'+id:''));
 const panel=el(''), list=el('list'), picker=doc.getElementById('query-algorithm'), output=doc.getElementById('query-output');
 let lastResult,notedTarget,options=[],entries=[];
 function update(result){
  if(result!==lastResult){
   lastResult=result;notedTarget=null;options=rows(result);entries=[];
   list.replaceChildren();
   panel.open=false;panel.hidden=!options.length;
   el('title').textContent='対応する計算法を比較（'+Math.max(0,options.length-1)+'手法）';
   if(!options.length)return;
   for(const option of options){
    const row=doc.createElement('li'),title=doc.createElement('h4'),meta=doc.createElement('dl'),button=doc.createElement('button');
    title.append(option.id==='auto'?'自動：'+option.name:option.name);
    function term(name,text){
     if(!text)return;
     const t=doc.createElement('dt'), d=doc.createElement('dd');
     t.textContent=name;d.textContent=text;
     meta.append(t,d);
    }
    term('計算量',option.cost);
    term('適用条件',option.conditions);
    term('全表出力',option.grid?'対応（最大100万セル・手法ごとの制約あり）':'非対応。クエリ列のみ。');
    button.type='button';button.className='secondary';button.dataset.planComparison=option.id;
    button.addEventListener('click',()=>{
     if(picker.value===option.id)return;
     picker.value=option.id;
     picker.dispatchEvent(new Event('change',{bubbles:true}));
    });
    row.append(title,meta,button);list.append(row);
    entries.push({option,row,button});
   }
  }
  const selected=picker.value,target=output.value;
  if(panel.hidden)return;
  if(target!==notedTarget){
   notedTarget=target;
   const observed=target==='queries'?root.SigmaExplain?.explain?.(result,{target,planId:'auto'})?.selection:'';
   el('note').textContent=[options[0].reason,observed,'計算量と適用条件を比較できます。実測の速さを保証するものではありません。'].filter(Boolean).join(' ');
  }
  for(const {option,row,button} of entries){
   const active=option.id===selected;
   button.textContent=active?'選択中':option.id==='auto'?'自動に戻す':target==='grid'&&!option.grid?'クエリ列で使う':'この手法を使う';
   button.setAttribute('aria-label',button.textContent+'：'+option.name);
   button.setAttribute('aria-pressed',String(active));
   row.classList.toggle('is-selected',active);
  }
  const picked=options.find(x=>x.id===selected);
  const status=picked?'選択中：'+(selected==='auto'?'自動 / ':'')+picked.name+' · '+(target==='grid'?'全表':'クエリ列'):'';
  if(el('status').textContent!==status)el('status').textContent=status;
 }
 return update;
}

const api={rows};
if(typeof module!=='undefined')module.exports=api;
root.SigmaPlanCompare=api;
if(typeof document!=='undefined')api.update=mount(document);
})(typeof globalThis!=='undefined'?globalThis:this);
