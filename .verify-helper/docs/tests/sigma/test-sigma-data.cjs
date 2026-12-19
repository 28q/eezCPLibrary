'use strict';
const assert=require('node:assert/strict');
const path=require('node:path');
const S=require(path.join(process.env.SIGMA_SOURCE_ROOT||__dirname,'samples.js'));
const {inspect}=require('./sigma-data.js');
const cases=[
 ['0\n1/2\n-2.5\n7','values',7],
 ['0, 1/2, -2.5, 7','values',7],
 ['n, value\r\n3,-2.5\r\n1\t2/4\r\n0 8\r\n2, 7\r\n','pairs',0],
 [' N, A(n)\n\n8 9\n3 10\n1 4\n4 8','pairs',0],
 ['0 1\n1 1\n2 2\n3 3','pairs',0],
 ['0 1\n1 1\n2 2\n3 3','values',100],
 ['0 1\n1 1\n1 2\n3 3','pairs',0],
 ['0 1\n1 1\n1 2\n3 3','values',0],
 ['0 1\n1 1\n2 2\n3 3','values',999997],
 ['1\n2\n3\n4','pairs',0],
 ['n,value\n0,2\n1,4\n2,8\n3,16','values',0],
 ['1 2 3 4','values',999997],
 ['1 2 3 4','values',999998],
 ['1/0 2 3 4','values',0],
 ['1e10 2 3 4','values',0],
 ['1 2 3','values',0],
 ['0,4\n1,9\n2,16','pairs',0],
 ['1 2 3 4','values',NaN],
 ['0 1\n1 1\n2 2\n1000001 3','pairs',0],
 [Array.from({length:768},(_,i)=>i).join(' '),'values',0],
 [Array.from({length:769},(_,i)=>i).join(' '),'values',0],
 ['4'.repeat(601)+' 1 2 3','values',0]
];
let verified=0;
function compare(text,format,start){
 const r=inspect(text,{format,start});
 assert.equal(r.format,format,'selected format must never change');
 assert(r.rows.length<=8);
 let points;try{points=S.parse(text,format,start);}catch{}
 assert.equal(r.ok,!!points,text.slice(0,100));
 if(points){
  assert.equal(r.rowCount,points.length);
  assert.equal(r.truncated,points.length>8);
  assert.deepEqual(r.errors,[]);
  assert.deepEqual(r.rows,points.slice(0,8).map(({n,value})=>[String(n),String(value)]));
 }else assert.equal(r.errors.length,1);
 if(r.recommendedFormat) assert.doesNotThrow(()=>S.parse(text,r.recommendedFormat,start));
 verified++;
}
for(const args of cases)compare(...args);
for(let seed=0;seed<475;seed++){
 const line=(n,i)=>n+[' ',', ','\t','  '][i%4]+(i%3===0?'-'+i+'/2':i%3===1?i+'.5':i);
 const amount=seed%18+1;
 const rows=Array.from({length:amount},(_,i)=>line((i*(seed%5+1)+seed)%21,i));
 const data=(seed%13===0?'n,Output\n':'')+(seed%2?rows:rows.reverse()).join(seed%5===0?'\r\n':'\n');
 for(const mode of ['pairs','values'])compare(data,mode,seed%11===0?999993:seed%7);
}
const preview=inspect('0\t1\n1\t2\n3\t3\n4\t4',{format:'pairs'});
assert(preview.warnings.some(w=>w.includes('添字に飛び')));
assert.equal(preview.recommendedFormat,null);
let x=inspect('0 1\n1 1\n1 2\n3 3',{format:'pairs'});
assert(x.errors.some(e=>e.includes('重複')));
assert.equal(x.recommendedFormat,null);
x=inspect('1\n2\n3\n4',{format:'pairs'});
assert.equal(x.recommendedFormat,'values');
assert(!x.ok);
x=inspect('n, value\n0,3\n1,5\n2,7\n3,9',{format:'values'});
assert.equal(x.recommendedFormat,'pairs');
assert(!x.ok);
x=inspect('0 3\n1 5\n2 7\n3 9',{format:'values'});
assert.equal(x.recommendedFormat,null);
assert(x.warnings.some(w=>w.includes('2列')));
assert.deepEqual(x.rows,[['0','0'],['1','3'],['2','1'],['3','5'],['4','2'],['5','7'],['6','3'],['7','9']]);
x=inspect('1\n2\n3\n<invalid>',{format:'values'});
assert(!JSON.stringify(x).includes('<invalid>'),'do not echo invalid tokens in rows or error text');
assert(inspect('1'.repeat(500001)).errors.length);
assert(inspect('',{format:'unknown'}).errors.length);
assert.deepEqual(inspect('').errors,[]);
assert.equal(inspect('').ok,false);
console.log('PASS pasted data: '+verified+' parser parity checks, inference/ambiguity/preview and limits');
