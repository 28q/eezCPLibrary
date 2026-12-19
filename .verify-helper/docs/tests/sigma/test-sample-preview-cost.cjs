'use strict';
const assert=require('node:assert/strict');
const S=require('./samples.js'),D=require('./sigma-data.js'),N=require('./sigma-samples-nd.js');
const original=S.parse;
const calls={pairs:0,values:0};
S.parse=(...args)=>{calls[args[1]]++;return original(...args);};
const fixture=n=>Array.from({length:n},(_,i)=>i+','+i*i).join('\n');
const half=S.maxPoints/2;
for(const rows of [half-1,half,half+1,S.maxPoints]){
 calls.pairs=calls.values=0;
 const data=D.inspectPaste(fixture(rows),{format:'pairs'});
 assert(data.ok);assert.equal(data.rowCount,rows);
 assert.equal(calls.pairs,1);
 assert.equal(calls.values,rows<=half?1:0);
 if(rows<=half)assert(data.warnings.some(w=>w.includes('現在選んでいる形式')));
 else assert.equal(data.recommendedFormat,'pairs');
}
const values=D.inspectPaste(fixture(half+1),{format:'values'});
assert(!values.ok);
assert.equal(values.diagnostic.line,half+1);
assert.equal(values.recommendedFormat,'pairs');
const header='n,value\n'+fixture(S.maxPoints);
assert(D.inspectPaste(header,{format:'pairs'}).ok);
assert.throws(()=>original(fixture(S.maxPoints+1),'pairs',0),/768件まで/);
const nd=Array.from({length:768},(_,i)=>[i%8,Math.floor(i/8)%8,Math.floor(i/64),i].join(',')).join('\n');
assert.equal(N.parse(nd,{sampleDimensions:3}).points.length,768);
assert(D.inspectPaste(nd,{format:'table-3'}).ok);
console.log('PASS sample preview cost: impossible alternate parses skipped only outside actual shared file limit; ambiguity and row errors unchanged');
