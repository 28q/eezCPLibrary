(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const LIMIT=1024n;
const integer=(x,n)=>x?.type==='num'&&x.value.eq(n);
const same=(a,b)=>E.format(a)===E.format(b);

// Full row only. In the body, the summation variable must not capture
// any variable in the binomial row's upper argument.
function isFullRow(ast){
 if(ast?.type!=='call'||ast.name!=='sum')return false;
 const [body,k,lo,hi]=ast.args;
 if(k.type!=='var'||!integer(lo,0)||E.freeVariables(hi).includes(k.name))return false;
 const other={type:'bin',op:'-',left:hi,right:k};
 function factors(t){
  if(t.type==='bin'&&t.op==='*')return factors(t.left)+factors(t.right);
  if(t.type==='bin'&&t.op==='^'&&(integer(t.right,2)||integer(t.right,3)))return factors(t.left)*Number(t.right.value.a);
  return t.type==='call'&&t.name==='binomial'&&same(t.args[0],hi)&&
   (same(t.args[1],k)||same(t.args[1],other))?1:Infinity;
 }
 return factors(body)===3;
}

const terms=[1n,2n];
function exact(arg,budget,emptyNegative=false){
 if(arg.b!==1n)throw Error('Franel 数の添字は整数が必要です');
 if(emptyNegative&&arg.a<0n)return E.q(0);
 if(arg.a<0n||arg.a>LIMIT)throw Error('Franel 数の厳密計算は添字 0〜1024 に対応します');
 const n=Number(arg.a),missing=Math.max(0,n+1-terms.length);
 if(budget&&(budget.steps+=missing)>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 for(let i=terms.length;i<=n;++i){
  const k=BigInt(i-1);
  // Franel (1894): (k+1)^2 F(k+1) = (7k(k+1)+2) F(k)+8k^2 F(k-1).
  // See the exact polynomial telescoping certificate in the regression.
  const next=((7n*k*(k+1n)+2n)*terms[i-1]+8n*k*k*terms[i-2])/((k+1n)*(k+1n));
  terms.push(next);
 }
 return E.q(terms[n]);
}
const api={isFullRow,exact};root.SigmaFranel=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
