'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'code-output.js'));
function code(expr,variables,name,cached=true){
 const r=Q.run(expr,{mode:'queries',variables,queries:variables.split(' ').fill(1).join(' ')});
 assert.equal(r.choices[0]?.id,'quotient-moments');
 const raw=C.queries(r,'auto','queries',false,name).code;
 assert.equal(raw.includes('QuotientFullCache'),cached);
 if(!cached)return raw;
 const where='mint quotient_moment_full(long long A) {';
 assert(raw.includes(where));
 return raw.replace(where,'int counted_full_calls=0;\n'+where+'++counted_full_calls;');
}
const values=[
 code('sum(divisors(k),k,l,r)','l r','divisors_range'),
 code('sum(divisorsum(k),k,l,r)','r l','sum_divisors_range'),
 code('sum((k^2+3*k-2)*floor(a/k),k,l,r)','r a l','moment'),
 code('sum((k+1)*(a-floor(a/k)*k),k,l,r)','a l r','remainder',false),
 code('sum(floor((a+b)/k),k,l,r)','l r a b','guarded'),
];
const slot=n=>Number(BigInt.asUintN(64,BigInt(n)*11400714819323198485n)>>58n);
const first=12000;
let other=first+1;while(slot(first)!==slot(other))++other;
const oracle=String.raw`
using w=__int128;
static constexpr long long P=998244353;
int modulo(w a){return (a%P+P)%P;}
w wprefix(long long n,int weight) {
 const w x=n;
 if(weight==0)return x;
 if(weight==1)return x*(x+1)/2;
 return x*(x+1)*(2*x+1)/6+3*x*(x+1)/2-2*x;
}
// Independent quotient-interval oracle (no square-root split or cache).
int direct_floor(long long a,long long l,long long r,int weight) {
 w ans=0;
 for(r=std::min(r,a);l<=r;){
  const long long q=a/l,h=std::min(r,a/q);
  ans+=(wprefix(h,weight)-wprefix(l-1,weight))*q;l=h+1;
 }
 return modulo(ans);
}
int divisor_interval(long long l,long long r,int weight) {
 return l>r?0:modulo(direct_floor(r,1,r,weight)-direct_floor(l-1,1,l-1,weight));
}
`;
const tests=String.raw`
void check(const std::vector<int>& a,const std::vector<int>& b){if(a!=b)throw std::runtime_error("oracle mismatch");}
template<class F> void must_throw(F f,const char* text){
 bool caught=false;try{f();}catch(const std::runtime_error& e){caught=std::string(e.what()).find(text)!=std::string::npos;}
 if(!caught)throw std::runtime_error("expected original rejection");
}
int main(){
 const long long U=1000000000000LL;
 long long state=901;
 std::vector<eez_sigma_divisors_range_query> ds;
 std::vector<eez_sigma_sum_divisors_range_query> ss;
 std::vector<eez_sigma_moment_query> ms;
 std::vector<int> a,b,c;
 for(int i=0;i<200;++i){
  state=(state*48271)%2147483647;
  const long long l=std::max(1LL,state%5200),r=(state/11000)%6000, n=(state%5201);
  ds.push_back({l,r});a.push_back(divisor_interval(l,r,0));
  ss.push_back({r,l});b.push_back(divisor_interval(l,r,1));
  ms.push_back({r,n,l});c.push_back(direct_floor(n,l,r,2));
 }
 check(divisors_range(ds),a);check(sum_divisors_range(ss),b);check(moment(ms),c);
 // Several distinct interval rows share boundaries; the common endpoint
 // must be looked up before installing the next upper endpoint.
 eez_sigma_divisors_range_detail::counted_full_calls=0;
 constexpr long long A=1000000,B=2000000,D=3000000,H=4000000;
 check(divisors_range({{A+1,B},{B+1,D},{D+1,H}}),
  {divisor_interval(A+1,B,0),divisor_interval(B+1,D,0),divisor_interval(D+1,H,0)});
 if(eez_sigma_divisors_range_detail::counted_full_calls!=4)throw std::runtime_error("endpoints not reused");
 // Verify 64-slot collision equality, not only arithmetic on hits.
 const long long l=${first},r=${other};
 check(divisors_range({{1,l},{1,r},{1,l},{1,r},{r+1,l},{1,0}}),
  {divisor_interval(1,l,0),divisor_interval(1,r,0),divisor_interval(1,l,0),divisor_interval(1,r,0),0,0});
 // Full-range moment keys use the numerator, not the irrelevant upper bound.
 eez_sigma_moment_detail::counted_full_calls=0;
 const long long n=U-17;
 check(moment({{n,n,1},{U,n,1},{U,n,n-5},{n+1,n,1},{0,n,1}}),
  {direct_floor(n,1,n,2),direct_floor(n,1,U,2),direct_floor(n,n-5,U,2),direct_floor(n,1,n+1,2),0});
 if(eez_sigma_moment_detail::counted_full_calls!=1)throw std::runtime_error("full numerator not reused");
 check(sum_divisors_range({{U,U-11},{U-10,U-10},{U,U-11}}),
  {divisor_interval(U-11,U,1),divisor_interval(U-10,U-10,1),divisor_interval(U-11,U,1)});
 check(remainder({{11,1,4},{11,2,4}}),{26,26});
 check(guarded({{1,0,U,1}}),{0}); // Empty interval still bypasses numerator evaluation.
 must_throw([&](){(void)guarded({{1,3,U-1,1},{1,3,U,1}});},"integer expression outside supported range");
 must_throw([&](){(void)divisors_range({{1,5000},{0,5000}});},"require L >= 1");
 must_throw([&](){(void)divisors_range({{1,U+1}});},"coordinates must be");
}
`;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-quotient-endpoints-'));
try{
 const src=path.join(tmp,'verify.cpp'),bin=path.join(tmp,'verify');
 fs.writeFileSync(src,values.join('\n')+'\n'+oracle+tests);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',bin],{stdio:'inherit'});
 cp.execFileSync(bin,[],{stdio:'inherit'});
 console.log('PASS quotient cache: 600 direct oracles, shared endpoints, collisions, mixed full/partial and 10^12 guards.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
