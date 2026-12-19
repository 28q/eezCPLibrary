'use strict';
const A=require('node:assert/strict');
const E=require('./engine.js'),O=require('./optimize.js'),F=require('./fast-cpp.js'),C=require('./code-output.js'),X=require('./sigma-explain.js');
const run=(source,count)=>O.analyze(source,{count,maxOrder:1,maxDegree:0});
const c='binomial(2*n,n)/(n+1)',catalans=[1n];
for(let n=0n;n<768n;n++)catalans.push(catalans.at(-1)*(4n*n+2n)/(n+2n));
// Genuine contradiction immediately beyond the old [0,127] cap.
for(const n of [120,127,128,139]){
 const probe=c+'+floor(1/(1+abs(n-'+n+')))';
 const r=run(probe,140);
 A.equal(String(r.seq[n]),String(catalans[n]+1n),probe);
 A.equal(r.gf,null);A.equal(r.fast,null);
 A.match(r.algebraicNotice,new RegExp('n = '+n+' .*独立検算に一致しません.*再試行していません'));
 A.equal(X.explain(r).selection,r.algebraicNotice);
 A.throws(()=>C.sequence(r,'fast-nth'),/まだ検出できません/);
 A.match(C.sequence(r,'direct').code,/PROVEN: identities/);
}
for(const count of [32,128,129,140]){
 const r=run(c,count),train=Math.min(120,count-8),holdout=count-train;
 A.equal(r.fast.kind,'algebraic');A.equal(r.gf.proven,false);
 A.deepEqual(r.gf.validation,{train,holdout});
 A.match(X.explain(r).detail,new RegExp('推定用 '+train+' 項。.* '+holdout+' 項で検算'));
 A.match(F.generate(r),new RegExp(train+' training terms; '+holdout+' held-out terms'));
 A.match(C.sequence(r).code,new RegExp(train+' initial terms; checked all '+holdout+' other observed coefficients'));
}
const long='binomial(-floor(n/2)-1,floor(n/2))*(1-mod(n,2))';
const high=run(long,768);
A.deepEqual(high.gf.validation,{train:120,holdout:648});
A.equal(high.gf.proven,false);A.equal(high.fast.kind,'algebraic');
let bin=1n;
const fractional=Array.from({length:768},(_,n)=>{
 if(n%2)return E.q(0);
 const k=BigInt(n/2);if(k)bin=bin*(4n*k-2n)/k;
 return new E.Q(k%2n?-bin:bin,7n);
});
const reduced=E.algebraicGF(fractional);
A.deepEqual(reduced.validation,{train:120,holdout:648});
A.deepEqual(high.seq.map(String),fractional.map(x=>String(x.mul(7))));
for(const n of [120,127,128,320,767]){
 const changed=fractional.slice();changed[n]=changed[n].add(new E.Q(1n,19n));
 const status={};
 A.equal(E.algebraicGF(changed,status),null);
 A.deepEqual(status,{status:'mismatch',n,train:120,holdout:648});
}
// Explicit arithmetic and timeout ceilings do not return a fitted model.
const huge=run(long+'+(2^1000)^5*floor(1/(1+abs(n-767)))',768);
A.equal(huge.seq[767].a,1n<<5000n);A.equal(huge.fast,null);A.equal(huge.gf,null);A.match(huge.algebraicNotice,/計算の上限.*採用しません/);
const hugeDenominator=fractional.slice();hugeDenominator[767]=new E.Q(1n,(1n<<4200n)+1n);
let report={};
A.equal(E.algebraicGF(hugeDenominator,report),null);A.equal(report.status,'budget');
const saved=Date.now;let ticks=0;
try{Date.now=()=>ticks++*4000;report={};A.equal(E.algebraicGF(fractional,report),null);A.equal(report.status,'budget');}
finally{Date.now=saved;}
const proved=run('fibonacci(n)',140);A.equal(proved.fast.proven,true);A.equal(proved.gf.proven,true);A.equal(proved.algebraicNotice,'');
console.log('PASS algebraic GF: 120-term frozen fit, exactly 648 checks at 768, old-cap counterexamples, exact fractions, controlled arithmetic/deadline abort, stable symbolic paths');
