'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const base=path.resolve(process.argv[2]||__dirname),load=name=>require(path.join(base,name));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),X=load('sigma-explain.js');
const scalar=(s,opts={})=>Q.run(s,{count:24,start:0,maxOrder:4,maxDegree:4,...opts});
const spike=(at,k=1)=>k+'*floor(1/(1+abs(n-'+at+')))';
const trap=(i,k)=>'(n-'+(i-1)+')*factorial(n)+'+spike(i,k);
function refuse(r,reason){
 assert.equal(r.search.recurrenceReason,reason);
 assert.equal(r.g,null);assert.equal(r.fast,null);assert.equal(r.gf,null);assert.equal(r.differential,null);
 assert.match(r.recurrenceNotice,/再試行していません/);
 assert.throws(()=>C.sequence(r,'recurrence'),/漸化式がありません/);
 assert.throws(()=>C.sequence(r,'fast-nth'),/高速計算方法/);
 assert.equal(X.explain(r,{target:'recurrence'}).status,'unavailable');
 assert.equal(X.explain(r,{target:'recurrence'}).strategy,r.recurrenceNotice);
}
const exact={exactSearch:true,maxOrder:1,maxDegree:2};
const guessed=scalar('(n+3)*factorial(n)+'+spike(70));
assert.equal(guessed.search.recurrenceReason,'holdout-match');assert.equal(guessed.g.proven,false);
assert.equal(guessed.differential.proven,false);assert.match(C.sequence(guessed,'recurrence').code,/NOT MATHEMATICALLY PROVEN/);
const check=scalar('(n-22)*factorial(n)');
assert.equal(check.g.proven,true);assert.equal(check.differential.proven,true);
const certifiedSingular=scalar('(n-22)*factorial(n)',exact);
assert.equal(certifiedSingular.search.recurrenceReason,'symbolic');assert.equal(certifiedSingular.g.proven,true);
assert.ok(E.polyEval(certifiedSingular.g.p[1],22).zero()); // An identity, not a predictive validation.
assert.equal(certifiedSingular.recurrenceNotice,'');
assert.match(C.sequence(certifiedSingular,'recurrence').code,/PROVEN: identities/);
assert.equal(scalar('factorial(n)').search.recurrenceReason,'known');
// This model's last equation has a zero leading coefficient. Neither a
// guessed formula nor its generated code may survive it as a prediction.
for(const k of [1,2,-3,11]){
 const r=scalar(trap(23,k)),singular=scalar(trap(23,k),exact);
 refuse(r,'holdout-mismatch');refuse(singular,'holdout-singular');
 assert.equal(r.search.attempts,check.search.attempts);assert.equal(singular.search.attempts,1);
 assert.match(singular.recurrenceNotice,/一意に決められません/);
 assert.deepEqual(r.seq.slice(0,16).map(String),check.seq.slice(0,16).map(String));
}
// The frozen candidate has the same problem at nonzero START.
refuse(scalar(trap(28,9),{...exact,start:5}),'holdout-singular');
// A nonsingular mismatch also stops, without entering another inferred family.
const saved=E.algebraicGF;
let promotions=0;E.algebraicGF=(...args)=>{promotions++;return saved(...args);};
try{refuse(scalar('2^n+'+spike(21,3)),'holdout-mismatch');assert.equal(promotions,0);}
finally{E.algebraicGF=saved;}
// Rejected guesses do not block an independently derived symbolic algorithm.
const symbolic=scalar('1+floor(n/19)');
assert.equal(symbolic.search.recurrenceReason,'holdout-mismatch');assert.equal(symbolic.g,null);
assert.equal(symbolic.fast?.kind,'rational');assert.equal(symbolic.fast.proven,true);assert.equal(symbolic.gf.proven,true);
const known=scalar('factorial(n)');
const a=C.sequence(scalar(trap(23,1)),'direct',false,'exact_formula').code,
 b=C.sequence(guessed,'recurrence',false,'validated_candidate').code,
 c=C.sequence(symbolic,'fast-nth',false,'independent_method').code,
 d=C.sequence(known,'recurrence',false,'known_factorial').code;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-formula-blind-'));
try{
 const file=path.join(dir,'t.cpp'),bin=path.join(dir,'t'),include=process.env.BOOST_INCLUDE;
 fs.writeFileSync(file,[a,b,c,d,'#include <cassert>',`
 int main(){
  boost::multiprecision::cpp_int fact=1;
  for(int n=0;n<62;++n){
   if(n>0)fact*=n;
   assert(validated_candidate(n).a==(n+3)*fact);
   assert(known_factorial(n).a==fact);assert(independent_method(n)==1+n/19);
   if(n>=22&&n<=24)assert(exact_formula(n).a==(n-22)*fact+(n==23));
  }
 }`].join('\n'));
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',...(include?['-I',include]:[]),file,'-o',bin],{stdio:'inherit'});
 cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS formula blind recurrence: frozen shape, nonzero predictive pivots, no promotion, valid exact/guessed/proved generated code');
