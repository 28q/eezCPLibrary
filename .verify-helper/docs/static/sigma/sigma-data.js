(function(root){
'use strict';
const S=root.SigmaSamples||(typeof require==='function'?require('./samples.js'):null);
const textLimit=500000, previewLimit=8;
const header=/^\s*n(?:[\s]*,[\s]*|\s+)(?:a\(n\)|value|output)\s*$/i;
const decimal=/^[+-]?(?:\d+(?:\.\d*)?|\.\d+|[0-9]+\/[+-]?\d+)$/;
const pairCells=line=>line.includes(',')?line.split(',',3).map(s=>s.trim()):line.trim().split(/\s+/,3);
const digits=/^\d+$/;
const safeValue=token=>token&&token.length<=600&&decimal.test(token)?token:'—';

function rowDiagnostic(err,message){
 return Number.isSafeInteger(err.line)&&err.line>0?
  {line:err.line,relatedLine:err.relatedLine??null,message}:null;
}
function lineRange(text,line){
 if(!Number.isSafeInteger(line)||line<1)return null;
 let start=0;
 for(let k=1;k<line;k++){
  const end=text.indexOf('\n',start);
  if(end===-1)return null;
  start=end+1;
 }
 const next=text.indexOf('\n',start);
 let end=next===-1?text.length:next;
 if(end>start&&text[end-1]==='\r')end--;
 return {start,end};
}

function read(text,format,start){
 try {return {points:S.parse(text,format,start)};}
 catch(err){
  // The parser can quote an invalid input token. Don't put that fragment
  // in the display model; the offending position/expected syntax is enough.
  const message=String(err.message).replace(/(値は整数・小数・分数で入力してください): [\s\S]*$/,'$1');
  return {error:message,diagnostic:rowDiagnostic(err,message)};
 }
}

// Plain text strings only. Use textContent for DOM rendering.
// A recommendation never changes the current format, data, or start index.
function inspect(text,{format='pairs',start=0,sampleMod=''}={}){
 const out={format,recommendedFormat:null,recommendationReason:'',headers:['n','a(n)'],
  rows:[],rowCount:0,truncated:false,errors:[],warnings:[],diagnostic:null,ok:false};
 if(format!=='pairs'&&format!=='values'){
  out.errors.push('未知のデータ形式です');
  return out;
 }
 if(typeof text!=='string'||text.length>textLimit){
  out.errors.push('データが大きすぎます（500,000文字まで）');
  return out;
 }
 // A cleared number field is not a deliberate start of zero.
 start=typeof start==='string'?(start.trim()?Number(start):NaN):start;
 if(format==='values'&&(!Number.isInteger(start)||start<0||start>1000000))out.startInvalid=true;
 if(!text.trim()){
  if(out.startInvalid)out.errors.push('開始添字は0〜1000000の整数です');
  return out;
 }

 const chosen=read(text,format,start);
 // Keep the eight preview rows and integer counters, not arrays of every
 // row/token. Input can have 250,000 one-digit cells even though only 768
 // fit the solver; early parse errors must still point to the original line.
 let hasHeader=false,pairCount=0,looksLikePairs=true,valueCount=0;
 const needValues=format==='values'&&!chosen.points;
 const preview=[];
 function takeValue(token){
  if(valueCount<previewLimit)preview.push([
   Number.isInteger(start)&&start>=0&&start+valueCount<=1000000?String(start+valueCount):'—',safeValue(token),
  ]);
  valueCount++;
 }
 for(const row of S.sampleLines(text)){
  const body=row.trim();
  if(needValues&&(body||row.includes('\t')))S.visitValueRow(row,takeValue);
  if(!body)continue;
  if(!pairCount&&header.test(body)){hasHeader=true;continue;}
  pairCount++;
  const wantPreview=format==='pairs'&&!chosen.points&&pairCount<=previewLimit;
  if(!wantPreview&&(!looksLikePairs||pairCount>S.maxPoints))continue;
  const cells=pairCells(body);
  if(cells.length!==2||!digits.test(cells[0]))looksLikePairs=false;
  if(wantPreview)preview.push([
   digits.test(cells[0])&&Number(cells[0])<=1000000?String(Number(cells[0])):'—',
   cells.length===2?safeValue(cells[1]):'—',
  ]);
 }
 const pairsFit=pairCount>0&&pairCount<=S.maxPoints;

 if(chosen.points){
  out.rowCount=chosen.points.length;
  out.rows=chosen.points.slice(0,previewLimit).map(({n,value})=>[String(n),String(value)]);
  out.ok=true;
  const min=chosen.points[0].n;
  const gap=chosen.points.findIndex((p,i)=>p.n!==min+i);
  if(String(sampleMod).trim()){
   const nonInteger=chosen.points.find(p=>p.value.b!==1n);
   if(gap>=0)out.errors.push('剰余の漸化式には連続する添字が必要です。n = '+(chosen.points[gap-1].n+1)+' の値から補ってください。');
   if(nonInteger)out.errors.push('mod 指定時の出力は整数で入力してください（n = '+nonInteger.n+'）。');
   out.ok=!out.errors.length;
  }else if(gap>=0)out.warnings.push('添字に飛びがあります。多項式・有理関数などは探索できますが、漸化式には連続した添字が必要です。');
 }else{
  out.errors.push(chosen.error);out.diagnostic=chosen.diagnostic;
  out.rowCount=format==='pairs'?pairCount:valueCount;
  out.rows=preview;
 }
 out.truncated=out.rowCount>out.rows.length;

 if(hasHeader&&pairsFit){
  const pairs=format==='pairs'?chosen:read(text,'pairs',0);
  if(pairs.points){
   out.recommendedFormat='pairs';
   out.recommendationReason='n と値の列見出しがあるため、添字付きの2列として読めます。';
  }
 }else if(looksLikePairs&&pairsFit){
  const pairs=format==='pairs'?chosen:read(text,'pairs',0);
  // Each structurally valid pair contains exactly two nonempty tokens.
  // Over-cap alternatives cannot parse, without normalizing any rationals.
  const listFits=pairCount*2<=S.maxPoints;
  const listed=format==='values'?!!chosen.points:listFits&&!!read(text,'values',start).points;
  if(pairs.points&&listed){
   out.warnings.push('2列のペアにも値だけの列にも読めます。現在選んでいる形式で解析します。');
  }else if(pairs.points&&!listed){
   out.recommendedFormat='pairs';
   out.recommendationReason='各行に非負整数の添字と値があり、添字付きの2列として読めます。';
  }
 }else if(format==='pairs'&&!chosen.points&&pairCount<=S.maxPoints){
  if(read(text,'values',start).points){
   out.recommendedFormat='values';
   out.recommendationReason='値だけの形式で読めます。添字は開始添字から順に振られます。';
  }
 }else if(format==='values'&&chosen.points){
  out.recommendedFormat='values';
  out.recommendationReason='値だけの形式で読めます。';
 }
 return out;
}

// The selected format remains authoritative. Detect table shapes by parsing them
// with the same coordinate/value rules as the worker, never by fitting a model.
function inspectPaste(text,{format='pairs',start=0,sampleMod=''}={}) {
 const nd=root.SigmaSampleND||(typeof require==='function'?require('./sigma-samples-nd.js'):null);
 const dimension=format==='table-2'?2:format==='table-3'?3:0;
 if(typeof text!=='string'||text.length>textLimit||!['values','pairs','table-2','table-3'].includes(format)){
  return {format,ok:false,headers:[],rows:[],rowCount:0,errors:['形式またはデータ量を確認してください（500,000文字まで）。'],warnings:[]};
 }
 const current=dimension?{format,ok:false,headers:[],rows:[],rowCount:0,errors:[],warnings:[],diagnostic:null}:inspect(text,{format,start,sampleMod});
 if(!dimension&&String(sampleMod).trim()){
  const M=root.SigmaModular||(typeof require==='function'?require('./modular.js'):null);
  try {current.modulus=M.parsePrime(sampleMod);}
  catch(e){current.modError=e.message;current.ok=false;}
 }
 if(!text.trim())return current;
 const first=text.trim().split(/\r?\n/,1)[0];
 const named=/^[A-Za-z"]/.test(first);
 // One row of plain numbers is usually an ordinary sequence. Do not suggest
 // a multi-axis grid for it. Quoted headers (including f(x,y)) go through
 // the real parser, which correctly handles quoted separators.
 for(const k of dimension?[dimension,5-dimension]:[2,3]){
  const isCurrent=k===dimension;
  if(!isCurrent&&!named&&(!/\r?\n\s*\S/.test(text.trim())||first.split(/[\s,]+/,5).length!==k+1))continue;
  let input;
  try{input=nd.parse(text,{sampleDimensions:k})}catch(e){
   if(isCurrent){current.errors.push(e.message);current.diagnostic=rowDiagnostic(e,e.message);}
   continue;
  }
  const n=input.points.length, axes=input.grid.axes.map(a=>a.length).join(' × ');
  if(isCurrent){
   current.ok=n>=4;current.headers=[...input.variables,'値'];
   current.rows=input.points.slice(0,previewLimit).map(p=>[...p.coords.map(String),String(p.value)]);
   current.rowCount=n;current.truncated=n>current.rows.length;
   if(!current.ok)current.errors.push('推定には4件以上の点が必要です。');
   current.warnings.push(input.grid.complete?'完全な格子: '+axes:'散在点: '+axes+' 通りの座標のうち '+n+' 点。未入力の値は補いません。');
   return current;
  }
  if(n<2&&!named)continue;
  current.recommendedFormat='table-'+k;
  current.recommendationReason=n+'点を '+input.variables.join(', ')+' と値の表として読み取れます。';
  return current;
 }
 if(dimension) {
  // A header is conclusive for pairs; plain 2-column data can also be a
  // flattened sequence. Offer the explicit pair interpretation first.
  const pairs=read(text,'pairs',0);
  if(pairs.points){current.recommendedFormat='pairs';current.recommendationReason='各行を n と値のペアとして読み取れます。';}
  else if((!text.trim().includes('\n') || !/[\s,]/.test(first)) && read(text,'values',Number(start)).points){current.recommendedFormat='values';current.recommendationReason='添字を順に振る値の列として読み取れます。';}
 }
 return current;
}

const importLimit=1024*1024;
function decodeImport(bytes){
 if(!(bytes instanceof Uint8Array)||bytes.length>importLimit)throw Error('ファイルは1 MiBまでです。');
 let encoding='utf-8';
 if(bytes[0]===0xff&&bytes[1]===0xfe)encoding='utf-16le';
 else if(bytes[0]===0xfe&&bytes[1]===0xff)encoding='utf-16be';
 let text;
 try{text=new TextDecoder(encoding,{fatal:true}).decode(bytes);}
 catch{throw Error('UTF-8、またはBOM付きUTF-16のテキストで保存してください。');}
 if(text.length>textLimit)throw Error('データは500,000文字までです。');
 if(/[\u0000-\u0008\u000b\u000c\u000e-\u001f\u007f-\u009f]/.test(text))throw Error('テキスト以外のデータを読み込めません。');
 if(!text.trim())throw Error('ファイルにデータがありません。');
 return text.replace(/\r\n?/g,'\n');
}
function outsideDelimiter(line) {
 let quoted=false,tab=false,field=false;
 for(let i=0;i<line.length;i++){
  const c=line[i];
  if(c==='"'){quoted=!quoted;field=true;}
  else if(!quoted&&c===',')return ',';
  else if(!quoted&&c==='\t'){
   tab=true;
   if(!field)continue;
   let next=i+1;
   while(line[next]===' '||line[next]==='\t')next++;
   // A tab can pad a CSV cell, but commas farther into a TSV label
   // (such as f(x, y, z)) do not change the file delimiter.
   return line[next]===','?',':'\t';
  }else if(c!==' ')field=true;
 }
 return tab?'\t':'';
}
function importCells(line,delimiter){
 const out=[];
 for(let i=0;;){
  while(line[i]===' ')i++;
  let cell='';
  if(line[i]==='"'){
   i++;
   let closed=false;
   while(i<line.length){
    const c=line[i++];
    if(c!=='"')cell+=c;
    else if(line[i]==='"'){cell+='"';i++;}
    else{closed=true;break;}
   }
   if(!closed)throw Error('列の引用符が閉じていません。');
   while(line[i]===' ')i++;
   if(i<line.length&&line[i]!==delimiter)throw Error('引用符の後に列区切りが必要です。');
  }else{
   const end=delimiter?line.indexOf(delimiter,i):-1,next=end<0?line.length:end;
   cell=line.slice(i,next);i=next;
   if(cell.includes('"'))throw Error('引用符は列全体を囲んでください。');
  }
  out.push(cell.trim());
  if(i>=line.length)break;
  i++;
 }
 if(out.some(cell=>!cell))throw Error('空の列があります。');
 return out;
}
function normalizeImport(text,filename){
 const lines=text.split('\n'),first=lines.find(x=>x.trim())||'';
 const delimiter=outsideDelimiter(first);
 // One-column exports may have a value header; also accept quoted integer
 // cells. Whitespace-only TXT keeps ordinary paste syntax and line numbers.
 if(!delimiter&&!/"/.test(first)&&!/^(?:value|output|a\(n\)|値)\s*$/i.test(first.trim()))return text;
 const sep=delimiter||(/\.tsv$/i.test(filename)?'\t':',');
 let width=null;
 const out=lines.map((line,i)=>{
  if(!line.trim()&&!(sep==='\t'&&line.includes('\t')))return '';
  try {
   const row=importCells(line,sep);
   if(width!==null&&row.length!==width)throw Error('他の行と列数が一致しません。');
   if(width===null){
    width=row.length;
    if(width===1&&/^(?:value|output|a\(n\)|値)$/i.test(row[0]))return '';
   }
   // Numeric cells and ordinary identifiers need no CSV quoting after validation.
   // Keep standard quotes for the multivariate result header f(x,y), etc.
   return row.map(x=>/[",\s]/.test(x)?'"'+x.replaceAll('"','""')+'"':x).join(',');
  }catch(err){throw Error((i+1)+'行目: '+err.message);}
 });
 return out.join('\n');
}
function planImport(text,filename,options){
 const normalized=normalizeImport(text,filename);
 const current=inspectPaste(normalized,options),preferred=current.recommendedFormat;
 const alternative=preferred&&preferred!==current.format?inspectPaste(normalized,{...options,format:preferred}):null;
 return {text:normalized,current,alternative:alternative?.ok?alternative:null};
}
function guideSamples(result,{format='pairs'}={}){
 if(!result?.samplePoints?.length||!['samples','samples-nd'].includes(result.mode))return null;
 const search=result.search??{},nd=result.mode==='samples-nd',covered=result.samplePoints.length;
 const fit=nd?!!result.candidate||Array.isArray(result.polynomialTerms):!!result.fast;
 const title=fit?'入力範囲と検算':'入力範囲と未検出の理由';
 const notes=[];
 let coverage,details,showChecks=false;
 if(nd){
  const grid=result.grid;
  if(!grid?.axes?.length||fit&&grid.complete)return null;
  coverage=grid.axes.map((axis,i)=>result.variables[i]+'：'+axis[0]+'〜'+axis.at(-1)+'（'+axis.length+'種類）');
  details='各軸で実際に入力された座標値の組合せ：'+covered+' / '+grid.combinations+'点。';
  if(!grid.complete)notes.push('未入力の組合せを0などで補わず、入力された座標だけで検算します。');
  if(fit)return {title,coverage,details,notes,showChecks:false};
  if(search.reason==='holdout-mismatch'){
   notes.push('推定用の点に合う式は、別に取っておいた検算用の点とは一致しませんでした。値や列順を確認してください。');
   if(search.holdoutMode==='coordinate-slices'){
    const axes=grid.axes.some(xs=>xs.length===1)?'いずれかの変化する軸':'いずれかの軸';
    notes.push('今回は、'+axes+'で最大の座標を取る点をまとめて検算用にしています。');
   }
   showChecks=search.holdout>0;
  }else if(search.reason==='arithmetic-budget'){
   notes.push('厳密値の計算が上限に達したため中止しました。式がないと確認したわけではありません。');
   if(search.maxDegree>0)notes.push('候補の次数上限を下げるか、桁数が小さい別の座標の厳密値で試してください。');
  }else if(search.reason==='coordinate-ambiguous'){
   notes.push('今の座標で同じ値になる候補が複数あります。案内された未入力の座標に実測値を1件追加すると、区別できる場合があります。');
  }else if(search.reason==='fit-unavailable'){
   notes.push('推定用の'+search.train+'点から、係数が一意に決まり全点に一致する候補を見つけられませんでした。');
   if(Number.isInteger(search.rankDegree)&&search.rankDegree<search.maxDegree)
    notes.push('係数の独立性を確認できた次数は '+search.rankDegree+' 以下です（設定上限 '+search.maxDegree+'）。');
   notes.push('同じ軸座標だけを繰り返すより、別の座標値や未入力の軸の組合せの値を追加すると、係数を区別できる場合があります。');
  }
 }else{
  const indices=result.samplePoints.map(p=>p.n),min=Math.min(...indices),max=Math.max(...indices);
  const missing=max-min+1-covered,ordered=[...indices].sort((a,b)=>a-b);
  const beforeGap=ordered.find((n,i)=>i+1<ordered.length&&ordered[i+1]!==n+1);
  if(fit&&!missing)return null;
  coverage=['n：'+min+'〜'+max+'（入力 '+covered+'件）'];
  details=missing?'この範囲で未入力の添字：'+missing+'件。最初の未入力は n = '+(beforeGap+1)+'。':'この範囲の添字はすべて入力されています。';
  if(fit)return {title,coverage,details,notes:['入力にない添字での一致は保証されません。'],showChecks:false};
  switch(search.sampleReason){
   case 'stride-holdout-budget':
    notes.push('検算点まで候補の漸化式を進める計算が上限に達しました。値の不一致を確認したわけではありません。近い添字の実測値で試してください。');break;
   case 'stride-holdout':
    notes.push('この等間隔の部分列を検算した結果、末尾の入力値と一致しませんでした。検算用の行の値を確認してください。');showChecks=true;break;
   case 'piecewise-holdout':
    notes.push('切替前の2点と末尾側の未使用点を検算に取りました。検算用の行の添字と値を確認してください。');showChecks=true;break;
   case 'piecewise-ambiguous':
    notes.push('切替位置の候補によって予測が異なるため、1つを選んでC++を出力することはしません。');break;
   case 'polynomial-rational-ambiguous':
    for(const [i,model] of (search.disambiguation?.models??[]).entries())
     notes.push((i===0?'多項式候補：':'有理関数候補：')+model.formula+'。');
    break;
   case 'polynomial-holdout':
    notes.push('推定用の点に合う多項式が、末尾の検算用の点とは一致しませんでした。値の転記を確認してください。');showChecks=true;break;
   case 'quasipolynomial-ambiguous':
    notes.push('同じ推定用データに複数の周期が合います。予測が異なる添字の実測値を加えると、区別できる場合があります。');break;
   case 'quasipolynomial-holdout':
   case 'periodic-holdout':
    notes.push('周期の検算に使える各剰余の点がそろうよう、末尾側の連続する添字の値を追加すると確認できる場合があります。');showChecks=true;break;
   case 'ratio-holdout':
    notes.push('検算用の添字で、候補の値が合わないか定義されませんでした。分母が0になる入力を別の値で埋めないでください。');showChecks=true;break;
   case 'periodic-ambiguous':
    notes.push('周期や開始位置の候補が複数あります。離れた点だけでなく、連続する追加の値で候補を区別できる場合があります。');break;
   case 'nonconsecutive':
    notes.push('指定の漸化式を調べるには、途中で抜けない連続した添字が必要です。');break;
   default:
    if(search.exponentialReason==='ambiguous'){
     const training=ordered.slice(0,search.train),parities=new Set(training.map(n=>n%2));
     if(parities.size===1){
      const even=training[0]%2===0;
      notes.push('指数型の候補が複数あり、推定用の添字は'+(even?'偶数':'奇数')+'のみでした。推定用の範囲にも'+(even?'奇数':'偶数')+'の値を追加すると区別できる場合があります。');
     }else notes.push('推定用の点に一致する指数型の候補が複数あります。推定用の範囲にも、別の添字の厳密値を追加してください。');
    }
    else if(search.exponentialReason==='budget')notes.push('指数型の候補探索は設定した上限で打ち切られました。未探索の候補が残っています。');
    else if(search.exponentialReason==='holdout-mismatch'){
     notes.push('指数型の候補は検算用の点と一致しませんでした。入力の対応を確認してください。');showChecks=true;
    }
  }
  const witness=search.disambiguation;
  if(['periodic','exponential','quasipolynomial','polynomial-rational'].includes(witness?.kind)&&Number.isSafeInteger(witness.n)&&
    witness.n>=0&&witness.n<=1000000&&!indices.includes(witness.n)&&Array.isArray(witness.alternatives)&&witness.alternatives.length===2){
   // The summary already names the suggested index. Keep the card focused on
   // the two differing predictions and how the user can add a measured value.
   const values=witness.alternatives.map(String);
   const compact=values[0]!==values[1]&&values.every(value=>value.length<=28&&/^[+-]?\d+(?:\/\d+)?$/.test(value));
   const how=format==='values'?(witness.n===max+1?'末尾に実際の値を1件追加できます。':'値だけの形式では、途中の添字の値も順に入力します。'):
    '実際の値を n と値の2列で1行追加できます。';
   const comparison=witness.kind==='polynomial-rational'?'多項式 '+values[0]+'、有理関数 '+values[1]:values.join(' と ');
   notes.unshift((compact?'この添字での候補値（未証明）：'+comparison+'。':'この添字では候補同士の予測値が異なります。')+how);
  }
  if(missing&&!fit)notes.push('抜けている添字の厳密値を追加すると、連続した添字が必要な探索も使える場合があります。');
  else if(!notes.length&&search.train>0)notes.push('推定用 '+search.train+'件、検算用 '+search.holdout+'件。より長い連続区間の厳密値が得られる場合は追加してください。');
 }
 return {title,coverage,details,notes,showChecks:showChecks&&search.holdout>0};
}

// A plain, re-importable snapshot of accepted sample inputs. Training and
// holdout values both come from the original data, never from predictions.
function reproduce(result){
 if(!result||!['samples','samples-nd'].includes(result.mode)||!result.samplePoints?.length)return null;
 const nd=result.mode==='samples-nd',axes=nd?result.variables:['n'];
 const valueName=['value','output','result','f','値'].find(name=>!axes.includes(name));
 const columns=[...axes,valueName];
 const rows=result.samplePoints.map(p=>[...(nd?p.coords:[p.n]),String(p.value)]);
 return {columns,count:rows.length,kind:nd?'table-'+axes.length:'pairs',
  text:[columns,...rows].map(row=>row.join(',')).join('\n')+'\n'};
}
root.SigmaData={inspect,inspectPaste,decodeImport,planImport,importLimit,lineRange,reproduce,guideSamples};
if(typeof module!=='undefined')module.exports=root.SigmaData;
})(typeof globalThis!=='undefined'?globalThis:this);
