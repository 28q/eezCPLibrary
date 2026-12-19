'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
let checked=0;
for(const [a,b] of [
 ['sum(k**2 for k in range(n+1))','sum(k^2,k,0,n)'],
 ['sum([a[k] for k in range(l,r+1)])','sum(array(k),k,l,r)'],
 ['prod(k+1 for k in range(n,-1,-1))','prod(k+1,k,0,n)'],
 ['sum(i*j for i in range(n+1) for j in range(i+1))','sum(sum(i*j,j,0,i),i,0,n)'],
 ['sum(sum(j for j in range(i+1)) for i in range(n+1))','sum(sum(j,j,0,i),i,0,n)'],
 ['sum(i for i in range(n+1) for i in range(i+1))','sum(sum(i,i,0,i),i,0,n)'],
 ['sum(r for r in range(l,r,1))','sum(r,r,l,r-1)'],
 ['sum(for+in+range for k in range(n+1))','sum(for+in+range,k,0,n)'],
 ['sum(for*x*in*range,k,0,n)','sum(for x in range,k,0,n)'],
 ['n for x in range','n*for*x*in*range'],
]){const x=E.parse(a,null),y=E.parse(b,null);assert.equal(E.format(x),E.format(y),a);assert.deepEqual(E.freeVariables(x),E.freeVariables(y));++checked;}
for(const [src,substr] of [
 ['sum(k for k in range(1,n,0))','0)'],['sum(k for k in range(1,n,2.5))','2.5)'],
 ['sum(k for k in range(1,n,d))','d)'],['sum(k for k in range())',')'],
 ['sum(k for k in range(n) if k)','if'],['sum([1,2,3])',','],
 ['sum([k for k in range(n))',')'],['sum(k for k in range(n+1) for j in range(m))','m)'],
]){assert.throws(()=>E.parse(src),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&e.position>=0&&e.position<src.length,src+' / '+substr);++checked;}
for(const [src,step,isProduct] of [
 ['sum((2*k-1)**2 for k in range(l,h))',1,false],
 ['sum([(2*k-1)**2 for k in range(l,h,-1)])',-1,false],
 ['prod((2*k-1)**2 for k in range(l,h,+1))',1,true],
 ['prod((2*k-1)**2 for k in range(l,h,-1))',-1,true]
]){const a=E.parse(src,null);for(let l=-8;l<=8;l++)for(let h=-8;h<=8;h++){
 let v=isProduct?1n:0n;for(let k=l;step>0?k<h:k>h;k+=step){const w=BigInt(2*k-1)**2n;v=isProduct?v*w:v+w;}
 assert.equal(String(E.evaluate(a,0,{steps:0},{l:E.q(l),h:E.q(h)})),String(v));++checked;
}}
const piece=Q.run('sum((k-l+1)**2 * a[k] for k in range(l,r+1))',{mode:'queries',variables:'l r',array:'1 2 3 4',queries:'0 2\n1 3'});
assert.equal(G.resolvePlan(piece,'auto').id,'array-polynomial-moments');assert.deepEqual(piece.values.map(x=>String(x.value)),['36','50']);
const seq=Q.run('sum(C(n,k)**2 for k in range(n+1))',{mode:'sequence',count:32});
assert.ok(seq.fast.proven);let coeff=1n;for(let n=0;n<32;n++){assert.equal(String(seq.seq[n]),String(coeff));coeff=coeff*BigInt(2*n+2)*BigInt(2*n+1)/BigInt((n+1)**2);++checked;}
const periodic=Q.run('sum([k*mod(k,7) for k in range(l,r+1)])',{mode:'queries',variables:'l r',queries:'0 0\n3 10'});
assert.equal(G.resolvePlan(periodic,'auto').id,'periodic-polynomial-sum');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-comprehension-'));
try{
 const file=path.join(dir,'bridge.cpp'),exe=path.join(dir,'bridge');
 fs.writeFileSync(file,D.queries(periodic,'auto','queries',true,'py_sum').code);cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
 function prefix(n){if(n<0n)return 0n;const a=n/7n,b=n%7n;return 147n*a*(a-1n)/2n+91n*a+7n*a*b*(b+1n)/2n+b*(b+1n)*(2n*b+1n)/6n;}
 const p=[[0n,0n],[1n,5n],[3n,10n],[323n,257n],[10n**12n-6n,10n**12n],[0n,10n**12n]];
 const got=cp.execFileSync(exe,[],{input:p.length+'\n'+p.map(x=>x.join(' ')).join('\n')+'\n',encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(got,p.map(([l,r])=>String(r<l?0n:(prefix(r)-prefix(l-1n))%998244353n)));checked+=p.length;
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS '+checked+' checks: half-open and reversed ranges, nested clauses, scopes, diagnostics, identities and periodic/array C++ planning.');
