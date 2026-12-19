'use strict';
const assert=require('node:assert/strict'),Q=require('./queries.js'),C=require('./code-output.js');
const r=Q.run('n^2',{start:120,count:256});
assert.equal(String(r.seq[257-r.start]),'66049');
const code=m=>C.sequence(r,m,false,'shifted_range');
const direct=code('direct');
assert.deepEqual(direct.directRange,{start:120,end:256});
assert.match(direct.example,/::shifted_range\(120\)/);
assert.match(direct.code,/Requires 120 <= n <= 256\./);
assert.match(direct.code,/if\s*\(n\s*<\s*120\s*\|\|\s*n\s*>\s*256\)/);
const recurrence=code('recurrence');
assert.equal(recurrence.directRange,null);
assert.match(recurrence.example,/::shifted_range\(100\)/);
assert.match(recurrence.code,/if\s*\(n\s*<\s*120\s*\|\|\s*n\s*>\s*10000\)/);
for(const [m,pattern] of [['fast-nth',/Returns a\(n\) modulo 998244353/],['fast-prefix',/START = 0/]]){
 const fast=code(m);
 assert.equal(fast.directRange,null);
 assert.match(fast.description,pattern);
 assert.match(fast.example,/::shifted_range\(100\)/);
}
const defaultDirect=C.sequence(Q.run('n^2'),'direct',false,'simple_range');
assert.deepEqual(defaultDirect.directRange,{start:0,end:256});
assert.match(defaultDirect.example,/::simple_range\(100\)/);
console.log('PASS direct C++ API advertises its actual shifted wrapper bounds and keeps example in range');
