'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),VDM=load('sigma-vandermonde.js'),Q=load('queries.js'),C=load('code-output.js'),S=VDM.reverse;
const pivot='sum(C(i+l,r)*C(h-i,s),i,-l,h)';
const weak='sum(C(h-i+s,s)*C(i+l+r,r),i,-l,h)';
const clipped='sum(C(i,r)*C(n-i,s),i,r,n-s)';
const negative='sum(C(i-l,r-1)*C(-h-i,s),i,l,-h)';
const overflow='sum(C(i+l,r+1)*C(h-i,s),i,-l,h)';
const old='sum(i*C(n,i)*C(m,r-i),i,0,n)';
const plan=(s,b=S)=>b.match(E.parse(s,null));
A.equal(plan(pivot)?.weak,false);A.equal(plan(weak)?.weak,true);A.equal(plan(clipped)?.weak,true);
A.ok(plan(negative));A.ok(plan(overflow));A.ok(plan(old,VDM));A.equal(plan(old),null);
for(const bad of [
 pivot.replace('i,-l,h','i,0,h'),
 pivot.replace('i,-l,h','i,-l,h-1'),
 pivot.replace('C(i+l,r)','C(i+l+r,r)'),
 pivot.replace('C(h-i,s)','C(h-i+s,s)'),
 pivot.replace('C(h-i,s)','C(h+i,s)'),
 pivot.replace('C(h-i,s)','C(h-i,s+i)'),
 pivot.replace('C(h-i,s)','C(h-i,s/2)'),
 pivot.replaceAll('h','h*h'),
 pivot.replace('C(h-i,s)','C(h-i+1,s)'),
 pivot.replace('C(h-i,s)','C(h-i,-1)'),
 pivot.replace('i,-l,h','i,-l,h+i'),
 pivot.replace('C(h-i,s)','2*C(h-i,s)')
])A.equal(plan(bad),null,bad);
const P=998244353n,T=1000000000000n,norm=x=>String((x%P+P)%P);
const casesPivot=[],casesWeak=[],casesClipped=[],casesPrior=[];
function choose(n,k){if(k<0n||k>n)return 0n;let a=1n;for(let i=1n;i<=k;i++)a=a*(n-i+1n)/i;return a;}
function hist(width){
 const counts=Array(width+2).fill(0n);
 for(let mask=0;mask<(1<<(width+1));mask++){
  let used=0;for(let x=mask;x;x&=x-1)used++;
  counts[used]++;
 }
 return counts;
}
function allocate(parts,k){
 // Ordinary unbounded tuple count via one explicit convolution per position.
 let ways=Array(k+1).fill(0n);ways[0]=1n;
 for(let i=0;i<parts;i++){
  const next=Array(k+1).fill(0n);
  for(let j=0;j<=k;j++)for(let a=0;j+a<=k;a++)next[j+a]+=ways[j];
  ways=next;
 }
 return ways[k];
}
for(let l=0;l<=6;l++)for(let h=0;h<=6;h++){
 const width=l+h,counts=hist(width);
 for(let r=0;r<=5;r++)for(let s=0;s<=5;s++){
  casesPivot.push([[l,h,r,s],counts[r+s+1]||0n]);
  if((l+h+r+s)%2)casesWeak.push([[l,h,r,s],allocate(r+s+2,width)]);
 }
}
for(let n=0;n<=10;n++)for(let r=0;r<=5;r++)for(let s=0;s<=5;s++)
 casesClipped.push([[n,r,s],hist(n)[r+s+1]||0n]);
