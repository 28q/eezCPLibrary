'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=name=>require(path.resolve(process.argv[2]||__dirname,name));
const E=load('engine.js'),S=load('samples.js'),C=load('code-output.js'),X=load('sigma-explain.js');
const field=998244353n,mode={sampleFormat:'values'},opts=start=>({...mode,sampleStart:start});
const seq=(den,start=0,a=E.q(1))=>{
 const out=[a];for(let i=0;i<12;i++)out.push(out.at(-1).div(den(BigInt(start+i))));return out;
};
const denFor=(exactRoot,modRoot,c)=>(n)=>(n-exactRoot)*(n+field-modRoot)*(n+c)*(n+c+1n);
const run=(d,start=0,a)=>S.analyze(seq(d,start,a).join(','),opts(start));
const cases=[
 {root:14n,modRoot:14n,start:0,exactPole:15,fieldPole:15},
 {root:14n-field,modRoot:14n,start:0,exactPole:null,fieldPole:15},
 {root:14n,modRoot:13n,start:0,exactPole:15,fieldPole:14},
 {root:30n,modRoot:31n,start:17,exactPole:31,fieldPole:31},
 {root:18n,modRoot:18n,start:0,exactPole:null,fieldPole:null}
];
for(const c of cases){
 const denominator=denFor(c.root,c.modRoot,3n),r=run(denominator,c.start);
 A.equal(r.g?.family,'short-hypergeometric');A.equal(r.search.recurrenceReason,'holdout-match');A.equal(r.g.proven,false);
 A.equal(r.search.train,10);A.equal(r.search.holdout,3);
 A.deepEqual(r.search.recurrenceForecastPoles,{exact:c.exactPole,modular:c.fieldPole});
 for(const [target,pole] of [['recurrence',c.exactPole],['fast-nth',c.fieldPole],['fast-prefix',c.fieldPole]]){
  const obj=C.sequence(r,target,false,'candidate');
  const index=c.start+12;
  A.match(obj.example,new RegExp('::candidate\\('+index+'\\)'));
  const within=X.explain(r,{target,n:index});A.doesNotMatch(within.selection,/特異点/);
  const beyond=X.explain(r,{target,n:100});
  if(pole===null){
   A.doesNotMatch(obj.code,/zero leading coefficient/);A.doesNotMatch(beyond.selection,/特異点/);
  }else{
   A.match(obj.code,new RegExp('unembedded term n = '+pole));
   A.match(beyond.selection,new RegExp('n = '+pole+' の特異点'));
   A.match(beyond.conditions,new RegExp('n = '+pole+' 以降は例外'));
   A.doesNotMatch(X.explain(r,{target,n:pole-1}).selection,/特異点/);
  }
 }
 const changed=seq(denominator,c.start);changed[12]=changed[12].add(1);
 const bad=S.analyze(changed.join(','),opts(c.start));
 A.equal(bad.search.recurrenceReason,'holdout-mismatch');A.equal(bad.fast,null);A.equal(bad.g,null);
 A.deepEqual(bad.search.recurrenceForecastPoles,{exact:null,modular:null});
 A.equal(bad.search.attempts,r.search.attempts);A.equal(bad.search.hypergeometricAttempts,r.search.hypergeometricAttempts);
}
const noField=run(denFor(14n,14n,3n),0,new E.Q(1n,field));
A.equal(noField.g.family,'short-hypergeometric');A.deepEqual(noField.search.recurrenceForecastPoles,{exact:15,modular:null});
A.throws(()=>C.sequence(noField,'fast-nth'),/分母/);A.match(C.sequence(noField,'recurrence').example,/\(12\)/);
console.log('PASS sampled recurrence forecast bounds: exact/modular stops separated, confirmed examples, untouched model selection and held-out verification');
