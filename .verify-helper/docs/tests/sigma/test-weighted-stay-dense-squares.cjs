'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const D=process.argv[2]||(fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma'));
const Q=require(D+'/queries.js'),Out=require(D+'/code-output.js'),S=require(D+'/sigma-bounded-walk.js').stayed;
const P=998244353n,U=1000000000000n,names='n a b s t u v';
function code(h,minus=false){
 const n=minus?'(n-1)':'n',z=minus?'n-1':'n';
 const src=`sum(C(${n},m)*(s-u)^(${n}-m)*bounded_walk(m,${h},a,b)*(t-v)^m,m,0,${z})`;
 const r=Q.run(src,{mode:'queries',variables:names,queries:minus?'0 90 90 0 0 0 0':'9 0 0 2 3 0 0'});
 const p=r.choices.find(p=>p.id===S.ID);A.ok(p,src);
 const out=Out.queries(r,p.id,'queries',false,minus?'stay_empty':'stay_'+h);
 const anchor=/Poly sw_reduce_power\([^{}]+\)\s*\{/;
 A.match(out.code,anchor);
 return {code:out.code.replace(anchor,x=>x+'++audit_calls;'),p,row:out.symbols.query};
}
const one=code(1),below=code(22),above=code(23),large=code(63),empty=code(63,true);
A.doesNotMatch(below.code,/__uint128_t raw/);A.match(above.code,/__uint128_t raw/);
let exact=0;
for(const n of [0n,1n,2n,3n,4n,6n,9n,16n,61n])for(const [s,t,u,v] of [
 [0n,0n,0n,0n],[1n,1n,0n,0n],[0n,1n,1n,0n],[1n,0n,0n,1n],
 [P,1n,0n,0n],[1n,P,0n,0n],[P-1n,1n,0n,0n],[P,0n,1n,1n],
 [P+1n,0n,P,1n],[2n*P-1n,P-1n,P,0n],[0n,P,1n,1n]
])for(let a=0n;a<2n;++a)for(let b=0n;b<2n;++b){
 const x=s-u,y=t-v;
 const value=((x+y)**n+(a===b?1n:-1n)*(x-y)**n)/2n;
 A.equal(String(S.evalAt(one.p,{n,a,b,s,t,u,v})),String(value));++exact;
}
const harness=String.raw`
const uint64_t P=998244353;
using M=std::vector<uint64_t>;
uint64_t residue(long long x){x%=static_cast<long long>(P);if(x<0)x+=P;return uint64_t(x);}
uint64_t power(uint64_t x,long long n){uint64_t a=1;for(;n;n>>=1,x=x*x%P)if(n&1)a=a*x%P;return a;}
M multiply(const M& a,const M& b,int d){
 M r(d*d);
 for(int i=0;i<d;++i)for(int j=0;j<d;++j){
  __uint128_t inner=0;for(int k=0;k<d;++k)inner+=a[i*d+k]*b[k*d+j];
  r[i*d+j]=inner%P;
 }
 return r;
}
M weighted_adjacency(long long n,int d,long long s,long long t){
 M shift(d*d),z(d*d);
 for(int i=0;i<d;++i){
  z[i*d+i]=1;shift[i*d+i]=residue(s);
  if(i+1<d)shift[i*d+i+1]=shift[(i+1)*d+i]=residue(t);
 }
 for(;n;n>>=1){if(n&1)z=multiply(z,shift,d);if(n>1)shift=multiply(shift,shift,d);}
 return z;
}
M step(const M& a,int d,long long s,long long t){
 M out(d*d);const uint64_t u=residue(s),v=residue(t);
 for(int i=0;i<d;++i)for(int j=0;j<d;++j){
  const auto q=a[i*d+j]*u+v*((j?a[i*d+j-1]:0)+(j+1<d?a[i*d+j+1]:0));
  out[i*d+j]=q%P;
 }
 return out;
}
template<class Row,class F> int threshold(int d,F f){
 int checks=0;
 for(auto [s,t]:std::vector<std::pair<long long,long long>>{{1,998244352},{998244352,1},{998244354,998244354}}){
  constexpr long long n=999999999997LL;
  const M expected=weighted_adjacency(n,d,s,t);std::vector<Row> q;
  for(int a:{0,d/2,d-1})for(int b:{0,1,2,d/2-1,d/2,d/2+1,d-2,d-1})q.push_back({n,a,b,s,t,0,0});
  audit_calls=0;const auto got=f(q);
  if(got.size()!=q.size()||audit_calls!=1)return -1;
  for(size_t i=0;i<q.size();++i)if(uint64_t(got[i])!=expected[q[i].a*d+q[i].b])return -1;
  checks+=q.size();
 }
 return checks;
}
int main(){
 using Row1=${one.row};using Row63=${large.row};
 constexpr long long U=1000000000000LL,Q=998244353LL;
 const int x=threshold<${below.row}>(23,stay_22),y=threshold<${above.row}>(24,stay_23);
 if(x<0||y<0)return 12;
 int checks=x+y;
 {
  std::vector<Row1> rows;
  for(long long n:{0LL,1LL,2LL,7LL,39LL,U-1,U})for(auto x:{std::pair(0LL,0LL),{Q,1LL},{1LL,Q},{Q-1,Q-1},{Q-1,1LL},{Q+1,Q-1},{Q+1,Q+1}})
   for(int a=0;a<2;++a)for(int b=0;b<2;++b)rows.push_back({n,a,b,x.first,x.second,0,0});
  const auto got=stay_1(rows);
  if(got.size()!=rows.size())return 3;
  for(size_t i=0;i<rows.size();++i){
   const auto [n,a,b,s,t,u,v]=rows[i];const auto first=power(residue(s-u+t-v),n),second=power(residue(s-u-t+v),n);
   const uint64_t value=(first+(a==b?second:P-second))*499122177ULL%P;
   if(uint64_t(got[i])!=value)return 4;
  }
  checks+=got.size();
 }
 auto verify=[&](std::vector<Row63> a,int expected_reductions){
  std::vector<uint64_t> oracle;
  const M m=weighted_adjacency(a[0].n,64,a[0].s-a[0].u,a[0].t-a[0].v);
  for(const auto& q:a)oracle.push_back(m[q.a*64+q.b]);
  std::reverse(a.begin(),a.end());std::reverse(oracle.begin(),oracle.end());
  audit_calls=0;const auto got=stay_63(a);
  if(got.size()!=oracle.size()||audit_calls!=expected_reductions)return false;
  for(size_t i=0;i<got.size();++i)if(uint64_t(got[i])!=oracle[i])return false;
  checks+=got.size();return true;
 };
 for(long long n:{328LL,329LL,330LL}){
  std::vector<Row63> a;for(int b=0;b<64;++b)a.push_back({n,31,b,Q+1,1,0,0});
  a.push_back({n,31,31,1,Q+1,0,0});
  if(!verify(a,n==330))return 5;
 }
 for(long long n:{163LL,164LL,165LL}){
  std::vector<Row63> a;for(int b=0;b<64;++b)for(int from:{3,58})a.push_back({n,from,b,1,Q-1,0,0});
  if(!verify(a,n==165))return 6;
 }
 for(const auto [s,t]:std::vector<std::pair<long long,long long>>{{Q-1,Q-1},{Q,2},{2,Q},{Q+1,Q-1},{Q-1,Q+1},{Q+2,Q+2}}){
  const long long n=U-(s&1);
  std::vector<Row63> a;
  for(int from:{0,9,31,63})for(int b:{0,1,8,9,31,47,62,63})a.push_back({n,from,b,s,t,0,0});
  if(!verify(a,t!=Q))return 7;
 }
 // Cost units: 34*(33*40+32) + 33*11 + 32*17 = 46875;
 // each unit is 256 estimated operations, so this is exactly 12,000,000.
 std::vector<Row63> budget;
 std::vector<uint64_t> wanted;
 const M low=weighted_adjacency(1500,64,1,-1);
 for(int a=0;a<17;++a){budget.push_back({1500,a,43,1,0,0,1});wanted.push_back(low[a*64+43]);}
 budget.push_back({1500,16,2,Q+1,Q-1,0,0});wanted.push_back(low[16*64+2]);
 M high=weighted_adjacency(U-33,64,1,-1);
 for(int i=0;i<34;++i){budget.push_back({U-33+i,31,43,1,0,0,1});wanted.push_back(high[31*64+43]);if(i<33)high=step(high,64,1,-1);}
 std::reverse(budget.begin(),budget.end());std::reverse(wanted.begin(),wanted.end());
 audit_calls=0;const auto got=stay_63(budget);if(audit_calls!=35||got.size()!=wanted.size())return 8;
 for(size_t i=0;i<got.size();++i)if(uint64_t(got[i])!=wanted[i])return 9;
 checks+=got.size();
 bool refused=false;budget.push_back({1500,17,43,1,0,0,1});
 try{stay_63(budget);}catch(const std::runtime_error& e){refused=std::string(e.what()).find("12000000 estimated steps")!=std::string::npos;}
 if(!refused)return 10;
 const auto skip=stay_empty({{0,999,999,U,U,0,0}});if(skip!=std::vector<int>{0})return 11;
 std::cout<<checks<<'\n';
}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-stay-audit-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,'int audit_calls=0;\n'+[one,below,above,large,empty].map(x=>x.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 const r=cp.spawnSync(exe,{encoding:'utf8',timeout:90000});
 A.equal(r.status,0,r.stderr||r.error);
 console.log('PASS weighted stay audit:',exact,'exact eigenvalue and',r.stdout.trim(),'compiled eigenvalue/dense transition oracle results; D=23/24, tie dispatch and exact 12M gate.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
