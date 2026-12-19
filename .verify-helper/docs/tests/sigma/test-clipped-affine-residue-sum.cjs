'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),F=load('sigma-floor-moments.js'),G=F.clippedResidue;
const rem='mod((a-d)*i+b-c,m)';
const minSum='sum(min(t-c,'+rem+'),i,-l,r)';
const excess='sum(max('+rem+'-(t-c),0),i,-l,r)';
const distance='sum(abs(t-c-'+rem+'),i,-l,r)';
const circle='sum(min(m-'+rem+','+rem+'),i,-l,r)';
const original='sum(floor(((a-d)*i+b-c)/m)^2,i,-l,r)';
const reversed=minSum.replace('i,-l,r','i,l,-r');
const negMod=minSum.replace(',m)',',m-1)');
const overflow=minSum.replace('(a-d)*i','(a+d)*i');
const plan=s=>G.match(E.parse(s,null));
for(const [kind,s] of [['min',minSum],['excess',excess],['distance',distance],['circle',circle],['min',reversed],['min',negMod],['min',overflow]])
 A.equal(plan(s)?.kind,kind);
A.equal(plan(original),null);
const Grid=load('query-cpp.js');
for(const text of [minSum,excess,distance,circle,negMod]){
 const p=plan(text);
 A.equal(Grid.supportsGrid(p),false);
 A.match(p.gridReason,/全座標0の点/);
}
for(const text of [minSum.replace(',m)',',m+1)'),minSum.replace('i,-l,r','i,l+1,r')]){
 const p=plan(text);
 A.equal(Grid.supportsGrid(p),true);
 A.equal(p.gridReason,'');
}

for(const s of [
 minSum.replace('min','max'),minSum.replace('t-c','t-c+i'),
 minSum.replace('(a-d)*i','(a-d)*i*i'),minSum.replace('(a-d)*i','a*d*i'),
 minSum.replace('i,-l,r','i,-l,r+i'),minSum.replace(',m)',',m+i)'),
 distance.replace('t-c-','t-c+'),excess.replace(',0)',',1)'),
 circle.replace('m-'+rem,'(m+1)-'+rem),
 circle.replace('m-'+rem,'m-'+rem.replace('b-c','b-c+1')),
 circle.replace(',m)',',m/2)'),
])A.equal(plan(s),null,s);
const P=998244353n,T=1000000000000n;
const mod=(x,m)=>(x%m+m)%m,norm=x=>String(mod(x,P));
const score=(kind,r,m,t)=>kind==='min'?(r<t?r:t):kind==='excess'?(r>t?r-t:0n):
 kind==='distance'?(r>t?r-t:t-r):r<m-r?r:m-r;
