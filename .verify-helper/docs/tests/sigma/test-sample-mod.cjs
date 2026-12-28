'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const S=require(path.join(base,'samples.js')),C=require(path.join(base,'code-output.js'));
const Q=require(path.join(base,'queries.js'));
const infer=(values,p,options={})=>Q.run('',{mode:'samples',sampleFormat:'values',
 samples:values.join(' '),sampleMod:p,...options});
const a=[1n,1n];
for(let n=2n;n<50n;n++)a.push(((2n*n+1n)*a.at(-1)+3n*(n-1n)*a.at(-2))/(n+2n));
for(const p of [101,998244353,1000000007,2147483647]){
 const P=BigInt(p),values=a.slice(0,40).map((v,i)=>v%P-(i%2?P:0n));
 const r=infer(values,String(p));
 assert.deepEqual([r.modulus,r.g.order,r.g.degree,r.search.holdout],[p,2,1,8]);
 assert.deepEqual(r.predictions.map(t=>t.value.a),a.slice(40,45).map(v=>v%P));
 assert.deepEqual(r.seq.map(t=>t.a),a.slice(0,40).map(v=>v%P));
 for(const mode of ['fast-nth','fast-prefix']){
  const code=C.sequence(r,mode,true,'term').code;
  assert.ok(code.includes('MOD = '+p+';'));
  if(p!==998244353)assert.doesNotMatch(code,/998244353|recurrence_bsgs/);
 }
 assert.throws(()=>C.sequence(r,'recurrence'),/厳密値/);
 const shifted=S.analyze(values.slice(4).map((v,i)=>(i+4)+','+v).join('\n'),
   {sampleMod:p,exactSearch:true,maxOrder:2,maxDegree:1});
 assert.equal(shifted.predictions[0].value.a,a[40]%P);
 values[39]++;
 const bad=infer(values,p);
 assert.equal(bad.g,null);
 assert.equal(bad.search.attempts,r.search.attempts);
 assert.deepEqual(bad.predictions,[]);
 assert.throws(()=>C.sequence(bad),/検算/);
}
const fib=[0,1];
while(fib.length<40)fib.push((fib.at(-1)+fib.at(-2))%2);
assert.equal(infer(fib,2).g.order,2);
for(const p of ['1',4,998244352,'1009.5','1e9',2147483648])assert.throws(()=>infer(fib,p),/素数/);
assert.throws(()=>infer([...fib,'1/2'],101),/整数/);
assert.throws(()=>S.analyze('0 1\n2 3\n3 4\n4 6',{sampleMod:101}),/連続/);
assert.equal(infer(a.slice(0,32),'').g.order,2);
// a(n) = 1/(n+1) modulo 17 cannot be extended through n=16.
const inv=Array.from({length:16},(_,i)=>Array.from({length:17},(_,j)=>j).find(x=>x*(i+1)%17===1));
const pole=infer(inv,17);
assert.equal(pole.g.order,1);
assert.equal(pole.predictions.length,0);
assert.match(pole.sampleNotice,/停止/);
console.log('modular sample inference OK');
