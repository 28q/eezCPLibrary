'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),PW=load('sigma-piecewise.js'),S=PW.correlatedSelector;
const wrap=(body,L='max(-c,-s-i)',U='min(d,t-i)',X='-a')=>'sum(sum('+body+',j,'+L+','+U+'),i,'+X+',b)';
const largest=wrap('max(i,j)');
const smallest=wrap('min(j,i)','max(-s-i,-c)','min(t-i,d)');
const mixed=wrap('(3*max(j,i)^2-w*max(i,j)+2)/3');
const lowerOnly=wrap('(min(i,j)+1)^2','max(-s-i,-c)','d');
const reversed=wrap('max(j,i)','max(-c,s-i)','min(d,-t-i)');
const domain=wrap('min(i,j)','max(-c,-s-i)','min(d+w-w,t-i)','a');
const base='sum(sum(i^2,j,max(-c,i-3),min(d,2*i+1)),i,-a,b)';
const plan=s=>S.match(E.parse(s,null));
for(const s of [largest,smallest,mixed,lowerOnly,reversed,domain])A.equal(plan(s)?.proven,true,s);
for(const s of [
 base,wrap('max(i,j)','-c','d'),wrap('max(i,j)','max(-c,-s-2*i)','min(d,t-i)'),
 wrap('max(i,j)','max(-c,-s-i)','min(d,t-j)'),wrap('max(i,j)','max(-c,-s-i)','d-i'),
 wrap('max(i,j)+i'),wrap('max(i,j)+min(i,j)'),wrap('abs(max(i,j))'),
 wrap('max(i,j)^8'),wrap('max(i,j)/998244353'),
 wrap('max(i,j)','max(-c,-s-i)','min(d,t-i)','j-a'),wrap('max(i,j)','max(-c,-s-i)','min(d,2*t-i*i)')
])A.equal(plan(s),null,s);
const P=998244353n,T=1000000000000n,norm=x=>String((x%P+P)%P);
const bigMin=(a,b)=>a<b?a:b,bigMax=(a,b)=>a>b?a:b;
const S1=n=>n*(n+1n)/2n,S2=n=>n*(n+1n)*(2n*n+1n)/6n,S3=n=>S1(n)**2n;
function fullTriangle(n){
 const h=n/2n,g=(n-1n)/2n;
 const volume=(n+1n)*(n+2n)/2n,min=S2(h)+S2(g)+S1(g);
 const min2=2n*(h*S2(h-1n)-S3(h-1n)+(g+1n)*S2(g)-S3(g))+S2(h);
 return {volume,min,max:S2(n)+S1(n)-min,max2:2n*((n+1n)*S2(n)-S3(n))-min2};
}
function brute(row,mode){
 const [a,b,c,d,s,t,w]=row;
 let value=0n;
 for(let i=-a;i<=b;i++)for(let j=-c;j<=d;j++){
  const sum=i+j;
  if(mode==='low' ? sum< -s : mode==='reverse' ? (sum<s||sum> -t) : (sum< -s||sum>t))continue;
  const m=bigMin(i,j),M=bigMax(i,j);
  if(mode==='low')value+=(m+1n)**2n;
  else if(mode==='min')value+=m;
  else if(mode==='poly')value+=3n*M*M-w*M+2n;
  else value+=M;
 }
 return [value,mode==='poly'?3n:1n];
}
function gcd(a,b){a=a<0n?-a:a;while(b)[a,b]=[b,a%b];return a;}
function fmt([a,b]){const k=gcd(a,b);return b===k?String(a/k):(a/k)+'/'+(b/k);}
const inv3=(P+1n)/3n;
let seed=67241;const rnd=k=>BigInt(((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%k);
const max=[],min=[],poly=[],one=[],rev=[];
for(let i=0;i<326;i++){
 const x=[9,9,9,9,16,16,11].map(rnd),y=x.slice(0,6);
 max.push([y,brute(x,'max')]);min.push([y,brute(x,'min')]);poly.push([x,brute(x,'poly')]);
 one.push([y.slice(0,5),brute(x,'low')]);rev.push([y,brute(x,'reverse')]);
}
for(const n of [T,T-1n,P,P+1n]){
 const f=fullTriangle(n);
 max.push([[0n,n,0n,n,0n,n],[f.max,1n]]);
 min.push([[0n,n,0n,n,0n,n],[f.min,1n]]);
 poly.push([[0n,n,0n,n,0n,n,13n],[3n*f.max2-13n*f.max+2n*f.volume,3n]]);
}
const N=T/2n,X=fullTriangle(2n*N);
max.push([[N,N,N,N,2n*N,0n],[X.max-N*X.volume,1n]],[[T,T,T,T,0n,0n],[2n*S1(T),1n]]);
min.push([[N,N,N,N,2n*N,0n],[X.min-N*X.volume,1n]],[[T,T,T,T,0n,0n],[-2n*S1(T),1n]]);
one.push([[0n,0n,0n,T,0n],[T+1n,1n]],[[T,0n,0n,0n,T],[S2(T-1n)+1n,1n]]);
rev.push([[T,T,T,T,0n,0n],[2n*S1(T),1n]],[[0n,T,0n,T,1n,1n],[0n,1n]]);
const keys='a b c d s t';
const sets=[
 [largest,'ct_max',keys,max],[smallest,'ct_min',keys,min],[mixed,'ct_mixed',keys+' w',poly],
 [lowerOnly,'ct_low','a b c d s',one],[reversed,'ct_rev',keys,rev],
 [domain,'ct_domain',keys+' w',[[[1n,0n,0n,T,0n,0n,1n],[0n,1n]],[[0n,0n,0n,T,0n,0n,0n],[0n,1n]]]],
];
const outputs=[],expected=[];
for(const [s,name,cols,rows] of sets){
 const p=plan(s),vars=cols.split(' ');
 for(const [x,y] of rows){
  const env=Object.fromEntries(vars.map((k,i)=>[k,x[i]]));
  A.equal(String(S.evalAt(p,env)),fmt(y),s+': '+x);expected.push(norm(y[0]*(y[1]===3n?inv3:1n)));
 }
 const samples=rows.slice(-5),r=Q.run(s,{mode:'queries',variables:cols,queries:samples.map(x=>x[0].join(' ')).join('\n')});
 A.equal(r.choices[0]?.id,S.ID,s);A.deepEqual(r.values.map(x=>String(x.value)),samples.map(x=>fmt(x[1])));
 const code=C.queries(r,'auto','queries',false,name);A.match(code.code,/tx_l/);A.match(code.code,/28q.github.io\/eezCPLibrary/);
 outputs.push({code,name,d:vars.length,rows});
}
const old=Q.run(base,{mode:'queries',variables:'a b c d',queries:'3 4 2 5'});
A.equal(old.choices[0]?.id,'piecewise-affine-polynomial');
let oldOracle=0n;for(let i=-3n;i<=4n;i++)for(let j=bigMax(-2n,i-3n);j<=bigMin(5n,2n*i+1n);j++)oldOracle+=i*i;
A.equal(String(old.values[0].value),String(oldOracle));
const compiledOld=C.queries(old,'auto','queries',false,'ct_previous');
A.throws(()=>S.evalAt(plan(domain),{a:0,b:0,c:0,d:T,s:0,t:0,w:1}),/途中値/);
const input=outputs.map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template<class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${outputs.map(({code,d,name})=>'read_impl<'+code.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 if(ct_previous({{3,4,2,5}}).at(0)!=${norm(oldOracle)})return 2;
 bool caught=false;
 try{ct_domain({{0,0,0,1000000000000LL,0,0,1}});}catch(const std::runtime_error& e){caught=std::string(e.what()).find("outside supported range")!=std::string::npos;}
 if(!caught)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-correlated-triangle-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,outputs.map(x=>x.code.code).join('\n')+compiledOld.code+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS correlated two-coordinate selector:',expected.length,'independent Cartesian and closed triangular exact/C++ checks; min/max, rational polynomial, transposition, signed diagonal, precise empty/overflow, and old columns.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
