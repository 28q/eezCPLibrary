'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const mod=998244353n,limit=1000000000000n,id='triangular-geometric';
const r=x=>(x%mod+mod)%mod;
function pow(a,n){let out=1n;a=r(a);for(;n;n>>=1n,a=a*a%mod)if(n&1n)out=out*a%mod;return out;}
function inv(a){assert(r(a));return pow(a,mod-2n);}
const geo=(x,n)=>r(x)===1n?r(n):r((pow(x,n)-1n)*inv(x-1n));
// Independent modular oracle: closed forms with separate singular cases.
function expected([a,b,L,R,l,c,W,D]){
 if(L>R)return 0n;
 L=L>l-c?L:l-c;if(L>R)return 0n;
 const w=R-L+1n,h=L+c-l+1n;
 let tri;
 if(r(a)!==1n)tri=r((geo(a*b,w)-geo(b,w))*inv(a-1n));
 else if(r(b)===1n)tri=r(w*(w-1n)/2n);
 else tri=r((b*geo(b,w)-w*pow(b,w))*inv(1n-b));
 return r(W*inv(D)*pow(a,l)*pow(b,L)*(geo(a,h)*geo(b,w)+pow(a,h)*tri));
}
function brute([a,b,L,R,l,c,W,D]){
 let s=0n;
 for(let i=L;i<=R;++i)for(let j=l;j<=i+c;++j)s+=(a**j)*(b**i);
 s*=W;
 return s%D===0n?String(s/D):s+'/'+D;
}
let state=923671,count=0;
function pick(n){state=(Math.imul(state,1664525)+1013904223)>>>0;return (state>>>11)%n;}
const small=()=>BigInt(pick(13));
const range=()=>[small(),small(),BigInt(pick(7)),small()];
const cases=[
 {
  source:'sum(sum(a^j*b^i,j,0,i),i,0,n)', names:'n a b',
  decode:([n,a,b])=>[a,b,0n,n,0n,0n,1n,1n],
  make:()=>[small(),BigInt(pick(6)),BigInt(pick(6))],
  big:[[limit,1n,1n],[limit,0n,0n],[limit,3n,4n],[limit,mod,mod+1n],[limit,mod+1n,mod],[limit,mod+1n,mod+1n],[limit,mod-1n,mod-1n]]
 },
 {
  source:'sum((a+1)/2*(b-3)^i*sum((a-4)^j,j,ll,i-c),i,lo,hi)',names:'a b lo hi ll c',
  decode:([a,b,L,R,l,c])=>[a-4n,b-3n,L,R,l,-c,a+1n,2n],
  make:()=>[BigInt(pick(9)),BigInt(pick(8)),...range()],
  big:[[3n,2n,0n,limit,9n,1n],[0n,mod+3n,0n,limit,3n,0n],[mod+4n,mod+4n,2n,limit,1n,1n],[mod+5n,mod+3n,0n,limit,0n,0n],[5n,4n,limit-2n,limit,limit-3n,2n],[3n,2n,limit,limit-5n,0n,0n]]
 },
 {
  source:'sum(sum((a-1)^j,j,0,i+1),i,m,n)',names:'n m a',
  decode:([n,m,a])=>[a-1n,1n,m,n,0n,1n,1n,1n],
  make:()=>[small(),small(),BigInt(pick(9))],
  big:[[limit-1n,2n,2n],[limit-1n,0n,1n],[limit-1n,1n,100n],[limit-1n,limit-12n,0n]]
 },
 {
  source:'sum((b-1)^i*sum(1,j,1,i),i,0,n)',names:'n b',
  decode:([n,b])=>[1n,b-1n,0n,n,1n,0n,1n,1n],
  make:()=>[small(),BigInt(pick(9))],
  big:[[limit,1n],[limit,2n],[limit,4n],[limit,mod+1n],[limit,2n*mod+2n]]
 }
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-tri-test-'));
try{
 for(const [k,x] of cases.entries()){
  const rows=Array.from({length:216},x.make);
  let analysis;
  for(let i=0;i<rows.length;i+=72){
   const group=rows.slice(i,i+72),queries=group.map(r=>r.join(' ')).join('\n');
   analysis=Q.run(x.source,{mode:'queries',variables:x.names,queries});
   assert.ok(analysis.choices.some(p=>p.id===id&&p.proven),x.source);
   assert.deepEqual(analysis.values.map(x=>x.error??String(x.value)),group.map(x.decode).map(brute),x.source);
   count+=group.length;
  }
  const large=Q.run(x.source,{mode:'queries',variables:x.names,queries:x.big.map(r=>r.join(' ')).join('\n')});
  for(const [i,v] of large.values.entries()){
   if(v.value!==null){const [n,d='1']=String(v.value).split('/');assert.equal(r(BigInt(n)*inv(BigInt(d))),expected(x.decode(x.big[i])));}
   else assert.match(v.error,/厳密値が大きすぎます/);
  }
  const code=C.generate(analysis,'auto');
  assert.match(code,/sigma_tri_value/);
  const source=path.join(tmp,'generated'+k+'.cpp'),executable=path.join(tmp,'generated'+k);
  fs.writeFileSync(source,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',executable]);
  const all=[...rows,...x.big];
  const got=cp.execFileSync(executable,{input:all.length+'\n'+all.map(r=>r.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:8000}).trim().split('\n');
  assert.deepEqual(got,all.map(x.decode).map(expected).map(String),x.source+' generated modular code');
  count+=all.length;
 }
 const scope='sum(sum(a^j*b^i,j,0,i+1),i,0,n)';
 const invalid=Q.run(scope,{mode:'queries',variables:'n a b',queries:'1000000000000 2 2'});
 assert.match(invalid.values[0].error,/内側区間/);
 const huge=Q.run(scope,{mode:'queries',variables:'n a b',queries:'1000000000 2 3'});
 assert.match(huge.values[0].error,/厳密値が大きすぎます/);
 const fast=Q.run('sum(sum((-1)^j * (-1)^i,j,0,i),i,0,n)',{mode:'queries',queries:'1000000000000'});
 assert.equal(String(fast.values[0].value),'500000000001');
 const invalidShapes=[
  'sum(sum((a+i)^j*b^i,j,0,i),i,0,n)', // Base depends on an iterator.
  'sum(sum(a^j*b^i,j,0,2*i),i,0,n)', // Not a unit-slope triangle.
  'sum(sum((j+1)*a^j*b^i,j,0,i),i,0,n)', // Width-dependent polynomial weights are not supported.
  'sum(sum(a^j*b^i,j,i/2,i),i,0,n)', // Inner lower must be independent.
  'sum(sum(a^j*b^i,j,0,i),i,0,n)+j', // Matcher does not absorb a free variable.
  'sum(sum(a^j*b^i/(a-1),j,0,i),i,0,n)' // Possible undefined rational weight.
 ];
 for(const source of invalidShapes)assert.ok(!Q.plan(Q.bind(source,{},true)).some(p=>p.id===id),source);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('triangular geometric: '+count+' exact and modular oracle comparisons passed');
