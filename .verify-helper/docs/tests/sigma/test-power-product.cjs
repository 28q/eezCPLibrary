'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const id='power-polynomial-product',M=998244353n,U=1000000000000n,J=M-1n;
const mod=(a,m=M)=>(a%m+m)%m;
function mpow(a,n){let r=1n;for(a=mod(a);n;n>>=1n,a=a*a%M)if(n&1n)r=r*a%M;return r;}
function gcd(a,b){while(b)[a,b]=[b,a%b];return a<0n?-a:a;}
const exact=(a,b)=>{if(b<0n){a=-a;b=-b;}const g=gcd(a,b);return b===g?String(a/g):(a/g)+'/'+(b/g);};
// Independent Faulhaber closed formulas; no Newton differences or lifted
// modulus implementation shared with either preview or generated C++.
function prefix(n,d){
 if(n<0n)return 0n;
 switch(d){
  case 0:return n+1n;
  case 1:return n*(n+1n)/2n;
  case 2:return n*(n+1n)*(2n*n+1n)/6n;
  case 3:return (n*(n+1n)/2n)**2n;
  case 4:return n*(n+1n)*(2n*n+1n)*(3n*n*n+3n*n-1n)/30n;
  case 6:return n*(n+1n)*(2n*n+1n)*(3n*n**4n+6n*n**3n-3n*n+1n)/42n;
  default:throw Error('unexpected audit degree');
 }
}
function sumPower(L,R,d){
 if(L>R)return 0n;
 if(R<0n)return (d%2?-1n:1n)*(prefix(-L,d)-prefix(-R-1n,d));
 if(L<0n)return (d%2?-1n:1n)*(prefix(-L,d)-prefix(0n,d))+prefix(R,d);
 return prefix(R,d)-prefix(L-1n,d);
}
function exactExpected(x){
 if(x.L>x.R)return '1';
 const s=x.sum;
 if(!s)return '1';
 if(!x.a)return '0';
 if(s>50000n||s< -50000n){
  if(x.a===x.b)return '1';
  if(x.a===-x.b)return s%2n?'-1':'1';
  return null; // exact materialization is outside the product's bit budget.
 }
 return s>0n?exact(x.a**s,x.b**s):exact(x.b**(-s),x.a**(-s));
}
function modularExpected(x){
 if(x.L>x.R)return 1n;
 const u=mod(x.a*mpow(x.b,J-1n));
 return !u?(x.sum?0n:1n):mpow(u,mod(x.sum,J));
}
let serial=31977,checks=0;
function draw(n){serial=(Math.imul(serial,1664525)+1013904223)>>>0;return BigInt((serial>>>12)%n);}
const configurations=[
 {
  source:'prod((a-1)^(k^2+1),k,l,r)',names:'a l r',
  plan:([a,L,R])=>({a:a-1n,b:1n,L,R,sum:sumPower(L,R,2)+sumPower(L,R,0)}),
  make:()=>[draw(7),draw(11),draw(13)],
  wide:[[3n,0n,3n],[0n,0n,U],[1n,0n,U],[2n,0n,U],[M+1n,0n,U],[3n,0n,U],[6n,0n,J-1n],[7n,0n,J],[9n,U-4n,U]]
 },
 {
  source:'prod((-1/2)^((k-b)^3+2*k),k,l-4,r-4)',names:'b l r',
  plan:([b,l,r])=>{const L=l-4n,R=r-4n;return {a:-1n,b:2n,L,R,sum:sumPower(L-b,R-b,3)+2n*sumPower(L,R,1)};},
  make:()=>[draw(4),draw(10),draw(11)],
  wide:[[0n,0n,U],[U,U-100n,U],[0n,U,U],[U,0n,3n],[0n,4n,J+4n],[1n,0n,1n],[3n,4n,4n]]
 },
 {
  source:'prod(a^((k-b)^2*(k-c)^2),k,l,r)',names:'a b c l r',
  plan:([a,b,c,L,R])=>({a,b:1n,L,R,sum:sumPower(L,R,4)-2n*(b+c)*sumPower(L,R,3)+(b*b+c*c+4n*b*c)*sumPower(L,R,2)-2n*b*c*(b+c)*sumPower(L,R,1)+b*b*c*c*sumPower(L,R,0)}),
  make:()=>[draw(5),draw(4),draw(4),draw(5),draw(5)],
  wide:[[0n,U-2n,U-1n,U-2n,U-1n],[0n,U-2n,U-1n,U-2n,U],[1n,0n,0n,0n,U],[M,U,U,U,U],[M,U,U,U-1n,U],[3n,U,U,0n,U],[2n,U,U-1n,U-1n,U]]
 },
 {
  source:'prod((a-b)^(k^6+3*k^2+c),k,l-2,r-2)',names:'b a l r c',
  plan:([b,a,l,r,c])=>{const L=l-2n,R=r-2n;return {a:a-b,b:1n,L,R,sum:sumPower(L,R,6)+3n*sumPower(L,R,2)+c*sumPower(L,R,0)};},
  make:()=>[draw(7),draw(7),draw(5),draw(5),draw(7)],
  wide:[[0n,7n,2n,U,0n],[0n,0n,2n,2n,0n],[0n,0n,2n,2n,1n],[1n,0n,0n,U,3n],[0n,2n,0n,J+1n,3n],[0n,2n,0n,J+2n,3n],[0n,2n,0n,J+3n,3n],[M,M,0n,U,0n]]
 }
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-power-products-'));
try{
 for(const [i,test] of configurations.entries()){
  const rows=Array.from({length:130},test.make),all=[...rows,...test.wide];
  let analysis;
  for(let start=0;start<all.length;start+=65){
   const group=all.slice(start,start+65);
   analysis=Q.run(test.source,{mode:'queries',variables:test.names,queries:group.map(row=>row.join(' ')).join('\n')});
   assert.ok(analysis.choices.some(p=>p.id===id&&p.proven),test.source);
   const names=test.names.split(' ');
   if(start<rows.length)assert.deepEqual(analysis.values.map(x=>x.error??String(x.value)),group.map(row=>String(Q.evaluateAt(analysis.ast,Object.fromEntries(row.map((v,i)=>[names[i],v]))))),test.source+' standalone AST');
   for(const [j,row] of group.entries()){
    const plan=test.plan(row),x=analysis.values[j],want=exactExpected(plan);
    if(want!==null&&want.length<10000)assert.equal(x.error??String(x.value),want,test.source);
    else assert.match(x.error??'厳密値が大きすぎます',/厳密値が大きすぎます/);
    if(x.value!==null&&x.value.b%M!==0n)assert.equal(mod(x.value.a*mpow(x.value.b,J-1n)),modularExpected(plan));
   }
   checks+=group.length;
  }
  const source=path.join(tmp,'products'+i+'.cpp'),exe=path.join(tmp,'products'+i);
  const code=C.generate(analysis,'auto');assert.match(code,/falling\s*=\s*narrow/);
  fs.writeFileSync(source,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe]);
  const actual=cp.execFileSync(exe,{input:all.length+'\n'+all.map(r=>r.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:9000}).trim().split('\n');
  assert.deepEqual(actual,all.map(test.plan).map(modularExpected).map(String),test.source+' modular compiled');
  checks+=all.length;
 }
 const affine=Q.run('prod(a^k,k,l-1,r-1)',{mode:'queries',variables:'a l r',queries:'0 0 3\n0 1 1\n0 1 2\n5 0 1\n0 4 3'});
 assert.match(affine.values[0].error,/底が0/);
 assert.deepEqual(affine.values.slice(1).map(x=>String(x.value)),['1','0','1/5','1']);
 const source=path.join(tmp,'zero.cpp'),binary=path.join(tmp,'zero');
 fs.writeFileSync(source,C.generate(affine,'auto'));
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',source,'-o',binary]);
 assert.match(cp.spawnSync(binary,{input:'1\n0 0 3\n',encoding:'utf8'}).stderr,/nonnegative exponents/);
 assert.match(cp.spawnSync(binary,{input:'1\n998244353 0 3\n',encoding:'utf8'}).stderr,/nonnegative exponents/);
 const limit=Q.run('prod(2^k,k,l,r)',{mode:'queries',queries:'39999 39999\n40000 40000'});
 assert.equal(String(limit.values[0].value),String(2n**39999n));
 assert.match(limit.values[1].error,/厳密値が大きすぎます/);
 for(const source of [
  'prod(k^a,k,l,r)',
  'prod(a^mod(k,4),k,l,r)',
  'prod(a^(k/2),k,l,r)',
  'prod(a^(k^7),k,l,r)',
  'prod(a^(floor(k)),k,l,r)'
 ])assert.ok(!Q.plan(E.parse(source,null)).some(p=>p.id===id),source);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('power products: '+checks+' exact and modular comparisons passed');
