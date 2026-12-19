'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-floor-moments.js').radixDigits;
const sum='sum(digit_sum((a-d)*i+b-c,g),i,-l,r)';
const count='sum(digit_count((a-d)*i+b-c,g,s),i,-l,r)';
const wrapped='sum(digit_count(abs((a-d)*i+b-c),g,s),i,-l,r)';
const empty=count.replace('i,-l,r','i,l,-r');
const excess=count.replace('(a-d)*i','(a+d)*i');
const plan=s=>S.match(E.parse(s,null));
for(const s of [sum,count,wrapped,empty,excess])A.equal(plan(s)?.proven,true,s);
for(const s of [
 sum.replace(',g)',',g+i)'),sum.replace('i,-l,r','i,-l,r+i'),
 sum.replace('(a-d)*i','(a-d)*i*i'),sum.replace('(a-d)*i','a*d*i'),sum.replace('b-c','b/2'),
 count.replace('g,s)','g,s+i)'),count.replace('g,s)','g,s*s)'),
 sum.replace('digit_sum','mod'),sum.replace('sum(','prod('),
])A.equal(plan(s),null,s);
const exact=s=>String(E.evaluate(E.parse(s,null),0));
A.equal(exact('digit_sum(-321,10)'),'6');
A.equal(exact('digit_count(-100,10,0)'),'2');
A.equal(exact('digit_count(0,10,0)'),'1');
A.equal(exact('digit_count(0,10,1)'),'0');
A.equal(exact('digit_sum(1000000000001000000000000,10)'),'2');
A.throws(()=>E.parse('digit_count(7,2)',null),/3/);
A.throws(()=>exact('digit_count(123,2,2)'),/進法未満/);
A.throws(()=>exact('digit_sum(123,1)'),/進法2/);
A.throws(()=>exact('digit_sum(2/3,10)'),/整数/);
const P=998244353n,T=1000000000000n,norm=x=>String((x%P+P)%P);
function score(x,base,digit){
 const repr=(x<0n?-x:x).toString(Number(base));
 if(digit===null)return BigInt([...repr].reduce((sum,x)=>sum+parseInt(x,36),0));
 return BigInt([...repr].filter(x=>x===digit.toString(36)).length);
}
function brute([a,b,c,d,g,l,r,s],isSum){
 let v=0n;
 for(let i=-l;i<=r;i++)v+=score((a-d)*i+b-c,g,isSum?null:s);
 return v;
}
function complete(base,n,digit){
 // Histogram of all zero-padded strings of n digits, with the leading
 // zero cells removed. Each digit occurs base^(n-1) times per column.
 const padded=n*base**(n-1n);
 if(digit===null)return padded*base*(base-1n)/2n;
 if(digit!==0n)return padded;
 let leading=0n;for(let p=base;p<base**n;p*=base)leading+=p;
 return padded-leading;
}
let seed=788165;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
const plus=[],digits=[],absDigits=[];
for(let i=0;i<510;i++){
 const x=[30,220,205,30,35,25,30,39].map(t=>BigInt(rand(t)));x[4]+=2n;x[7]%=x[4];
 plus.push([x.slice(0,7),brute(x,true)]);digits.push([x,brute(x,false)]);
 if(i%3===0)absDigits.push([x,brute(x,false)]);
}
for(const [base,k] of [[2n,39n],[10n,12n],[36n,7n]]) {
 const n=base**k-1n,all=[1n,0n,0n,0n,base,n,n];
 plus.push([all,2n*complete(base,k,null)]);
 for(const d of [0n,1n,base-1n])digits.push([[...all,d],2n*complete(base,k,d)-(d===0n?1n:0n)]);
}
// |T*i| appends 12 zeros for nonzero i; zero has exactly one canonical zero.
const wide=[T,0n,0n,0n,10n,T,T],sgn=[0n,0n,0n,T,10n,T,T];
const dsum=complete(10n,12n,null)+1n,zero=complete(10n,12n,0n)+12n,one=complete(10n,12n,1n)+1n;
plus.push([wide,2n*dsum],[sgn,2n*dsum]);
digits.push([[...wide,0n],2n*zero-1n+24n*T],[[...sgn,0n],2n*zero-1n+24n*T],
 [[...wide,1n],2n*one],[[...wide,9n],2n*complete(10n,12n,9n)]);
