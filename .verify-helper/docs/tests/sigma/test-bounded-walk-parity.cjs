'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const run=Q.run('bounded_walk(n,h,a,b)',{mode:'queries',variables:'n h a b',queries:'5 9 2 3\n7 9 3 4'});
A.equal(run.choices[0]?.id,'bounded-walk');
const code=Out.queries(run,'auto','queries',false,'walk_parity').code;
const anchor=/Poly bw_path_power\(long long n,\s*int d\)\s*\{/;
A.match(code,anchor);
const diagnostic='int path_calls=0;\n'+code.replace(anchor,x=>x+'++path_calls;');
// Literal adjacency matrices: no characteristic polynomial, parity
// compression, reflection or shared starting-height data in this oracle.
const harness=String.raw`
using Matrix=std::vector<unsigned>;
Matrix multiply(const Matrix& a,const Matrix& b,int d){
 Matrix out(d*d);
 for(int i=0;i<d;++i)for(int j=0;j<d;++j){
  __uint128_t wide=0;
  for(int t=0;t<d;++t)wide+=uint64_t(a[i*d+t])*b[t*d+j];
  out[i*d+j]=wide%998244353;
 }
 return out;
}
Matrix path_count(long long n,int d){
 Matrix r(d*d),a(d*d);
 for(int i=0;i<d;++i){r[i*d+i]=1;if(i+1<d)a[i*d+i+1]=a[(i+1)*d+i]=1;}
 for(;n;n>>=1){if(n&1)r=multiply(r,a,d);if(n>1)a=multiply(a,a,d);}
 return r;
}
int main(){
 long long count=0;
 auto check=[&](long long n,int d,bool must_pow){
  const auto expected=path_count(n,d);
  std::vector<eez_sigma_walk_parity_query> q;
  for(int i=d*d-1;i>=0;--i)q.push_back({n,d-1,i%d,i/d});
  q.push_back({n,d-1,0,n%2});q.push_back(q.front());q.push_back(q.back());
  path_calls=0;
  const auto r=walk_parity(q);
  if(r.size()!=q.size()||path_calls!=int(must_pow))return false;
  for(size_t i=0;i<r.size();++i){
   const auto [steps,h,a,b]=q[i];
   if(unsigned(r[i])!=expected[a*d+b]){std::cerr<<n<<' '<<d<<' '<<a<<' '<<b<<'\n';return false;}
  }
  count+=r.size();return true;
 };
 constexpr long long U=1000000000000LL,P=998244353LL;
 for(int d:{3,4,5,10,17,35,36,37,38,63,64}){
  if(!check(U-d,d,true)||!check(U-d-1,d,true))return 3;
 }
 for(int d:{3,4,5,7,12,36,37,64})for(int n:{0,1,2,11})if(!check(n,d,false))return 4;
 if(!check(P,6,true)||!check(P+1,7,true))return 5;
 int refusals=0;
 try{walk_parity({{20,2,3,0}});}catch(std::runtime_error& e){refusals+=std::string(e.what()).find("endpoints")!=std::string::npos;}
 try{walk_parity({{900000000, U, U/2, U/2}});}catch(std::runtime_error& e){refusals+=std::string(e.what()).find("12000000")!=std::string::npos;}
 if(refusals!=2)return 6;
 std::cout<<count<<'\n';
}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-walk-parity-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,diagnostic+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 const r=cp.spawnSync(exe,{encoding:'utf8',timeout:30000});
 A.equal(r.status,0,r.stderr||r.error);
 const groups=[3,4,5,10,17,35,36,37,38,63,64],small=[3,4,5,7,12,36,37,64];
 const sum=xs=>xs.reduce((s,d)=>s+d*d+3,0);
 A.equal(Number(r.stdout.trim()),2*sum(groups)+4*sum(small)+sum([6,7]));
 console.log('PASS parity-compressed bounded walks:',r.stdout.trim(),'compiled adjacency matrix checks, actual paths and original guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
