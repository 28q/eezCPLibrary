'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const T=require(path.join(dir,'sigma-query-exact-tree.js'));
const U=1000000000000n,M=998244353n,Norm=x=>(x%M+M)%M;
const S2=n=>n*(n+1n)*(2n*n+1n)/6n;
const S5=n=>n*n*(n+1n)**2n*(2n*n*n+2n*n-1n)/12n;
const cycle=n=>n%2n?1n:2n;
function choose(n,k){
 if(n<0n||k<0n||k>n)return 0n;
 let c=1n;for(let i=1n;i<=k;i++)c=c*(n-i+1n)/i;return c;
}
const cases=[
 {
  source:'sum(k^5,k,0,n)',names:'n',plans:['polynomial'],groups:[[U],[U-1n],[0n],[256n],[257n]],
  result:([n])=>S5(n)
 },
 {
  source:'bounded_walk(n,1,a,b)+prod((2-3*mod(k,2))^2/2,k,0,n)',
  names:'a n b',plans:['bounded-walk','periodic-finite-product'],
  groups:[[0n,U,0n],[0n,U-1n,0n],[1n,U,0n],[1n,U-1n,0n],[1n,U,1n],[1n,U-1n,1n]],
  result:([a,n,b])=>((a+n)%2n===b?1n:0n)+cycle(n)
 },
 {
  source:'mahonian(n,k)-prod((2-3*mod(j,2))^2/2,j,0,n)',
  names:'k n',plans:['mahonian-inversions','periodic-finite-product'],
  groups:[[0n,U],[1n,U],[2n,U],[0n,U-11n],[1n,U-11n],[2n,U-11n],[1n,2n],[2n,2n]],
  result:([k,n])=>(k===0n?1n:k===1n?n-1n:choose(n,2n)-1n)-cycle(n)
 },
 {
  source:'sum(C(n,3*k+r)*0^k,k,0,n)+sum(k^2,k,0,n)',
  names:'r n',plans:['binomial-progression','polynomial'],
  groups:[[0n,U],[1n,U],[2n,U],[0n,U-1n],[1n,U-1n],[2n,U-1n],[1n,0n],[2n,0n]],
  result:([r,n])=>choose(n,r)+S2(n)
 },
 {
  source:'sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))+sum(k^2,k,0,n)',
  names:'t f n',plans:['bounded-composition','polynomial'],
  groups:[[0n,2n,U],[1n,2n,U],[2n,2n,U],[8n,2n,U-100n],[8n,2n,5n],[3n,2n,5n],[7n,2n,5n]],
  result:([t,f,n])=>{assert.equal(f,2n);return choose(n,t)+S2(n);}
 },
 {
  source:'sum(k^2*C(n,k)*C(m,r-k),k,0,n)*prod((2-3*mod(k,2))^2/2,k,0,n)',
  names:'m r n',plans:['weighted-vandermonde','periodic-finite-product'],
  groups:[[3n,4n,U],[2n,0n,U],[0n,5n,U-1n],[U,8n,U],[U,1n,U],[U,2n,U-1n],[3n,2n,5n]],
  result:([m,r,n])=>(n*(n-1n)*choose(n+m-2n,r-2n)+n*choose(n+m-1n,r-1n))*cycle(n)
 }
];
function eachPlan(p,found){found.add(p.id);for(const part of p.parts||[])eachPlan(part.choice,found);}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-preview-audit-'));
function verifyCpp(result,input,expected,name){
 const src=path.join(tmp,name+'.cpp'),binary=path.join(tmp,name);
 const code=C.generate(result,'auto');
 fs.writeFileSync(src,code);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',binary]);
 const actual=cp.execFileSync(binary,{input,encoding:'utf8',timeout:9000}).trim().split('\n');
 assert.deepEqual(actual,expected.map(Norm).map(String),name+' generated C++');
}
let checks=0;
try{
 for(const [i,t] of cases.entries()){
  const result=Q.run(t.source,{mode:'queries',variables:t.names,queries:t.groups.map(row=>row.join(' ')).join('\n')});
  const found=new Set();eachPlan(result.choices[0],found);
  for(const name of t.plans)assert.ok(found.has(name),t.source+' expected '+name);
  const expected=t.groups.map(t.result);
  assert.deepEqual(result.values.map(v=>v.error??String(v.value)),expected.map(String),t.source+' exact preview');
  verifyCpp(result,t.groups.length+'\n'+t.groups.map(row=>row.join(' ')).join('\n')+'\n',expected,'case'+i);
  checks+=expected.length*2;
 }
 // Real two-coordinate projection: valid array indices >256 cannot be
 // evaluated by an unregistered exact leaf. C++ still computes the batch.
 const data=Array.from({length:400},(_,i)=>i<300?0:i<320?1:2+i%2);
 const projected=Q.run('distinct(y,x)',{mode:'queries',variables:'x y',queries:'350 300\n399 390\n310 300\n12 2',array:data.join(' ')});
 assert.equal(projected.choices[0].kind,'project');
 assert.deepEqual(projected.choices[0].coordinates,['y','x']);
 assert.ok(projected.values.slice(0,3).every(x=>x.value===null&&/直接検算/.test(x.error)));
 assert.equal(String(projected.values[3].value),'1');
 verifyCpp(projected,data.length+'\n'+data.join(' ')+'\n4\n350 300\n399 390\n310 300\n12 2\n',[3n,2n,1n,1n],'projected');
 checks+=8;
 // A projected exact leaf still receives the canonical coordinate order.
 const exactProject={id:'project-polynomial',kind:'project',coordinates:['y','x'],child:{id:'polynomial',terms:[
  {coefficient:E.q(100),powers:{n:1}},{coefficient:E.q(1),powers:{m:1}}
 ]}};
 assert.equal(String(T.compile([exactProject],{})({x:13,y:400})),'40013');
 const invalid={id:'polynomial',terms:[{coefficient:E.q(1),powers:{n:NaN}}]};
 assert.equal(T.compile([invalid],{}),null);
 const overflowing=Q.run('mahonian(n,k)+prod(2,k,0,n)',{mode:'queries',variables:'n k',queries:'1000000000000 1'});
 assert.match(overflowing.values[0].error,/厳密値が大きすぎます/);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('exact preview coverage: '+checks+' wide exact and projected C++ comparisons passed');
