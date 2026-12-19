'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),B=load('sigma-bounded-composition.js'),Q=load('queries.js'),C=load('code-output.js');
const plain='sum((-1)^k*C(n,k)*C(t-f*k+n,n),k,0,min(n,floor(t/f)))';
const nested='sum(sum((-1)^k*C(n,k)*C(s-f*k+n-1,n-1),k,0,min(n,floor(s/f))),s,0,t)';
const shifted='sum((-1)^k*C(n,k)*C(t-f*k,n),k,0,floor((t-n)/f))';
const exact='sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))';
const plan=(s,b=B.prefix)=>b.match(E.parse(s,null));
for(const s of [plain,nested,shifted])A.equal(plan(s)?.id,B.prefix.ID);
A.equal(plan(exact,B)?.id,B.ID);
A.equal(plan(exact),null);
for(const bad of [
 plain.replace('t-f*k+n,n','t-f*k+n-1,n'),
 plain.replace('min(n,floor(t/f))','min(n,floor(t/(f+1)))'),
 plain.replace('min(n,floor(t/f))','min(n,floor(t/f)-1)'),
 plain.replace('min(n,floor(t/f))','max(n,floor(t/f))'),
 plain.replace('k,0,min','k,1,min'),
 plain.replace('(-1)^k','1^k'),
 plain.replaceAll('t','t*t'),
 nested.replace('s,0,t','s,1,t'),
 nested.replaceAll('s-f*k','s+1-f*k').replaceAll('floor(s/f)','floor((s+1)/f)'),
 nested.replace('s,0,t','s,0,s+t'),
 nested.replaceAll('n,','s,').replaceAll('+n-1','+s-1'),
 nested.replaceAll('f*k','s*k').replaceAll('floor(s/f)','floor(s/s)')
]) A.equal(plan(bad),null,bad);
const mod=998244353n,norm=x=>String((x%mod+mod)%mod);
function coefficients(n,f){
 // Independent oracle: one literal convolution by 0..F-1 per position.
 let row=[1n];
 for(let i=0;i<n;i++){
  const next=Array(row.length+f-1).fill(0n);
  for(let j=0;j<row.length;j++)for(let x=0;x<f;x++)next[j+x]+=row[j];
  row=next;
 }
 return row;
}
const running=row=>{let s=0n;return row.map(x=>s+=x);};
const prefixAt=(row,t)=>t<0?0n:row[Math.min(t,row.length-1)];
function choose(n,k){let a=1n;for(let j=1n;j<=k;j++)a=a*(n-j+1n)/j;return a;}
const full=[], again=[], shift=[], old=[];
for(let n=1;n<=12;n++)for(let f=1;f<=8;f++){
 const row=coefficients(n,f),p=running(row);
 for(let t=0;t<=row.length+1;t++){
  full.push([[n,f,t],prefixAt(p,t)]);
  if((n*f+t)%3===0)again.push([[n,f,t],prefixAt(p,t)]);
  if((n*f+t)%4===0)old.push([[n,f,t],row[t]||0n]);
  shift.push([[n,f,t],prefixAt(p,t-n)]);
 }
}
// Reuse a genuine dense row and its reflected / saturated queries.
const dense=running(coefficients(306,6));
for(let i=0;i<190;i++){
 const t=(79*i)%381+27, t2=i%2?t:dense.length-2-t;
 full.push([[306,6,t2],prefixAt(dense,t2)]);
}
const T=1000000000000n,pBound=running(coefficients(5,3)),m2=running(coefficients(5,2));
full.push(
 [[1n,T,T],T],[[1n,T,T-2n],T-1n],[[50000n,1n,T],1n],
 [[3n,T,T],choose(T+3n,3n)-3n],
 [[T,T,60n],choose(T+60n,60n)],
 [[2n,mod,2n*mod-3n],mod**2n-1n],
 [[2n,mod,2n*mod-4n],mod**2n-3n],
 [[2n,mod,2n*mod-2n],mod**2n],
 [[mod,2n,0n],1n],
 // Over Fp: (1+z+z^2)^(p+5)=(1+z^p+z^(2p))(1+z+z^2)^5.
 [[mod+5n,3n,5n],pBound[5],true],
 [[mod+5n,3n,12n],pBound.at(-1),true],
 [[mod+5n,2n,4n],m2[4],true],
 [[mod,2n,70n],1n,true],
 [[mod,T,30n],1n,true],
);
for(const x of [[1,1,0],[12,4,50],[4,6,12],[11,1,1]])again.push([x,prefixAt(running(coefficients(x[0],x[1])),x[2])]);
const cases=[['bc_prefix_a',plain,full,B.prefix],['bc_prefix_b',nested,again,B.prefix],
 ['bc_prefix_shifted',shifted,shift,B.prefix],['bc_coefficient_prev',exact,old,B]];
const generated=[],wanted=[];
for(const [name,s,data,backend] of cases){
 const pf=plan(s,backend);
 for(const [[n,f,t],y,modOnly] of data){
  const x=backend.evalAt(pf,{n,f,t}).a;
  A.equal(modOnly?norm(x):String(x),modOnly?norm(y):String(y),s+': '+[n,f,t]);
  wanted.push(norm(y));
 }
 const sample=Q.run(s,{mode:'queries',variables:'n f t',queries:data.slice(-6).map(x=>x[0].join(' ')).join('\n')});
 A.equal(sample.choices[0]?.id,backend.ID);
 for(let i=0;i<sample.values.length;i++){
  const [_,y,modOnly]=data.at(-sample.values.length+i),v=sample.values[i].value;
  A.equal(modOnly?norm(v.a):String(v),modOnly?norm(y):String(y));
 }
 const out=C.queries(sample,'auto','queries',false,name);
 A.match(out.code,/bc_dense/);A.match(out.code,/bc_sparse/);A.match(out.code,/28q.github.io\/eezCPLibrary/);
 generated.push(out);
}
A.throws(()=>B.prefix.evalAt(plan(plain),{n:0,f:1,t:1}),/1以上/);
A.throws(()=>B.prefix.evalAt(plan(nested),{n:1,f:0,t:1}),/1以上/);
A.throws(()=>B.prefix.evalAt(plan(plain),{n:T,f:2,t:T}),/4万bit/);
A.throws(()=>B.prefix.evalAt(plan(plain),{n:T,f:3,t:T/2n}),/9万/);
const main=`template <class Row,class F> void read_run(F f){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){long long a,b,c;std::cin>>a>>b>>c;rows.push_back({a,b,c});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${cases.map(([name],i)=>'read_run<'+generated[i].symbols.query+'>('+name+');').join('')}
 int caught=0;
 try{bc_prefix_a({{0,1,1}});}catch(const std::runtime_error&){caught++;}
 try{bc_prefix_b({{1,0,1}});}catch(const std::runtime_error&){caught++;}
 try{bc_prefix_a({{1000000000000LL,3,500000000000LL}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("12000000 step")!=std::string::npos)caught++;}
 if(caught!=3)return 2;
}`;
const input=cases.map(x=>x[2].length+'\n'+x[2].map(y=>y[0].join(' ')).join('\n')).join('\n');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-prefix-composition-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),wanted);
 console.log('PASS bounded composition prefix:',wanted.length,'exact/modular and compiled oracle comparisons, direct/nested/shifted, coefficient regression and bounds.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
