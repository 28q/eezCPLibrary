'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
let checked=0;
const direct=(a,b,s,f,init,op)=>{let r=init;for(let i=a;s>0n?i<b:i>b;i+=s)r=op(r,f(i));return r;};
const add=(a,b)=>a+b,mul=(a,b)=>a*b;
const ev=(ast,env)=>String(E.evaluate(ast,0,{steps:0},Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)]))));
for(const step of [-13n,-6n,-3n,-2n,-1n,1n,2n,3n,6n,13n,1000000000000n,-1000000000000n]){
 const s=String(step),ast=E.parse('sum(3*k^2-5*k+2 for k in range(a,b,'+s+'))',null);
 const product=E.parse('prod([k+4 for k in range(a,b,'+s+')])',null);
 const printed=E.parse(E.format(ast),null);
 assert.deepEqual(E.freeVariables(ast),['a','b']);
 for(let a=-9n;a<=11n;a++)for(let b=-9n;b<=11n;b++){
  const f=k=>3n*k*k-5n*k+2n,want=String(direct(a,b,step,f,0n,add));
  assert.equal(ev(ast,{a,b}),want);assert.equal(ev(printed,{a,b}),want);checked+=2;
  assert.equal(ev(product,{a,b}),String(direct(a,b,step,k=>k+4n,1n,mul)));++checked;
 }
}
for(const src of [
 'sum(k for k in range(0,n,0))','sum(k for k in range(0,n,-0))','sum(k for k in range(0,n,3/2))',
 'sum(k for k in range(0,n,2.25))','sum(k for k in range(0,n,-1000000000001))',
 'sum(k for k in range(0,n,1000000000001))','sum(k for k in range(0,n,1+1))',
 'sum(k for k in range(0,n,d))','sum(k for k in range(k,n,3))',
 'sum(k for k in range(0,n,2) for j in range(y,n,4))',
]){
 assert.throws(()=>E.parse(src),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&e.position>=0);++checked;
}
// The pre-transformation start is outside the new binder, and insertion may
// cross same-name nested binders. These oracles use independent nested loops.
for(let a=-4n;a<=10n;a++)for(let n=0n;n<=20n;n++){
 const x=E.parse('sum(sum(j*i+5*j for j in range(i-2,i+3,2)) for i in range(j,n,3))',null);
 const want=direct(a,n,3n,i=>direct(i-2n,i+3n,2n,j=>j*i+5n*j,0n,add),0n,add);
 assert.deepEqual(E.freeVariables(x),['n','j']);assert.equal(ev(x,{n,j:a}),String(want));++checked;
 const y=E.parse('sum(i^2+1 for i in range(_sigma_range_0,n,2) for i in range(i+4,i-3,-3))',null);
 const wantY=direct(a,n,2n,i=>direct(i+4n,i-3n,-3n,j=>j*j+1n,0n,add),0n,add);
 assert.deepEqual(E.freeVariables(y),['n','_sigma_range_0']);assert.equal(ev(y,{n,_sigma_range_0:a}),String(wantY));++checked;
}
assert.equal(ev(E.parse('sum(1/(k-2) for k in range(1,8,2))'),{}),'8/15');
assert.equal(ev(E.parse('prod(1/(k-2) for k in range(1,8,2))'),{}),'-1/15');
assert.equal(ev(E.parse('sum(1/0 for k in range(4,4,-2))'),{}),'0');
assert.equal(ev(E.parse('prod(1/0 for k in range(4,4,2))'),{}),'1');checked+=4;
for(const source of ['sum(1 for k in range(1/2,9/2,2))','prod(1 for k in range(4/3,1,-2))']){
 assert.throws(()=>ev(E.parse(source),{}),/端点.*整数/);++checked;
}
const bad=Q.run('sum(k^2 for k in range(a,n+a,2))',{mode:'queries',parameters:'a=1/2',queries:'0\n4'});
assert.ok(bad.values.every(x=>x.value===null&&/端点.*整数/.test(x.error)));
assert.ok(!bad.choices.some(p=>p.id==='periodic-polynomial-sum'));checked+=3;

const mod=998244353n,m=x=>String((x%mod+mod)%mod);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-strides-'));
try{
 let serial=0;
 function compile(program){
  const exe=path.join(tmp,'out'+serial++),src=exe+'.cpp';
  fs.writeFileSync(src,program);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 for(const [formula,step,fun] of [
  ['sum(k^2-3*k+7 for k in range(n-25,m-25,2))',2n,k=>k*k-3n*k+7n],
  ['sum((k+2)^2*(k%5)-3 for k in range(n-25,m-25,-3))',-3n,k=>(k+2n)**2n*((k%5n+5n)%5n)-3n],
 ]){
  const rows=[],want=[],run=Q.run(formula,{mode:'queries',variables:'n m',queries:'30 93\n93 30\n0 0'});
  const choice=G.resolvePlan(run,'auto');assert.equal(choice.id,'periodic-polynomial-sum');assert.equal(choice.stride.step,step);
  assert.ok(choice.proven);checked+=3;
  for(const x of run.values){const [n,m]=x.coords.map(BigInt);assert.equal(String(x.value),String(direct(n-25n,m-25n,step,fun,0n,add)));++checked;}
  for(let a=0n;a<=100n;a+=5n)for(let b=0n;b<=125n;b+=3n){
   rows.push([a,b]);want.push(m(direct(a-25n,b-25n,step,fun,0n,add)));
  }
  if(step===2n){
   const cap=1000000000000n,t=cap/2n,start=-25n;
   const sum=t*start*start+2n*start*t*(t-1n)+4n*t*(t-1n)*(2n*t-1n)/6n-3n*(t*start+t*(t-1n))+7n*t;
   rows.push([0n,cap]);want.push(m(sum));
   const r=Q.run(formula,{mode:'queries',queries:'0 '+cap});assert.equal(String(r.values[0].value),String(sum));++checked;
  }
  const go=compile(D.queries(run,'auto','queries',true,'stride_query').code);
  assert.deepEqual(go(rows.length+'\n'+rows.map(x=>x.join(' ')).join('\n')+'\n'),want);checked+=rows.length;
 }
 const formula='prod(k+2 for k in range(n-2,0,-3))';
 const r=Q.run(formula,{mode:'sequence',count:24});
 const exact=compile(D.sequence(r,'direct',true,'stride_exact').code);
 const seq=r.seq.map(String);
 for(let n=0;n<24;n++){
  const v=String(direct(BigInt(n)-2n,0n,-3n,k=>k+2n,1n,mul));
  assert.equal(seq[n],v);assert.deepEqual(exact(String(n)+'\n'),[v]);checked+=2;
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' checks for signed strides, capture avoidance, exact fallback and proven query C++17.');
