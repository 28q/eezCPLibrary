'use strict';
const BUILD='20261228-sigma37';
const E=SigmaEngine,$=id=>document.getElementById(id);
const escapeHTML=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const examples=['sum(binomial(n,k)^2,k,0,n)','sum(stirling2(n,k),k,0,n)','prod(k,k,1,n)','sum(binomial(n,k)^2*binomial(n+k,k)^2,k,0,n)'];
let result=null,workerJob=null,job=0,toastTimer;
const inspectedQueryArrays=new WeakMap();
function math(a){
 a=SigmaMathDisplay.project(a);
 const fence=x=>'<mrow><mo>(</mo>'+x+'<mo>)</mo></mrow>';
 const priority=x=>x.type==='bin'?({'+':1,'-':1,'*':2,'/':2,'^':4}[x.op]):x.type==='neg'?3:5;
 function draw(x){
  if(x.type==='num'){let negative=x.value.a<0n,n=negative?-x.value.a:x.value.a;let value=x.value.b===1n?'<mn>'+n+'</mn>':'<mfrac><mn>'+n+'</mn><mn>'+x.value.b+'</mn></mfrac>';return negative?'<mrow><mo>−</mo>'+value+'</mrow>':value;}
  if(x.type==='var')return '<mi>'+escapeHTML(x.name)+'</mi>';
  if(x.type==='neg')return '<mrow><mo>−</mo>'+(priority(x.x)<3?fence(draw(x.x)):draw(x.x))+'</mrow>';
  if(x.type==='bin'){
   let left=draw(x.left),right=draw(x.right),p=priority(x);
   if(x.op==='/')return '<mfrac>'+left+right+'</mfrac>';
   if(x.op==='^'){if(priority(x.left)<=4||(x.left.type==='num'&&x.left.value.a<0n))left=fence(left);return '<msup>'+left+right+'</msup>';}
   if(priority(x.left)<p)left=fence(left);
   if(priority(x.right)<p||(x.op==='-'&&priority(x.right)===p))right=fence(right);
   let op=x.op==='*'?(x.left.type==='num'&&x.right.type!=='num'?'⁢':'·'):x.op==='-'?'−':x.op;
   return '<mrow>'+left+'<mo>'+op+'</mo>'+right+'</mrow>';
  }
  let [body,k,lo,hi]=x.args;
  if(x.displayResidue){
   const {lower,upper,modulus,residue}=x.displayResidue;
   const interval='<mrow>'+draw(lower)+'<mo>≤</mo>'+draw(k)+'<mo>≤</mo>'+draw(upper)+'</mrow>';
   const congruence='<mrow>'+draw(k)+'<mo>≡</mo>'+draw(residue)+'<mspace width=".3em"/>'+fence('<mrow><mi mathvariant="normal">mod</mi><mspace width=".25em"/>'+draw(modulus)+'</mrow>')+'</mrow>';
   const limits='<mtable columnalign="center"><mtr><mtd>'+interval+'</mtd></mtr><mtr><mtd>'+congruence+'</mtd></mtr></mtable>';
   return '<mrow><munder><mo movablelimits="false">'+(x.name==='sum'?'∑':'∏')+'</mo>'+limits+'</munder>'+(priority(body)<=1?fence(draw(body)):draw(body))+'</mrow>';
  }
  if(x.displayRange){
   const {start,stop,step,filter}=x.displayRange;
   const interval='<mrow>'+draw(k)+'<mo>∈</mo><mi mathvariant="normal">range</mi>'+fence('<mrow>'+[start,stop,step].map(draw).join('<mo>,</mo>')+'</mrow>')+'</mrow>';
   const limits=filter?'<mtable columnalign="center"><mtr><mtd>'+interval+'</mtd></mtr><mtr><mtd><mrow>'+draw(filter[0])+'<mo>≤</mo>'+draw(k)+'<mo>≤</mo>'+draw(filter[1])+'</mrow></mtd></mtr></mtable>':interval;
   return '<mrow><munder><mo movablelimits="false">'+(x.name==='sum'?'∑':'∏')+'</mo>'+limits+'</munder>'+(priority(body)<=1?fence(draw(body)):draw(body))+'</mrow>';
  }
  if(x.name==='sum'||x.name==='prod')return '<mrow><munderover><mo movablelimits="false">'+(x.name==='sum'?'∑':'∏')+'</mo><mrow>'+draw(k)+'<mo>=</mo>'+draw(lo)+'</mrow>'+draw(hi)+'</munderover>'+(priority(body)<=1?fence(draw(body)):draw(body))+'</mrow>';
  if(x.name==='binomial')return fence('<mfrac linethickness="0">'+draw(body)+draw(k)+'</mfrac>');
  if(x.name==='factorial')return '<mrow>'+(priority(body)<5?fence(draw(body)):draw(body))+'<mo>!</mo></mrow>';
  const names={bell:'B',catalan:'C',fibonacci:'F',lucas:'L',bernoulli:'B',harmonic:'H',stirling2:'S',stirling1:'c',stirling1s:'s'};
  return '<mrow><mi mathvariant="normal">'+escapeHTML(names[x.name]||x.name)+'</mi><mo>⁡</mo>'+fence('<mrow>'+x.args.map(draw).join('<mo>,</mo>')+'</mrow>')+'</mrow>';
 }
 return '<math xmlns="http://www.w3.org/1998/Math/MathML" display="block" aria-label="'+escapeHTML(SigmaMathDisplay.label(a))+'">'+draw(a)+'</math>';
}
let dictionaryReturn=null;
const editorDiagnostic=SigmaFormulaDiagnostics.mount(document,source=>E.parse(source,null),{lookup:lookupFunction});
function lookupFunction(term){
 const editor=$('expression'),search=$('function-search'),category=$('category');
 dictionaryReturn={source:editor.value,start:editor.selectionStart,end:editor.selectionEnd,
  direction:editor.selectionDirection,top:editor.scrollTop,left:editor.scrollLeft,search:search.value,category:category.value};
 $('dictionary-diagnostic-context').hidden=false;
 search.value=term; category.value='すべて';
 view('dictionary'); dictionary();
 search.focus(); search.setSelectionRange?.(term.length,term.length);
}
function returnToFormula(){
 const previous=dictionaryReturn;
 dictionaryReturn=null;
 $('dictionary-diagnostic-context').hidden=true;
 $('function-search').value=previous.search; $('category').value=previous.category;
 view('calculator'); dictionary();
 const editor=$('expression');
 editor.focus();
 if(editor.value===previous.source){
  editor.setSelectionRange(previous.start,previous.end,previous.direction);
  editor.scrollTop=previous.top; editor.scrollLeft=previous.left;
 }
}
$('dictionary-return').addEventListener('click',()=>view('calculator'));
let previewSource=null;
function preview(){
 editorDiagnostic.clear();
 if($('input-mode').value==='samples'){samplePreview();return;}
 globalThis.SigmaBindings?.refresh();
 const source=$('expression').value,area=$('math-preview'),status=$('parse-status');
 if(!source.trim()){previewSource=null;area.textContent='';status.textContent='';return;}
 try{
  const queries=$('input-mode').value==='queries',params=SigmaQueries.parameters($('parameters').value);
  const ast=queries&&globalThis.SigmaInput?.parsePreview?SigmaInput.parsePreview(source):E.parse(source,queries?null:['n',...Object.keys(params)]);
  if(previewSource!==source){area.innerHTML=math(ast);previewSource=source;}
  status.textContent='入力を確認済み';
  if(queries){const bound=SigmaQueries.bind(source,params,true);$('query-order').textContent='列の順序: '+SigmaQueries.variables(bound,$('query-variables').value).join(' → ');}
 }catch(e){
  previewSource=null;
  if(editorDiagnostic.show(e)){area.textContent='';status.textContent='数式を確認してください';}
  else {area.textContent=source;status.textContent=e.message;}
 }
 if(result)$('stale').hidden=false;
}
function view(name){if(name==='calculator'&&dictionaryReturn){returnToFormula();return;}if(name!=='calculator'){clearCodeSelection('cpp-code');clearCodeSelection('query-code');}document.querySelectorAll('.view').forEach(x=>x.hidden=x.id!==name);$('query-results').hidden=name!=='calculator'||!result||result.mode!=='queries';document.querySelectorAll('.nav').forEach(x=>x.classList.toggle('active',x.dataset.view===name));$('breadcrumb').textContent={calculator:'数式の計算',dictionary:'関数の説明',guide:'入力形式と計算方法',algorithms:'計算法・対応状況'}[name];window.scrollTo({top:0,behavior:'smooth'})}
const resultTablist=$('results').querySelector('[role="tablist"]');
const resultTabs=[...resultTablist.querySelectorAll('[role="tab"][data-tab]')];
function tab(name,{focus=false}={}){
 const chosen=resultTabs.find(tab=>tab.dataset.tab===name);
 if(!chosen)return;
 if(name!=='code')clearCodeSelection('cpp-code');
 for(const button of resultTabs){
  const on=button===chosen;
  button.classList.toggle('active',on);
  button.setAttribute('aria-selected',String(on));
  button.tabIndex=on?0:-1;
  $(button.dataset.tab).hidden=!on;
 }
 if(focus)chosen.focus();
}
resultTablist.addEventListener('keydown',event=>{
 const i=resultTabs.indexOf(event.target);
 if(i===-1||event.altKey||event.ctrlKey||event.metaKey)return;
 const count=resultTabs.length;
 let next;
 if(event.key==='ArrowLeft')next=(i-1+count)%count;
 else if(event.key==='ArrowRight')next=(i+1)%count;
 else if(event.key==='Home')next=0;
 else if(event.key==='End')next=count-1;
 else return;
 event.preventDefault();tab(resultTabs[next].dataset.tab,{focus:true});
});
function insert(example){
 if($('calculator').hidden)view('calculator');
 const field=$('expression'),start=field.selectionStart,end=field.selectionEnd;
 const selected=field.value.slice(start,end),hasSelection=!!selected.trim();
 let text;
 try{text=SigmaFunctionSearch.snippet(example,selected,source=>E.parse(source,null));}
 catch(error){field.focus();field.setSelectionRange(start,end);toast(error.message);return;}
 SigmaFormulaEdit.insertText(field,text,start,end);
 field.focus();
 const marker=example.search(/\(n\b/u);
 if(marker>=0){
  const first=start+marker+(hasSelection?2:1);
  field.setSelectionRange(first,first+(hasSelection?selected.length:1));
 }
}
function toast(text){$('toast').textContent=text;$('toast').hidden=false;clearTimeout(toastTimer);toastTimer=setTimeout(()=>$('toast').hidden=true,2600)}
function revive(x){if(Array.isArray(x))return x.map(revive);if(x&&typeof x==='object'){if(typeof x.a==='bigint'&&typeof x.b==='bigint')return new E.Q(x.a,x.b);for(let k of Object.keys(x))x[k]=revive(x[k])}return x}
function cancelWorker(){
 const previous=workerJob;
 workerJob=null;
 previous?.cancel();
}
let calculationOrigin=null, calculationFocusMoved=false;
document.addEventListener('focusin',event=>{
 if(calculationOrigin&&event.target!==calculationOrigin&&event.target!==$('cancel-calculation'))calculationFocusMoved=true;
});
function setCalculating(active,{origin=null,finish=false,cancel=false}={}){
 const focused=document.activeElement, wasOnCancel=focused===$('cancel-calculation');
 if(active){calculationOrigin=origin;calculationFocusMoved=false;}
 $('busy').hidden=!active;
 for(const id of ['calculate','sample-calculate','sigma-run-values']){
  const button=$(id);
  if(button)button.disabled=active;
 }
 if(!active){
  const previous=calculationOrigin, moved=calculationFocusMoved;
  calculationOrigin=null;
  // A disabled Run button can drop focus to the body. Restore only that
  // transient loss, or an explicit use of the now-disappearing Cancel button.
  if(cancel||wasOnCancel||finish&&!moved&&previous&&focused===document.body){
   const mode=$('input-mode').value;
   const target=previous?.getClientRects().length?previous:
    mode==='samples'?$('sample-calculate'):mode==='queries'&&!$('sigma-run-values').hidden?$('sigma-run-values'):$('calculate');
   target.focus();
  }
 }
}
$('cancel-calculation').addEventListener('click',()=>{
 if($('busy').hidden)return;
 job++;
 cancelWorker();
 setCalculating(false,{cancel:true});
 toast('計算を中断しました。入力は変更していません。');
});
function runWorker(source,options){
 const active=SigmaWorkerJob.start(new Worker('worker.js?v='+BUILD),{request:{source,options},build:BUILD,decode:revive});
 workerJob=active;
 return active.promise.finally(()=>{if(workerJob===active)workerJob=null;});
}
async function run(event){
 if($('input-mode').value!=='samples'&&editorDiagnostic.hasCurrent()){
  // A free query coordinate can look invalid before the workflow switches
  // modes. Block only syntax errors confirmed with unrestricted free names.
  try{E.parse($('expression').value,null);}catch(e){if(editorDiagnostic.show(e)){invalidate();$('error').hidden=true;editorDiagnostic.focus();return;}}
 }
 if(globalThis.SigmaFlow&&!SigmaFlow.beforeRun())return;let id=++job,source=$('expression').value,options={mode:$('input-mode').value,samples:$('sample-data').value,...sampleDataOptions(),sampleStart:Number($('sample-start').value),variables:$('query-variables').value,parameters:$('parameters').value,queries:globalThis.SigmaFlow?.normalizedQueries() ?? $('query-points').value,array:$('query-array').value,start:Number($('start').value),count:Number($('count').value),maxOrder:Number($('max-order').value),maxDegree:Number($('max-degree').value),maxUnknowns:Number($('max-unknowns').value),maxAttempts:Number($('max-attempts').value),exactSearch:$('exact-search').checked},time=performance.now();cancelWorker();$('error').hidden=true;setCalculating(true,{origin:event?.currentTarget});
 try{
  let data;
  if(location.protocol==='file:'){
   await new Promise(r=>setTimeout(r,20));
   if(id!==job)return;
   data=SigmaQueries.run(source,options);
  }else data=await runWorker(source,options);
  if(id!==job)return;if(!data||(!['queries','samples','samples-nd'].includes(data.mode)&&(!data.simple||!data.structure||!data.search)))throw Error('解析結果に必要な情報がありません。計算用ファイルを一式更新してください。');result=data;if(data.mode==='queries')inspectedQueryArrays.set(data,options.array);render();globalThis.SigmaFlow?.renderResult(data);$('stale').hidden=source===$('expression').value&&options.start===Number($('start').value)&&options.count===Number($('count').value)&&options.maxOrder===Number($('max-order').value)&&options.maxDegree===Number($('max-degree').value);$('query-timing').textContent=Math.round(performance.now()-time)+' ms';$('timing').textContent=(data.count||options.count)+' terms · '+Math.round(performance.now()-time)+' ms';try{localStorage.setItem('sigma-lab-input',source);localStorage.setItem('sigma-lab-state',JSON.stringify({source,mode:options.mode,samples:options.samples,sampleFormat:options.sampleFormat,sampleDimensions:options.sampleDimensions,sampleStart:options.sampleStart,sampleMod:options.sampleMod??'',search:pickSearchSettings(options),variables:options.variables,parameters:options.parameters,queries:options.queries,array:options.array}))}catch{}}
 catch(e){if(id!==job||e===SigmaWorkerJob.CANCELLED)return;console.error(e);$('error').textContent=e.message;$('error').hidden=false;$('results').hidden=true;$('query-results').hidden=true;if(result)$('stale').hidden=false}finally{if(id===job)setCalculating(false,{finish:true})}
}
function renderSamplePredictions(predictions){
 const host=$('sample-predictions');
 const lines=predictions.map(p=>'a('+p.n+')'+(p.value===null?' は未定義（分母 0）':' = '+p.value));
 const title='次の値の予測（未証明）',text=lines.join('、');
 if(text.length<=250){host.textContent=text?title+': '+text:'';return;}
 const details=document.createElement('details'),summary=document.createElement('summary'),list=document.createElement('ul');
 summary.textContent=title+'を表示 · '+lines.length+'件';
 for(const text of lines){
  const li=document.createElement('li');li.textContent=text;list.append(li);
 }
 details.append(summary,list);host.replaceChildren(details);
}
function renderModulus(result){
 const p=result.modulus??998244353;
 $('algorithm-badge').textContent='mod '+p;
 $('sequence-table-title').textContent=result.modulus?'剰余のテーブル（mod '+p+'）':'厳密値のテーブル';
 document.querySelector('#overview .result-grid').hidden=!!result.modulus;
 for(const mode of ['fast-nth','fast-prefix']){
  const option=document.querySelector('#code-mode option[value="'+mode+'"]');
  option.textContent=option.textContent.replace(/mod \d+/,'mod '+p);
 }
 if(result.modulus&&$('code-mode').value==='recurrence')$('code-mode').value='fast-nth';
}
function render(){if(result.mode==='queries'){renderQueries();return;}
 renderModulus(result);
 if(result.mode==='samples-nd'){renderSampleND();return;}
 const returnToSequenceSamples=result.mode==='samples'&&$('results').hasAttribute('data-samples-nd');
 $('results').removeAttribute('data-samples-nd');$('sample-nd-overview').hidden=true;
 if(returnToSequenceSamples)tab('overview');
 $('value-columns').innerHTML='<th scope="col">n</th><th scope="col">a(n) · '+(result.modulus?'mod '+result.modulus:'厳密値')+'</th><th scope="col">用途</th>';
 $('query-results').hidden=true;const isData=result.mode==='samples';const heldRows=isData&&Array.isArray(result.search.holdoutRows)?new Set(result.search.holdoutRows):null;
 const held=i=>isData?(heldRows?heldRows.has(i):i>=result.search.train):(result.g&&!result.g.proven&&i>=result.g.train);
 $('sample-summary').hidden=!isData;$('identity-badge').className='badge '+(isData?'amber':'green');$('identity-title').textContent=isData?'データに一致する多項式候補':'式の簡約';if(isData){$('sample-notice').textContent=result.sampleNotice;renderSamplePredictions(result.predictions);}let {simple,steps,seq,g,gf,start,count}=result;$('results').hidden=false;$('terms-badge').textContent=count;$('simplified').innerHTML=simple?math(simple):'—';$('identity-badge').textContent=steps.length?'恒等式で変形':'入力の定義';$('identity-note').textContent=steps.length?'n ≥ 0 の整数で成り立つ、登録済みの変形規則を適用しました。':'登録済みの簡約規則では、これ以上変形できませんでした。';if(isData){$('identity-badge').textContent=simple?'推測・未証明':'未検出';$('identity-note').textContent=result.sampleNotice;}$('steps').hidden=!steps.length;$('step-list').innerHTML=steps.map(s=>'<li>'+escapeHTML(s)+'</li>').join('');
 if(isData&&result.fast?.kind==='quasipolynomial'){
  const plan=result.fast;
  $('identity-title').textContent='剰余別の多項式候補：周期 '+plan.period;
  $('identity-badge').textContent='推測・未証明';
  const rows=plan.branches.map((p,r)=>{
   const row=document.createElement('div');
   row.textContent='n ≡ '+r+' (mod '+plan.period+')：'+E.polyText(p);
   return row;
  });
  $('simplified').replaceChildren(...rows);
 }
 if(isData&&result.fast?.kind==='rational-values'){
  const {A,B}=result.fast;
  $('identity-title').textContent='有理関数の候補';
  $('identity-badge').textContent='推測・未証明';
  $('simplified').textContent='a(n) = ('+E.polyText(A)+') / ('+E.polyText(B)+')';
 }
 if(isData&&result.fast?.kind==='eventual-periodic'){
  const plan=result.fast;
  $('identity-title').textContent='途中から周期的な数列の候補';
  $('identity-badge').textContent='推測・未証明';
  const rows=['n = '+plan.start+' … '+(plan.begin-1)+'：前置列を使用',
   'n ≥ '+plan.begin+'：'+plan.tail.join('、')+' を反復'].map(line=>{
   const el=document.createElement('div');el.textContent=line;return el;
  });
  $('simplified').replaceChildren(...rows);
 }
 if(isData&&result.fast?.kind==='sparse-exponential-values'){
  const plan=result.fast,offset=plan.start?'n−'+plan.start:'n';
  $('identity-title').textContent='指数和の候補';
  $('identity-badge').textContent='推測・未証明';
  const text=(plan.constant.zero()?[]:[String(plan.constant)]).concat(plan.terms.map(({base,coefficient})=>
   '('+coefficient+') · ('+base+')^('+offset+')'));
  $('simplified').textContent='a(n) = '+text.join(' + ');
 }
 if(isData&&result.fast?.kind==='piecewise-polynomial'){
  const plan=result.fast;
  $('identity-title').textContent='切替1回の区分多項式候補';
  $('identity-badge').textContent='推測・未証明';
  const rows=['n < '+plan.threshold+'：'+E.polyText(plan.left),'n ≥ '+plan.threshold+'：'+E.polyText(plan.right)].map(line=>{
   const row=document.createElement('div');row.textContent=line;return row;
  });
  $('simplified').replaceChildren(...rows);
 }
 const strided=isData&&result.fast?.kind==='stride-recurrence';
 document.querySelector('#code-mode option[value="fast-prefix"]').disabled=!!strided;
 if(strided){
  const {start,stride,g}=result.fast;
  if($('code-mode').value==='fast-prefix')$('code-mode').value='fast-nth';
  $('identity-title').textContent='等間隔の部分列の候補';
  $('identity-badge').textContent='推測・未証明';
  $('simplified').textContent='b(k) = a('+start+' + '+stride+'k)（k ≥ 0）／'+
    E.recurrenceText(g).replace(/\ba\(/g,'b(').replace(/\bn\b/g,'k');
 }
 const gfIssue=gf?.algebraic?SigmaFastCPP.algebraicFieldIssue(result):null;
 const gfChecked=gf?.validation?' 先頭'+gf.validation.train+'係数で推定し、残り'+gf.validation.holdout+'係数で独立検算。':'';
 $('gf-formula').textContent=gf?gf.formula:'—';$('gf-badge').textContent=gf?(gf.proven?'既知の '+(gf.kind.includes('指数')?'EGF':'OGF'):'推測・未証明'):'未検出';$('gf-note').textContent=isData&&gf?'入力データから得た未証明の候補。G(x)=Σ a('+(result.fast.kind==='polynomial'?0:start)+'+k)x^k。':gf?(gf.kind+' · '+(gf.proven?'定義・既知の公式から取得。':gf.algebraic?'G(x)=Σ a(n)xⁿ。入力から推定した未証明の関係式。'+gfChecked+(gfIssue?' '+gfIssue:''):'定数係数の漸化式候補から構成。')):(result.algebraicNotice||(start!==0?'母関数を調べるには開始 n を 0 にしてください。':'登録公式・有理型候補では検出できませんでした。存在しないことを意味しません。'));
 $('recurrence').textContent=g?(result.modulus?E.recurrenceText(g).replace(/ = 0$/,' ≡ 0 (mod '+result.modulus+')'):E.recurrenceText(g)):strided?'元の数列の漸化式は未検出です。「等間隔の部分列の候補」に、部分列だけの漸化式を表示しています。':'探索範囲内に、検算を通過する候補はありません。';$('rec-badge').textContent=g?(g.proven?'記号的検証済み':'推測・未証明'):'未検出';$('rec-note').textContent=g?'階数 '+g.order+' · 係数の次数 '+g.degree+(g.proven?' · 記号的に検証。':' · '+g.train+' 項から推測 / 未使用の '+g.holdout+' 項で一致。')+g.method+(g.primes?'（'+g.primes.length+'素数、未知係数'+g.unknowns+'）':'')+'。'+(g.proven?g.certificate:'有限個の一致は証明ではありません。'):'階数 ≤ '+result.search.maxOrder+'、次数 ≤ '+result.search.maxDegree+'、未知係数 ≤ '+result.search.maxUnknowns+'、探索した候補 '+result.search.attempts+'。指定範囲の必要項数の目安は '+result.search.sampleRequirement+' 項です。見つからないことは不存在の証明ではありません。';
 if(!g&&result.recurrenceNotice)$('rec-note').textContent=result.recurrenceNotice;
 $('differential-panel').hidden=!result.differential;if(result.differential){$('differential-formula').textContent=result.differential.formula;$('differential-definition').textContent=result.differential.definition;$('differential-status').textContent=result.differential.proven?'PROVEN — 証明済み漸化式から形式的に導出':'GUESSED — 未証明の漸化式候補に依存します';}$('sequence-label').textContent='n = '+start+' … '+(isData?result.samplePoints[Math.min(7,seq.length-1)].n:start+Math.min(7,seq.length-1));$('sequence').innerHTML=seq.slice(0,8).map((x,i)=>'<div><small>n = '+(isData?result.samplePoints[i].n:start+i)+'</small><b title="'+x+'">'+x+'</b></div>').join('');$('value-rows').innerHTML=seq.map((x,i)=>'<tr class="'+(held(i)?'holdout':'')+'"><td>'+(isData?result.samplePoints[i].n:start+i)+'</td><td>'+x+'</td><td>'+(isData?(!held(i)?'入力値・推定用':result.fast?'入力値・検算一致':'入力値・検算用'):g&&!g.proven?(i<g.train?'係数の推定':'独立検算 ✓'):'厳密評価')+'</td></tr>').join('');document.querySelector('#code-mode option[value="direct"]').disabled=isData;document.querySelector('#code-mode option[value="recurrence"]').disabled=!g||!!result.modulus;if(isData&&$('code-mode').value==='direct')$('code-mode').value='fast-nth';if(isData&&!g)$('rec-note').textContent=result.polynomial?'多項式候補を検出しました。 '+result.search.train+'件で決定し、残り'+result.search.holdout+'件で検算しています。':result.sampleNotice;if(!g&&$('code-mode').value==='recurrence')$('code-mode').value='fast-nth';$('structure-note').textContent=result.structure.type+'：'+result.structure.reason;$('algorithm-note').textContent=result.fast?result.fast.method+' ／ '+(result.fast.proven?'恒等式・記号的検証に基づく':'推測に基づく・未証明'):result.modulus?result.sampleNotice:'対応する高速計算法は未検出です。項数・探索上限の変更や厳密値モードを利用してください。';$('complexity-note').textContent=result.fast?'第N項: '+result.fast.nthComplexity+' ／ 列: '+result.fast.prefixComplexity+'。M(t)=O(t log t)。':'';renderCode();}
function renderSampleND(){
 const r=result,names=r.variables,found=SigmaSampleEval.hasCandidate(r);
 $('results').setAttribute('data-samples-nd','');$('results').hidden=false;$('query-results').hidden=true;
 $('sample-nd-overview').hidden=false;$('terms-badge').textContent=r.count;
 $('sample-nd-proof').textContent=found?'推測・未証明':'未検出';
 const kind=r.candidate?.kind;
 const model=kind==='low-rank'?' ／ 軸ごとの積 '+r.candidate.rank+' 個の和（'+names.map((name,i)=>name+'：'+r.candidate.degrees[i]+'次以下').join('、')+'）':
  kind==='separable'?' ／ 軸ごとの因数分解':'';
 $('sample-nd-summary').textContent='入力列: '+names.join('、')+' ／ '+r.search.train+'件を推定用、'+r.search.holdout+'件を独立検算用に分割'+model;
 $('sample-nd-formula').innerHTML=found&&r.simple?math(r.simple):'';
 $('sample-nd-notice').textContent=r.sampleNotice;
 $('sample-nd-grid').textContent=r.grid?.complete?'完全な直積格子（'+r.grid.axes.map(a=>a.length).join(' × ')+'）':
  '散在した点／一部の点がない格子。入力にない点での一致は保証しません。';
 $('value-columns').innerHTML=names.map(x=>'<th scope="col">'+escapeHTML(x)+'</th>').join('')+'<th scope="col">入力値 · 厳密値</th><th scope="col">用途</th>';
 const held=Array.isArray(r.search.holdoutRows)?new Set(r.search.holdoutRows):null;
 $('value-rows').innerHTML=r.samplePoints.map((p,i)=>'<tr'+(held?.has(i)?' class="holdout"':'')+'>'+p.coords.map(x=>'<td>'+escapeHTML(x)+'</td>').join('')+
  '<td>'+escapeHTML(p.value)+'</td><td>'+(!held?'入力点':!held.has(i)?'推定用':found?'検算一致':'検算用')+'</td></tr>').join('');
 SigmaSampleEval.mount($('sample-nd-evaluate'),r,download);
 renderCode();tab('overview');
}
let ndMainFixture=null;
function showNDMainFixture(sample=null){
 if((!sample&&!ndMainFixture)||ndMainFixture?.sample===sample)return;
 const panel=$('sigma-nd-fixture');
 ndMainFixture=null;
 const point=sample?.samplePoints[sample.search.holdoutRows?.[0]];
 if(point){
  try{ndMainFixture={sample,input:point.coords.join(' ')+'\n',output:String(SigmaOptimize.residue(point.value))+'\n'};}
  catch{} // No example if the observed value has no residue.
 }
 panel.hidden=!ndMainFixture;panel.open=false;
 for(const key of ['input','output'])$('sigma-nd-fixture-'+key).value=ndMainFixture?.[key]||'';
 $('sigma-nd-fixture-status').textContent='';
}
for(const key of ['input','output'])$('sigma-nd-fixture-copy-'+key).addEventListener('click',async()=>{
 const current=ndMainFixture,status=$('sigma-nd-fixture-status');
 if(!current)return;
 try{
  await navigator.clipboard.writeText(current[key]);
  if(current===ndMainFixture)status.textContent=(key==='input'?'標準入力':'期待出力')+'をコピーしました。';
 }catch{
  if(current!==ndMainFixture)return;
  status.textContent='自動コピーできませんでした。選択したテキストをコピーしてください。';
  const field=$('sigma-nd-fixture-'+key);field.focus();field.select();
 }
});
function renderSampleNDCode(){
 const hasCandidate=SigmaSampleEval.hasCandidate(result),{reason,holdoutStatus}=result.search;
 $('code-proof').textContent=reason==='coordinate-ambiguous'?'入力座標だけでは候補を区別できません。':
  hasCandidate?'GUESSED — 未証明の多項式候補です。未入力点に対する正しさは保証しません。':
  holdoutStatus==='mismatch'?'候補なし — 独立検算で一致しない点がありました。':
  holdoutStatus==='interrupted'?'候補なし — 計算上限のため独立検算が未完了です。':
  reason==='arithmetic-budget'?'候補なし — 推定中に計算上限に達し、独立検算は未実施です。':
  '候補なし — 推定できる式が見つからず、独立検算は未実施です。';
 $('code-proof').className=hasCandidate?'proof-banner guessed':'proof-banner';
 $('arithmetic-note').textContent='C++17 / 1点の候補値 mod 998244353 / 外部ライブラリ不要';
 try{
  const output=sequenceOutput();showCode('cpp-code',output.code);$('sequence-api').hidden=false;
  $('solve-signature').textContent=output.signature;$('solve-example').textContent=output.example;
  const fixed=(result.fixedAxes??[]).map(({axis,value})=>result.variables[axis]+' = '+value).join('、');
  $('solve-description').textContent='列順に、符号付き64 bit整数の座標を渡します。'+(fixed?'固定軸（'+fixed+'）の範囲外は例外です。':'')+'返り値は候補の値を 998244353 で割った剰余です。';
  $('code-note').textContent='学習点と独立検算点で一致した候補です。'+(output.withMain?'付属 main の入力は、列順に空白で区切った座標1組です（見出し不要）。':'');
  showNDMainFixture(output.withMain?result:null);
  exportNameFeedback('function-name');
  $('download-code').disabled=$('copy-code').disabled=false;
 }catch(e){
  showNDMainFixture();
  const invalidName=exportNameFeedback('function-name',hasCandidate);
  $('cpp-code').replaceChildren();$('sequence-api').hidden=true;
  $('code-note').textContent=invalidName?'':hasCandidate?e.message:result.sampleNotice;$('download-code').disabled=$('copy-code').disabled=true;
 }
}
function sequenceOutput(){if(result.mode==='samples-nd')return SigmaCodeOutput.sampleND(result,$('include-main').checked,$('function-name').value);return SigmaCodeOutput.sequence(result,$('code-mode').value,$('include-main').checked,$('function-name').value)}
function generatedCode(){return sequenceOutput().code}
function queryOutput(){return SigmaCodeOutput.queries(result,$('query-algorithm').value,$('query-output').value,$('query-include-main').checked,$('query-function-name').value)}
function clearCodeSelection(id){
 const help=$(id+'-copy-help'),manual=$(id+'-copy-text');
 if(help.hidden)return;
 help.hidden=manual.hidden=true;
 manual.value='';
}
async function copyGeneratedCode(button,id){
 const code=$(id),text=code.textContent,previous=result,focus=document.activeElement;
 const current=()=>!!previous&&previous===result&&!button.disabled&&text===code.textContent&&!!code.getClientRects().length;
 if(!current())return;
 clearCodeSelection(id);
 try{
  await navigator.clipboard.writeText(text);
  if(current())toast('C++コードをコピーしました');
 }catch{
  // Do not retry with another clipboard API. The user copies the selection.
  if(!current()||(document.activeElement!==focus&&document.activeElement!==button))return;
  const help=$(id+'-copy-help'),manual=$(id+'-copy-text');
  manual.value=text;
  help.hidden=manual.hidden=false;
  manual.focus();
  manual.select();
 }
}
function showCode(id,code){$(id).textContent=code;$(id).innerHTML=SigmaCodeOutput.highlight(code)}
function renderCode(){if(!result)return;clearCodeSelection('cpp-code');if(result.mode==='samples-nd'){renderSampleNDCode();return;}let mode=$('code-mode').value,fast=mode.startsWith('fast-');const ambiguity=result.mode==='samples'&&!result.fast&&!result.g?(result.search.sampleReason==='quasipolynomial-ambiguous'?'準多項式の周期は未確定':result.search.sampleReason==='polynomial-rational-ambiguous'?'多項式と有理関数を区別できません':result.search.exponentialReason==='ambiguous'?'推測候補を区別できません':''):'';const proven=fast?result.fast&&result.fast.proven:mode==='direct'||result.g&&result.g.proven;$('code-proof').textContent=ambiguity||(fast&&!result.fast?'高速計算法は未検出':proven?'PROVEN — 恒等式・定義・記号的証明に基づく':'GUESSED — NOT PROVEN / 有限個の検算は証明ではありません');$('code-proof').className='proof-banner '+(proven?'proven':'guessed');$('arithmetic-note').textContent=fast?'C++17 / mod '+(result.modulus??998244353)+' / 外部ライブラリ不要':'C++17 / Boost / 厳密有理数';try{const output=sequenceOutput();showCode('cpp-code',output.code);$('sequence-api').hidden=false;$('solve-signature').textContent=output.signature;$('solve-example').textContent=output.example;$('solve-description').textContent=output.directRange?'生成 C++ の入力は '+output.directRange.start+' ≤ n ≤ '+output.directRange.end+'（画面の検算範囲とは別）。厳密な有理数を返します。表示は answer.str()。':output.recurrenceRange?'生成 C++ の入力は '+output.recurrenceRange.start+' ≤ n ≤ '+output.recurrenceRange.end+'（画面の検算範囲とは別）。未解決の特異点では例外になります。':result.fast?.kind==='stride-recurrence'?'n = '+result.fast.start+' + '+result.fast.stride+'k（整数 k ≥ 0）の項だけを返します。範囲外は例外です。':mode==='fast-prefix'?'返り値は START='+(result.fast.start||0)+' から添字 n までの値。各要素は 0〜'+((result.modulus??998244353)-1)+' の整数です。':fast?(result.fast.start?'整数 n（n ≥ '+result.fast.start+'）':'非負整数 n')+' を受け取り、第n項を 0〜'+((result.modulus??998244353)-1)+' の整数で返します。':'第n項を多倍長の有理数で返します。answer.str() で表示できます。';exportNameFeedback('function-name');$('download-code').disabled=false;$('copy-code').disabled=false;$('code-note').textContent=fast?(result.fast.method+'。'+(mode==='fast-nth'?'第n項を返します。':'返り値は START='+(result.fast.start||0)+' から添字 n までの列を返します。')+(result.fast.proven?' 恒等式・記号的検証に基づきます。':' 未証明の推測を使用します。')+' 計算量・定義域はコードのコメントと使い方を参照してください。'):mode==='recurrence'?'初期値と専用漸化式だけを出力します。未解決の特異点では例外になります。':'定義から厳密評価する汎用版です。高速化には上の高速モードを選んでください。'}catch(e){const invalidName=exportNameFeedback('function-name',fast?!!result.fast:mode==='recurrence'?!!result.g:result.mode!=='samples');$('sequence-api').hidden=true;$('cpp-code').textContent=invalidName?'':'// '+e.message;$('code-note').textContent=invalidName?'':ambiguity?result.sampleNotice:e.message;$('download-code').disabled=true;$('copy-code').disabled=true}}
function download(text,name,type){let url=URL.createObjectURL(new Blob([text],{type})),a=document.createElement('a');a.href=url;a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(url),5000)}
function dictionary(){
 SigmaFunctionSearch.show(document,E.CATALOG,{readOnly:!!dictionaryReturn,
  insert(example){
   const field=$('expression'),start=field.selectionStart,end=field.selectionEnd;
   const text=SigmaFunctionSearch.snippet(example,field.value.slice(start,end),source=>E.parse(source,null));
   if($('input-mode').value==='samples')$('sigma-formula-source').click();
   view('calculator');
   SigmaFormulaEdit.insertText(field,text,start,end);
   field.focus();
  }
 });
}

function functionButtons(){
 const labels={stirling1:'スターリング数・第一種',stirling1s:'スターリング数・第一種（符号付）',stirling2:'スターリング数・第二種',eulerian:'オイラー数（Eulerian）',euler:'オイラー数（Euler）',lah:'ラー数',totient:'トーシェント',mobius:'メビウス関数'};
 const groups=[...new Set(E.CATALOG.map(f=>f.category))];
 $('function-buttons').innerHTML=groups.map(category=>'<div class="function-group"><h4>'+category+'</h4><div>'+E.CATALOG.filter(f=>f.category===category).map(f=>'<button type="button" class="function-insert" data-function="'+f.id+'" data-insert="'+escapeHTML(f.example)+'" title="'+escapeHTML(f.example+' — '+f.description)+'" aria-describedby="function-help">'+escapeHTML(labels[f.id]||f.name)+'</button>').join('')+'</div></div>').join('');
 function explain(event){let button=event.target.closest('[data-function]');if(!button)return;let f=E.CATALOG.find(f=>f.id===button.dataset.function);$('function-help').innerHTML='<strong>'+escapeHTML(f.name)+'</strong> <code>'+escapeHTML(f.example)+'</code><span>'+escapeHTML(f.description)+' '+escapeHTML(f.formula)+'</span>'}
 $('function-buttons').addEventListener('pointerover',explain);$('function-buttons').addEventListener('focusin',explain);
}
document.addEventListener('click',event=>{let el=event.target.closest('button');if(!el)return;if(el.dataset.view)view(el.dataset.view);if(el.dataset.tab)tab(el.dataset.tab,{focus:!resultTabs.includes(el)});if(el.dataset.insert)insert(el.dataset.insert);if(el.dataset.example!==undefined){globalThis.SigmaFlow?.setChoice('sequence');$('input-mode').value='sequence';modeChanged();$('expression').value=examples[Number(el.dataset.example)];$('start').value=0;preview();view('calculator');tab('overview');run()}});
const expressionInput=$('expression');
let formulaComposing=false;
expressionInput.addEventListener('input',()=>{invalidate();preview()});
expressionInput.addEventListener('compositionstart',()=>{formulaComposing=true;});
for(const event of ['compositionend','blur'])expressionInput.addEventListener(event,()=>{formulaComposing=false;});
expressionInput.addEventListener('keydown',e=>{
 if(e.key!=='Enter'||e.defaultPrevented||formulaComposing||e.isComposing||e.keyCode===229)return;
 if(!e.shiftKey||e.ctrlKey||e.metaKey){e.preventDefault();run(e);}
});
$('calculate').addEventListener('click',run);$('sample-calculate').addEventListener('click',run);$('function-name').addEventListener('input',renderCode);$('query-function-name').addEventListener('input',renderQueryCode);$('code-mode').addEventListener('change',renderCode);$('function-search').addEventListener('input',dictionary);$('category').addEventListener('change',dictionary);['start','count','max-order','max-degree','max-unknowns','max-attempts','exact-search'].forEach(id=>$(id).addEventListener('change',()=>{invalidate()}));
$('download-code').addEventListener('click',()=>{if(result)download(generatedCode(),'sigma.cpp','text/x-c++src')});$('download-csv').addEventListener('click',()=>{if(result?.mode==='samples-nd'){
 const rows=[result.variables.concat('value'),...result.samplePoints.map(p=>p.coords.concat(String(p.value)))];
 download(rows.map(row=>row.join(',')).join('\r\n'),'sigma-values.csv','text/csv;charset=utf-8');return;
 }if(result)download('n,a(n)\r\n'+result.seq.map((x,i)=>(result.mode==='samples'?result.samplePoints[i].n:result.start+i)+','+x).join('\r\n'),'sigma-values.csv','text/csv;charset=utf-8')});$('copy-code').addEventListener('click',e=>copyGeneratedCode(e.currentTarget,'cpp-code'));
const queryExamples=[['二項部分和 / Mo','sum(binomial(n,k),k,0,m)'],['スターリング / DP・NTT','stirling2(n,m)'],['二変数多項式','sum(2*k*k+3*m*k,k,0,n)'],['矩形和','sum(sum(gcd(i,j),j,0,m),i,0,n)'],['floor_sum','sum(floor((3*k+2)/m),k,0,n-1)'],['互いに素な組数','sum(mobius(k)*floor(n/k)*floor(m/k),k,1,min(n,m))'],['配列の区間和','sum(array(k),k,n,m)'],['配列のdistinct','distinct(n,m)'],['配列の最小値','range_min(n,m)'],['二項係数×min / Mo','sum(sum(binomial(n,i)*binomial(m,j)*min(i,j),i,0,n),j,0,n)'],['4変数 / 部分式の合成','sum(binomial(n,i),i,0,m)+a*bell(r)'],['3次元累積和','sum(sum(sum(gcd(i,j)+k,k,0,c),j,0,b),i,0,a)']];
function invalidate(){clearCodeSelection('cpp-code');clearCodeSelection('query-code');result=null;showNDMainFixture();globalThis.SigmaQueryFixture?.update?.(null);job++;cancelWorker();setCalculating(false);$('results').hidden=true;$('query-results').hidden=true;}
function modeChanged(){invalidate();const query=$('input-mode').value==='queries';sampleLayout();$('query-inputs').hidden=!query;$('sequence-settings').hidden=query||$('input-mode').value==='samples';if(result){$('results').hidden=true;$('query-results').hidden=true;}preview();}
function queryModularPreview(value){
 if(value===null)return '—';
 if(value.b%998244353n===0n)return '<abbr title="既約分母が 998244353 の倍数です">分母の逆元なし</abbr>';
 return String(SigmaOptimize.residue(value));
}
function renderQueries(){
 const exact=result.values.filter(row=>row.value!==null&&!row.error).length;
 $('sigma-query-exact-summary').textContent='画面の厳密値（'+result.values.length+'件中'+exact+'件）';
 $('results').hidden=true;$('query-results').hidden=false;$('query-formula').innerHTML=math(result.ast);$('query-algorithm').innerHTML=(result.choices.length?'<option value="auto">自動（推奨）</option>':'')+result.choices.map(p=>'<option value="'+p.id+'">'+escapeHTML(p.name)+'</option>').join('')||'<option value="">対応手法は未検出</option>';$('query-columns').innerHTML=result.variables.map(x=>'<th>'+escapeHTML(x)+'</th>').join('')+'<th>厳密値 / 検算範囲</th><th>mod 998244353</th>';$('query-values').innerHTML=result.values.map(x=>'<tr>'+x.coords.map(v=>'<td>'+v+'</td>').join('')+'<td>'+escapeHTML(x.error||x.value)+'</td><td>'+queryModularPreview(x.value)+'</td></tr>').join('');renderQueryCode();}
function exportNameFeedback(id,check=false){
 const field=$(id),note=$(id+'-error');let message='';
 if(check)try{SigmaCodeOutput.publicName(field.value);}catch(error){message=error.message;}
 if(note.textContent!==message)note.textContent=message;
 note.hidden=!message;
 if(message)field.setAttribute('aria-invalid','true');else field.removeAttribute('aria-invalid');
 return !!message;
}
function queryNameFeedback(check=false){exportNameFeedback('query-function-name',check);}
function renderQueryCode(){if(!result||result.mode!=='queries')return;clearCodeSelection('query-code');let p=SigmaQueryCPP.resolvePlan(result,$('query-algorithm').value);const grid=$('query-output').querySelector('option[value="grid"]');grid.disabled=!!p&&!SigmaQueryCPP.supportsGrid(p);grid.textContent=grid.disabled?'全表（この手法はクエリ列のみ）':'各変数の上限までの全表';if(grid.disabled&&$('query-output').value==='grid')$('query-output').value='queries';globalThis.SigmaPlanCompare?.update?.(result);$('query-code-proof').hidden=!p;$('query-cost').textContent=p?p.cost:'式の形に適用できる実装済みの高速化がありません。計算法・対応状況を確認してください。';$('query-condition').textContent=p?[p.condition,p.gridReason].filter(Boolean).join(' '):'';function explain(p){return [p.name,p.cost,p.derivation,p.definition,p.condition,...(p.parts||[]).map(x=>E.format(x.ast)+'\n'+explain(x.choice))].filter(Boolean).join('\n');}$('query-derivation').hidden=!(p&&(p.derivation||p.parts));$('query-rewrite-details').hidden=$('query-derivation').hidden;$('query-derivation').textContent=p&&p.parts?explain(p):p?[p.derivation,p.definition].filter(Boolean).join('\n'):'';try{const output=queryOutput();showCode('query-code',output.code);$('query-api').hidden=false;$('query-solve-signature').textContent=output.signature;$('query-solve-example').textContent=output.example;$('query-solve-description').textContent=$('query-output').value==='grid'?'各座標と値をまとめて返します。各上限を含み、最後の座標から順に変化します。':'Query の座標順: '+result.variables.join(', ')+'。入力した順序で答えを返します。各値は mod 998244353 の整数です。'+(p.array?' data は0始まりの配列です。':'');$('query-code-note').textContent='C++17 / GCC・Clang / mod 998244353 / 外部ライブラリ不要。mainを付ける場合の入力: '+($('query-output').value==='grid'?result.variables.join('・')+' の上限（それぞれ0から含む）':(p.array?'L、L個の配列値、':'')+'Q、Q行の '+result.variables.join(' '))+'。関数は入力順の答えを返します。計算量の記号と制約は選択した手法の説明を参照してください。';queryNameFeedback();$('query-copy').disabled=false;$('query-download').disabled=false;
 globalThis.SigmaQueryFixture?.update?.(result,{plan:p,target:$('query-output').value,withMain:$('query-include-main').checked,arrayText:inspectedQueryArrays.get(result)});
 }catch(e){queryNameFeedback(!!p);globalThis.SigmaQueryFixture?.update?.(null);$('query-api').hidden=true;$('query-code').textContent='// '+e.message;$('query-code-note').textContent=e.message;$('query-copy').disabled=true;$('query-download').disabled=true;}}
$('query-algorithm').addEventListener('change',renderQueryCode);$('query-output').addEventListener('change',renderQueryCode);
$('input-mode').addEventListener('change',modeChanged);
$('parameters').addEventListener('input',()=>{invalidate();preview();if(result){$('results').hidden=true;$('query-results').hidden=true;}});
$('query-variables').addEventListener('input',()=>{invalidate();preview();});for(const id of ['query-points','query-array'])$(id).addEventListener('input',invalidate);
$('query-download').addEventListener('click',()=>download($('query-code').textContent,'sigma-queries.cpp','text/x-c++src'));
$('query-copy').addEventListener('click',e=>copyGeneratedCode(e.currentTarget,'query-code'));
function queryPreviewCSV(result){
 const header=[...result.variables,'value'];
 const missing=result.values.some(row=>row.value===null);
 // Successful exports retain the original columns and bytes. Partial exports
 // carry the same per-row diagnostic as the exact preview, not a modular guess.
 if(missing){
  let key='preview_error';while(header.includes(key))key+='_';
  header.push(key);
 }
 const cells=row=>row.map(value=>{
  const text=String(value);
  return /[",\r\n]/.test(text)?'"'+text.replace(/"/g,'""')+'"':text;
 }).join(',');
 const rows=result.values.map(row=>{
  const values=[...row.coords,row.value===null?'':String(row.value)];
  if(missing)values.push(row.value===null?(row.error||''):'');
  return values;
 });
 return [header,...rows].map(cells).join('\r\n');
}
$('query-csv').addEventListener('click',()=>{if(result&&result.mode==='queries')download(queryPreviewCSV(result),'sigma-queries.csv','text/csv;charset=utf-8')});
$('query-examples').innerHTML=queryExamples.map(([label],i)=>'<button class="secondary" data-query-example="'+i+'">'+label+'</button>').join('');
$('query-examples').addEventListener('click',event=>{const button=event.target.closest('[data-query-example]');if(!button)return;globalThis.SigmaFlow?.setChoice('queries');const i=Number(button.dataset.queryExample);$('expression').value=queryExamples[i][1];$('parameters').value='';$('query-variables').value='';$('query-points').value=i===10?'0 0 1 0\n3 2 2 4\n5 3 3 5':i===11?'0 0 0\n2 3 4\n4 2 3':i===9?'0 0\n2 2\n2 5\n5 2':i>=6?'0 0\n0 3\n2 7\n4 9':i===4?'0 1\n3 2\n5 3\n8 5':'0 0\n3 2\n5 3\n8 5';preview();run();});
$('algorithm-catalog').innerHTML=SigmaQueries.catalog.map(([name,status,description])=>'<article class="card catalog-item"><div><h3>'+escapeHTML(name)+'</h3><span class="badge '+(status==='実装済み'?'green':'')+'">'+status+'</span></div><p>'+escapeHTML(description)+'</p></article>').join('');
const mathExamples=[
 ['重み付き二項和','sum(k^3*C(n,k),k,0,n)','sequence'],
 ['シフト付きVandermonde','sum(C(n,k+a)*C(m,k+b),k,-a,n-a)','queries','2 3 1 0\n4 5 2 1\n6 3 1 2'],
 ['階乗の望遠鏡和','sum(k*factorial(k),k,0,n)','sequence'],
 ['多項式×等比数列','sum(k^2*3^k,k,0,n)','sequence'],
 ['gcdの二重和','sum(sum(gcd(i,j),j,1,m),i,1,n)','queries','0 0\n3 4\n10 12'],
 ['48未知係数の探索','(n+1)^23','sequence','modular'],
 ['符号付き floor_sum','sum(floor((a*k+b)/d),k,1,n)','queries','n a b d\n5 2 1 3\n6 0 4 2'],
 ['変数底の多項式×等比和','sum((k+1)^3*a^k,k,l,r)','queries','a l r\n2 0 5\n1 1 7\n0 0 3'],
 ['間引き Fibonacci の重み付き和','sum(k^2*fibonacci(3*k+2),k,0,n)','sequence'],
 ['Catalan の部分畳み込み','sum(catalan(k)*catalan(n-k),k,0,m)','queries','n m\n5 3\n8 8'],
 ['商の区間分割・べき重み','sum(k^2*floor(n/k)^2,k,1,m)','queries','n m\n20 8\n40 50'],
 ['配列の添字重み付き区間和','sum((k-l+1)^2*array(k),k,l,r)','queries',{points:'l r\n0 2\n2 5',array:'2 -1 4 0 3 2'}],
 ["二項係数の重み付き部分和", "sum((k^2+1)*binomial(n,k)*2^k,k,l,r)", "queries", "n l r\n5 1 3\n6 0 2\n4 2 6"],
 ["三角形の二重等比和", "sum(sum(a^j*b^i,j,0,i),i,0,n)", "queries", "n a b\n3 2 4\n1000000000000 1 1"],
 ["床・天井関数の混合モーメント", "sum((k+1)*floor((a*k+b)/d)^2,k,l,r)", "queries", "a b d l r\n2 1 3 0 4\n1 0 1 0 1000000000000"],
 ["長方形と斜めの境界の格子点","sum(sum(1,j,-d,min(u,floor((b*i+c)/a))),i,-l,r)","queries","a b c d l r u\n3 4 2 2 4 5 7\n2 1 0 0 0 10 10"],
 ["長方形内のマンハッタン距離付き格子点","sum(sum(1,j,max(-d,b-r+abs(i-a)),min(u,b+r-abs(i-a))),i,-l,h)","queries","a b d h l r u\n2 1 3 6 4 5 7\n0 0 10 10 10 5 10"],
 ["区間どうしの二重和・重なり", "sum(sum(max(0,min(i+a,j+b)-max(i,j)+1)^2,j,0,m),i,0,n)", "queries", "n m a b\n3 4 2 3\n1000000000000 1000000000000 0 0"],
 ["周期付きの区間積", "prod((a-3*mod(k,2))^2/2,k,l,r)", "queries", "a l r\n2 1 3\n2 0 1000000000000\n0 0 1000000000000"],
 ["多項式指数の区間積", "prod((a-1)^(k^2+1),k,l,r)", "queries", "a l r\n3 0 3\n2 0 1000000000000\n1 0 1000000000000"],
 ["有理母関数の離散クエリ", "sum(fibonacci(2*k+1)*lucas(3*(n-k)+2),k,0,n)", "queries", "n\n0\n5\n1000000000000"],
 ["区間が空になる二重和", "sum(sum(1,j,2*i,m+i),i,0,n)", "queries", "n m\n0 0\n3 4\n8 1\n1000000000000 1000000000000"],
 ["周期付き多項式の区間和", "sum((k+1)^2*mod(k,7),k,l,r)", "queries", "l r\n0 11\n7 18\n0 1000000000000"],
 ["絶対値・min/max の区間和", "sum(abs(2*k-a)*max(0,k-b),k,l,r)", "queries", "a b l r\n3 4 0 15\n6 0 1 1000000000000"],
 ["重み付き Vandermonde", "sum(k^2*C(n,k)*C(m,r-k),k,0,n)", "queries", "n m r\n5 3 2\n4 2 3\n1000000000000 2 3"],
 ["Python風の有限和", "sum(k^2 for k in range(1,n+1))", "sequence"],
 ["サイズの剰余を指定した部分集合数", "sum(k^2*C(n,3*k+r),k,0,n)", "queries", "n r\n20 1\n30 0"],
 ["Σの添字に不等式", "Σ_{0 ≤ k < n+1}{C(n,k)^2}", "sequence"],
 ["床除算と剰余の入力", "sum(k*(k%7) for k in range(l,r+1))", "queries", "l r\n1 3\n2 10"],
 ["範囲付きの総和（サイコロ）", "sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))", "queries", "n f t\n4 6 12\n6 3 6"],
 ["刻み付きの有限和", "sum(k^2 for k in range(1,n+1,2))", "queries", "n\n5\n10\n999999999999"],
 ["高さ制限付きの歩道", "bounded_walk(n,h,a,b)", "queries", "n a b h\n4 0 0 2\n8 0 0 3"],
 ["転倒数を指定した順列数", "mahonian(n,k)", "queries", "n k\n4 3\n5 3"],
 ["範囲を絞った内包表記", "sum(k^2 for k in range(n+1) if l<=k<r)", "queries", "n l r\n10 2 6\n20 3 9"],
 ["剰余で絞る内包表記", "sum(k^2 for k in range(l,r+1) if k % 3 == 1)", "queries", "l r\n1 10\n0 100"],
 ["固定点を指定した順列の包除和","C(n,k)*sum((-1)^j*C(n-k,j)*factorial(n-k-j),j,0,n-k)","queries","n k\n0 0\n6 2\n9 3\n998244360 5"],
 ["降下数別の順列数（Eulerian 数）","sum((-1)^j*C(n+1,j)*(k+1-j)^n,j,0,k)","queries","n k\n0 0\n5 2\n10 4\n1000000000000 3"],
 ["完全 p 分木の順序森（Raney 数）","raney(n,p,r)","queries","n p r\n0 3 2\n5 3 2\n7 2 1"],
 ["順序森の畳み込み","sum(raney(k,3,2)*raney(n-k,3,3),k,0,n)","queries","n\n0\n5\n8"],
 ["山の個数を指定した Dyck 路","narayana(n,k)","queries","n k\n0 0\n4 2\n8 3\n998244353 2"],
 ["使えるサイズを指定した順序付き分割","compositions(n,1,3,4)","sequence"],
 ["印付き部分集合の区間和", "sum(C(n,k)*C(k,m),k,l,r)", "queries", "n m l r\n8 2 3 5\n12 4 0 12\n1000000000000 2 4 7"],
 ["中央三項係数（±1・0 の歩道）","sum(C(n,2*k)*C(2*k,k),k,0,floor(n/2))","sequence"],
 ["中央 Delannoy 数（等比重み付き二項二乗和）", "sum(C(n,k)^2*2^k,k,0,n)", "sequence"],
 ["二項係数の三乗和（Franel 数）", "sum(C(n,k)^3,k,0,n)", "sequence"],
 ["等差数列の桁和", "sum(digit_sum(a*i+c,b),i,-l,r)", "queries", "a b c l r\n10 10 0 1 1\n10 2 0 1 1\n1 10 9 0 3"],
 ["入力指数のべき和", "sum((a*i+c)^e,i,-l,r)", "queries", "a c e l r\n2 1 3 1 2\n2 0 0 1 2\n2 1 2 0 4"]
];
SigmaMathExamples.mount($('sigma-math-examples'), mathExamples, {
 renderMath: source=>math(E.parse(source,null)),
 apply({source,mode,input}){
  const expression=$('expression'), changedMode=$('input-mode').value!==mode;
  globalThis.SigmaFlow?.setChoice(mode);
  $('input-mode').value=mode;
  $('parameters').value=''; $('query-variables').value='';
  expression.value=source; $('error').hidden=true;
  if(mode==='queries'){
   $('query-points').value=typeof input==='string'?input:(input?.points||'');
   if(input?.array!==undefined)$('query-array').value=input.array;
  }else{
   const exact=input==='modular';
   $('start').value='0'; $('count').value=exact?'64':'40';
   $('max-order').value=exact?'1':'8'; $('max-degree').value=exact?'23':'4';
   $('max-unknowns').value='128'; $('max-attempts').value='96'; $('exact-search').checked=exact;
  }
  if(changedMode)modeChanged();
  expression.dispatchEvent(new Event('input',{bubbles:true}));
  tab('overview'); expression.focus();
  expression.setSelectionRange(source.length,source.length);
 }
});
function pickSearchSettings(options){
 const {maxOrder,maxDegree,maxUnknowns,maxAttempts,exactSearch}=options;
 return {maxOrder,maxDegree,maxUnknowns,maxAttempts,exactSearch};
}
function restoreSearchSettings(settings){
 if(!settings||typeof settings!=='object')return;
 for(const [key,id] of Object.entries({maxOrder:'max-order',maxDegree:'max-degree',maxUnknowns:'max-unknowns',maxAttempts:'max-attempts'})){
  const field=$(id),v=settings[key];
  if(Number.isInteger(v)&&v>=Number(field.min)&&v<=Number(field.max))field.value=v;
 }
 if(typeof settings.exactSearch==='boolean')$('exact-search').checked=settings.exactSearch;
}
$('function-count').textContent=E.CATALOG.length;$('palette-count').textContent=E.CATALOG.length+'種類';try{let previous=localStorage.getItem('sigma-lab-input');if(previous)$('expression').value=previous;let state=JSON.parse(localStorage.getItem('sigma-lab-state')||'null');if(state&&typeof state.source==='string'){$('expression').value=state.source;$('input-mode').value=['queries','samples'].includes(state.mode)?state.mode:'sequence';$('sample-data').value=state.samples||$('sample-data').value;$('sample-format').value=state.sampleFormat==='values'?'values':state.sampleFormat==='table'?(Number(state.sampleDimensions)===3?'table-3':'table-2'):'pairs';$('sample-start').value=state.sampleStart||0;$('sample-mod').value=typeof state.sampleMod==='string'?state.sampleMod:'';restoreSearchSettings(state.search);$('parameters').value=state.parameters||'';$('query-variables').value=state.variables||'';$('query-points').value=state.queries||$('query-points').value;$('query-array').value=state.array||'';$('query-inputs').hidden=$('input-mode').value!=='queries';$('sequence-search').hidden=$('input-mode').value==='queries';$('sequence-settings').hidden=$('input-mode').value==='queries';}}catch{}functionButtons();dictionary();sampleLayout();if($('expression').value)preview();else{$('parse-status').textContent='';$('math-preview').textContent='';}

$('include-main').addEventListener('change',renderCode);$('query-include-main').addEventListener('change',renderQueryCode);

function showSearchSettings(){
 const input=$('input-mode').value,nd=input==='samples'&&sampleDataOptions().sampleFormat==='table';
 const degree=$('max-degree'),unknown=$('max-unknowns'),settings=$('sequence-search');
 // Data preview runs on each edit. Update this panel only if its controls or mode changed.
 const layout=nd?'nd:'+degree.value+':'+unknown.value:input;
 if(settings.dataset.searchLayout===layout)return;
 settings.dataset.searchLayout=layout;
 settings.hidden=input==='queries';
 $('sigma-search-title').textContent=nd?'多変数多項式の探索設定':input==='samples'?'データ推測の探索設定':'漸化式の探索設定';
 $('sigma-search-degree-label').textContent=nd?'次数上限':'係数の次数上限';
 settings.querySelectorAll('[data-one-dimensional-search]').forEach(e=>{e.hidden=nd;});
 $('sigma-nd-search-note').hidden=!nd;
 if(nd){
  const limits=SigmaSampleND.searchLimits({maxDegree:Number(degree.value),maxUnknowns:Number(unknown.value)});
  degree.min=limits.degreeMin;degree.max=limits.degreeMax;
  unknown.min=limits.unknownMin;unknown.max=limits.unknownMax;
  $('sigma-nd-search-applied').textContent='実際に適用する上限：次数 '+limits.maxDegree+'・未知係数 '+limits.maxUnknowns+
   '。指定範囲は次数 '+limits.degreeMin+'〜'+limits.degreeMax+'、未知係数 '+limits.unknownMin+'〜'+limits.unknownMax+'（範囲外でも入力欄は書き換えません）。';
 }else{
  degree.min=0;degree.max=255;unknown.min=4;unknown.max=512;
  $('sigma-nd-search-applied').textContent='';
 }
}
for(const id of ['max-degree','max-unknowns'])$(id).addEventListener('input',showSearchSettings);
function sampleLayout(){
 const multi=$('sample-format').value.startsWith('table-');
 $('sample-mod-label').hidden=multi;
 $('sample-mod-help').hidden=multi;
 showSearchSettings();const on=$('input-mode').value==='samples';$('editor-title').textContent=on?'入出力データを入力':'数式を入力';$('parameter-label').hidden=on;$('sample-inputs').hidden=!on;$('formula-inputs').hidden=on;$('sample-calculate').hidden=!on;$('function-palette').hidden=on;$('parameters').disabled=on;$('sample-start-label').hidden=$('sample-format').value!=='values';if(on)$('sequence-settings').hidden=true;document.querySelector('.editor-layout').classList.toggle('sample-layout',on);}
function sampleDataOptions(){
 const selection=$('sample-format').value;
 if(selection==='table-2'||selection==='table-3')return {sampleFormat:'table',sampleDimensions:Number(selection.at(-1))};
 return {sampleFormat:selection,sampleMod:$('sample-mod').value.trim()};
}
function samplePreview(){
 sampleLayout();
 if(globalThis.SigmaFlow)return SigmaFlow.dataPreview();
 try{
  const opt=sampleDataOptions(),text=$('sample-data').value;
  if(opt.sampleFormat==='table'){
   const preview=SigmaSampleND.parse(text,opt);$('sample-info').textContent=preview.points.length+'件 / '+preview.variables.join(', ');
  }else{
   const points=SigmaSamples.parse(text,opt.sampleFormat,Number($('sample-start').value));$('sample-info').textContent=points.length+'件 / n = '+points[0].n+' … '+points.at(-1).n;
  }
 }catch(e){$('sample-info').textContent=e.message;}
}
let sampleExampleBackup=null;
function forgetSampleExample(){
 sampleExampleBackup=null;
 $('sigma-restore-sample-example').hidden=true;
}
for(const id of ['sample-data','sample-format','sample-start','sample-mod'])$(id).addEventListener('input',()=>{forgetSampleExample();invalidate();samplePreview()});
$('exact-search').addEventListener('change',forgetSampleExample);
$('sigma-restore-sample-example').addEventListener('click',()=>{
 const before=sampleExampleBackup;if(!before)return;
 const field=$('sample-data');
 field.value=before.text;$('sample-mod').value=before.mod;$('sample-format').value=before.format;$('sample-start').value=before.first;restoreSearchSettings(before.search);
 forgetSampleExample();invalidate();samplePreview();
 field.focus({preventScroll:true});field.setSelectionRange(before.start,before.end);
 field.scrollTop=before.scrollTop;field.scrollLeft=before.scrollLeft;field.scrollIntoView({block:'nearest'});
});
$('sample-inputs').addEventListener('click',event=>{
 const button=event.target.closest('[data-sample-example]');if(!button)return;
 const field=$('sample-data');
 if(!sampleExampleBackup&&field.value.trim()){
  sampleExampleBackup={text:field.value,mod:$('sample-mod').value,format:$('sample-format').value,first:$('sample-start').value,
   search:{maxOrder:Number($('max-order').value),maxDegree:Number($('max-degree').value),maxUnknowns:Number($('max-unknowns').value),maxAttempts:Number($('max-attempts').value),exactSearch:$('exact-search').checked},
   start:field.selectionStart,end:field.selectionEnd,scrollTop:field.scrollTop,scrollLeft:field.scrollLeft};
  $('sigma-restore-sample-example').hidden=false;
 }
 const example=button.dataset.sampleExample;
 $('sample-mod').value=example==='motzkin-mod'?'998244353':'';
 if(example==='matching-mod'){
  const {start,modulus,values}=SigmaMatchingExample;
  $('sample-format').value='values';$('sample-start').value=start;
  $('sample-mod').value=modulus;$('sample-data').value=values.join('\n');
  // Use the documented default search budget even after a narrower manual search.
  restoreSearchSettings({maxOrder:8,maxDegree:4,maxUnknowns:128,maxAttempts:96,exactSearch:false});
 }else if(example==='table-2'||example==='table-3'){
  const d=Number(example.at(-1)),lines=[d===2?'x,y,value':'x,y,z,value'];
  for(let x=0;x<(d===2?4:3);x++)for(let y=0;y<(d===2?4:3);y++)for(let z=0;z<(d===2?1:3);z++){
   const v=x*x+x*y+2*y+3*z;
   lines.push(d===2?[x,y,v].join(','):[x,y,z,v].join(','));
  }
  $('sample-format').value=example;$('sample-data').value=lines.join('\n');
 }else{
  let seq;
  if(example==='quasipolynomial')seq=Array.from({length:24},(_,n)=>Math.floor(n/2)*(Math.floor(n/2)+1));
  else if(example==='motzkin-mod'){
   seq=[1n,1n];
   for(let n=2n;n<32n;n++)seq.push(((2n*n+1n)*seq.at(-1)+3n*(n-1n)*seq.at(-2))/(n+2n));
   seq=seq.map(x=>x%998244353n);
  }
  else if(example==='squares')seq=[0,1,4,9,16];
  else if(example==='fibonacci'){seq=[0,1];while(seq.length<16)seq.push(seq.at(-1)+seq.at(-2));}
  else{seq=[1n];while(seq.length<20)seq.push(seq.at(-1)*BigInt(seq.length));}
  $('sample-format').value='pairs';$('sample-data').value=seq.map((v,n)=>n+' '+v).join('\n');
 }
 $('exact-search').checked=false;invalidate();samplePreview();run();
});
$('sample-data').addEventListener('keydown',e=>{if(e.key==='Enter'&&!e.isComposing&&(e.ctrlKey||e.metaKey)){e.preventDefault();run()}});

$('square-example').addEventListener('click',()=>{globalThis.SigmaFlow?.setChoice('sequence');$('input-mode').value='sequence';$('parameters').value='';$('start').value=0;$('expression').value='sum k² from k=1 to n';modeChanged();tab('overview');run();});
