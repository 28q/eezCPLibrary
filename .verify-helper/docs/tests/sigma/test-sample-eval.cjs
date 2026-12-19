const assert=require('node:assert/strict');
const E=require('./engine.js'),ND=require('./sigma-samples-nd.js'),O=require('./optimize.js'),V=require('./sigma-sample-eval.js');
const q=(a,b)=>new E.Q(a,b),M=BigInt(O.MOD),lo=-(1n<<63n),hi=(1n<<63n)-1n;
assert.deepEqual(V.parse('U V\r\n\r\n+01\t-000\r\n2,3',['u','v']),[[1n,0n],[2n,3n]]);
assert.deepEqual(V.parse('"x","y","z"\n"4","5","6"\n'+lo+','+hi+',000001',['x','y','z']),[[4n,5n,6n],[lo,hi,1n]]);
assert.deepEqual(V.parse('1 2\n1 2',['x','y']),[[1n,2n],[1n,2n]]);
assert.throws(()=>V.parse('x,y\r\n\r\n3,\r\n4,1',['x','y']),e=>e.line===3&&/3行目/.test(e.message));
assert.throws(()=>V.parse('x,y\n1,2,3',['x','y']),/2行目.+2個/);
assert.throws(()=>V.parse('y,x\n1,2',['x','y']),/1行目/);
for(const row of ['0\t\t2\t0','\t0\t2\t0','0\t2\t0\t','0\t \t2\t0','\t\t']){
 assert.throws(()=>V.parse('u\tv\tw\r\n\r\n'+row,['u','v','w']),
  e=>e.line===3&&/3行目: 空の座標欄.*u → v → w/.test(e.message));
}
assert.deepEqual(V.parse('u\tv\tw\n0   -2  0\n0\t-2\t0\n0\t,-2,0',['u','v','w']),
 [[0n,-2n,0n],[0n,-2n,0n],[0n,-2n,0n]]);
assert.throws(()=>V.parse('1,2\n'+(hi+1n)+' 0',['x','y']),e=>e.line===2&&/2行目.+64 bit/.test(e.message));
assert.throws(()=>V.parse((lo-1n)+' 0',['x','y']),/1行目.+64 bit/);
assert.throws(()=>V.parse('1.0,2',['x','y']),/1行目.+整数/);
assert.throws(()=>V.parse('0x1,2',['x','y']),/1行目.+整数/);
assert.throws(()=>V.parse('x,y',['x','y']),/1行以上/);
assert.equal(V.parse('1 2\n'.repeat(256),['x','y']).length,256);
assert.throws(()=>V.parse('x,y\n'+ '1 2\n'.repeat(257),['x','y']),e=>e.line===258&&/256件/.test(e.message));
assert.throws(()=>V.parse(' '.repeat(24001),['x','y']),/24,000文字/);

let checked=0;
for(const dim of [2,3]){
 const names=['u','v','w'].slice(0,dim);
 const f=([x,y,z=0n])=>q(3n*x*x-11n*y*y+5n*x*y+2n*z*z+x*z-4n*y*z+3n,7n).add(q(2n*x+y-z,13n));
 const coords=[];
 for(let x=-3;x<=3;x++)for(let y=-3;y<=3;y++)for(let z=0;z<(dim===3?3:1);z++){
  if(x===0&&y===0&&z===0)continue;
  coords.push(dim===2?[BigInt(x),BigInt(y)]:[BigInt(x),BigInt(y),BigInt(z)]);
 }
 const input=names.concat('value').join(',')+'\n'+coords.map(c=>[...c,String(f(c))].join(',')).join('\n');
 const result=ND.analyze(input,{sampleDimensions:dim,maxDegree:2}),model=V.evaluator(result);
 assert(model.codeAvailable);
 for(const c of [...coords,names.map(()=>0n),names.map((_,i)=>i%2?lo:hi)]){
  const answer=model.evaluate(c);
  assert.equal(answer.exact,String(f(c)));assert.equal(answer.modular,String(O.residue(f(c))));
  assert.equal(answer.scope,coords.includes(c)?'observed':c[0]===0n?'unobserved':'extrapolation');++checked;
 }
}
const frac={
 variables:['candidate_exact','mod_998244353'],
 samplePoints:[{coords:[0,0]},{coords:[2,0]},{coords:[0,2]},{coords:[2,2]}],
 polynomialTerms:[{coefficient:q(1,M),powers:{candidate_exact:1}},{coefficient:q(-1,M),powers:{mod_998244353:1}}]
};
const model=V.evaluator(frac);assert(!model.codeAvailable);
const rows=[[1n,0n],[1n,1n],[0n,1n],[M,0n]].map(model.evaluate);
assert.deepEqual(rows.map(r=>[r.scope,r.exact,r.modular]),[
 ['unobserved','1/'+M,null],['unobserved','0','0'],['unobserved','-1/'+M,null],['extrapolation','1','1']
]);
assert.equal(V.csv(frac.variables,rows),
 'candidate_exact,mod_998244353,candidate_exact_,mod_998244353_,point_scope,mod_status\r\n'+
 '1,0,1/998244353,,unobserved,not_invertible\r\n'+
 '1,1,0,0,unobserved,ok\r\n'+
 '0,1,-1/998244353,,unobserved,not_invertible\r\n'+
 '998244353,0,1,1,extrapolation,ok\r\n');
const zero=V.evaluator({...frac,polynomialTerms:[]});
assert.deepEqual(zero.evaluate([lo,hi]),{coords:[lo,hi],scope:'extrapolation',exact:'0',modular:'0'});
assert.throws(()=>V.evaluator({...frac,polynomialTerms:null}),/候補がありません/);
console.log('ND batch exact/mod ✓ '+checked+' coordinates + signed int64, missing/invalid CSV, modular poles, zero, exported scopes');
