'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const load=n=>require(path.resolve(process.argv[2]||__dirname,n));
const E=load('engine.js'),Q=load('queries.js'),S=load('samples.js'),N=load('sigma-samples-nd.js');
let checks=0;
const opt={mode:'samples',sampleFormat:'table',sampleDimensions:3};
const grid=(axes)=>axes.reduce((a,xi)=>a.flatMap(row=>xi.map(x=>[...row,x])),[[]]);
const make=(rows,f,header='')=>[...(header?[header]:[]),...rows.map(x=>[...x,f(...x)].join(','))].join('\r\n');
function fit(text,opts={}){return Q.run('',{...opt,...opts,samples:text});}
function predicts(r,oracle,sets){
 assert(r.candidate,r.sampleNotice);
 assert.equal(r.mode,'samples-nd');
 assert.equal(r.candidate.proven,false);
 assert(r.sampleNotice.includes('未証明'));
 assert(r.search.holdout>=2);
 assert.equal(r.search.train+r.search.holdout,r.count);
 for(const row of grid(sets)){
  const env=Object.fromEntries(r.variables.map((k,i)=>[k,E.q(row[i])]));
  assert.equal(String(E.evaluate(r.simple,0,{steps:0},env)),String(oracle(...row)),row.join(','));
  checks++;
 }
}

const cube=grid([[-2,0,7],[-3,1,5],[-1,4,8]]);
const rational=(x,y,z)=>new E.Q(3n*BigInt(2*x*x*y-2*z+x*z)+1n,6n);
const exact=make(cube,rational,'u,v,t,"f(u,v,t)"');
const a=fit(exact);
assert.deepEqual(a.variables,['u','v','t']);
assert.deepEqual(a.grid,{complete:true,axes:[[-2,0,7],[-3,1,5],[-1,4,8]],combinations:27});
assert.equal(a.candidate.degree,3);
predicts(a,rational,[[-4,-2,0,9],[-7,3,15],[-8,0,2,9]]);

const basis3=(x,y,z)=>BigInt(x*x+2*y*z-z+3*x);
const scattered=cube.filter((_,i)=>i%7!==0);
const b=fit(make(scattered,basis3),{maxDegree:2});
assert(!b.grid.complete);
assert.equal(b.grid.combinations,27);
predicts(b,basis3,[[-24,0,21],[3,-7,13],[-10,1,8]]);

const basis2=(x,y)=>new E.Q(BigInt(x*x*y+4*x-2*y),3n);
const sheet=grid([[-5,0,3,4],[-4,0,2,7]]);
const b2=fit(make(sheet,basis2,'row col output').replace(/,/g,(m,i,s)=>s[i+1]!=='\n'?' ':m),{sampleDimensions:'2'});
assert.deepEqual(b2.variables,['row','col']);
predicts(b2,basis2,[[4,-6,7],[-5,0,20]]);

let r=fit('0 0 0 7\n1 0 0 8\n2 0 0 7\n3 0 0 7',{maxDegree:0});
assert.equal(r.search.reason,'holdout-mismatch');
assert.equal(r.polynomialTerms,null);
assert.equal(r.candidate,null);
assert.equal(r.simple,null);
r=fit(make(Array.from({length:12},(_,i)=>[i,i,i]),x=>3*x+1),{maxDegree:5});
assert.equal(r.search.rankDegree,0);
assert(!r.grid.complete);
assert.equal(r.candidate,null);
r=fit(make(cube,()=>0),{maxDegree:1});
assert.deepEqual(r.polynomialTerms,[]);
assert.equal(String(E.evaluate(r.simple,0)), '0');

const one=Q.run('',{mode:'samples',sampleFormat:'values',samples:'0,1,4,9,16,25,36,49'});
assert.equal(one.mode,'samples');
assert.equal(one.fast.kind,'polynomial');
assert.equal(String(E.evaluate(one.simple,8)),'64');
assert.equal(String(S.parseValue('-0.125')),'-1/8');

const header=N.parse('A\tB\tC\tvalue\n-1000000\t1000000\t0\t -2.5',{sampleDimensions:3});
assert.deepEqual(header.variables,['a','b','c']);
assert.deepEqual(header.points[0].coords,[-1000000,1000000,0]);
assert.equal(String(header.points[0].value),'-5/2');
assert.equal(N.parse('a,b,value\n1,2,3',{sampleDimensions:2}).grid.complete,true);
for(const [data,re] of [
 ['x,y,z,value\n0,0,0,1\n-0,+0,0,2',/3行目.*重複/],
 ['x,x,z,value\n0,0,0,1',/1行目.*重複/],
 ['constructor,y,z,value\n0,0,0,1',/1行目.*予約/],
 ['x,y,z,value\n0,1,,2',/2行目.*4列/],
 ['x,y,z,value\n0,1,2,3,',/2行目.*4列/],
 ['x,y,z,value\n0,1,2,1/0',/2行目.*ゼロ除算/],
 ['x,y,z,value\n-1000001,1,2,3',/2行目.*座標/],
 ['x,y,z,value\n1/2,1,2,3',/2行目.*座標/],
 ['x,y,z,value\n0,1,2,"3',/2行目.*引用符/],
 ['x,y,z,value',/1行以上/],
 ['x'.repeat(500001),/50万文字/],
 [make(Array.from({length:769},(_,i)=>[i,0,0]),()=>1),/768件/],
]){
 assert.throws(()=>N.parse(data,{sampleDimensions:3}),re);
 checks++;
}
assert.throws(()=>N.parse('1 2 3 4',{sampleDimensions:4}),/次元/);
assert.throws(()=>fit('0 0 0 1\n1 0 0 2\n2 0 0 3'),/4件以上/);

// Larger exact recovery exercises nontrivial modular rank and Bareiss pivoting.
let rng=821;
function next(){rng=(Math.imul(rng,1664525)+1013904223)>>>0;return (rng%31)-15;}
const coords=new Map();
while(coords.size<103){const pt=[next(),next(),next()];coords.set(pt.join(','),pt);}
const poly6=(x,y,z)=>new E.Q(BigInt(x)**6n+3n*BigInt(x*y*z)**2n+BigInt(x*z)**2n-9n*BigInt(y),11n);
const c=fit(make([...coords.values()],poly6),{maxDegree:6});
assert.equal(c.candidate.degree,6);
predicts(c,poly6,[[-18,-17,0,25],[13,20,24],[-22,-21,19]]);
console.log('PASS 2D/3D samples:',checks,'external predictions and parse checks; exact holdout, rank, sparse, and legacy 1D');
