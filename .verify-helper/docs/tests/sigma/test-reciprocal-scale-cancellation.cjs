'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),F=load('sigma-query-fixture.js');
const S=load('sigma-power-product.js').reciprocal;
const P=998244353n,norm=x=>String((x%P+P)%P);
const two='sum(c/((a*i+b)*(a*(i+1)+b)),i,l,r)';
const step='sum((c-d)/((a*i+b)*(a*(i+2)+b)),i,l,r)';
const three='sum(c/((a*i+b)*(a*(i+1)+b)*(a*(i+2)+b)),i,l,r)';
const comp=three+'+1',rewritten='sum(2*(c/((a*i+b)*(a*(i+1)+b)*(a*(i+2)+b))),i,l,r)';
const simple='a b c l r',shifted='a b c d l r';
function gcd(a,b){a=a<0n?-a:a;b=b<0n?-b:b;while(b)[a,b]=[b,a%b];return a;}
const reduce=(a,b)=>{let d=gcd(a,b)*(b<0n?-1n:1n);return [a/d,b/d];};
const fmt=([a,b])=>b===1n?String(a):a+'/'+b;
function inv(x){let y=1n;x=(x%P+P)%P;for(let e=P-2n;e;e/=2n,x=x*x%P)if(e%2n)y=y*x%P;return y;}
function brute(a,b,c,l,r,s,h){
 let v=[0n,1n];
 for(let i=l;i<=r;i++){
  let d=1n;for(let j=0;j<h;j++)d*=a*(i+s*BigInt(j))+b;
  if(!d)return null;
  v=reduce(v[0]*d+c*v[1],v[1]*d);
 }
 return v;
}
const accepted=[
 [[1n,P,P,0n,0n],reduce(1n,P+1n)], // Previously a ready fixture that threw at runtime.
 [[1n,P,P,0n,P-1n],[1n,2n]], // p² in both common scale and endpoint denominator product.
 [[0n,P,P,0n,P-1n],[1n,1n]], // Zero slope and both retained factors divisible by p.
 [[1n,P,0n,0n,1n],[0n,1n]], // Actual zero weight does not require modular invertibility.
 [[1n,0n,0n,1n,0n],[0n,1n]], // Empty interval precedes original-denominator checks.
 [[1n,1n,1n,0n,P-1n],reduce(P,P+1n)], // Interior modular zeros eliminated by exact telescoping.
 [[1n,1n,1n,0n,3n],[4n,5n]],
 [[1n,P,P,1n,1n],brute(1n,P,P,1n,1n,1n,2)]
];
const advanced=[];
for(const row of [[1n,P,P,0n,0n,2n],[1n,P,0n,P,0n,2n],[1n,P-1n,P,0n,0n,2n],[0n,P,P,0n,0n,P-1n],[1n,1n,0n,2n,0n,2n]]){
 const [a,b,c,d,l,r]=row;
 advanced.push([row,r===P-1n?[1n,1n]:brute(a,b,c-d,l,r,2n,2)]);
}
const largeRejection=[1n,P,P,0n,P-2n];
const reduced=reduce(3n*(P-1n),4n*(P+1n)*(2n*P-1n));
const singular=[1n,P,1n,0n,0n],originalPole=[1n,0n,0n,0n,0n];
const reports=[],expected=[];
const query=(source,keys,rows)=>Q.run(source,{mode:'queries',variables:keys,queries:rows.map(x=>x.join(' ')).join('\n')});
const fixture=(r,withMain=true)=>F.build(r,{plan:r.choices[0],withMain});
const checkIssue=(source,keys,row,reason)=>{
 const r=query(source,keys,[row]);const blocked=fixture(r);
 A.equal(blocked.status,'unavailable');
 A.match(blocked.message,reason);
 A.doesNotMatch(fixture(r,false).message,/main を付ける/);
 return r;
};
const nonrepresentable=checkIssue(two,simple,singular,/1件目.*法998244353.*約分しきれません/);
A.equal(String(nonrepresentable.values[0].value),fmt([1n,P*(P+1n)]));
const cross=checkIssue(three,simple,largeRejection,/1件目.*約分しきれません/);
A.equal(String(cross.values[0].value),fmt(reduced));
A.notEqual(cross.values[0].value.b%P,0n); // Exact rational is representable, but not by certified per-term cancellation.
const plus=checkIssue(comp,simple,largeRejection,/1件目.*約分しきれません/);
A.equal(String(plus.values[0].value),fmt(reduce(reduced[0]+reduced[1],reduced[1])));
const rewrite=checkIssue(rewritten,simple,largeRejection,/1件目.*約分しきれません/);
A.equal(rewrite.choices[0]?.kind,'rewrite');
A.equal(String(rewrite.values[0].value),fmt(reduce(2n*reduced[0],reduced[1])));
const pole=checkIssue(two,simple,originalPole,/1件目.*元の和の分母が0/);
A.match(pole.values[0].error,/元の和の分母が0/);
for(const [source,keys,name,rows] of [[two,simple,'rc_one',accepted],[step,shifted,'rc_two',advanced]]){
 const r=query(source,keys,rows.map(x=>x[0]));
 A.equal(r.choices[0]?.id,S.ID);
 A.deepEqual(r.values.map(x=>String(x.value)),rows.map(x=>fmt(x[1])));
 const f=fixture(r);
 A.equal(f.status,'ready');
 const want=rows.map(([,v])=>norm(v[0]*inv(v[1])));
 A.deepEqual(f.output.trim().split('\n'),want);
 A.doesNotMatch(fixture(r,false).message,/対象外/);
 reports.push({code:C.queries(r,'auto','queries',false,name),name,rows,d:keys.split(' ').length});
 expected.push(...want);
}
reports.push({code:C.queries(cross,'auto','queries',false,'rc_three')},
 {code:C.queries(plus,'auto','queries',false,'rc_comp')},
 {code:C.queries(rewrite,'auto','queries',false,'rc_rewrite')});
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${reports.filter(x=>x.rows).map(({code,d,name})=>'read_impl<'+code.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 int guards=0;
 try{rc_one({{1,998244353,1,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("retained denominator")!=std::string::npos)guards++;}
 try{rc_one({{1,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("original denominator")!=std::string::npos)guards++;}
 try{rc_three({{1,998244353,998244353,0,998244351}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("retained denominator")!=std::string::npos)guards++;}
 try{rc_comp({{1,998244353,998244353,0,998244351}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("retained denominator")!=std::string::npos)guards++;}
 try{rc_rewrite({{1,998244353,998244353,0,998244351}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("retained denominator")!=std::string::npos)guards++;}
 if(guards!=5)return 2;
}`;
const input=reports.filter(x=>x.rows).map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-reciprocal-scale-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,reports.map(x=>x.code.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS reciprocal scale cancellation:',expected.length,'exact and compiled modular fixtures; five compiled guard checks include original pole and unverified aggregate cancellation.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