// Adding 7 is digit concatenation for i>0; i=0 is the unpadded number 7.
const concatenated=[T,7n,0n,0n,10n,0n,T];
plus.push([concatenated,dsum+7n*(T+1n)]);
digits.push([[...concatenated,0n],zero-1n+11n*T],[[...concatenated,7n],complete(10n,12n,7n)+T+1n]);
const pos=[0n,0n,255n,0n,16n,T,T];
plus.push([pos,30n*(2n*T+1n)]);
digits.push([[...pos,15n],2n*(2n*T+1n)],[[...pos,0n],0n]);
const oneZero=[0n,0n,0n,0n,2n,T,T];
digits.push([[...oneZero,0n],2n*T+1n],[[...oneZero,1n],0n]);
for(const x of [[T,T,T-1n,T-1n,36n,0n,3n,1n],[0n,0n,T,T,2n,1n,1n,0n],[1n,1n,0n,3n,10n,5n,5n,0n]]){
 plus.push([x.slice(0,7),brute(x,true)]);digits.push([x,brute(x,false)]);
}
const sets=[
 [sum,'rd_sum','a b c d g l r',plus],[count,'rd_count','a b c d g l r s',digits],
 [wrapped,'rd_abs','a b c d g l r s',absDigits],
 [empty,'rd_empty','a b c d g l r s',[[[0n,0n,0n,0n,0n,2n,1n,0n],0n]]],
 [excess,'rd_guard','a b c d g l r s',[[[1n,1n,0n,1n,10n,0n,0n,1n],1n]]]
];
const seen=[],out=[];
for(const [source,name,keys,rows] of sets){
 const p=plan(source),vars=keys.split(' ');
 for(const [args,want] of rows){
  const env=Object.fromEntries(vars.map((k,i)=>[k,args[i]]));
  A.equal(String(S.evalAt(p,env)),String(want),source+': '+args);seen.push(norm(want));
 }
 const sample=rows.slice(-5),preview=Q.run(source,{mode:'queries',variables:keys,queries:sample.map(x=>x[0].join(' ')).join('\n')});
 A.equal(preview.choices[0]?.id,S.ID);
 A.deepEqual(preview.values.map(x=>String(x.value)),sample.map(x=>String(x[1])));
 const generated=C.queries(preview,'auto','queries',false,name);
 A.match(generated.code,/hp_floor_sum/);A.match(generated.code,/28q.github.io\/eezCPLibrary/);
 out.push({generated,name,d:vars.length,rows});
}
A.throws(()=>S.evalAt(plan(count),{a:0,b:0,c:0,d:0,g:1,l:0,r:0,s:0}),/進法/);
A.throws(()=>S.evalAt(plan(count),{a:0,b:0,c:0,d:0,g:3,l:0,r:0,s:3}),/進法/);
A.throws(()=>S.evalAt(plan(excess),{a:T,b:0,c:0,d:1,g:3,l:0,r:0,s:0}),/10\^12/);
const scalar='digit_sum(n-175,10)+digit_count(n-175,10,0)';
const scalarCode=C.sequence(E.analyze(scalar,{count:24,skipGuess:true}),'direct',false,'rd_scalar').code;
const indexes=[0,5,25,65,75,174,175,176,180,185,255];
seen.push(...indexes.map(n=>String(score(BigInt(n-175),10n,null)+score(BigInt(n-175),10n,0n))));
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${out.map(({generated,d,name})=>'read_impl<'+generated.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 for(int i:{${indexes.join(',')}})std::cout<<rd_scalar(i).str()<<"\\n";
 int guards=0;
 try{rd_count({{0,0,0,0,1,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("base")!=std::string::npos)guards++;}
 try{rd_count({{0,0,0,0,3,0,0,3}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("valid digit")!=std::string::npos)guards++;}
 try{rd_guard({{1000000000000LL,0,0,1,3,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guards++;}
 if(guards!=3)return 2;
}`;
const input=out.map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-radix-digits-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,out.map(x=>x.generated.code).join('\n')+scalarCode+main);
 cp.execFileSync(process.env.CXX||'g++',[
  '-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',
  ...(process.env.BOOST_INCLUDE?['-I',process.env.BOOST_INCLUDE]:[]),src,'-o',exe
 ],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),seen);
 console.log('PASS affine radix digit aggregates:',seen.length,'exact/modular C++ comparisons, string-digit oracle, signed 10²⁴ values, leading zeros, complete blocks and guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
