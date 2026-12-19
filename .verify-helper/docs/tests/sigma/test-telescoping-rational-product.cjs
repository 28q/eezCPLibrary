'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-power-product.js').telescoping;
const pos='prod((a*(i+3)+b)/(a*i+b),i,-l,r)';
const neg='prod((i+b-2)/(i+b),i,-l,r)';
const multi='prod(((a*(i+1)+b)*(-i+c-2)*(i+2+d)*u)/((i+d)*(a*i+b)*u*(-i+c)),i,-l,r)';
const assignment='prod(((i+2)*(i+129))/((i+65)*(i+1)),i,0,n)';
const modular='prod((i+2)/(i+1),i,l,r)';
const modularSq='prod((a*(i+2)+b)/(a*(i+1)+b),i,l,r)';
const modularCross='prod(((i+b+1)*(2*(i-1)+c))/((i+b)*(2*i+c)),i,l,r)';
const empty=pos.replace('i,-l,r','i,l,-r');
const overflow='prod(((a+b)*(i+3)+c)/((a+b)*i+c),i,-l,r)';
const plan=s=>S.match(E.parse(s,null));
for(const s of [pos,neg,multi,assignment,modular,modularSq,modularCross,empty,overflow])A.equal(plan(s)?.proven,true,s);
for(const s of [
 pos.replace('a*(i+3)','a*(i+t)'),pos.replace('i+3','i+65'),
 pos.replace('a*(i+3)','(a+1)*(i+3)'),pos.replace('+b)/(a*i','+b+c)/(a*i'),
 pos.replace('a*(i+3)','a*(i+3)^2'),pos.replace('a*i','a*i*i'),pos.replace('a*i','a*a*i'),
 pos.replace('i,-l,r','i,-l,r+i'),pos.replace('prod(','sum('),
 multi.replace('(i+2+d)*u','(i+2+d)*u*(i+3)'),multi.replace('(i+2+d)*u','(i+2+d)'),
 'prod(((i+2)*(i+3)*(i+4)*(i+5)*(i+6))/((i+1)*(i+2)*(i+3)*(i+4)*(i+5)),i,l,r)',
 'prod((i+b)/(i+b),i,l,r)'
])A.equal(plan(s),null,s);
A.deepEqual(plan(assignment).lines.map(x=>x.s),[64n,1n]); // Requires non-greedy pairing.
const M=998244353n,T=1000000000000n;
function gcd(a,b){a=a<0n?-a:a;b=b<0n?-b:b;while(b)[a,b]=[b,a%b];return a;}
function reduce(n,d){const g=(d<0n?-1n:1n)*gcd(n,d);return [n/g,d/g];}
function oracle(L,R,at){
 let n=1n,d=1n;
 for(let i=L;i<=R;i++){
  const [a,b]=at(i);if(!b)return null;
  [n,d]=reduce(n*a,d*b);
 }
 return [n,d];
}
const str=([a,b])=>b===1n?String(a):a+'/'+b;
const mod=x=>(x%M+M)%M;
function inv(a){let r=1n;for(let n=M-2n;n;n/=2n,a=a*a%M)if(n%2n)r=r*a%M;return r;}
const residue=([a,b])=>mod(mod(a)*inv(mod(b)));
const posOracle=([a,b,l,r])=>oracle(-l,r,i=>[a*(i+3n)+b,a*i+b]);
const negOracle=([b,l,r])=>oracle(-l,r,i=>[i+b-2n,i+b]);
const multiOracle=([a,b,c,d,l,r,u])=>oracle(-l,r,i=>[
 (a*(i+1n)+b)*(-i+c-2n)*(i+2n+d)*u,(i+d)*(a*i+b)*u*(-i+c)
]);
const crossOracle=([b,c,l,r])=>oracle(l,r,i=>[(i+b+1n)*(2n*(i-1n)+c),(i+b)*(2n*i+c)]);
let seed=82711;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
const vals=(n,lim)=>Array.from({length:n},()=>lim.map(x=>BigInt(rand(x))));
const add=(rows,x,oracle)=>{const out=oracle(x);if(out)rows.push([x,out]);};
const positive=[],negative=[],multiple=[],mixed=[];
for(const x of vals(500,[9,19,9,9]))add(positive,x,posOracle);
for(const x of vals(420,[25,10,14]))add(negative,x,negOracle);
for(const x of vals(2000,[8,20,20,20,7,7,5]))add(multiple,x,multiOracle);
for(const x of vals(280,[13,30,6,12]))add(mixed,x,crossOracle);
positive.push(
 [[0n,M,5n,9n],[1n,1n]], // constant nonzero integer, even though all factors are zero mod p
 [[1n,T,0n,T],reduce((2n*T+1n)*(2n*T+2n)*(2n*T+3n),T*(T+1n)*(T+2n))],
 [[T,T,0n,T],reduce((T+2n)*(T+3n)*(T+4n),6n)],
 [[T,T-1n,T,T],reduce((T*(T+1n)+T-1n)*(T*(T+2n)+T-1n)*(T*(T+3n)+T-1n),
  (-T*T+T-1n)*(-T*(T-1n)+T-1n)*(-T*(T-2n)+T-1n))],
);
negative.push([[2n,0n,2n],[0n,1n]],[[T,0n,T],reduce((T-2n)*(T-1n),(2n*T-1n)*(2n*T))]);
mixed.push([[M,M+2n,0n,0n],reduce(M+1n,M+2n)],[[M,2n,0n,0n],[0n,1n]]);
const cases=[
 [pos,'tp_positive',['a','b','l','r'],positive],
 [neg,'tp_negative',['b','l','r'],negative],
 [multi,'tp_multiple',['a','b','c','d','l','r','u'],multiple],
 [assignment,'tp_assignment',['n'],Array.from({length:71},(_,n)=>[[BigInt(n)],oracle(0n,BigInt(n),i=>[(i+2n)*(i+129n),(i+65n)*(i+1n)])])],
 [modular,'tp_modular',['l','r'],[
  [[M-1n,2n*M-2n],[2n,1n]],[[0n,M-2n],[M,1n]],[[0n,2n*M-1n],[2n*M+1n,1n]],
 ]],
 [modularSq,'tp_modular_sq',['a','b','l','r'],[[[M,0n,M-1n,2n*M-2n],[2n,1n]]]],
 [modularCross,'tp_cross',['b','c','l','r'],mixed],
 [empty,'tp_empty',['a','b','l','r'],[[[0n,0n,1n,1n],[1n,1n]]]],
 [overflow,'tp_bound',['a','b','c','l','r'],[[[1n,0n,2n,0n,0n],[5n,2n]]]]
];
A.throws(()=>S.evalAt(plan(pos),{a:1,b:1,l:5,r:4}),/分母が0/);
A.throws(()=>S.evalAt(plan(multi),{a:1,b:1,c:2,d:1,l:0,r:0,u:0}),/分母が0/);
A.throws(()=>S.evalAt(plan(overflow),{a:T,b:1,c:1,l:0,r:0}),/10¹²/);
A.equal(String(S.evalAt(plan(modular),{l:M-1n,r:M})),(M+2n)+'/'+M);
const seen=[],generated=[];
for(const [s,name,keys,rows] of cases){
 const p=plan(s);
 for(const [x,y] of rows){
  const env=Object.fromEntries(keys.map((k,i)=>[k,x[i]]));
  A.equal(String(S.evalAt(p,env)),str(y),s+': '+x);
 }
 // A true modular pole is intentionally not passed to the ordinary batch.
 const accepted=rows.filter(([,y])=>mod(y[1])!==0n);
 const shown=accepted.slice(-4);
 const report=Q.run(s,{mode:'queries',variables:keys.join(' '),queries:shown.map(row=>row[0].join(' ')).join('\n')});
 A.equal(report.choices[0]?.id,S.ID);
 A.deepEqual(report.values.map(x=>String(x.value)),shown.map(row=>str(row[1])));
 const out=C.queries(report,'auto','queries',false,name);
 A.match(out.code,/valuation/);A.match(out.code,/28q.github.io\/eezCPLibrary/);
 generated.push({out,d:keys.length,name,accepted});
 seen.push(...accepted.map(x=>String(residue(x[1]))));
}
const input=generated.map(x=>x.accepted.length+'\n'+x.accepted.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${generated.map(({out,d,name})=>'read_impl<'+out.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 int guards=0;
 try{tp_positive({{1,1,5,4}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("original denominator")!=std::string::npos)guards++;}
 try{tp_multiple({{1,1,2,1,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("original denominator")!=std::string::npos)guards++;}
 try{tp_modular({{998244352,998244353}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("reduced denominator")!=std::string::npos)guards++;}
 try{tp_bound({{1000000000000LL,1,1,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guards++;}
 if(guards!=4)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-telescoping-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.out.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),seen);
 console.log('PASS telescoping rational product:',seen.length,'exact and C++ oracle comparisons, original/canceled poles, valuation, signed shifts, four factors, 10¹² boundaries.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
