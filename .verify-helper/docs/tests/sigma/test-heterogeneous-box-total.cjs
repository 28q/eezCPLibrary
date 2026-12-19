'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),B=load('sigma-nested.js').boxTotal;
const prefix='sum(sum(sum(1,z,-e,min(f,t-x-y)),y,-c,d),x,-a,b)';
const band='sum(sum(sum(1,z,max(s-y-x,-e),min(t-(x+y),f)),y,-c,d),x,-a,b)';
const strict='sum(sum(sum(1,z,max(s+1-y-x,-e),min(t-1-(x+y),f)),y,-c,d),x,-a,b)';
const signed='sum(sum(sum(1,z,max(e-f,s-x-y),min(f-e,t-x-y)),y,c-d,d-c),x,a-b,b-a)';
const overflow=prefix.replace('min(f,t-x-y)','min(f+1000000000000,t-x-y)').replace('x,-a,b','x,a,b');
const letters=['a','b','c','d','e','f','g'],indices=['x','y','z','w','v','u','i'];
function cube(d,range=true){
 const rest=indices.slice(0,d-1).join('-'),k=indices[d-1],u=letters[d-1];
 let s='sum(1,'+k+','+(range?'max(0,s-'+rest+')':'0')+',min('+u+',t-'+rest+'))';
 for(let i=d-2;i>=0;i--)s='sum('+s+','+indices[i]+',0,'+letters[i]+')';
 return s;
}
const cap4=cube(4),cap5=cube(5,false),cap6=cube(6);
const plan=s=>B.match(E.parse(s,null));
for(const s of [prefix,band,strict,signed,overflow,cap4,cap5,cap6])A.equal(plan(s)?.proven,true,s);
for(const bad of [
 prefix.replace('t-x-y','t-x-2*y'),prefix.replace('t-x-y','t-x-y-z'),prefix.replace('t-x-y','t-x'),
 prefix.replace('t-x-y','t-(x+y)*f'),prefix.replace('t-x-y','t*f-x-y'),prefix.replace('t-x-y','t/2-x-y'),
 prefix.replace('y,-c,d','y,x-c,d'),prefix.replace('min(f,t-x-y)','max(f,t-x-y)'),
 prefix.replace('min(f,t-x-y)','t-x-y'),prefix.replace('sum(1,z','sum(z,z'),
 prefix.replace('sum(1,z','sum(1,y'),band.replace('max(s-y-x,-e)','min(s-y-x,-e)'),
 prefix.replace('min(f,t-x-y)','min(f+y,t-x-y)'),
 'sum(sum(1,y,0,min(b,t-x)),x,0,a)',cube(7,false),
])A.equal(plan(bad),null,bad);
const P=998244353n,T=1000000000000n,norm=x=>String((x%P+P)%P);
function choose(n,k){let a=1n;for(let i=1n;i<=k;i++)a=a*(n-i+1n)/i;return a;}
function dp(box,lo,hi){
 // Independent direct convolution by each shifted finite interval.
 let states=new Map([[0,1n]]);
 for(const [L,U] of box){
  const next=new Map();
  for(const [sum,count] of states)for(let x=L;x<=U;x++)next.set(sum+x,(next.get(sum+x)||0n)+count);
  states=next;
 }
 let result=0n;
 for(const [sum,count] of states)if(lo<=sum&&sum<=hi)result+=count;
 return result;
}
const thirdBox=([a,b,c,d,e,f])=>[[-a,b],[-c,d],[-e,f]];
const diffBox=([a,b,c,d,e,f])=>[[a-b,b-a],[c-d,d-c],[e-f,f-e]];
const small=[];
let seed=717;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
for(let i=0;i<430;i++)small.push(Array.from({length:8},(_,j)=>rand(j<6?7:16)));
const hasCap=small.map(x=>[x.slice(0,6).concat(x[7]),dp(thirdBox(x),-Infinity,x[7])]);
const hasRange=small.map(x=>[x,dp(thirdBox(x),x[6],x[7])]);
const strictly=small.map(x=>[x,dp(thirdBox(x),x[6]+1,x[7]-1)]);
const mixed=small.map(x=>[x,dp(diffBox(x),x[6],x[7])]);
hasCap.push(
 [[0n,T,0n,T,0n,T,T],choose(T+3n,3n)],
 [[T,0n,T,0n,T,0n,0n],(T+1n)**3n],
 [[0n,P,0n,P,0n,P,P],choose(P+3n,3n)],
 [[0n,P-1n,0n,P-1n,0n,P-1n,P-1n],choose(P+2n,3n)],
);
hasRange.push(
 [[T,T,T,T,T,T,0n,0n],3n*T*T+3n*T+1n],
 [[0n,T,0n,T,0n,T,T,T],choose(T+2n,2n)],
 [[T,T,T,T,T,T,P,P-1n],0n],
 [[0n,0n,0n,0n,0n,0n,0n,0n],1n],
);
strictly.push([[T,T,T,T,T,T,5n,6n],0n],[[T,T,T,T,T,T,0n,0n],0n]);
mixed.push([[1n,0n,0n,T,0n,T,0n,T],0n],[[0n,T,1n,0n,0n,T,0n,T],0n]);
function more(d,range){
 const out=[];
 for(let z=0;z<220;z++){
  const cap=Array.from({length:d},()=>rand(6)),s=rand(20),t=rand(24);
  out.push([cap.concat(range?[s,t]:[t]),dp(cap.map(a=>[0,a]),range?s:0,t)]);
 }
 return out;
}
const d4=more(4,true),d5=more(5,false),d6=more(6,true);
d6.push(
 [[T,T,T,T,T,T,0n,T],choose(T+6n,6n)], // Larger than even __int128.
 [[T,T,T,T,T,T,T,T],choose(T+5n,5n)],
 [[1n,2n,3n,4n,5n,T,0n,T],720n*(T+1n)-360n*15n],
 [[1n,2n,3n,4n,5n,T,0n,0n],1n],
);
const sets=[
 [prefix,'sb_prefix','a b c d e f t',hasCap],[band,'sb_band','a b c d e f s t',hasRange],
 [strict,'sb_strict','a b c d e f s t',strictly],[signed,'sb_signed','a b c d e f s t',mixed],
 [cap4,'sb_four','a b c d s t',d4],[cap5,'sb_five','a b c d e t',d5],[cap6,'sb_six','a b c d e f s t',d6],
 [overflow,'sb_bound','a b c d e f t',[[[1,0,0,0,0,1,0],0n]]],
];
const expected=[],generated=[];
for(const [source,name,columns,rows] of sets){
 const p=plan(source),vars=columns.split(' ');
 for(const [args,answer] of rows){
  const value=B.evalAt(p,Object.fromEntries(vars.map((x,i)=>[x,args[i]])));
  A.equal(String(value),String(answer),source+': '+args);
  expected.push(norm(answer));
 }
 const sample=rows.slice(-4);
 const preview=Q.run(source,{mode:'queries',variables:columns,queries:sample.map(x=>x[0].join(' ')).join('\n')});
 A.equal(preview.choices[0]?.id,B.ID,source);
 A.deepEqual(preview.values.map(x=>String(x.value)),sample.map(x=>String(x[1])));
 const code=C.queries(preview,'auto','queries',false,name);
 A.match(code.code,/inv_factorial/);A.match(code.code,/28q.github.io\/eezCPLibrary/);generated.push({code,d:vars.length,name,rows});
}
A.throws(()=>B.evalAt(plan(overflow),{a:0,b:0,c:0,d:0,e:0,f:1,t:0}),/10¹²/);
const input=generated.map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${generated.map(({code,d,name})=>'read_impl<'+code.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 bool guarded=false;
 try{sb_bound({{0,0,0,0,0,1,0}});}catch(const std::runtime_error& e){guarded=std::string(e.what()).find("outside supported range")!=std::string::npos;}
 if(!guarded)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-heterogeneous-box-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.code.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS heterogeneous box total:',expected.length,'exact and C++ comparisons, independent DP, signed/empty intervals, near-prime and 10¹² boundaries.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
