'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
const ev=(ast,vars)=>String(E.evaluate(ast,0,{steps:0},Object.fromEntries(Object.entries(vars).map(([k,v])=>[k,E.q(v)]))));
const mod=(x,m)=>(x%m+m)%m,M=998244353n;
function walk(a,b,s,f){for(let k=a;s>0n?k<b:k>b;k+=s)f(k);}
let checked=0;
for(const m of [1n,2n,3n,5n,13n,64n])for(const r of new Set([0n,m/2n,m-1n]))for(const s of [-1n,1n]){
 const clause=' for k in range(a,b,'+s+') if k%'+m+' == '+r;
 const sum=E.parse('sum(k^2+3*k-7'+clause+')',null),prod=E.parse('prod([k+3'+clause+'])',null),
  round=E.parse(E.format(sum),null);
 for(let a=-10n;a<=10n;a++)for(let b=-10n;b<=10n;b++){
  let x=0n,y=1n;walk(a,b,s,k=>{if(mod(k,m)===r){x+=k*k+3n*k-7n;y*=k+3n;}});
  assert.equal(ev(sum,{a,b}),String(x));assert.equal(ev(round,{a,b}),String(x));
  assert.equal(ev(prod,{a,b}),String(y));checked+=3;
 }
}
const nested=E.parse('sum(k^2 for k in range(l,n) if k%3==1 for k in range(k-2,k+5) if mod(k,4)==2)',null);
assert.deepEqual(E.freeVariables(nested),['n','l']);++checked;
for(let l=-10n;l<=8n;l++)for(let n=0n;n<=20n;n++){
 let x=0n;walk(l,n,1n,i=>{if(mod(i,3n)===1n)walk(i-2n,i+5n,1n,k=>{if(mod(k,4n)===2n)x+=k*k;});});
 assert.equal(ev(nested,{l,n}),String(x));++checked;
}
for(const [src,want] of [
 ['sum(1/k for k in range(-4,5) if k%2==1)','0'],
 ['prod(1/(k-1) for k in range(-4,5) if k%2==0)','-1/45'],
 ['prod(1/0 for k in range(2,3) if k%3==1)','1'],
 [String.raw`sum(k for k in range(-4,5) if k\bmod 3 == 1)`,'3'],
]){assert.equal(ev(E.parse(src),{}),want);++checked;}
for(const src of [
 'sum(k for k in range(0,n,2) if k%2==0)','sum(k for k in range(n) if k%0==0)',
 'sum(k for k in range(n) if k%-2==0)','sum(k for k in range(n) if k%65==0)',
 'sum(k for k in range(n) if k%2.5==0)','sum(k for k in range(n) if k%2==-1)',
 'sum(k for k in range(n) if k%2==2)','sum(k for k in range(n) if k%2==1.5)',
 'sum(k for k in range(n) if k%2==r)','sum(k for k in range(n) if k%m==1)',
 'sum(k for k in range(n) if (k+1)%2==0)','sum(k for k in range(n) if j%2==0)',
 'sum(k for k in range(n) if k%2=0)','sum(k for k in range(n) if k%2===0)',
 'sum(k for k in range(n) if 1<=k<n if k%2==0)','sum(k for k in range(n) if k%2==0 if 1<=k<n)',
 '1==1',
]){assert.throws(()=>E.parse(src,null),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&e.position<src.length,src);++checked;}
const rational=Q.run('sum(k for k in range(a,n+1) if k%5==2)',{mode:'queries',parameters:'a=1/2',queries:'0\n15'});
assert.ok(rational.values.every(x=>x.value===null&&/整数/.test(x.error)));assert.ok(!rational.choices.some(p=>p.residueFilter));checked+=3;
const mismatched=Q.run('sum(k,k,_sigma_residue_first(0,3,0),_sigma_residue_last(n,2,0))',{mode:'queries',queries:'9'});
assert.ok(!mismatched.choices.some(p=>p.residueFilter));++checked;

const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-residue-filter-'));
try{
 let serial=0;
 function compile(source){
  const exe=path.join(dir,'binary'+serial++),src=exe+'.cpp';fs.writeFileSync(src,source);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 for(const s of [-1n,1n]){
  const source='sum((k^2-3)*(k%7-2) for k in range(l-50,r-50,'+s+') if k%5==2)';
  const r=Q.run(source,{mode:'queries',variables:'l r',queries:'32 0\n0 32'});
  const p=G.resolvePlan(r,'auto');assert.ok(p.proven&&p.residueFilter&&p.period===7);++checked;
  const rows=[],want=[];
  for(let l=0n;l<=211n;l+=5n)for(let r=0n;r<=223n;r+=7n){
   let x=0n;walk(l-50n,r-50n,s,k=>{if(mod(k,5n)===2n)x+=(k*k-3n)*(mod(k,7n)-2n);});
   rows.push([l,r]);want.push(String(mod(x,M)));
  }
  const run=compile(D.queries(r,'auto','queries',true,'sum_residue').code);
  assert.deepEqual(run(rows.length+'\n'+rows.map(row=>row.join(' ')).join('\n')+'\n'),want);checked+=rows.length;
 }
 {
  const cap=1000000000000n,m=64n,r=63n,low=-cap,high=cap-1n;
  const source='sum(k*k for k in range(-1000000000000,n+1) if k%64==63)';
  const result=Q.run(source,{mode:'queries',queries:String(high)});
  const first=low+mod(r-low,m),t=(high-first)/m+1n;
  const want=t*first*first+first*m*t*(t-1n)+m*m*t*(t-1n)*(2n*t-1n)/6n;
  assert.equal(String(result.values[0].value),String(want));
  const run=compile(D.queries(result,'auto','queries',true,'large_residue').code);
  assert.deepEqual(run('1\n'+high+'\n'),[String(mod(want,M))]);checked+=2;
 }
 const source='prod([k+7 for k in range(n+1,-6,-1) if k%3==1])',r=Q.run(source,{mode:'sequence',count:24});
 const exact=compile(D.sequence(r,'direct',true,'exact_residue').code);
 for(let n=0;n<24;n++){
  let want=1n;walk(BigInt(n)+1n,-6n,-1n,k=>{if(mod(k,3n)===1n)want*=k+7n;});
  assert.equal(String(r.seq[n]),String(want));
  assert.deepEqual(exact(String(n)+'\n'),[String(want)]);checked+=2;
 }
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS '+checked+' exact residue filters, signed ranges, scope, and generated exact/modular C++17 comparisons.');
