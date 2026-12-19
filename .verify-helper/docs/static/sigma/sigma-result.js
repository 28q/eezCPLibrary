(function(root){
'use strict';
const MOD=998244353n;
const normalize=x=>(x%MOD+MOD)%MOD;
function modPow(x,k){
 let r=1n;
 for(;k;k>>=1n,x=x*x%MOD)if(k&1n)r=r*x%MOD;
 return r;
}
function fraction(value){
 let a,b;
 if(value&&typeof value==='object'&&typeof value.a==='bigint'&&typeof value.b==='bigint'){
  a=value.a;b=value.b;
 }else{
  const part=/^(-?\d+)(?:\/(\d+))?$/.exec(String(value));
  if(!part)return null;
  a=BigInt(part[1]);b=BigInt(part[2]||'1');
 }
 if(b<=0n)return null;
 return {a,b};
}
function indexValue(input){
 if(typeof input==='number')return Number.isSafeInteger(input)&&input>=0?input:null;
 if(typeof input!=='string'||!/^\d+$/.test(input.trim()))return null;
 const n=Number(input);return Number.isSafeInteger(n)?n:null;
}
function status(proof){
 return proof==='proven'?'証明済み':proof==='guessed'?'推測・未証明':'利用できる C++ はありません';
}
// Preview a value already evaluated by the engine (or supplied by the user).
// The selected algorithm's proof status is independent of that exact value.
function view(result,{n,mode='direct',functionName,output,codeAvailable=true}={}){
 const sample=result?.mode==='samples';
 const exactLabel=sample?'入力データの値':'厳密値';
 const points=sample?result.samplePoints:null;
 const seq=Array.isArray(result?.seq)?result.seq:[];
 const indices=seq.map((_,i)=>sample?points?.[i]?.n:result.start+i);
 const start=indices[0]??null,end=indices.at(-1)??null;
 const selected=n==null?(indices.includes(10)?10:start):indexValue(n);
 const i=selected==null?-1:indices.indexOf(selected),exactValue=i<0?null:fraction(seq[i]);
 const available=exactValue!==null;
 let exact=null,mod=null,call=null,callValue=null,callLabel=null;
 let proof='unavailable';
 const fast=mode==='fast-nth'||mode==='fast-prefix',prefix=mode==='fast-prefix';
 const plan=fast?result?.fast:null;
 const methodAvailable=!codeAvailable?false:fast?!!plan:mode==='recurrence'?!!result?.g:mode==='direct'&&!sample&&!!result?.simple;
 let name;
 if(methodAvailable){
  try{
   const validate=root.SigmaCodeOutput?.publicName;
   name=output?.symbols?.name||(validate?validate(functionName):typeof functionName==='string'&&/^[A-Za-z][A-Za-z0-9_]*$/.test(functionName.trim())&&!functionName.includes('__')?functionName.trim():'solve');
   proof=mode==='direct'||(fast?plan.proven:result.g.proven)?'proven':'guessed';
  }catch{ /* The code panel owns its validation message. */ }
 }
 if(available){
  const {a,b}=exactValue;
  exact=String(a)+(b===1n?'':'/'+b);
  const den=normalize(b);
  if(fast&&plan&&den)mod=String(normalize(a)*modPow(den,MOD-2n)%MOD);
  const methodStart=fast?(plan?.start??0):result.start;
  const C=mode==='recurrence'?(root.SigmaCPP||(typeof require==='function'?require('./cpp.js'):null)):null;
  const methodEnd=prefix?(1<<21)-1:mode==='recurrence'?C.exactRecurrenceEnd(result):fast?Number.MAX_SAFE_INTEGER:256;
  if(name&&selected>=methodStart&&selected<=methodEnd&&(!fast||mod!==null)){
   const invoke='::'+name+'('+selected+')';
   call=prefix?invoke+'['+(selected-methodStart)+']':fast?invoke:invoke+'.str()';
   // A sampled value is not, by itself, evidence that a guessed algorithm
   // returns this value. Do not present it as an evaluated C++ result.
   callValue=proof==='proven'?(fast?mod:exact):null;
   callLabel=fast?'mod 998244353':'厳密値';
  }
 }
 return {available,n:selected,start,end,indices,exact,exactLabel,mod,modulus:Number(MOD),proof,proofLabel:status(proof),call,callValue,callLabel};
}
root.SigmaResult={view};if(typeof module!=='undefined')module.exports=root.SigmaResult;
})(typeof globalThis!=='undefined'?globalThis:this);
