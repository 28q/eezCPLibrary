'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const S=require(path.join(base,'samples.js')),M=require(path.join(base,'modular.js')),E=require(path.join(base,'engine.js')),C=require(path.join(base,'code-output.js')),Q=require(path.join(base,'queries.js'));
const q=E.q,fit=(seq,opts={})=>S.analyze(seq.map((x,n)=>n+' '+x).join('\n'),{sampleFormat:'pairs',...opts});
const rationalOutlier=Array.from({length:25},(_,n)=>n===3?q(9):new E.Q(1n,BigInt(n+1)));
// This was accepted in the samples UI: the order-1 candidate erases the
// outlier via 0=0 at two different shifts. The library's old relation-only
// verification is still available for expression callers.
const vacuous=M.fit(rationalOutlier,0,1,3,{holdout:6});
assert(vacuous);
assert(M.verify(vacuous,rationalOutlier,0));
assert(E.polyEval(vacuous.p[0],2).zero());
assert(E.polyEval(vacuous.p[1],2).zero());
assert(!M.verify(vacuous,rationalOutlier,0,true));
assert.equal(M.fit(rationalOutlier,0,1,3,{holdout:6,trainOnly:true}),null);
// Padding the lag window to replace the early rows with seeds cannot
// launder the same outlier as an order-5 recurrence with lowest lag 4.
const padded=M.fit(rationalOutlier,0,5,1,{holdout:6});
assert(padded&&padded.p[0].every(x=>x.zero()));
assert.equal(M.fit(rationalOutlier,0,5,1,{holdout:6,trainOnly:true}),null);
const rejected=fit(rationalOutlier);
assert.equal(rejected.fast,null);assert.equal(rejected.g,null);assert.equal(rejected.predictions.length,0);
assert.throws(()=>C.sequence(rejected,'fast-nth'),/高速計算方法/);
let fib=[q(0),q(1)];while(fib.length<36)fib.push(fib.at(-1).add(fib.at(-2)));
const good=fit(fib);assert.equal(good.fast.kind,'rational');assert.equal(good.search.recurrenceReason,'holdout-match');
for(let n=good.search.train;n<fib.length;n++){
 const bad=fib.map((x,i)=>i===n?x.add(19):x),r=fit(bad);
 assert.equal(r.search.train,good.search.train);
 assert.equal(r.search.attempts,good.search.attempts,'holdout must not alter training template selection');
 assert.equal(r.search.recurrenceReason,'holdout-mismatch');
 assert.equal(r.fast,null);assert.equal(r.g,null);assert.equal(r.predictions.length,0);
 assert.match(r.sampleNotice,/再試行していません/);
 const trainFit=M.fit(bad,0,2,0,{holdout:8,trainOnly:true});
 assert(trainFit&&M.verify(trainFit,bad.slice(0,-8),0,true));assert(!M.verify(trainFit,bad,0,true));
}
const singular=[];
for(let n=0,a=q(1);n<40;n++){
 singular.push(a);a=n===31?q(7):a.mul(2*n+3).div(n-31);
}
const first=M.fit(singular,0,1,1,{holdout:8,trainOnly:true});
assert(first);assert(E.polyEval(first.p[1],31).zero());assert(!M.verify(first,singular,0,true));
const rs=fit(singular,{exactSearch:true,maxOrder:1,maxDegree:1});
assert.equal(rs.search.attempts,1);assert.equal(rs.search.recurrenceReason,'holdout-mismatch');assert.equal(rs.fast,null);
const fac=Array.from({length:30},(_,n)=>q(Array.from({length:n},(_,i)=>BigInt(i+1)).reduce((a,b)=>a*b,1n)));
const genuine=fit(fac);
assert.equal(genuine.fast.kind,'p-recursive');assert.equal(genuine.g.order,1);
assert(M.verify(genuine.g,fac,0,true));assert.equal(genuine.search.recurrenceReason,'holdout-match');
assert.equal(Q.run('fibonacci(n)',{mode:'sequence',count:40,start:0}).fast.proven,true);
console.log('PASS sample recurrence validation: 0=0 and padded-lag outliers rejected, frozen search under 8 changed holdouts, singular/valid recurrence distinction, proven formula preserved');
