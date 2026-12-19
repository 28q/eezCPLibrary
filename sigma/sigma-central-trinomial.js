(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const LIMIT=1024n;
const number=(x,y)=>x?.type==='num'&&x.value.eq(y);
const variable=(x,name)=>x?.type==='var'&&x.name===name;
function match(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,k,lo,hi]=ast.args;
 if(k.type!=='var'||k.name==='n'||!number(lo,0))return null;
 const isN=x=>variable(x,'n'),isK=x=>variable(x,k.name);
 const half=x=>x?.type==='bin'&&x.op==='/'&&isN(x.left)&&number(x.right,2);
 const twice=x=>x?.type==='bin'&&x.op==='*'&&((isK(x.left)&&number(x.right,2))||(number(x.left,2)&&isK(x.right)));
 const nMinusK=x=>x?.type==='bin'&&x.op==='-'&&isN(x.left)&&isK(x.right);
 const n=isN(hi)?hi:hi.type==='call'&&hi.name==='floor'&&half(hi.args[0])?hi.args[0].left:null;
 if(!n)return null;
 if(body.type!=='bin'||body.op!=='*')return null;
 const first=body.left,second=body.right;
 if([first,second].some(x=>x.type!=='call'||x.name!=='binomial'||x.args.length!==2))return null;
 function pair(a,b){
  return isN(a.args[0])&&isK(b.args[1])&&(
   twice(a.args[1])&&twice(b.args[0])||isK(a.args[1])&&nMinusK(b.args[0])
  );
 }
 return pair(first,second)||pair(second,first)?n:null;
}
// T_n is [x^0](1+x+x^-1)^n. Pairing +1/-1 terms gives
// (1-z)^-1 sum_k C(2k,k)(z/(1-z))^(2k) = 1/sqrt(1-2z-3z^2).
// Thus (1-2z-3z^2)G'=(1+3z)G, yielding the coefficient recurrence below.
const formula='1 / √(1 − 2x − 3x²)';
const known={name:'中央三項係数',p:[[-3,-3],[-3,-2],[2,1]],init:[1,1]};
const terms=[1n,1n];
function exact(n,budget){
 if(n.b!==1n||n.a>LIMIT)throw Error('中央三項係数の厳密計算は整数 n ≤ 1024 に対応します');
 if(n.a<0n)return E.q(0); // both accepted upper bounds give an empty sum
 const index=Number(n.a),missing=Math.max(0,index+1-terms.length);
 if(budget&&(budget.steps+=missing)>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 for(let i=terms.length;i<=index;i++){
  const j=BigInt(i);
  terms.push(((2n*j-1n)*terms[i-1]+3n*(j-1n)*terms[i-2])/j);
 }
 return E.q(terms[index]);
}
const api={match,exact,known,formula};root.SigmaCentralTrinomial=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
