'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-bindings.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const {inspect,append,valueRange}=require(path.join(base,'sigma-bindings.js'));
const source='sum(k*m,k,1,n)+a';
assert.deepEqual(inspect(source,'a=-3/2 ; z= 5'),{names:['n','m','a'],free:['n','m'],fixed:[{name:'a',value:'-3/2'}]});
assert.deepEqual(inspect('sum(k,k,k,n)','').free,['n','k']); // Lower endpoint k is free.
assert.deepEqual(inspect('sum(prod(k+j,j,1,m),k,0,n)','m=2').free,['n']);
assert.deepEqual(inspect('n+m','M=4/2').fixed,[{name:'m',value:'2'}]);
assert.deepEqual(inspect('1','n=123').names,[]);
assert.deepEqual(inspect('sum(k,k,1,n)','').free,['n']);
assert.match(inspect('n+m','m=1,m=2').error,/重複/);
assert.equal(append(source,'a=-3/2 ; z= 5','m',' 2 '),'a=-3/2 ; z= 5, m=2');
assert.equal(append(source,'A=6/4,','m','-1 / 3'),'A=6/4, m=-1 / 3');
assert.equal(append('m','','m','3'),'m=3');
assert.throws(()=>append(source,'','k','2'),/固定できません/);
assert.throws(()=>append(source,'','m,n','2'),/固定できません/);
assert.throws(()=>append(source,'a=4','a','1'),/固定できません/);
assert.throws(()=>append(source,'','m','1/0'),/ゼロ除算/);
assert.throws(()=>append(source,'','m','1, n=4'),/整数または分数/);
assert.throws(()=>append(source,'','m',''),/整数または分数/);
assert.throws(()=>append(source,'a=','m','2'),/形式/);
for(const [raw,name,value] of [['a=2, M = -1 / 2 ,z=3','m','-1 / 2'],['n=0; m=409','m','409'],['\n n= 2','n','2']]){
 const [l,r]=valueRange(raw,name);
 assert.equal(raw.slice(l,r),value);
}
assert.equal(valueRange('m=3','n'),null);
console.log('sigma bindings scope, signed rationals, safe append, duplicate/unused rejection and exact value selection');
