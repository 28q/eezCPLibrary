'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),V=load('sigma-vandermonde.js'),Q=load('queries.js'),C=load('code-output.js'),S=V.partial;
const plain='sum(C(a,j)*C(b,k-j),j,l,r)';
const shifted='sum(C(b,k-j)*C(a,j),j,l-3,r-2)';
const signed='sum(C(a-1,j)*C(b,k-j),j,l,r)';
const overflow='sum(C(a+1,j)*C(b,k-j),j,l,r)';
const full='sum(C(a,j)*C(b,k-j),j,0,a)';
const old='sum(j*C(a,j)*C(b,k-j),j,0,a)';
const plan=s=>S.match(E.parse(s,null));
for(const s of [plain,shifted,signed,overflow])A.equal(plan(s)?.id,S.ID);
for(const s of [
 full,old,plain.replace('k-j','k+j'),plain.replace('k-j','k-2*j'),
 plain.replace('k-j','k-j*j'),plain.replace('C(a,j)','C(a+j,j)'),plain.replace('l,r','l+j,r'),
 plain.replace('l,r','l/2,r'),plain.replace('C(b,k-j)','C(b*b,k-j)'),
 plain.replace('C(b,k-j)','C(b,k-j)/2'),plain.replace('C(b,k-j)','C(b,k-j)+C(b,k-j)'),
])A.equal(plan(s),null,s);
const P=998244353n,T=1000000000000n;
const norm=x=>String((x%P+P)%P);
const min=(a,b)=>a<b?a:b;
function choose(n,k){
 if(k<0n||k>n)return 0n;
 k=min(k,n-k);A.ok(k<=2100n,'oracle deliberately restricted to small sides');
 let c=1n;for(let i=1n;i<=k;i++)c=c*(n-k+i)/i;
 return c;
}
const pascal=[[1n]];
for(let n=1;n<=18;n++)pascal.push(Array.from({length:n+1},(_,k)=>(pascal[n-1][k-1]||0n)+(pascal[n-1][k]||0n)));
function brute(a,b,k,l,r){
 let value=0n;
 for(let i=l;i<=r;i++)value+=(pascal[a][i]||0n)*(pascal[b][k-i]||0n);
 return value;
}
let seed=22673;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>7)%n;
const base=[],offset=[];
for(let i=0;i<1700;i++){
 const a=rand(19),b=rand(19),k=rand(a+b+10),l=rand(24),r=rand(33);
 const x=[a,b,k,l,r];
 base.push([x,brute(a,b,k,l,r)]);
 offset.push([x,brute(a,b,k,l-3,r-2)]);
}
A.equal(String(Q.run(full,{mode:'queries',variables:'a b k',queries:'5 6 4'}).values[0].value),'330');
base.push([[T,T,1n,0n,1n],2n*T],[[T,T,4n,2n,2n],choose(T,2n)**2n],
 [[T,T,0n,1n,T],0n],[[T,0n,T,0n,T],1n],[[T,0n,T,0n,T-1n],0n]);
