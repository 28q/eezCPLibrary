(function(root){
'use strict';
const S=root.SigmaSamples||(typeof require==='function'?require('./samples.js'):null);
const textLimit=500000, previewLimit=8;
const header=/^\s*n(?:[\s]*,[\s]*|\s+)(?:a\(n\)|value|output)\s*$/i;
const decimal=/^[+-]?(?:\d+(?:\.\d*)?|\.\d+|[0-9]+\/[+-]?\d+)$/;
const cells=text=>text.trim().split(/[\s,]+/);
const pairCells=line=>line.includes(',')?line.split(',').map(s=>s.trim()):line.trim().split(/\s+/);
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
function inspect(text,{format='pairs',start=0}={}){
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
 start=typeof start==='string'?Number(start):start;
 if(!text.trim()) return out;

 const lines=text.split(/\r?\n/).filter(line=>line.trim());
 let first=0;
 while(first<lines.length&&header.test(lines[first]))first++;
 const hasHeader=first>0;
 const body=lines.slice(first), entries=body.map(pairCells);
 const missingCSV=entries.some(row=>row.some(cell=>!cell));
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
  out.errors.push(chosen.error);out.diagnostic=chosen.diagnostic;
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
 }else if(format==='pairs'&&!chosen.points&&!missingCSV){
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
 const current=dimension?{format,ok:false,headers:[],rows:[],rowCount:0,errors:[],warnings:[],diagnostic:null}:inspect(text,{format,start});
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
 let quoted=false,tab=false;
 for(const c of line){
  if(c==='"')quoted=!quoted;
  else if(!quoted&&c===',')return ',';
  else if(!quoted&&c==='\t')tab=true;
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
root.SigmaData={inspect,inspectPaste,decodeImport,planImport,importLimit,lineRange};
if(typeof module!=='undefined')module.exports=root.SigmaData;
})(typeof globalThis!=='undefined'?globalThis:this);
