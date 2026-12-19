'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),P0=load('sigma-power-product.js'),Q=load('queries.js'),C=load('code-output.js'),S=P0.affinePowerSum;
const formula='sum(((a-d)*i+b-c)^e,i,-l,r)';
const empty=formula.replace('i,-l,r','i,l,-r');
const negative=formula.replace(')^e',')^(e-1)');
const overflow=formula.replace('(a-d)*i','(a+d)*i');
const fixed='sum((2*i+3)^2,i,0,n)';
const staticHigh='sum((2*i+3)^80,i,0,n)';
const plan=s=>S.match(E.parse(s,null));
for(const s of [formula,empty,negative,overflow,staticHigh])A.equal(plan(s)?.id,S.ID);
for(const s of [
 fixed,formula.replace(')^e',')^(e+i)'),formula.replace(')^e',')^(e+i-i)'),
 formula.replace('(a-d)*i','(a-d)*i*i'),formula.replace('(a-d)*i','a*d*i'),
 formula.replace(')^e',')^(e/2)'),formula.replace('i,-l,r','i,-l,r+i'),
 formula.replace(')^e',')^(-1)'),formula.replace('sum','prod')
])A.equal(plan(s),null,s);
A.equal(Q.run(fixed,{mode:'queries',queries:'4'}).choices[0]?.id,'polynomial');
const P=998244353n,T=1000000000000n,mod=x=>(x%P+P)%P,norm=x=>String(mod(x));
function power(x,n){
 x=mod(x);let r=1n;
 for(;n;n/=2n,x=x*x%P)if(n%2n)r=r*x%P;
 return r;
}
const inv=x=>power(x,P-2n);
function brute([a,b,c,d,e,l,r]){
 let result=0n;for(let i=-l;i<=r;i++)result+=((a-d)*i+b-c)**e;
 return result;
}
function exactMoment([a,b,c,d,e,l,r]){
 // Binomial telescoping, independent of the Newton sample evaluator.
 const step=a-d,x=b-c-step*l,n=l+r+1n,y=x+step*n;
 if(!step)return n*x**e;
 const S=[],start=[1n],end=[1n],powers=[1n];let choose=[1n];
 for(let degree=0;degree<=Number(e);degree++){
  const k=degree+1;start[k]=start[k-1]*x;end[k]=end[k-1]*y;powers[k]=powers[k-1]*step;
  choose=Array.from({length:k+1},(_,j)=>(choose[j-1]||0n)+(choose[j]||0n));
  let value=end[k]-start[k];
  for(let j=0;j<degree;j++)value-=choose[j]*powers[k-j]*S[j];
  A.equal(value%(step*BigInt(k)),0n);
  S.push(value/(step*BigInt(k)));
 }
 return S.at(-1);
}
function modularMoment([a,b,c,d,E,l,r]){
 // Same telescoping identity in the finite field for known effective degrees.
 const e=Number(E%(P-1n)),step=mod(a-d),x=mod(b-c-step*l),N=r+l+1n,y=mod(x+step*N);
 A.ok(e>0&&step!==0n&&e<=512);
 const S=[],start=[1n],end=[1n],powers=[1n];let choose=[1n];
 for(let degree=0;degree<=e;degree++){
  const k=degree+1;start[k]=start[k-1]*x%P;end[k]=end[k-1]*y%P;powers[k]=powers[k-1]*step%P;
  choose=Array.from({length:k+1},(_,j)=>((choose[j-1]||0n)+(choose[j]||0n))%P);
  let value=end[k]-start[k];
  for(let j=0;j<degree;j++)value=mod(value-choose[j]*powers[k-j]*S[j]);
  S.push(mod(value*inv(step*BigInt(k))));
 }
 return S.at(-1);
}
function shortMod([a,b,c,d,e,l,r]){
 const n=r+l+1n,rest=n%P,step=a-d,x=b-c-step*l;
 let value=0n;
 if(rest<=P/2n){
  A.ok(rest<=256n);
  for(let i=0n;i<rest;i++)value+=power(x+step*i,e);
 }else{
  A.ok(P-rest<=256n);
  for(let i=rest;i<P;i++)value-=power(x+step*i,e);
 }
 return mod(value);
}
function floor(x,p){return x/p-(x%p<0n?1n:0n);}
let seed=39231;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
const normal=[];
for(let i=0;i<1050;i++){
 const x=[33,38,34,35,64,35,35].map(k=>BigInt(rand(k)));normal.push([x,brute(x)]);
}
for(const x of [
 [T,T,T-1n,0n,64n,T,T],[0n,7n,T,T,17n,T,T-13n],
 [0n,0n,0n,T,24n,T,T-3n],[T,0n,T,T,0n,T,T],
 [T,0n,1n,T,T,T,T],[T,0n,0n,T,T,T,T]
])normal.push([x,exactMoment(x[4]>64n?[...x.slice(0,4),x[4]%2n+2n,...x.slice(5)]:x)]);
for(const e of [5n,17n,31n,80n,221n,503n,3n*(P-1n)+128n]){
 for(let j=0;j<5;j++){
  const x=[BigInt(j+3),3n*P+17n,2n*P+16n,5n,e,T-BigInt(j*27),T-BigInt(j*19)];
  if(mod(x[0]-x[3])===0n)x[3]=9n;
  normal.push([x,modularMoment(x),true]);
 }
}
for(const x of [
 [1n,1n,0n,0n,2n*(P-1n)+524289n,P-4n,0n],
 [3n,13n,17n,9n,P+600000n,3n*P+132n,P+17n],
 [3n,13n,17n,9n,P+600000n,2n*P-82n,0n],
 [T,0n,0n,T-2n,P+600000n,2n*P-1n,0n],
 [5n,1n,0n,1n,99n,17n,P-13n],
])normal.push([x,shortMod(x),true]);
for(const [l,r] of [[0n,0n],[0n,P-1n],[P,P],[P+1n,P+1n],[T,T]]){
 const n=l+r+1n,zeros=floor(r,P)-floor(-l-1n,P);
 normal.push([[1n,0n,0n,0n,P-1n,l,r],n-zeros,true]);
}
normal.push(
 [[P,P,0n,0n,P-1n,T,T],0n,true],
 [[P,P+1n,0n,0n,2n*(P-1n),T,T],2n*T+1n,true],
 [[P,0n,0n,0n,0n,T,T],2n*T+1n],
 [[P,7n,0n,0n,796933n,T,T],mod(power(7n,796933n)*(2n*T+1n)),true]
);
const sets=[
 [formula,'ap_base',normal],
 [empty,'ap_empty',[[[0n,0n,0n,0n,0n,1n,1n],0n]]],
 [negative,'ap_negative',[[[1n,0n,0n,0n,1n,1n,1n],3n]]],
 [overflow,'ap_bound',[[[1n,0n,0n,1n,1n,0n,2n],6n]]],
];
const expected=[],out=[];
const names='a b c d e l r';
for(const [s,name,data] of sets){
 const p=plan(s);
 for(const [x,y,modOnly] of data){
  if(!modOnly){
   const env=Object.fromEntries(names.split(' ').map((k,i)=>[k,x[i]]));
   A.equal(String(S.evalAt(p,env)),String(y),s+': '+x);
  }
  expected.push(norm(y));
 }
 const previewData=data.filter(x=>!x[2]).slice(-6);
 const preview=Q.run(s,{mode:'queries',variables:names,queries:previewData.map(x=>x[0].join(' ')).join('\n')});
 A.equal(preview.choices[0]?.id,S.ID,s);
 A.deepEqual(preview.values.map(x=>String(x.value)),previewData.map(x=>String(x[1])));
 const code=C.queries(preview,'auto','queries',false,name);
 A.match(code.code,/aps_eval/);A.match(code.code,/28q.github.io\/eezCPLibrary/);out.push(code);
}
A.throws(()=>S.evalAt(plan(formula),{a:1,b:1,c:0,d:0,e:65,l:0,r:8}),/64/);
A.throws(()=>S.evalAt(plan(negative),{a:1,b:1,c:0,d:0,e:0,l:0,r:8}),/非負/);
A.throws(()=>S.evalAt(plan(overflow),{a:T,b:1,c:0,d:1,e:1,l:0,r:8}),/10¹²/);
const input=sets.map(x=>x[2].length+'\n'+x[2].map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template<class Row,class F>void read_run(F f){
 int n;std::cin>>n;std::vector<Row> rows;while(n--){
  long long a,b,c,d,e,l,r;std::cin>>a>>b>>c>>d>>e>>l>>r;rows.push_back({a,b,c,d,e,l,r});
 }
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${sets.map(([_,name],i)=>'read_run<'+out[i].symbols.query+'>('+name+');').join('')}
 int guards=0;
 try{ap_base({{1,1,0,0,524288,0,90000000}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("80000000")!=std::string::npos)guards++;}
 try{ap_negative({{1,1,0,0,0,0,8}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("nonnegative")!=std::string::npos)guards++;}
 try{ap_bound({{1000000000000LL,1,0,1,1,0,8}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guards++;}
 if(guards!=3)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-affine-input-power-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,out.map(x=>x.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS affine input power sums:',expected.length,'exact and modular C++ oracle comparisons: signed binomial telescoping, p-period complement, constant slopes, 0^0 and work guard.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