for(let n=0;n<=4;n++)for(let m=0;m<=4;m++)for(let r=0;r<=8;r++){
 let x=0n;
 for(let i=0;i<=n;i++)x+=BigInt(i)*choose(BigInt(n),BigInt(i))*choose(BigInt(m),BigInt(r-i));
 casesPrior.push([[n,m,r],x]);
}
// Dense-path precompute, with intentionally non-monotone batch coordinates.
for(let i=0;i<100;i++){
 const w=304+(47*i)%100,r=27+(7*i)%55,s=50+(11*i)%70;
 casesPivot.push([[0,w,r,s],choose(BigInt(w+1),BigInt(r+s+1))]);
}
casesPivot.push(
 [[T,T,0n,0n],2n*T+1n],
 [[T,T,1n,1n],choose(2n*T+1n,3n)],
 [[T,T,T,T],1n],
 [[0n,P-1n,0n,0n],P],
 [[0n,P-1n,P-1n,0n],1n],
 [[0n,2n*P+12n,P+1n,0n],156n,true],
 [[0n,2n*P+12n,P+13n,0n],0n,true]
);
const k=(2n*T+1n)/P*P;
casesWeak.push(
 [[0n,2n,T,T],choose(2n*T+3n,2n)],
 [[0n,P+5n,3n,2n],choose(P+11n,6n)],
 [[T,T,T,k-1n-T],choose((2n*T+k)/P,k/P),true] // K_low=0 exactly: first Lucas digit contributes 1.
);
const sets=[
 [pivot,'vdm_pivot',['l','h','r','s'],casesPivot,S],
 [weak,'vdm_weak',['l','h','r','s'],casesWeak,S],
 [clipped,'vdm_clipped',['n','r','s'],casesClipped,S],
 [negative,'vdm_negative',['l','h','r','s'],[[[1,1,0,0],0n],[[0,0,1,0],1n]],S],
 [overflow,'vdm_bound',['l','h','r','s'],[[[0,0,0,0],0n]],S],
 [old,'vdm_fixed_top',['n','m','r'],casesPrior,VDM],
];
const generated=[],expected=[];
for(const [s,name,vars,rows,backend] of sets){
 const pp=plan(s,backend);
 for(const [args,count,modOnly] of rows){
  const val=()=>backend.evalAt(pp,Object.fromEntries(vars.map((x,i)=>[x,args[i]]))).a;
  if(!modOnly)A.equal(String(val()),String(count),s+': '+args);
  else A.throws(val,/1024/);
  expected.push(norm(count));
 }
 const subset=rows.filter(x=>!x[2]).slice(-5);
 const report=Q.run(s,{mode:'queries',variables:vars.join(' '),queries:subset.map(x=>x[0].join(' ')).join('\n')});
 A.equal(report.choices[0]?.id,backend.ID);A.deepEqual(report.values.map(x=>String(x.value)),subset.map(x=>String(x[1])));
 const code=C.queries(report,'auto','queries',false,name);
 A.match(code.code,/vdm_sparse_choose/);A.match(code.code,/28q.github.io\/eezCPLibrary/);generated.push(code);
}
A.throws(()=>S.evalAt(plan(negative),{l:0,h:0,r:0,s:0}),/非負/);
A.throws(()=>S.evalAt(plan(overflow),{l:0,h:0,r:T,s:0}),/10¹²/);
const srcMain=`template <class Row,class F> void read_run(int d,F f){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,4> x{};for(int i=0;i<d;i++)std::cin>>x[i];
  if constexpr(sizeof(Row) == sizeof(long long)*3)rows.push_back({x[0],x[1],x[2]});
  else rows.push_back({x[0],x[1],x[2],x[3]});
 }
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${sets.map(([_,name,vars],i)=>'read_run<'+generated[i].symbols.query+'>('+vars.length+','+name+');').join('')}
 int guards=0;
 try{vdm_negative({{0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("nonnegative")!=std::string::npos)guards++;}
 try{vdm_bound({{0,0,1000000000000LL,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guards++;}
 try{vdm_pivot({{0,100000000,50000000,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("4000000")!=std::string::npos)guards++;}
 if(guards!=3)return 2;
}`;
const input=sets.map(x=>x[3].length+'\n'+x[3].map(y=>y[0].join(' ')).join('\n')).join('\n');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-reversed-binomial-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+srcMain);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS reversed-top binomial convolution:',expected.length,'exact and C++ oracle comparisons, full supports, Lucas/dense and guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
