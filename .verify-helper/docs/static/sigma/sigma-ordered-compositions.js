(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const NAME='compositions',MAX_PART=24,MAX_EXACT=1024n;
function partList(values){
 if(values.length<1||values.length>MAX_PART||values.some(x=>x?.b!==1n||x.a<1n||x.a>BigInt(MAX_PART)))return null;
 const a=values.map(x=>Number(x.a)).sort((x,y)=>x-y);
 return new Set(a).size===a.length?a:null;
}
function partSet(ast){
 if(ast?.type!=='call'||ast.name!==NAME||ast.args[0]?.type!=='var'||ast.args[0].name!=='n')return null;
 return partList(ast.args.slice(1).map(t=>t.type==='num'?t.value:null));
}
function denominator(parts){
 const q=Array.from({length:parts.at(-1)+1},()=>E.q(0));q[0]=E.q(1);
 for(const p of parts)q[p]=E.q(-1);
 return q;
}
// A composition is an ordered list of allowed positive parts. Its generating
// function is Σ_{k>=0}(Σ_{s∈S} x^s)^k = 1/(1−Σ_{s∈S}x^s); s>0 makes the
// sum locally finite. Thus F(0)=1 and F(n)=Σ_{s∈S,s<=n} F(n−s).
const cache=new Map();
function exact(args,budget){
 const n=args[0],parts=partList(args.slice(1));
 if(!parts)throw Error('compositions の部分サイズは 1〜24 の相異なる整数です');
 if(n?.b!==1n||n.a<0n||n.a>MAX_EXACT)throw Error('compositions の厳密計算は整数 0 ≤ n ≤ 1024 に対応します');
 const key=parts.join(','),N=Number(n.a);
 let terms=cache.get(key);
 if(!terms){if(cache.size>=4)cache.delete(cache.keys().next().value);cache.set(key,terms=[1n]);}
 const missing=Math.max(0,N+1-terms.length);
 if(budget&&(budget.steps+=missing*parts.length)>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 for(let i=terms.length;i<=N;i++){
  let c=0n;
  for(const p of parts){if(p>i)break;c+=terms[i-p];}
  terms.push(c);
 }
 return E.q(terms[N]);
}
const api={NAME,MAX_PART,partSet,denominator,exact};root.SigmaOrderedCompositions=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