function brute([a,b,c,d,l,m,r,t],kind){
 let out=0n;
 for(let i=-l;i<=r;i++)out+=score(kind,mod((a-d)*i+b-c,m),m,t===undefined?0n:t-c);
 return out;
}
function periodic(x,kind){
 const [a,b,c,d,l,m,r,t]=x,n=l+r+1n;
 let sum=0n,remain=0n;
 for(let i=0n;i<m;i++){
  const v=score(kind,mod((a-d)*(i-l)+b-c,m),m,t===undefined?0n:t-c);
  sum+=v;if(i<n%m)remain+=v;
 }
 return sum*(n/m)+remain;
}
function complete(m,t,kind){
 const total=m*(m-1n)/2n;
 const cap=t<=0n?m*t:t>=m?total:t*(t-1n)/2n+t*(m-t);
 if(kind==='min')return cap;
 if(kind==='excess')return total-cap;
 if(kind==='distance')return total+m*t-2n*cap;
 return m*m/4n;
}
let seed=82771;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
const rows=Array.from({length:380},()=>{
 const x=[71,120,83,71,45,150,45,250].map(k=>BigInt(rand(k)));x[5]+=1n;return x;
});
rows.push(
 [0n,9n,0n,1n,2n,7n,0n,2n],[2n,0n,1n,0n,0n,11n,2n,31n],
 [1n,0n,2n,2n,10n,8n,7n,3n],[0n,2n,3n,0n,12n,1n,18n,0n],
 [8n,5n,7n,8n,10n,31n,25n,1n],[1n,5n,0n,0n,42n,7n,19n,0n],
);
const source=[['min',minSum,'cr_min'],['excess',excess,'cr_excess'],['distance',distance,'cr_distance'],['circle',circle,'cr_circle']];
const cases=[];
for(const [kind,s,name] of source){
 const cir=kind==='circle',keys=cir?'a b c d l m r':'a b c d l m r t';
 const trim=x=>cir?x.slice(0,7):x;
 const data=rows.map(x=>[trim(x),brute(x,kind)]);
 for(const x of [
  [0n,T,T-1n,T,T,11n,T,1n],
  [T,T-1n,T,0n,T,17n,T,T-1n],
  [T,T-1n,T,T,T,19n,T,1n],
  [T,T-1n,T,T,T,1n,T,0n]
 ])data.push([trim(x),periodic(x,kind)]);
 for(const m of [T,T-1n,P,P+1n]){
  // A=-1; every residue occurs once regardless of the negative start.
  const l=m/2n,r=m-l-1n,c=10n;
  for(const t of [0n,1n,m/2n,m-1n,T])
   data.push([trim([0n,T,c,1n,l,m,r,t]),complete(m,t-c,kind)]);
 }
 // A=±1 on a huge partial interval with no wrap; r is a permutation of
 // 0..n-1 inside a much larger modulus. Threshold is n/2 or an outlier.
 const n=T/3n,t=n/2n;
 const partial=kind==='circle'?n*(n-1n)/2n:complete(n,t,kind);
 data.push([trim([1n,0n,0n,0n,0n,T,n-1n,t]),partial]);
 data.push([trim([0n,n-1n,0n,1n,0n,T,n-1n,t]),partial]);
 cases.push([s,name,keys,data,G]);
}
const keys='a b c d l m r t';
cases.push(
 [reversed,'cr_empty',keys,[[[0n,0n,0n,0n,1n,0n,1n,0n],0n]],G],
 [negMod,'cr_guard',keys,[[[0n,4n,2n,0n,0n,7n,0n,5n],2n]],G],
 [overflow,'cr_bound',keys,[[[1n,1n,0n,1n,0n,7n,0n,5n],1n]],G],
 [original,'cr_prior','a b c d l m r',[[[4n,0n,2n,1n,7n,11n,8n],36n],[[1n,0n,0n,2n,0n,2n,2n],2n]],F]
);
// Old floor moment checks the shared code generator without comparing it to itself.
function floor(x,m){return x/m-(x%m<0n?1n:0n);}
for(const record of cases.at(-1)[3]){
 const [[a,b,c,d,l,m,r]]=record;
 let total=0n;for(let i=-l;i<=r;i++)total+=floor((a-d)*i+b-c,m)**2n;record[1]=total;
}
const expected=[],generated=[];
for(const [s,name,cols,values,backend] of cases){
 const names=cols.split(' '),p=backend.match(E.parse(s,null));
 for(const [args,x] of values){
  const env=Object.fromEntries(names.map((k,i)=>[k,args[i]]));
  const got=backend===G?G.evalAt(p,env):F.evaluate(p,env);
  A.equal(String(got),String(x),s+': '+args);expected.push(norm(x));
 }
 const sample=values.slice(-4);
 const preview=Q.run(s,{mode:'queries',variables:cols,queries:sample.map(x=>x[0].join(' ')).join('\n')});
 A.equal(preview.choices[0]?.id,backend===G?G.ID:'affine-floor-moments',s);
 A.deepEqual(preview.values.map(x=>String(x.value)),sample.map(x=>String(x[1])));
 const out=C.queries(preview,'auto','queries',false,name);
 A.match(out.code,/fm_moments/);A.match(out.code,/28q.github.io\/eezCPLibrary/);generated.push({out,d:names.length,name,values});
}
A.throws(()=>G.evalAt(plan(minSum),{a:0,b:0,c:0,d:0,l:0,m:0,r:0,t:0}),/正の整数/);
A.throws(()=>G.evalAt(plan(negMod),{a:0,b:0,c:0,d:0,l:0,m:0,r:0,t:0}),/正の整数/);
A.throws(()=>G.evalAt(plan(overflow),{a:T,b:0,c:0,d:1,l:0,m:1,r:0,t:0}),/10\^12/);
const input=generated.map(x=>x.values.length+'\n'+x.values.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${generated.map(({out,d,name})=>'read_impl<'+out.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 int guards=0;
 try{cr_min({{0,0,0,0,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("positive modulus")!=std::string::npos)guards++;}
 try{cr_guard({{0,0,0,0,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("positive modulus")!=std::string::npos)guards++;}
 try{cr_bound({{1000000000000LL,0,0,1,0,1,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("abs <= 10")!=std::string::npos)guards++;}
 if(guards!=3)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-clipped-residues-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.out.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS clipped affine residue sums:',expected.length,'exact and C++ independent brute/periodic/orbit comparisons, signed slopes, odd/even rings, huge endpoints and guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
