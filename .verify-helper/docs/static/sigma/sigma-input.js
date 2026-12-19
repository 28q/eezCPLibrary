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

function splitRow(line){
 // Preserve empty fields from CSV/TSV; treating them as spaces could shift values.
 if(line.includes(','))return line.split(',').map(cell=>cell.trim());
 if(line.includes('\t'))return line.split('\t').map(cell=>cell.trim());
 return line.trim().split(/\s+/);
}

// A name header is optional. Its order must match the active column order.
// Preview may show some good rows beside errors; normalized is null unless
// the whole input is valid. Send normalized, not the pasted source, to Q.run.
function previewPoints(text,headers,{limit=6}={}){
 if(!Array.isArray(headers)||!headers.length||headers.some(n=>!NAME.test(n))||new Set(headers).size!==headers.length)
  throw Error('列名を確認してください');
 const rows=[],points=[],errors=[];
 const lines=String(text??'').split(/\r\n?|\n/).map((content,i)=>({content,line:i+1})).filter(x=>x.content.trim());
 let header=null;
 if(lines.length){
  const columns=splitRow(lines[0].content);
  if(columns.every(name=>NAME.test(name))){
   const {line}=lines.shift();
   header={line,columns:columns.map(name=>name.toLowerCase())};
   if(header.columns.length!==headers.length||header.columns.some((name,i)=>name!==headers[i]))
    errors.push({line,message:'列名は「'+headers.join(' ')+'」の順にしてください。'});
  }
 }
 if(!lines.length)errors.push({line:header?header.line+1:1,message:'検算点を1行以上入力してください。'});
 if(lines.length>MAX_POINTS)errors.push({line:lines[MAX_POINTS].line,message:'検算点は'+MAX_POINTS+'行までです。'});
 const shown=Number.isSafeInteger(limit)?Math.min(MAX_POINTS,Math.max(0,limit)):6;
 for(const {content,line} of lines.slice(0,MAX_POINTS)){
  const columns=splitRow(content);
  let values=null,error=null;
  if(columns.length!==headers.length)error=headers.length+'列必要です（'+headers.join('、')+'）。';
  else {
   const bad=columns.findIndex(cell=>!/^[0-9]+$/.test(cell)||Number(cell)>MAX_COORDINATE);
   if(bad>=0)error='「'+headers[bad]+'」に 0〜10^12 の整数を入力してください。';
   else values=columns.map(Number);
  }
  if(error)errors.push({line,message:error});
  else points.push(values);
  if(rows.length<shown)rows.push({line,values,error});
 }
 const valid=errors.length===0;
 return {headers:headers.slice(),header,rows,points,errors,valid,total:lines.length,
         normalized:valid?points.map(row=>row.join(' ')).join('\n'):null};
}

function examplePoints(headers){
 return [headers,headers.map(()=>0),headers.map((_,i)=>i+1)].map(row=>row.join(' ')).join('\n');
}

const api={inspect,parsePreview,previewPoints,examplePoints};
root.SigmaInput=api;
if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
