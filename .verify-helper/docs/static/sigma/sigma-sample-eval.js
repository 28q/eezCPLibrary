(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const limit=256,min=-(1n<<63n),max=(1n<<63n)-1n,mod=BigInt(O.MOD);
const labels={observed:'入力済みの点',unobserved:'未入力・軸範囲内',extrapolation:'外挿・軸範囲外'};
function integer(text){
 const match=/^([+-]?)([0-9]+)$/.exec(text.trim());
 if(!match)throw Error('座標は符号付き整数です。');
 const digits=match[2].replace(/^0+(?=\d)/,'');
 if(digits.length>19)throw Error('座標は符号付き64 bitの範囲です。');
 const n=BigInt(match[1]+digits);
 if(n<min||n>max)throw Error('座標は符号付き64 bitの範囲です。');
 return n;
}
function rowError(line,message){return Object.assign(Error(line+'行目: '+message),{line});}
function parseRows(text,names){
 if(text.length>24000)throw Error('座標一覧は24,000文字までです。');
 const points=[];
 let first=true;
 for(const [i,line] of text.split(/\r?\n/).entries()){
  // Tabs can mark empty spreadsheet cells; splitting on whitespace alone
  // would drop them and shift the axes of a malformed pasted TSV row.
  if(!line.includes(',')&&line.includes('\t')&&line.split('\t').some(cell=>!cell.trim()))
   throw rowError(i+1,'空の座標欄があります。列順: '+names.join(' → '));
  const stripped=line.trim();
  if(!stripped)continue;
  const parts=(stripped.includes(',')?stripped.split(','):stripped.split(/\s+/)).map(s=>s.trim());
  // Accept unquoted or spreadsheet-quoted column names and integers; never coalesce missing CSV columns.
  const cells=parts.map(s=>/^"[^"]*"$/.test(s)?s.slice(1,-1).trim():s);
  if(first&&cells.length===names.length&&cells.every((s,j)=>s.toLowerCase()===names[j])){first=false;continue;}
  first=false;
  if(points.length>=limit)throw rowError(i+1,'座標は'+limit+'件まで一度に評価できます。');
  if(cells.length!==names.length||cells.some(s=>!s))throw rowError(i+1,names.length+'個の座標（'+names.join('、')+'）を入力してください。');
  try{points.push({coords:cells.map(integer),line:i+1});}catch(err){throw rowError(i+1,err.message);}
 }
 if(!points.length)throw Error('座標を1行以上入力してください。値そのものの列は不要です。');
 return points;
}
function parse(text,names){return parseRows(text,names).map(row=>row.coords);}
function evaluateBatch(text,names,evaluate){
 // Evaluation may reject a parsed point (e.g. on a different fixed-axis
 // slice). Keep its physical line even when a header or blank rows were skipped.
 return parseRows(text,names).map(({coords,line})=>{
  try{return evaluate(coords);}catch(err){throw rowError(line,err.message);}
 });
}
function gcd(a,b){while(b){const r=a%b;a=b;b=r;}return a;}
function hasCandidate(result){
 return Array.isArray(result.polynomialTerms)||['separable','low-rank'].includes(result.candidate?.kind);
}
function exactPlan(result){
 const candidate=result.candidate;
 if(['separable','low-rank'].includes(candidate?.kind)){
  const N=root.SigmaSampleND||(typeof require==='function'?require('./sigma-samples-nd.js'):null);
  const products=candidate.kind==='low-rank'?candidate.products:[candidate];
  // C++ emits each factored product separately; it cannot cancel poles across products.
  const denominator=products.reduce((d,p)=>d/gcd(d,p.scale.b)*p.scale.b,1n);
  return {denominator,evaluate:coords=>N.evaluateCandidate(result,coords)};
 }
 if(!Array.isArray(result.polynomialTerms))throw Error('独立検算に一致した候補がありません。');
 const {variables:names,polynomialTerms:terms}=result,cap=names.map(()=>0);
 // One common denominator makes batch evaluation exact with just one rational reduction per tuple.
 const denominator=terms.reduce((d,t)=>d/gcd(d,t.coefficient.b)*t.coefficient.b,1n);
 const compiled=terms.map(t=>({
  n:t.coefficient.a*(denominator/t.coefficient.b),
  powers:names.flatMap((name,i)=>{
   const k=Object.hasOwn(t.powers,name)?t.powers[name]:0;
   cap[i]=Math.max(cap[i],k);return k?[[i,k]]:[];
  })
 }));
 return {denominator,evaluate(coords){
  const powers=coords.map((x,i)=>{
   const p=[1n];
   for(let k=1;k<=cap[i];k++)p.push(p[k-1]*x);
   return p;
  });
  let numerator=0n;
  for(const t of compiled){let n=t.n;for(const [i,k] of t.powers)n*=powers[i][k];numerator+=n;}
  return new E.Q(numerator,denominator);
 }};
}
function evaluator(result){
 const plan=exactPlan(result),{variables:names,samplePoints}=result;
 const checkFixedAxes=result.fixedAxes?.length?
  (root.SigmaSampleND||(typeof require==='function'?require('./sigma-samples-nd.js'):null)).checkFixedAxes:null;
 const observed=new Set(samplePoints.map(p=>p.coords.join(',')));
 const bounds=names.map((_,i)=>{
  const col=samplePoints.map(p=>p.coords[i]);
  return [BigInt(Math.min(...col)),BigInt(Math.max(...col))];
 });
 return {codeAvailable:plan.denominator%mod!==0n,evaluate(coords){
  checkFixedAxes?.(result,coords);
  const scope=observed.has(coords.join(','))?'observed':
   coords.some((x,i)=>x<bounds[i][0]||x>bounds[i][1])?'extrapolation':'unobserved';
  const exact=plan.evaluate(coords);
  // A point may cancel even if the symbolic coefficients prevent modular C++ generation.
  return {coords,scope,exact:String(exact),modular:exact.b%mod===0n?null:String(O.residue(exact))};
 }};
}
function csv(names,rows){
 // User-chosen coordinate labels may coincide with default output column names.
 const used=new Set(names);
 function unique(name){while(used.has(name))name+='_';used.add(name);return name;}
 const header=[...names,...['candidate_exact','mod_998244353','point_scope','mod_status'].map(unique)];
 return [header,...rows.map(row=>[...row.coords,row.exact,row.modular??'',row.scope,row.modular===null?'not_invertible':'ok'])].map(row=>row.join(',')).join('\r\n')+'\r\n';
}
function mount(panel,result,download){
 panel.replaceChildren();
 panel.hidden=!hasCandidate(result);
 if(panel.hidden)return;
 const model=evaluator(result),names=result.variables;
 function element(tag,text='',className=''){
  const node=document.createElement(tag);
  node.textContent=text;if(className)node.className=className;return node;
 }
 const line=element('div','','sample-nd-points'),note=element('output','','sample-nd-value');
 note.id='sample-nd-single-status';
 const inputs=names.map((name,i)=>{
  const label=element('label',name),input=element('input');
  input.type='text';input.size=9;input.setAttribute('aria-errormessage',note.id);
  input.value=String(result.samplePoints[0].coords[i]);label.append(input);line.append(label);
  input.addEventListener('input',evaluateSingle);return input;
 });
 function evaluateSingle(){
  const errors=[];
  const coords=inputs.map((input,i)=>{
   try{const value=integer(input.value);input.removeAttribute('aria-invalid');return value;}
   catch(err){input.setAttribute('aria-invalid','true');errors.push(names[i]+'：'+err.message);return null;}
  });
  if(errors.length){note.textContent=errors.join(' ／ ');return;}
  try{
   const row=model.evaluate(coords);
   const residue=row.modular??'定義なし（既約分母が法の倍数）';
   note.textContent=labels[row.scope]+' · 候補の厳密値: '+row.exact+' ／ mod 998244353: '+residue+
    (model.codeAvailable?'':' ／ この法の C++ は生成不可');
  }catch(err){note.textContent=err.message;}
 }
 const heading=element('h4','1点で評価');
 const details=element('details','','sample-nd-batch');
 const summary=element('summary','複数の座標をまとめて評価');
 const instructions=element('p','列順: '+names.join(' → ')+'。1行に座標1組。カンマ・タブ・空白区切りに対応（最大'+limit+'件）。');
 instructions.id='sample-nd-batch-help';
 const label=element('label','評価する座標');
 label.htmlFor='sample-nd-batch-input';
 const input=element('textarea');input.id=label.htmlFor;input.rows=4;input.spellcheck=false;input.wrap='off';
 input.setAttribute('aria-describedby',instructions.id);
 input.placeholder=names.join(',')+'\n'+(result.fixedAxes?.length?result.samplePoints[0].coords:names.map((_,i)=>i+1)).join(',');
 const actions=element('div','','sample-nd-batch-actions');
 const run=element('button','候補値を計算','primary small');
 const save=element('button','候補値のCSVを保存','secondary');run.type=save.type='button';save.disabled=true;
 const message=element('p');message.id='sample-nd-batch-status';message.setAttribute('role','status');
 input.setAttribute('aria-errormessage',message.id);
 const table=element('div','','table-scroll');table.hidden=true;table.tabIndex=0;table.setAttribute('role','region');
 table.setAttribute('aria-label','座標ごとの候補値');
 let rows=null;
 function clear(){
  rows=null;save.disabled=true;table.hidden=true;table.replaceChildren();message.textContent='';
  input.removeAttribute('aria-invalid');
 }
 function runBatch(){
  clear();
  try{
   const next=evaluateBatch(input.value,names,model.evaluate);
   const t=element('table'),head=t.createTHead().insertRow(),body=t.createTBody();
   for(const h of [...names,'候補の厳密値','mod 998244353','点の種類']){
    const th=element('th',h);th.scope='col';head.append(th);
   }
   for(const row of next){
    const tr=body.insertRow();
    for(const cell of [...row.coords,row.exact,row.modular??'定義なし',labels[row.scope]])tr.insertCell().textContent=cell;
   }
   const missing=next.filter(row=>row.modular===null).length;
   message.textContent=next.length+'件を評価。未入力点の値は未証明です。'+(missing?' '+missing+'件は、既約分母が998244353の倍数なので mod の値は定義されません。':'');
   rows=next;table.append(t);table.hidden=false;save.disabled=false;
  }catch(err){
   input.setAttribute('aria-invalid','true');message.textContent=err.message;
   const range=root.SigmaData?.lineRange(input.value,err.line);
   if(!range){input.focus();return;}
   input.focus({preventScroll:true});input.setSelectionRange(range.start,range.end);
   const style=getComputedStyle(input),lineHeight=parseFloat(style.lineHeight);
   if(Number.isFinite(lineHeight))input.scrollTop=Math.max(0,(err.line-.5)*lineHeight+parseFloat(style.paddingTop)-input.clientHeight/2);
   input.scrollLeft=0;input.scrollIntoView({block:'nearest'});
  }
 }
 actions.append(run,save);run.addEventListener('click',runBatch);
 input.addEventListener('input',clear);
 input.addEventListener('keydown',event=>{
  if(event.key==='Enter'&&!event.isComposing&&(event.ctrlKey||event.metaKey)){event.preventDefault();runBatch();}
 });
 save.addEventListener('click',()=>{if(rows)download(csv(names,rows),'sigma-predictions.csv','text/csv;charset=utf-8');});
 details.append(summary,instructions,label,input,actions);
 if(!model.codeAvailable)details.append(element('p','係数の分母に998244353の倍数があるため、この法のC++コードは生成できません。各点の mod の値は、代入後の既約分母から個別に判定します。'));
 details.append(message,table);
 panel.append(heading,line,note,details);evaluateSingle();
}
function scalarEvaluator(result){
 const S=root.SigmaSamples||(typeof require==='function'?require('./samples.js'):null);
 if(!S?.candidateEvaluator)return null;
 if(result?.modulus&&result.fast?.kind==='p-recursive'){
  const field=S.candidateEvaluator(result,'modular');
  function wrap(n,fieldResult){
   if(['invalid-index','index-out-of-range'].includes(fieldResult.code))return {error:fieldResult};
   const index=BigInt(n),known=result.samplePoints.some(p=>BigInt(p.n)===index);
   return {scope:known?'observed':'extrapolation',field:fieldResult};
  }
  const run=n=>{try{return wrap(n,{value:String(field(n))});}
   catch(e){return wrap(n,{code:e.code,message:e.message});}};
  run.async=async(n,cancelled)=>{try{return wrap(n,{value:String(await field.async(n,cancelled))});}
   catch(e){return wrap(n,{code:e.code,message:e.message});}};
  run.maxN=field.maxN;
  return run;
 }
 const exact=S.candidateEvaluator(result,'exact');
 let field=null,fieldError=null;
 function call(fn,n){
  try{return {value:String(fn(n))};}catch(error){return {code:error.code,message:error.message};}
 }
 return n=>{
  const rational=call(exact,n);
  // A rejected index does not need field work (or modular coefficient prep).
  if(['invalid-index','index-out-of-range'].includes(rational.code))return {error:rational};
  if(!field&&!fieldError){
   try{field=S.candidateEvaluator(result,'modular');}
   catch(error){fieldError={code:error.code,message:error.message};}
  }
  const index=BigInt(n),known=result.samplePoints.some(p=>BigInt(p.n)===index);
  const within=index>=BigInt(result.samplePoints[0].n)&&index<=BigInt(result.samplePoints.at(-1).n);
  return {scope:known?'observed':within?'unobserved':'extrapolation',exact:rational,field:fieldError??call(field,n)};
 };
}
const scalarErrors={
 'unsupported-model':'この候補の種類は1点評価の対象外です。',
 'exact-pole':'分母が0のため、厳密値は定義されません。',
 'field-pole':'法の上で分母が0になるため、値は定義されません。',
 'field-zero-denominator':'分母の多項式がこの法では常に0です。',
 'field-coefficients':'係数の分母をこの法で逆元にできないため、生成C++と同じ法の計算はできません。',
 'invalid-index':'添字には整数を入力してください。',
 'index-out-of-range':'この候補の開始添字以降、符号付き64 bitの範囲で指定してください。'
};
function detailError(error){return scalarErrors[error.code]||error.message||'この点の値は計算できません。';}
function mountScalar(panel,result){
 panel.replaceChildren();panel.hidden=result.mode!=='samples'||!result.fast;
 if(panel.hidden)return; // The existing result notice describes absent or ambiguous candidates.
 function node(tag,text=''){const el=document.createElement(tag);el.textContent=text;return el;}
 let run;
 try{run=scalarEvaluator(result);}catch(error){panel.append(node('p',detailError(error)));return;}
 if(!run){panel.hidden=true;return;}
 const details=node('details'),summary=node('summary','指定した n の候補値を確認');
 const help=node('p','入力にない添字の値は未証明です。法の値は、生成C++の単項出力と同じ規則です。列の出力は別の条件に従います。');
 if(run.async)help.textContent='指定した法で第 n 項を評価します。未入力の項は未証明の予測で、整数の厳密値は推定しません。ブラウザー上限 n = '+run.maxN+'。次項の係数が 0 なら停止します。';
 help.id='sigma-sample-scalar-help';
 const form=node('form'),label=node('label','添字 n'),input=node('input'),button=node('button','候補値を計算');
 form.className='sigma-sample-scalar-form';label.htmlFor=input.id='sigma-sample-scalar-n';
 input.type='text';input.inputMode='numeric';input.placeholder=String(result.samplePoints[0].n);
 input.setAttribute('aria-describedby',help.id);
 button.className='primary small';button.type='submit';
 const message=node('div');message.setAttribute('role','status');
 let job=0;
 function clear(){job++;message.replaceChildren();input.removeAttribute('aria-invalid');}
 input.addEventListener('input',clear);
 form.addEventListener('submit',async event=>{
  event.preventDefault();clear();
  let row;
  try{
   const n=integer(input.value),id=job;
   if(run.async){
    const cancelled=()=>job!==id||!panel.contains(message);
    message.textContent='候補値を計算中…';
    row=await run.async(n,cancelled);if(cancelled())return;message.replaceChildren();
   }else row=run(n);
   if(row.error)throw Error(detailError(row.error));
  }catch(error){
   input.setAttribute('aria-invalid','true');message.append(node('p',error.message.replace('座標','添字')));return;
  }
  const scope={observed:'入力済みの添字',unobserved:'未入力・入力範囲内',extrapolation:'外挿・入力範囲外'};
  message.append(node('p',scope[row.scope]+' · 推測に基づく候補値'));
  const values=node('dl');
  const modDescription=row.exact?.value!==undefined&&row.field.code==='field-pole'?
   '候補式の分母を法で評価すると0です。厳密値を約分してから剰余を取る計算とは異なり、この添字は単項C++では計算できません。':
   row.field.value??detailError(row.field);
  if(row.exact)values.append(node('dt','候補の厳密値'),node('dd',row.exact.value??detailError(row.exact)));
  values.append(node('dt','mod '+(result.modulus??998244353)),node('dd',modDescription));
  message.append(values);
 });
 form.append(label,input,button);details.append(summary,help,form,message);panel.append(details);
}
root.SigmaSampleEval={parse,evaluateBatch,evaluator,csv,mount,hasCandidate,scalarEvaluator,mountScalar};
if(typeof module!=='undefined')module.exports=root.SigmaSampleEval;
})(typeof globalThis!=='undefined'?globalThis:this);
