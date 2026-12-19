'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),cp=require('node:child_process');
const os=require('node:os'),path=require('node:path');
const sigma=process.env.SIGMA_DIR||__dirname;
const E=require(path.join(sigma,'engine')),O=require(path.join(sigma,'optimize')),Q=require(path.join(sigma,'queries')),S=require(path.join(sigma,'code-output'));
const wd=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-nested-test-'));
let cpp='#include <bits/stdc++.h>\n',main='int main(){\n',expected=[];
function add(source,points,oracle,options={}){
 const record=Q.run(source,{mode:'queries',...options,queries:points.slice(0,128).map(p=>p.join(' ')).join('\n')});
 const plan=record.choices.find(p=>p.id==='nested-affine-clip');assert.ok(plan,source);
 const answers=points.map(oracle);assert.deepEqual(record.values.map(v=>v.error),Array(Math.min(128,points.length)).fill(null),source);
 assert.deepEqual(record.values.map(v=>String(v.value)),answers.slice(0,128).map(String),source);
 const ident='nested_test_'+(expected.length+1),gen=S.queries(record,'auto','queries',false,ident);
 assert.equal(gen.symbols.name,ident);
 cpp+=gen.code.replace(/^#include[^\n]*\n/gm,'')+'\n';
 main+='for(auto value:'+ident+'(std::vector<'+gen.symbols.query+'>{'+points.map(p=>'{'+p.join(',')+'}').join(',')+'}))std::cout<<value<<"\\n";\n';
 expected.push(...answers.map(x=>String(O.residue(x))));
 return record;
}
const small=Array.from({length:64},(_,z)=>[z>>3,z&7]);
add('sum(sum(i*j,j,2*i,m+i),i,0,n)',small,([n,m])=>{
 let z=0;for(let i=0;i<=n;i++)for(let j=2*i;j<=m+i;j++)z+=i*j;return z;
});
const r=add('sum(sum(1,j,2*i,m+i),i,0,n)',[[0,0],[4,3],[5,20],[750000000000,700000000000],[1000000000000,1000000000000]],([n,m])=>{
 let h=BigInt(Math.min(n,m)),y=BigInt(m);
 return (h+1n)*(y+1n)-h*(h+1n)/2n;
});
add('sum(sum(i,j,m,i),i,-2,n)',[[0,2],[4,4],[8,2],[1e12,7e11]],([n,m])=>{
 const U=BigInt(n),L=BigInt(m);if(L>U)return 0n;
 const sq=t=>t*(t+1n)*(2n*t+1n)/6n,lin=t=>t*(t+1n)/2n;
 return sq(U)-sq(L-1n)-(L-1n)*(lin(U)-lin(L-1n));
});
add('sum(sum(i-j,j,m,i),i,1000000000000*n,1000000000000*n+4)',[[0,0],[2,3],[1e12,1e12]],([n,m])=>{
 let z=0n;for(let k=0n;k<=4n;k++){const d=1000000000000n*BigInt(n)+k-BigInt(m);if(d>=0n)z+=d*(d+1n)/2n;}return z;
});
add('sum(sum((i*j+w)^2/3,j,2*i+s,m+i),i,-2,n)',[[3,7,2,1],[2,0,6,2],[1,2,3,4]],([w,s,m,n])=>{
 let z=0;for(let i=-2;i<=n;i++)for(let j=2*i+s;j<=m+i;j++)z+=(i*j+w)**2;
 return new E.Q(z,3);
},{variables:'w s m n'});
add('sum(sum(i+j,j,m-3,n-2),i,n+2,m)',small,([n,m])=>{
 let z=0;for(let i=n+2;i<=m;i++)for(let j=m-3;j<=n-2;j++)z+=i+j;return z;
});
let seed=188133;function rand(n){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return (seed>>>9)%n;}
for(let t=0;t<16;t++){
 const a=rand(7)-3,b=rand(7)-3,c=rand(5)-2,d=rand(5)-2,e=rand(5)-2;
 const source='sum(sum((i^2+j^3+'+e+'*i*j)/7,j,('+a+')*i+m+('+c+'),('+b+')*i+n+('+d+')),i,-3,m+2)';
 add(source,small,([n,m])=>{
  let z=0;
  for(let i=-3;i<=m+2;i++)for(let j=a*i+m+c;j<=b*i+n+d;j++)z+=i**2+j**3+e*i*j;
  return new E.Q(z,7);
 });
}
for(const source of [
 'sum(sum(i+j,j,i,2*i),i,0,n)', // already covered intrinsically
 'sum(sum(i+j,j,i^2,m),i,0,n)', // nonlinear bound
 'sum(sum((i+j)/(n-m),j,i,m),i,0,n)', // variable division
 'sum(sum(i+j,j,i/2,m),i,0,n)', // nonintegral bound
 'sum(sum(i+j,j,i,m),i,n,1000000000001*n)', // affine coefficient budget
 'sum(sum((i+j)/998244353,j,i,m),i,0,n)', // modular denominator
]){
 const choices=Q.run(source,{mode:'queries'}).choices;
 assert.ok(!choices.some(p=>p.id==='nested-affine-clip'),source);
}
cpp+=main+'}\n';fs.writeFileSync(path.join(wd,'checks.cpp'),cpp);
cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',path.join(wd,'checks.cpp'),'-o',path.join(wd,'checks')],{stdio:'inherit'});
const output=cp.execFileSync(path.join(wd,'checks'),[],{encoding:'utf8'}).trim().split('\n');
assert.deepEqual(output,expected);
const standalone=S.queries(r,'auto','queries',true,'sample_nested');
fs.writeFileSync(path.join(wd,'single.cpp'),standalone.code);
cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',path.join(wd,'single.cpp'),'-o',path.join(wd,'single')],{stdio:'inherit'});
assert.equal(cp.execFileSync(path.join(wd,'single'),[],{encoding:'utf8',input:'3\n0 0\n3 4\n8 1\n'}).trim(),'1\n14\n3');
console.log('PASS:',expected.length,'exact JS results, matching standalone GCC C++ results, signed bounds, clipping, custom/reordered arguments, >64-bit bounds, and 6 rejections');
const grid=S.queries(r,'auto','grid',true,'nested_grid');
fs.writeFileSync(path.join(wd,'grid.cpp'),grid.code);
cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',path.join(wd,'grid.cpp'),'-o',path.join(wd,'grid')],{stdio:'inherit'});
const gridOracle=[];
for(let n=0;n<=3;n++)for(let m=0;m<=4;m++){const h=Math.min(n,m);gridOracle.push([n,m,(h+1)*(m+1)-h*(h+1)/2].join(' '));}
assert.deepEqual(cp.execFileSync(path.join(wd,'grid'),[],{encoding:'utf8',input:'3 4\n'}).trim().split('\n'),gridOracle);
console.log('PASS: emitted grid main, coordinates and order');
fs.rmSync(wd,{recursive:true,force:true});
