(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine.js'):null);
const Q=root.SigmaQueries||(typeof require!=='undefined'?require('./queries.js'):null);
const ARRAY_CALLS=new Set(['array','distinct','range_min','range_max','range_gcd']);
const MAX_POINTS=128,MAX_COORDINATE=1000000000000;
const NAME=/^[a-zA-Z_][a-zA-Z_0-9]*$/;

function containsArray(a){
 if(a.type==='call')return ARRAY_CALLS.has(a.name)||a.args.some(containsArray);
 if(a.type==='neg')return containsArray(a.x);
 return a.type==='bin'&&(containsArray(a.left)||containsArray(a.right));
}

// Formula-only editor clients share a single read-only raw-source AST. Its
// unrestricted scope is important: the worker still parses independently
// with the session's actual bindings and validates all execution inputs.
let lastSource,lastAst,lastError;
function parsePreview(source){
 if(typeof source!=='string'||source.length>3000)return E.parse(source,null);
 if(source!==lastSource){
  lastSource=source;lastAst=lastError=undefined;
  try{lastAst=E.parse(source,null);}catch(error){lastError=error;}
 }
 if(lastError)throw lastError;
 return lastAst;
}

// The parser decides what is free, including binder shadowing and free names
// in a binder's limits. Reuse the query module for parameter and column rules.
function inspect(source,{parameters='',variables='',mode='sequence'}={}){
 const params=Q.parameters(parameters);
 const ast=parsePreview(source);
 const freeVariables=E.freeVariables(ast).filter(name=>!Object.hasOwn(params,name));
 const requiresArray=containsArray(ast);
 const topLevelCombinatorialQuery=ast.type==='call'&&['bounded_walk','mahonian'].includes(ast.name);
 const suggestedMode=requiresArray||topLevelCombinatorialQuery||freeVariables.some(name=>name!=='n')?'queries':'sequence';
 let headers=freeVariables.length?freeVariables.slice():['n'],columnError=null;
 if(variables.trim()){
  try{headers=Q.variables(Q.bind(source,params,true),variables);}
  catch(error){columnError=error.message;}
 }
 const switchSuggested=mode==='sequence'&&suggestedMode==='queries';
 const warning=switchSuggested
  ?(requiresArray?'配列を使う式はクエリモードで計算します。':topLevelCombinatorialQuery?'この数え上げ関数はクエリモードで計算します。':'自由変数 '+freeVariables.join('、')+' はクエリとして値を指定できます。')
  :null;
 return {ast,freeVariables,headers,mode:suggestedMode,switchSuggested,requiresArray,columnError,warning};
}

// The range is a UTF-16 textarea selection, including blank CSV/TSV cells.
// Do not normalize line endings or collapse empty cells before finding it.
function physicalLines(source){
 const rows=[];let start=0;
 function add(end){rows.push({line:rows.length+1,start,end,content:source.slice(start,end)});}
 for(const newline of source.matchAll(/\r\n?|\n/g)){add(newline.index);start=newline.index+newline[0].length;}
 add(source.length);
 return rows;
}
function splitCells(row){
 const {content,start}=row,separator=content.includes(',')?',':content.includes('\t')?'\t':null;
 if(!separator)return Array.from(content.matchAll(/\S+/gu),m=>({text:m[0],start:start+m.index,end:start+m.index+m[0].length}));
 const cells=[];let offset=start;
 for(const raw of content.split(separator)){
  const text=raw.trim(),first=offset+(raw.length-raw.trimStart().length);
  cells.push({text,start:first,end:first+text.length});
  offset+=raw.length+1;
 }
 return cells;
}

// A name header is optional. Its order must match the active column order.
// Preview may show some good rows beside errors; normalized is null unless
// the whole input is valid. Send normalized, not the pasted source, to Q.run.
function previewPoints(text,headers,{limit=6}={}){
 if(!Array.isArray(headers)||!headers.length||headers.some(n=>!NAME.test(n))||new Set(headers).size!==headers.length)
  throw Error('列名を確認してください');
 const source=String(text??''),physical=physicalLines(source),lines=physical.filter(x=>x.content.trim());
 const rows=[],points=[],errors=[];
 let header=null,diagnostic=null;
 function note(row,message,kind,cell,column){
  errors.push({line:row.line,message});
  if(!diagnostic)diagnostic={line:row.line,message,kind,column:column??null,
      start:cell?.start??row.start,end:cell?.end??row.end};
 }
 const rowEnd=row=>({start:row.end,end:row.end});
 if(lines.length){
  const cells=splitCells(lines[0]),columns=cells.map(cell=>cell.text);
  if(columns.every(name=>NAME.test(name))){
   const row=lines.shift();
   header={line:row.line,columns:columns.map(name=>name.toLowerCase())};
   const different=headers.findIndex((name,i)=>name!==header.columns[i]);
   if(different>=0||header.columns.length!==headers.length){
    const index=different>=0?different:headers.length;
    note(row,'列名は「'+headers.join(' ')+'」の順にしてください。','header',cells[index]??rowEnd(row),headers[index]);
   }
  }
 }
 if(!lines.length){
  const line=header?header.line+1:1,offset=physical[line-1]?.start??source.length;
  note({line,start:offset,end:offset},'検算点を1行以上入力してください。','empty');
 }
 if(lines.length>MAX_POINTS){
  const extra=lines[MAX_POINTS];
  note(extra,'検算点は'+MAX_POINTS+'行までです。','count',{start:extra.start,end:source.length});
 }
 const shown=Number.isSafeInteger(limit)?Math.min(MAX_POINTS,Math.max(0,limit)):6;
 for(const row of lines.slice(0,MAX_POINTS)){
  const cells=splitCells(row),columns=cells.map(cell=>cell.text);
  let values=null,error=null;
  if(columns.length!==headers.length){
   error=headers.length+'列必要です（'+headers.join('、')+'）。';
   note(row,error,'width',cells[headers.length]??rowEnd(row),headers[columns.length]);
  }else{
   const bad=columns.findIndex(cell=>!/^[0-9]+$/.test(cell)||Number(cell)>MAX_COORDINATE);
   if(bad>=0){
    error='「'+headers[bad]+'」に 0〜10^12 の整数を入力してください。';
    note(row,error,'value',cells[bad],headers[bad]);
   }else values=columns.map(Number);
  }
  if(!error)points.push(values);
  if(rows.length<shown)rows.push({line:row.line,values,error});
 }
 const valid=errors.length===0;
 return {headers:headers.slice(),header,rows,points,errors,diagnostic,valid,total:lines.length,
         normalized:valid?points.map(row=>row.join(' ')).join('\n'):null};
}

function examplePoints(headers){
 return [headers,headers.map(()=>0),headers.map((_,i)=>i+1)].map(row=>row.join(' ')).join('\n');
}

const api={inspect,parsePreview,previewPoints,examplePoints};
root.SigmaInput=api;
if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
