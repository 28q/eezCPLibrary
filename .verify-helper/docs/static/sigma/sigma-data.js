(function(root){
'use strict';
const S=root.SigmaSamples||(typeof require==='function'?require('./samples.js'):null);
const textLimit=500000, previewLimit=8;
const header=/^\s*n[\s,]+(?:a\(n\)|value|output)\s*$/i;
const decimal=/^[+-]?(?:\d+(?:\.\d*)?|\.\d+|[0-9]+\/[+-]?\d+)$/;
const cells=text=>text.trim().split(/[\s,]+/);
const digits=/^\d+$/;
const safeValue=token=>token&&token.length<=600&&decimal.test(token)?token:'—';

function read(text,format,start){
 try {return {points:S.parse(text,format,start)};}
 catch(err){
  // The parser can quote an invalid input token. Don't put that fragment
  // in the display model; the offending position/expected syntax is enough.
  const message=String(err.message).replace(/(値は整数・小数・分数で入力してください): [\s\S]*$/,'$1');
  return {error:message};
 }
}

// Plain text strings only. Use textContent for DOM rendering.
// A recommendation never changes the current format, data, or start index.
function inspect(text,{format='pairs',start=0}={}){
 const out={format,recommendedFormat:null,recommendationReason:'',headers:['n','a(n)'],
  rows:[],rowCount:0,truncated:false,errors:[],warnings:[],ok:false};
 if(format!=='pairs'&&format!=='values'){
  out.errors.push('未知のデータ形式です');
  return out;
 }
 if(typeof text!=='string'||text.length>textLimit){
  out.errors.push('データが大きすぎます（500,000文字まで）');
  return out;
 }
 start=typeof start==='string'?Number(start):start;
 if(!text.trim()) return out;

 const lines=text.split(/\r?\n/).filter(line=>line.trim());
 let first=0;
 while(first<lines.length&&header.test(lines[first]))first++;
 const hasHeader=first>0;
 const body=lines.slice(first), entries=body.map(cells);
 const looksLikePairs=entries.length>0&&entries.every(row=>row.length===2&&digits.test(row[0]));
 const values=format==='values'?cells(text).filter(Boolean):null;

 const chosen=read(text,format,start);
 if(chosen.points){
  out.rowCount=chosen.points.length;
  out.rows=chosen.points.slice(0,previewLimit).map(({n,value})=>[String(n),String(value)]);
  out.ok=true;
  const min=chosen.points[0].n;
  if(chosen.points.some((p,i)=>p.n!==min+i))out.warnings.push('添字に飛びがあります。多項式候補のみを探索します。');
 }else{
  out.errors.push(chosen.error);
  out.rowCount=format==='pairs'?entries.length:values.length;
  if(format==='pairs')out.rows=entries.slice(0,previewLimit).map(row=>[
   digits.test(row[0])&&Number(row[0])<=1000000?String(Number(row[0])):'—',
   row.length===2?safeValue(row[1]):'—',
  ]);
  else out.rows=values.slice(0,previewLimit).map((token,i)=>[
   Number.isInteger(start)&&start>=0&&start+i<=1000000?String(start+i):'—',safeValue(token),
  ]);
 }
 out.truncated=out.rowCount>out.rows.length;

 if(hasHeader){
  const pairs=format==='pairs'?chosen:read(text,'pairs',0);
  if(pairs.points){
   out.recommendedFormat='pairs';
   out.recommendationReason='n と値の列見出しがあるため、添字付きの2列として読めます。';
  }
 }else if(looksLikePairs){
  const pairs=format==='pairs'?chosen:read(text,'pairs',0);
  const list=format==='values'?chosen:read(text,'values',start);
  if(pairs.points&&list.points){
   out.warnings.push('2列のペアにも値だけの列にも読めます。現在選んでいる形式で解析します。');
  }else if(pairs.points&&!list.points){
   out.recommendedFormat='pairs';
   out.recommendationReason='各行に非負整数の添字と値があり、添字付きの2列として読めます。';
  }
 }else if(format==='pairs'&&!chosen.points){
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
function inspectPaste(text,{format='pairs',start=0}={}) {
 const nd=root.SigmaSampleND||(typeof require==='function'?require('./sigma-samples-nd.js'):null);
 const dimension=format==='table-2'?2:format==='table-3'?3:0;
 if(typeof text!=='string'||text.length>textLimit||!['values','pairs','table-2','table-3'].includes(format)){
  return {format,ok:false,headers:[],rows:[],rowCount:0,errors:['形式またはデータ量を確認してください（500,000文字まで）。'],warnings:[]};
 }
 const current=dimension?{format,ok:false,headers:[],rows:[],rowCount:0,errors:[],warnings:[]}:inspect(text,{format,start});
 if(!text.trim())return current;
 const first=text.trim().split(/\r?\n/,1)[0];
 const named=/^[A-Za-z"]/.test(first);
 // One row of plain numbers is usually an ordinary sequence. Do not suggest
 // a multi-axis grid for it. Quoted headers (including f(x,y)) go through
 // the real parser, which correctly handles quoted separators.
 for(const k of dimension?[dimension,5-dimension]:[2,3]){
  const isCurrent=k===dimension;
  if(!isCurrent&&!named&&(!/\r?\n\s*\S/.test(text.trim())||first.split(/[\s,]+/).length!==k+1))continue;
  let input;
  try{input=nd.parse(text,{sampleDimensions:k})}catch(e){
   if(isCurrent)current.errors.push(e.message);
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
root.SigmaData={inspect,inspectPaste};
if(typeof module!=='undefined')module.exports=root.SigmaData;
})(typeof globalThis!=='undefined'?globalThis:this);
