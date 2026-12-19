'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-power-product.js').reciprocal;
const two='sum(c/((a*i+b)*(a*(i+1)+b)),i,-l,r)';
const three='sum(c/((a*(i+6)+b)*(a*i+b)*(a*(i+3)+b)),i,-l,r)';
const four='sum(c/((a*(i-32)+b)*(a*(i+32)+b)*(a*i+b)*(a*(i+64)+b)),i,-l,r)';
const negative='sum((-c)/(((b-a)*(i+2)+d-e)*((b-a)*i+d-e)),i,-l,r)';
const empty=two.replace('i,-l,r','i,l,-r');
const overflow=two.replaceAll('a*i','(a+1)*i').replaceAll('a*(i+1)','(a+1)*(i+1)');
const plan=s=>S.match(E.parse(s,null));
for(const s of [two,three,four,negative,empty,overflow])A.equal(plan(s)?.id,S.ID,s);
for(const s of [
 two.replace('i+1','i+33'),two.replace('i+1','i'),two.replace('i+1','i+t'),
 two.replace('a*i+b','(a+1)*i+b'),two.replace('a*i+b','a*i*i+b'),
 two.replace('a*i+b','a*b*i+b'),two.replace('c/','(c+i)/'),
 two.replace('c/','(1/2)/'),two.replace('i,-l,r','i,-l,r+i'),two.replace('sum','prod'),
 three.replace('i+3','i+2'),four.replace('i+64','i+64+c'),four.replace('i+64','i+64-1'),
 two.replace('a*(i+1)+b','a*(i+1)+b)*(a*(i+2)+b)*(a*(i+3)+b)*(a*(i+4)+b')
])A.equal(plan(s),null,s);
const P=998244353n,T=1000000000000n;
function gcd(a,b){a=a<0n?-a:a;b=b<0n?-b:b;while(b)[a,b]=[b,a%b];return a;}
function reduce(a,b){const g=(b<0n?-1n:1n)*gcd(a,b);return [a/g,b/g];}
const add=([a,b],[c,d])=>reduce(a*d+b*c,b*d);
const str=([a,b])=>b===1n?String(a):a+'/'+b;
const mod=x=>(x%P+P)%P;
function inv(a){let r=1n;for(let k=P-2n;k;k/=2n,a=a*a%P)if(k%2n)r=r*a%P;return r;}
const residue=([a,b])=>mod(mod(a)*inv(mod(b)));
function original(a,b,c,L,R,first,s,h){
 let sum=[0n,1n];
 for(let k=L;k<=R;k++){
  let d=1n;
  for(let j=0;j<h;j++)d*=a*(k+first+s*BigInt(j))+b;
  if(!d)return null;
  sum=add(sum,[c,d]);
 }
 return sum;
}
function residueClasses(a,b,c,L,R,first,s,h){
 // Large independent fixture: split into literal residues mod s and
 // telescope directly in each residue class (no replacement-product formula).
 const den=k=>Array.from({length:h-1},(_,j)=>a*(k+first+s*BigInt(j))+b).reduce((x,y)=>x*y,1n);
 let sum=[0n,1n];
 for(let r=0n;r<s&&L+r<=R;r++){
  const low=L+r,after=low+((R-low)/s+1n)*s;
  const A=den(low),B=den(after);
  sum=add(sum,reduce(c*(B-A),A*B*a*s*BigInt(h-1)));
 }
 return sum;
}
let seed=9279;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>7)%n;
const twos=[],threes=[],fours=[],signs=[];
for(let i=0;i<580;i++){
 const [a,b,c,l,r]=[12,110,13,12,13].map(k=>BigInt(rand(k))),x=[a,b,c,l,r];
 for(const [first,s,h,arr] of [[0n,1n,2,twos],[0n,3n,3,threes],[-32n,32n,4,fours]]){
  const y=original(a,b,c,-l,r,first,s,h);
  if(y)arr.push([x,y]);
 }
 const raw=[13,13,8,26,26,11,9].map(k=>BigInt(rand(k))),[u,v,w,d,e,L,R]=raw;
 const y=original(v-u,d-e,-w,-L,R,0n,2n,2);
 if(y)signs.push([raw,y]);
}
const wide2=[[1n,1n,1n,0n,T],[0n,3n,1n,T,T],[T,T-1n,T,T,T],[P,1n,3n,T,T]];
for(const [a,b,c,l,r] of wide2){
 const y=a?reduce(c*(l+r+1n),(b-a*l)*(b+a*(r+1n))):reduce(c*(l+r+1n),b*b);
 twos.push([[a,b,c,l,r],y]);
}
twos.push([[1n,1n,1n,0n,P-1n],[P,P+1n]]); // Interior field-zero factors cancel safely.
for(const [a,b,c,l,r] of [[2n,1n,3n,T,T],[P,1n,2n,T,T],[2n,1n,0n,0n,T]]){
 threes.push([[a,b,c,l,r],residueClasses(a,b,c,-l,r,0n,3n,3)]);
 fours.push([[a,b,c,l,r],residueClasses(a,b,c,-l,r,-32n,32n,4)]);
}
threes.push([[0n,8n,3n,T,T],reduce(3n*(2n*T+1n),512n)]);
fours.push([[0n,8n,3n,T,T],reduce(3n*(2n*T+1n),4096n)]);
const sets=[
 [two,'ra_two','a b c l r',twos],[three,'ra_three','a b c l r',threes],
 [four,'ra_four','a b c l r',fours],[negative,'ra_neg','a b c d e l r',signs],
 [empty,'ra_empty','a b c l r',[[[0n,0n,0n,1n,1n],[0n,1n]]]],
 [overflow,'ra_bound','a b c l r',[[[0n,1n,1n,0n,0n],[1n,2n]]]],
];
const want=[],out=[];
for(const [s,name,cols,rows] of sets){
 const keys=cols.split(' '),p=plan(s);
 for(const [args,y] of rows){
  const env=Object.fromEntries(keys.map((k,i)=>[k,args[i]]));
  A.equal(String(S.evalAt(p,env)),str(y),s+': '+args);
 }
 const accepted=rows.filter(([,y])=>mod(y[1])!==0n);
 const samples=accepted.slice(-5);
 const report=Q.run(s,{mode:'queries',variables:cols,queries:samples.map(x=>x[0].join(' ')).join('\n')});
 A.equal(report.choices[0]?.id,S.ID,s);
 A.deepEqual(report.values.map(x=>String(x.value)),samples.map(x=>str(x[1])));
 const generated=C.queries(report,'auto','queries',false,name);
 A.match(generated.code,/inverse_scale/);A.match(generated.code,/28q.github.io\/eezCPLibrary/);
 out.push({name,d:keys.length,rows:accepted,generated});want.push(...accepted.map(x=>String(residue(x[1]))));
}
const pole=Q.run(two,{mode:'queries',variables:'a b c l r',queries:'1 1 0 3 3'});
A.match(pole.values[0].error,/元の和の分母が0/);
A.throws(()=>S.evalAt(plan(two),{a:1,b:1,c:0,l:3,r:3}),/元の和の分母が0/);
A.throws(()=>S.evalAt(plan(overflow),{a:T,b:1,c:1,l:0,r:0}),/10¹²/);
A.equal(String(S.evalAt(plan(two),{a:1,b:P,c:1,l:0,r:0})),'1/'+String(P*(P+1n)));
const input=out.map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${out.map(({generated,d,name})=>'read_impl<'+generated.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 int guards=0;
 try{ra_two({{1,1,0,3,3}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("original denominator")!=std::string::npos)guards++;}
 try{ra_two({{1,998244353,1,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("retained denominator")!=std::string::npos)guards++;}
 try{ra_bound({{1000000000000LL,1,1,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guards++;}
 if(guards!=3)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-reciprocal-affine-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,out.map(x=>x.generated.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS reciprocal affine sum:',want.length,'exact and C++ rational oracle comparisons, original-domain poles, negative stride origin, min(width,step), A=0, 10¹².');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
