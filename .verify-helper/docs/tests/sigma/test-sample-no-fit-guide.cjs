'use strict';
const assert=require('node:assert/strict');
const D=require('./sigma-data.js'),N=require('./sigma-samples-nd.js'),S=require('./samples.js');
const f=(txt,d=2,maxDegree=4)=>N.analyze(txt,{sampleDimensions:d,maxDegree});
const wrong=f('0 0 1\n0 1 1\n1 0 1\n1 1 8');
assert.equal(wrong.search.reason,'holdout-mismatch');
let guide=D.guideSamples(wrong);
assert(guide.showChecks);assert.match(guide.notes.join(''),/一致しませんでした/);assert(!guide.notes.join('').includes('次数'));
const rank=f('0 0 1\n0 1 2\n1 0 3\n1 1 8',2,0);
assert.equal(rank.search.reason,'fit-unavailable');
guide=D.guideSamples(rank);assert(!guide.showChecks);assert.match(guide.notes.join(''),/係数が一意/);
const near=f('0 0 0 2\n0 0 1 2\n0 1 0 2\n1 0 0 2',3);
guide=D.guideSamples(near);assert.deepEqual(guide.coverage,['x：0〜1（2種類）','y：0〜1（2種類）','z：0〜1（2種類）']);
assert.equal(guide.title,'入力範囲と検算');assert.match(guide.details,/4 \/ 8点/);assert.match(guide.notes.join(''),/未入力/);
assert.equal(D.guideSamples(f('0 0 2\n0 1 2\n1 0 2\n1 1 2')),null);
const budget={...wrong,search:{...wrong.search,reason:'arithmetic-budget'}};
guide=D.guideSamples(budget);assert(!guide.showChecks);assert.match(guide.notes.join(''),/上限に達した/);assert(!guide.notes.join('').includes('一致しませんでした'));
const ndRows=[];
for(let x=0;x<7;x++)for(let y=0;y<7;y++)ndRows.push([x,y,x===6&&y===6?911:(x**4+x+2)*(y**4+y+5)].join(' '));
const slice=f(ndRows.join('\n'));assert.equal(slice.search.reason,'holdout-mismatch');assert.equal(slice.search.holdoutMode,'coordinate-slices');
guide=D.guideSamples(slice);assert.match(guide.notes.join(''),/軸で最大/);assert(guide.showChecks);
const gaps=S.analyze('1 1\n3 3\n4 7\n6 5',{exactSearch:true});
assert.equal(gaps.search.sampleReason,'nonconsecutive');
assert.match(gaps.structure.reason,/候補がなかったため、検算には進んでいません/);guide=D.guideSamples(gaps);
assert.equal(guide.details,'この範囲で未入力の添字：2件。最初の未入力は n = 2。');
assert.match(guide.notes.join(''),/連続した添字/);
const scalarWrong=S.analyze('0 0\n1 0\n2 0\n3 0\n4 100\n5 200');
assert.equal(scalarWrong.search.sampleReason,'polynomial-holdout');
assert.doesNotMatch(scalarWrong.structure.reason,/検算には進んでいません/);
guide=D.guideSamples(scalarWrong);assert(guide.showChecks);assert.match(guide.notes.join(''),/多項式が、末尾の検算用/);
const exp=Array.from({length:18},(_,j)=>2*j).concat([37,39,41,43,45,47]).map(n=>n+' '+2n**BigInt(n)).join('\n');
const ambiguous=S.analyze(exp);
assert.equal(ambiguous.search.exponentialReason,'ambiguous');
guide=D.guideSamples(ambiguous);assert.match(guide.notes.join(''),/推定用の添字は偶数のみ.*奇数/);assert(!guide.showChecks);
const witness={...ambiguous,search:{...ambiguous.search,disambiguation:{kind:'exponential',n:1,alternatives:[1,9]}}};
assert.match(D.guideSamples(witness).notes[0],/候補値（未証明）：1 と 9.*2列/);
assert(!D.guideSamples(witness).notes[0].includes('n = 1')); // summary already shows index
witness.search.disambiguation.n=0;
assert(!D.guideSamples(witness).notes.join('').includes('候補値（未証明）')); // observed
witness.search.disambiguation.n=1000001;
assert(!D.guideSamples(witness).notes.join('').includes('候補値（未証明）')); // unsupported index
witness.search.disambiguation.n=48;
assert.match(D.guideSamples(witness,{format:'values'}).notes[0],/末尾に実際の値を1件/);
witness.search.disambiguation.alternatives=[1,10n**35n];
assert.match(D.guideSamples(witness,{format:'values'}).notes[0],/予測値が異なります/); // keep card compact
assert.equal(D.guideSamples({mode:'sequence',samplePoints:[{n:0}]}),null);
console.log('PASS exact no-fit guidance: independent mismatch vs unavailable vs budget, coordinate slices, sparse coverage, rank bounds, missing n and verified exponential training ambiguity');
