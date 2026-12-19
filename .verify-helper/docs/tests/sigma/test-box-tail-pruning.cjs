'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,OFFSET=U/2n,norm=x=>String((x%P+P)%P);
const min=(a,b)=>a<b?a:b,max=(a,b)=>a>b?a:b;
const dims=['a','b','c','d','e','f'],indices=['x','y','z','w','v','u'];
function generate(d){
 const prev=indices.slice(0,d-1).join('-'),idx=indices[d-1],ext=dims[d-1];
 let s=`sum(1,${idx},max(-${ext},s-${OFFSET}-${prev}),min(${ext},t-${OFFSET}-${prev}))`;
 for(let j=d-2;j>=0;--j)s=`sum(${s},${indices[j]},-${dims[j]},${dims[j]})`;
 const r=Q.run(s,{mode:'queries',variables:dims.slice(0,d).join(' ')+' s t',queries:[...Array(d).fill('3'),OFFSET,OFFSET+4n].join(' ')});
 A.equal(r.choices[0]?.id,'heterogeneous-box-total');
 const o=Out.queries(r,'auto','queries',false,'signed_box_'+d);
 const flip=/if\s*\(reflected\)\s*t\s*=\s*maximum\s*-\s*t\s*-\s*1;/;
 const prune=/ways\s*=\s*count\(t,\s*active,\s*size\);/;
 A.match(o.code,flip);A.match(o.code,prune);
 o.code=o.code.replace(flip,'if(reflected){std::cerr<<\'R\';t=maximum-t-1;}')
  .replace(prune,x=>x+`std::cerr<<'A'<<size;`);
 return o;
}
function conv(extents){
 let counts=new Map([[0n,1n]]);
 for(const a of extents){
  const next=new Map();
  for(const [z,n] of counts)for(let x=-a;x<=a;++x)next.set(z+x,(next.get(z+x)||0n)+n);
  counts=next;
 }
 return counts;
}
function central(extents,l,r){
 if(l>r)return 0n;
 let answer=0n;
 for(const [x,n] of conv(extents))if(l<=x&&x<=r)answer+=n;
 return answer;
}
function oneWide(extents,l,r){
 if(l>r)return 0n;
 const [wide,...small]=[...extents].sort((a,b)=>a>b?-1:a<b?1:0);let answer=0n;
 for(const [z,n] of conv(small))answer+=n*max(0n,min(wide,r-z)-max(-wide,l-z)+1n);
 return answer;
}
// Count literal coordinate deficits from one corner. No signed prefix or
// inclusion-exclusion steps used by the generated solver are used here.
function corner(extents,l,r){
 if(l>r)return 0n;
 const L=Number(max(0n,l)),R=Number(r);
 let old=new Array(R+1).fill(0n);old[0]=1n;
 for(const a of extents){
  const w=Number(min(BigInt(R),2n*a));const next=[];let running=0n;
  for(let i=0;i<=R;++i){running+=old[i]-(i>w?old[i-w-1]:0n);next.push(running);}
  old=next;
 }
 return old.slice(L).reduce((a,b)=>a+b,0n);
}
function freeChoose(n,d){let x=1n;for(let k=1n;k<=BigInt(d);++k)x=x*(n+k)/k;return x;}
const total=e=>e.reduce((z,n)=>z+n,0n),volume=e=>e.reduce((z,n)=>z*(2n*n+1n),1n);
const cases={3:[],6:[]};
function put(d,e,l,r,n){cases[d].push({e,l,r,n});}
let seed=31n;
const rng=n=>(seed=seed*48271n%2147483647n)%n;
for(const d of [3,6]){
 for(let i=0;i<123;++i){
  const e=Array.from({length:d},()=>rng(7n)),l=rng(39n)-17n,r=rng(46n)-20n;
  put(d,e,l,r,central(e,l,r));
 }
 for(const e of [Array.from({length:d},(_,i)=>i===d-1?300000000000n:BigInt(i+1)),
                  Array.from({length:d},(_,i)=>2000000000n+107n*BigInt(i)),
                  Array.from({length:d},(_,i)=>BigInt(i%2?2:3))]){
  const sum=total(e);
  for(const [l,r] of [[0n,0n],[0n,6n],[6n,7n],[7n,8n],[0n,9n],[3n,55n],[4n,101n]]){
   const want=corner(e,l,r);
   put(d,e,sum-r,sum-l,want);put(d,e,-sum+l,-sum+r,want);
  }
  put(d,e,-sum-1n,sum+1n,volume(e));put(d,e,sum+1n,sum+2n,0n);
  put(d,e,-sum-2n,-sum-1n,0n);
 }
 const mixed=Array.from({length:d},(_,i)=>i===d-1?400000000000n:BigInt(i+1));
 for(const [l,r] of [[-15n,30n],[-U/2n,U/2n],[-400000000002n,-399999999998n],[399999999998n,400000000005n]])
  put(d,mixed,l,r,oneWide(mixed,l,r));
 const wide=Array.from({length:d},()=>2000000000n),S=total(wide);
 for(const w of [P-2n,P-1n,P,P+1n,P+2n]){
  const need=freeChoose(w,d)-freeChoose(w-3n,d);
  put(d,wide,S-w,S-w+2n,need);put(d,wide,-S+w-2n,-S+w,need);
 }
 cases[d].push(...cases[d].slice(132,143).reverse());
}
const generated=[generate(3),generate(6)];
const harness=String.raw`
template<class Row,size_t D,class F,size_t... I> void run(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> a;
 for(int i=0;i<n;++i){std::array<long long,D> q{};for(auto& x:q)std::cin>>x;a.push_back({q[I]...});}
 for(int v:f(a))std::cout<<v<<'\n';
}
int main(){try{
 int d;if(!(std::cin>>d))return 2;
 if(d==3)run<${generated[0].symbols.query},5>(signed_box_3,std::make_index_sequence<5>{});
 else run<${generated[1].symbols.query},8>(signed_box_6,std::make_index_sequence<8>{});
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-signed-box-tail-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(d,rows){return cp.spawnSync(exe,{input:d+'\n'+rows.length+'\n'+rows.map(s=>s.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0,pruned=0,flipped=0;
 for(const d of [3,6]){
  const rows=cases[d];const r=run(d,rows.map(({e,l,r})=>[...e,OFFSET+l,OFFSET+r]));
  A.equal(r.status,0,r.stderr||r.error);A.equal(r.stdout.trim(),rows.map(x=>norm(x.n)).join('\n'));
  const tokens=[];
  for(const {e,l,r} of rows){
   if(l>r)continue;
   const S=total(e);
   for(let t of [r+S,l+S-1n])if(t>=0n&&t<2n*S){
    if(t>2n*S-t-1n){tokens.push('R');t=2n*S-t-1n;++flipped;}
    const active=e.filter(a=>2n*a+1n<=t).length;
    if(active<d){tokens.push('A'+active);++pruned;}
   }
  }
  A.deepEqual((r.stderr.match(/R|A\d/g)||[]).sort(),tokens.sort());checks+=rows.length;
 }
 const bad=run(3,[[U+1n,1n,0n,OFFSET,OFFSET]]);
 A.equal(bad.status,1,bad.stderr);A.equal(bad.stdout,'');A.match(bad.stderr,/coordinates/);
 console.log('PASS signed-box tails:',checks,'compiled finite DP, one-wide and corner comparisons,',flipped,'reflections and',pruned,'pruned subset scans.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
