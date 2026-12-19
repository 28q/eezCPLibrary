'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'fast-cpp.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const F=require(path.join(dir,'fast-cpp.js'));
const generated=F.library(['inv']);
const harness=String.raw`
constexpr uint64_t P=998244353;
uint64_t norm(long long x){x%=static_cast<long long>(P);if(x<0)x+=static_cast<long long>(P);return uint64_t(x);}
uint64_t power(uint64_t a,uint64_t k){uint64_t ans=1;for(;k;k>>=1,a=a*a%P)if(k&1)ans=ans*a%P;return ans;}
uint64_t seed=9001;
std::vector<long long> sample(int n,int kind){
 std::vector<long long> a(n);
 for(int i=0;i<n;++i){
  seed=48271*seed%2147483647;
  a[i]=kind==0?static_cast<long long>(seed)*77773-100000000000000LL:kind==1?(i&1?-1:0):-1;
 }
 return a;
}
Poly convert(const std::vector<long long>& a){Poly out;for(auto x:a)out.emplace_back(x);return out;}
bool check(const Poly& got,const std::vector<uint64_t>& want){
 if(got.size()!=want.size())return false;
 for(size_t i=0;i<want.size();++i)if(got[i].v<0||uint64_t(got[i].v)!=want[i])return false;
 return true;
}
// Literal coefficient/frequency formula; no repeated butterfly in this oracle.
std::vector<uint64_t> dft(const std::vector<long long>& a,bool inv){
 const int n=a.size();const uint64_t root=power(3,(P-1)/n);
 std::vector<uint64_t> out(n);
 for(int k=0;k<n;++k){
  __uint128_t sum=0;
  for(int j=0;j<n;++j){
   const int e=(inv?-j*k:j*k)%n;
   sum+=norm(a[j])*power(root,e<0?e+n:e);
  }
  out[k]=sum%P;
  if(inv)out[k]=out[k]*power(n,P-2)%P;
 }
 return out;
}
std::vector<uint64_t> convolution(const std::vector<long long>& a,const std::vector<long long>& b){
 if(a.empty()||b.empty())return {};
 std::vector<uint64_t> out(a.size()+b.size()-1);
 for(int k=0;k<int(out.size());++k){
  __uint128_t sum=0;
  const int l=std::max(0,k-int(b.size())+1),r=std::min(k,int(a.size())-1);
  for(int j=l;j<=r;++j)sum+=norm(a[j])*norm(b[k-j]);
  out[k]=sum%P;
 }
 return out;
}
std::vector<uint64_t> reciprocal(const std::vector<long long>& f,int n){
 std::vector<uint64_t> g(n);
 if(!n)return g;
 const uint64_t scale=power(norm(f[0]),P-2);g[0]=scale;
 for(int i=1;i<n;++i){
  __uint128_t sum=0;
  for(int j=1;j<=i&&j<int(f.size());++j)sum+=norm(f[j])*g[i-j];
  g[i]=(P-static_cast<uint64_t>(sum%P))*scale%P;
 }
 return g;
}
int main(){
 int frequencies=0,products=0,series=0;
 for(int n:{1,2,4,8,16,32,64,128,256})for(int kind=0;kind<3;++kind){
  const auto a=sample(n,kind);
  for(bool inv:{false,true}){auto f=convert(a);ntt(f,inv);if(!check(f,dft(a,inv)))return 3;frequencies+=n;}
  auto f=convert(a);ntt(f,false);ntt(f,true);
  for(int i=0;i<n;++i)if(uint64_t(f[i].v)!=norm(a[i]))return 4;
 }
 for(auto [n,m]:std::vector<std::pair<int,int>>{{0,0},{0,93},{1,4097},{3,35},{31,93},{32,64},{33,33},{33,97},{68,193},{188,362},{256,107},{1024,893}}){
  for(int kind=0;kind<3;++kind){
   const auto a=sample(n,kind),b=sample(m,kind==2?2:0);
   const auto want=convolution(a,b);
   if(!check(mul(convert(a),convert(b)),want))return 5;products+=want.size();
  }
 }
 for(int n:{0,1,2,17,31,32,33,34,47,63,64,65,127,129,257,1025})for(int kind=0;kind<3;++kind){
  auto f=sample(std::max(1,kind==0?n:n/3),kind);
  f[0]=kind==1?998244352LL:kind==2?-1:2;
  if(!check(fps_inv(convert(f),n),reciprocal(f,n)))return 6;series+=n;
 }
 int guards=0;
 for(int n:{0,3,6})try{Poly a(n);ntt(a,false);}catch(const std::runtime_error& e){guards+=std::string(e.what())=="NTT length exceeds 2^23";}
 try{fps_inv(Poly{1},(1<<23)+1);}catch(const std::runtime_error& e){guards+=std::string(e.what())=="FPS inverse length exceeds 2^23";}
 try{fps_inv(Poly{0},10);}catch(const std::runtime_error& e){guards+=std::string(e.what())=="FPS inverse needs nonzero constant term";}
 if(guards!=5)return 7;
 std::cout<<frequencies<<' '<<products<<' '<<series<<'\n';
}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-ntt-canonical-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 const result=cp.spawnSync(exe,{encoding:'utf8',timeout:20000});
 A.equal(result.status,0,result.stderr||result.error);
 const counts=result.stdout.trim().split(' ');
 A.equal(counts.length,3);A.ok(counts.every(x=>Number(x)>2000));
 console.log('PASS generated canonical NTT:',...counts,'independent direct DFT / convolution / FPS inverse values, and original guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
