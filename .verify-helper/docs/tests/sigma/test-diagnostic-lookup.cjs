'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-function-search.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const E=require(path.join(base,'engine.js')),D=require(path.join(base,'sigma-diagnostics.js')),F=require(path.join(base,'sigma-function-search.js'));
function diagnostic(source){
 try{E.parse(source,null);return null;}catch(error){return D.locate(source,error);}
}
for(const [source,term] of [['  n+\n  ＧＤＣ(n,2)','ＧＤＣ'],['fibonaci(n)','fibonaci'],['range_mim(n,m)','range_mim']]){
 const located=diagnostic(source);
 assert.equal(D.unknownFunction(located),term);
 assert.equal(source.slice(located.start,located.end),term);
}
for(const src of ['C(n,2)','choose(n,2)','fib(n)','sum(k,k,1,n','\u00a7(n)','1+\n@',String.raw`\unknown{n}`, 'range_min(n)']){
 assert.equal(D.unknownFunction(diagnostic(src)),null,src);
}
assert.equal(D.unknownFunction({token:'wrong',message:'未対応の関数: gcd'}),null);
assert.deepEqual(F.suggest(E.CATALOG,'ＧＤＣ').map(x=>x.id),['gcd']);
assert.deepEqual(F.suggest(E.CATALOG,'fibonaci').map(x=>x.id),['fibonacci']);
assert.deepEqual(F.suggest(E.CATALOG,'range_mim').map(x=>x.id),['range_min']);
assert.deepEqual(F.suggest(E.CATALOG,'gdc','配列'),[]);
assert.deepEqual(F.suggest(E.CATALOG,'unknown_call_123'),[]);
assert.equal(F.search(E.CATALOG,'fib')[0].id,'fibonacci');
console.log('sigma diagnostic dictionary lookup on real unknown-function tokens, no parser alias changes, typo hints only');
