'use strict';
const assert=require('node:assert/strict'), {inspectPaste:I}=require('./sigma-data.js'),ND=require('./sigma-samples-nd.js');
const xy='u,v,value\r\n0,0,1\r\n0,1,-1/2\r\n1,0,3\r\n1,1,0';
const xyz='"u","v","w","f(u,v,w)"\n0,0,0,1\n0,0,1,-.5\n2,2,0,3\n1,1,1,0';
for(const [s,target] of [[xy,'table-2'],[xyz,'table-3']]){
 for(const active of ['pairs','values','table-2','table-3']){
  const r=I(s,{format:active});assert.equal(r.format,active);
  if(active!==target){assert.equal(r.recommendedFormat,target);assert(!r.ok);}
  else {assert(r.ok);assert.equal(r.rowCount,4);assert.equal(r.rows[1].at(-1),'-1/2');assert.equal(r.headers[0],'u');}
 }
}
assert(I(xy,{format:'table-2'}).warnings.some(x=>x.includes('2 × 2')));
assert(I(xyz,{format:'table-3'}).warnings.some(x=>x.includes('散在点')));
const raw='0 0 1\n0 1 0\n1 0 1\n1 1 4';
let r=I(raw,{format:'values'});assert(r.ok);assert.equal(r.rowCount,12);assert.equal(r.recommendedFormat,'table-2'); // ambiguous: do not replace flattened values.
r=I('0 1 2 3',{format:'values'});assert.equal(r.recommendedFormat,'values'); // a single row is not a grid
r=I('n,value\n0,4\n1,6\n2,8\n3,10',{format:'table-3'});assert(!r.ok);assert.equal(r.recommendedFormat,'pairs');
r=I('1\n2\n3\n4',{format:'table-3'});assert.equal(r.recommendedFormat,'values');
r=I('0,0,1\n0,0,2\n0,1,3\n1,0,4',{format:'table-2'});assert(!r.ok);assert(!r.recommendedFormat);assert.match(r.errors[0],/重複/);
assert.equal(I(xy.split('\r\n').slice(0,3).join('\n'),{format:'table-2'}).ok,false);
assert.equal(I(' '.repeat(500001),{format:'table-3'}).ok,false);
assert.equal(I('x'.repeat(500001),{format:'pairs'}).ok,false);
assert.equal(I('',{format:'table-3'}).errors.length,0);

const pts=Array.from({length:30},(_,i)=>{const x=i%5,y=Math.floor(i/5)%3,z=Math.floor(i/15);return [x,y,z,x+2*y+7*z];});
const rotate=pts.slice(11).concat(pts.slice(0,11));
function fit(points){return ND.analyze(points.map(p=>p.join(',')).join('\n'),{sampleDimensions:3,maxDegree:2});}
for(const data of [pts,rotate]){
 const good=fit(data),ids=good.search.holdoutRows;assert(good.candidate);assert.equal(new Set(ids).size,good.search.holdout);
 assert(ids.some(i=>i<good.search.train),'holdouts need not be the last rows');
 for(const i of ids){
  const bad=data.map((p,j)=>p.map((x,k)=>j===i&&k===3?x+9:x));
  const no=fit(bad);assert(!no.candidate);assert.equal(no.search.reason,'holdout-mismatch');
 }
}
function heldCoords(data){return fit(data).search.holdoutRows.map(i=>data[i].slice(0,3).join(',')).sort();}
assert.deepEqual(heldCoords(pts),heldCoords(rotate));
console.log('PASS: 1D/2D/3D paste hints preserve interpretation, grid preview, quoted headers, holdout membership matches actual independent checks.');
