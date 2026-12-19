'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
let checks=0;
for(let lincl=0;lincl<2;lincl++)for(let hincl=0;hincl<2;hincl++)for(let desc=0;desc<2;desc++){
 const left=lincl?'≤':'<',right=hincl?'≤':'<',reverse=x=>x==='≤'?'≥':'>';
 const lo='(a - 2/3)',hi='(b + 1/4)';
 const bounds=desc?hi+reverse(right)+'k'+reverse(left)+lo:lo+left+'k'+right+hi;
 for(const op of ['sum','prod']){
  const source=op==='sum'?'∑_{'+bounds+'}{k*k+1}':'prod(k*k+1,'+bounds+')',raw=E.parse(source,null);
  for(let an=-7;an<=7;an++)for(let bn=-6;bn<=6;bn++){
   const a=new E.Q(an,2),b=new E.Q(bn,3);
   const bound=Q.bind(source,{a,b},true);
   let expected=op==='sum'?0n:1n;
   for(let k=-9;k<=9;k++){
    // k compared to an/2−2/3 and bn/3+1/4 using exact cross multiplication.
    const L=6*k-(3*an-4),R=(4*bn+3)-12*k;
    if((lincl?L>=0:L>0)&&(hincl?R>=0:R>0)){const w=BigInt(k*k+1);expected=op==='sum'?expected+w:expected*w;}
   }
   assert.equal(String(E.evaluate(raw,0,{steps:0},{a,b})),String(expected));assert.equal(String(E.evaluate(bound,0)),String(expected));checks+=2;
  }
 }
}
for(const [s,canonical] of [
 [String.raw`\sum_{0\leq k\lt n+1}{\binom{n}{k}^2}`,'sum(binomial(n,k)^2,k,0,n)'],
 ['sum(k,n>k>=m-1)','sum(k,k,m-1,n-1)'],['sum(k,n≥k>m-1)','sum(k,k,m,n)'],
 ['Sum[k,0≦k≦n]','sum(k,k,0,n)'],['prod(k, n ≧ k ＞ 0)','prod(k,k,1,n)'],
 ['sum(i, 0<=i<=n)+sum(j, 0<=j<n)','sum(i,i,0,n)+sum(j,j,0,n-1)'],
 ['∑_{0 ≤ i ≤ n}{∑_{i < j ≤ m}{i*j}}','sum(sum(i*j,j,i+1,m),i,0,n)'],
]){assert.equal(E.format(Q.bind(s,{},true)),E.format(E.parse(canonical,null)),s);checks++;}
assert.equal(E.format(Q.bind('ceil(n)+floor(n)',{},true)),'(ceil(n)+floor(n))');
assert.deepEqual(E.freeVariables(E.parse('sum(k, k <= k < n)',null)),['n','k']);
for(const s of ['n < m','sum(k,0<=k>=n)','sum(k,0<=k+1<n)','sum(k,0<=3<n)','∑_{0 ≤ i}{i}','Π_{n ≥ i ≤ l}{i}', 'sum(k,0<k<n<m)','Σ_{0 <= k <= }k']){
 assert.throws(()=>E.parse(s,null),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&e.position>=0,s);checks++;
}
const a=Q.run(String.raw`\sum_{0\le k\lt n+1}{\binom{n}{k}^2}`,{mode:'sequence',count:32});assert.equal(a.fast.proven,true);
const b=Q.run('sum(k*mod(k,7), l≤k<r+1)',{mode:'queries',variables:'l r',queries:'0 2\n2 3'});assert.equal(G.resolvePlan(b,'auto').id,'periodic-polynomial-sum');
assert.deepEqual(b.values.map(v=>String(v.value)),['5','13']);
const f=Q.run('sum(k, a < k <= x)',{mode:'queries',parameters:'a=-3/2',variables:'x',queries:'0\n2\n4'});assert.deepEqual(f.values.map(v=>String(v.value)),['-1','2','9']);
const td=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-bounds-'));
try{
 const c=path.join(td,'q.cpp'),exe=path.join(td,'main');
 fs.writeFileSync(c,D.queries(b,'auto','queries',true,'half_open').code);cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',c,'-o',exe]);
 const input='4\n0 2\n2 3\n5 4\n1000000000000 1000000000000\n',got=cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(got,['5','13','0',String((10n**12n)*(10n**12n%7n)%998244353n)]);checks+=4;
}finally{fs.rmSync(td,{recursive:true,force:true});}
console.log('PASS '+checks+' bounded inequality checks: rational strict/inclusive intervals, reversed chains, exact fixed-parameter binding, existing fast paths and C++.');
