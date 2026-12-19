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

root.SigmaData={inspect};
if(typeof module!=='undefined')module.exports=root.SigmaData;
})(typeof globalThis!=='undefined'?globalThis:this);