function modularChoose(n,k){
 if(k<0n||k>n)return 0n;
 return choose(n%P,k%P)%P*(choose(n/P,k/P)%P)%P;
}
function originalMod(a,b,k,l,r){
 let x=0n;
 for(let j=l;j<=r;j++)x=(x+modularChoose(a,j)*modularChoose(b,k-j))%P;
 return x;
}
for(const x of [
 [2n*P-5n,3n*P+23n,3n*P+2n,P-19n,P+12n],
 [2n*P-5n,3n*P+23n,3n*P+2n,P-21n,P-6n],
 [3n*P-1n,4n*P+19n,5n*P+4n,2n*P-12n,2n*P+9n],
 [P+19n,4n*P-1n,3n*P+1n,P-1n,P+18n],
 [T,T,1008n,P-2n,P+2n]
])base.push([x,originalMod(...x),true]);
// Independent sparse expansion via (1+z)^p = 1+z^p. No borrow arithmetic
// or support blocks in this oracle: build the exponents of both polynomials.
function row(n){let c=1n;const a=[1n];for(let i=1n;i<=n;i++){c=c*(n-i+1n)/i;a.push(c%P);}return a;}
function frobenius(n){
 const low=row(n%P),high=row(n/P),map=new Map();
 for(let i=0;i<high.length;i++)for(let j=0;j<low.length;j++)
  map.set(P*BigInt(i)+BigInt(j),high[i]*low[j]%P);
 return map;
}
const hugeA=1000n*P+32n,hugeB=999n*P+71n,hugeK=1000n*P+83n;
const fa=frobenius(hugeA),fb=frobenius(hugeB);
for(const [l,r] of [
 [0n,hugeK],[10n*P+13n,900n*P+7n],[100n*P+16n,100n*P+30n],
 [110n*P+3n,112n*P+4n],[0n,500n*P+5n],[999n*P+25n,1000n*P+3n]
]){
 let x=0n;for(const [j,c] of fa)if(l<=j&&j<=r)x=(x+c*(fb.get(hugeK-j)||0n))%P;
 base.push([[hugeA,hugeB,hugeK,l,r],x,true]);
}
// 499,122,175 included terms would fail the 4M budget. The two excluded
// terms are cheap; the full sum is 0 mod p since K_low>20=(A+B)_low.
const mid=(P-1n)/2n,aWide=mid,bWide=mid+21n;
base.push([[aWide,bWide,mid,1n,mid-1n],-choose(bWide,21n)-1n,true]);
const sets=[
 [plain,'twop_base',base],[shifted,'twop_shift',offset],
 [signed,'twop_guard',[[[3,5,4,0,1],brute(2,5,4,0,1)],[[0,0,0,2,1],0n]]],
 [overflow,'twop_bound',[[[2,4,4,1,3],brute(3,4,4,1,3)]]],
];
const want=[],out=[];
for(const [s,name,data] of sets){
 const pp=plan(s);
 for(const [x,y,modOnly] of data){
  const [a,b,k,l,r]=x;
  if(!modOnly)A.equal(String(S.evalAt(pp,{a,b,k,l,r})),String(y),s+': '+x);
  want.push(norm(y));
 }
 const sample=data.filter(x=>!x[2]).slice(-5);
 const q=Q.run(s,{mode:'queries',variables:'a b k l r',queries:sample.map(x=>x[0].join(' ')).join('\n')});
 A.equal(q.choices[0]?.id,S.ID,s);A.deepEqual(q.values.map(x=>String(x.value)),sample.map(x=>String(x[1])));
 const code=C.queries(q,'auto','queries',false,name);
 A.match(code.code,/hfd_choose_range/);A.match(code.code,/28q.github.io\/eezCPLibrary/);out.push(code);
}
A.throws(()=>S.evalAt(plan(plain),{a:aWide,b:bWide,k:mid,l:1n,r:mid-1n}),/4096/);
A.throws(()=>S.evalAt(plan(signed),{a:0,b:1,k:0,l:0,r:0}),/非負/);
A.throws(()=>S.evalAt(plan(overflow),{a:T,b:1,k:0,l:0,r:0}),/10¹²/);
const input=sets.map(x=>x[2].length+'\n'+x[2].map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template<class Row,class F>void read_run(F f){
 int n;std::cin>>n;std::vector<Row> rows;while(n--){
  long long a,b,k,l,r;std::cin>>a>>b>>k>>l>>r;rows.push_back({a,b,k,l,r});
 }
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${sets.map(([_,name],i)=>'read_run<'+out[i].symbols.query+'>('+name+');').join('')}
 int guards=0;
 try{twop_base({{100000000,100000000,100000000,40000000,60000000}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("4000000")!=std::string::npos)guards++;}
 try{twop_guard({{0,1,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("nonnegative")!=std::string::npos)guards++;}
 try{twop_bound({{1000000000000LL,1,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guards++;}
 if(guards!=3)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-two-population-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,out.map(x=>x.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS two-population selection range:',want.length,'exact and modular C++ oracle comparisons, borrowed digits, Frobenius, 10¹² and complementary half-billion terms.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
