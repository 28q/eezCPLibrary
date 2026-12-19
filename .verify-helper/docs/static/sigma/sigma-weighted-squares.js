(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const cap=64n;
function literal(t) {
 if(t?.type==='num'&&t.value.b===1n)return t.value.a;
 if(t?.type==='neg'&&t.x.type==='num'&&t.x.value.b===1n)return -t.x.value.a;
 return null;
}
function match(t) {
 if(t?.type!=='call'||t.name!=='sum'||t.args.length!==4)return null;
 const [body,k,lo,hi]=t.args;
 if(literal(lo)!==0n||k.type!=='var'||hi.type!=='var'||hi.name!=='n'||k.name===hi.name)return null;
 const index=x=>x?.type==='var'&&x.name===k.name;
 const complement=x=>x?.type==='bin'&&x.op==='-'&&x.left.type==='var'&&x.left.name==='n'&&index(x.right);
 const binom=x=>x?.type==='call'&&x.name==='binomial'&&x.args[0].type==='var'&&x.args[0].name==='n'&&(index(x.args[1])||complement(x.args[1]));
 const weights=[null,null];let degree=0;
 function factor(x){
  if(x.type==='bin'&&x.op==='*')return factor(x.left)&&factor(x.right);
  if(binom(x)){degree++;return true;}
  if(x.type!=='bin'||x.op!=='^')return false;
  if(binom(x.left)&&literal(x.right)===2n){degree+=2;return true;}
  const j=index(x.right)?0:complement(x.right)?1:-1,b=literal(x.left);
  if(j<0||weights[j]!==null||b===null||b < -cap||b>cap)return false;
  weights[j]=b;return true;
 }
 if(!factor(body)||degree!==2||weights.every(x=>x===null))return null;
 const [a,b]=weights.map(x=>x??1n);
 return a<=b?[a,b]:[b,a]; // k ↔ n-k; both evaluation and the recurrence are symmetric
}
// S_n = CT[((1+x)(a+b/x))^n]. Summing in n and pairing equal
// exponents gives 1/sqrt((1-(a+b)z)^2-4ab z^2).
// Differentiation yields (n+2)S_(n+2)=(2n+3)(a+b)S_(n+1)-(n+1)(a-b)^2 S_n.
function leaf(a,b){
 if(a===0n||b===0n)return {name:'等比重み付き二項係数の二乗和',p:[[-(a+b)],[1]],init:[1],preferRational:true};
 if(a===b)return {name:'等比重み付き中央二項係数',p:[[-2n*a,-4n*a],[1,1]],init:[1]};
 const s=a+b,d=(a-b)**2n;
 return {name:'等比重み付き二項係数の二乗和',p:[[d,d],[-3n*s,-2n*s],[2,1]],init:[1,s]};
}
const cache=new Map();
function exact(n,a,b,budget){
 if(n.b!==1n||n.a>1024n)throw Error('重み付き二項二乗和の厳密計算は整数 n ≤ 1024 に対応します');
 if(n.a<0n)return E.q(0); // empty sum; do not turn into a negative-index sequence
 const s=a+b,d=(a-b)**2n,key=a+','+b;
 if((a===0n||b===0n)&&s>=-1n&&s<=1n)return E.q(s**n.a); // includes 0^0 = 1
 let terms=cache.get(key);
 if(!terms){if(cache.size>=4)cache.delete(cache.keys().next().value);cache.set(key,terms=[1n,s]);}
 const h=Number(n.a),extra=Math.max(0,h+1-terms.length);
 if(budget&&(budget.steps+=extra)>600000)throw Error('計算量の上限に達しました');
 if(a===0n||b===0n){ // Extend the cached geometric prefix at one multiplication per term.
  for(let i=terms.length;i<=h;i++)terms.push(s*terms[i-1]);
 }else if(a===b){ // a^n C(2n,n); no second state or square-weight recurrence needed.
  for(let i=terms.length;i<=h;i++){const j=BigInt(i);terms.push((2n*j-1n)*s*terms[i-1]/j);}
 }else{
  for(let i=terms.length;i<=h;i++){const j=BigInt(i);terms.push(((2n*j-1n)*s*terms[i-1]-(j-1n)*d*terms[i-2])/j);}
 }
 return E.q(terms[h]);
}
const API={match,leaf,exact};root.SigmaWeightedSquares=API;if(typeof module!=='undefined')module.exports=API;
})(typeof globalThis!=='undefined'?globalThis:this);
