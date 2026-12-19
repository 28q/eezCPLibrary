(function(root){
'use strict';
// The public exact emitter follows AST dependencies: a polynomial does not
// pull in the combinatorics catalog or a runtime string dispatch table.
const basic=String.raw`#include <boost/multiprecision/cpp_int.hpp>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;
using Z = boost::multiprecision::cpp_int;
inline Z az(Z a){return a<0?-a:a;}
inline Z gz(Z a,Z b){a=az(a);b=az(b);while(b!=0){Z t=a%b;a=b;b=t;}return a;}
struct Q {
 Z a,b;
 Q(long long n=0):a(n),b(1){}
 Q(Z n,Z d):a(n),b(d){
  if(b==0)throw runtime_error("division by zero");
  if(b<0){a=-a;b=-b;}if(b!=1){Z g=gz(a,b);a/=g;b/=g;}
 }
 Q operator+(const Q& y)const{return Q(a*y.b+y.a*b,b*y.b);}
 Q operator-()const{return Q(-a,b);}
 Q operator-(const Q& y)const{return Q(a*y.b-y.a*b,b*y.b);}
 Q operator*(const Q& y)const{return Q(a*y.a,b*y.b);}
 Q operator/(const Q& y)const{return Q(a*y.b,b*y.a);}
 bool iszero()const{return a==0;}
 string str()const{return a.convert_to<string>()+(b==1?"":"/"+b.convert_to<string>());}
};
`;
const defs=new Map(), catalog=new Map();
function define(name,code,deps=[]){defs.set(name,{code,deps});}
function builtin(id,arity,body,deps=[]){
 const name=(id.startsWith('_sigma_')?'fn':'fn_')+id;
 define(name,'inline Q '+name+'('+['x','y','s'].slice(0,arity).map(v=>'const Q& '+v).join(',')+'){'+body+'}',deps);
 catalog.set(id,{name,arity});
}
define('ix',`inline int ix(const Q& x,int lo,int hi){
 if(x.b!=1||x.a<lo||x.a>hi)throw runtime_error("integer argument out of range");
 return x.a.convert_to<int>();
}`);
define('pw',`inline Q pw(Q base,const Q& exponent){
 int k=ix(exponent,-1000,1000);if(k<0){base=Q(1)/base;k=-k;}
 Q r(1);while(k){if(k&1)r=r*base;k/=2;if(k)base=base*base;}return r;
}`,['ix']);
define('range',`template<class T> Q range(bool product,const Q& lo,const Q& hi,T f){
 int l=ix(lo,-512,512),h=ix(hi,-512,512);if(h-l>512)throw runtime_error("range too large");
 Q r(product?1:0);for(int i=l;i<=h;i++){Q v=f(Q(i));r=product?r*v:r+v;}return r;
}`,['ix']);
define('choose',`inline Z choose(int n,int k){
 if(k<0||(n>=0&&k>n))return 0;if(n>=0&&n-k<k)k=n-k;
 Z ans=1;for(int i=1;i<=k;i++){ans*=n-i+1;ans/=i;}return ans;
}`);
define('fact',`inline Z fact(int n){Z ans=1;for(int i=2;i<=n;i++)ans*=i;return ans;}`);
builtin('abs',1,'return Q(az(x.a),x.b);');
builtin('mod',2,'if(x.b!=1||y.b!=1||y.a<=0)throw runtime_error("mod requires integers and a positive modulus");Z r=x.a%y.a;if(r<0)r+=y.a;return Q(r,1);');
builtin('digit_sum',2,'const int b=ix(y,2,36);Z n=az(x.a);if(x.b!=1||n>Z("1000000000001000000000000"))throw runtime_error("invalid digit argument");long long sum=0;do{sum+=(n%b).convert_to<int>();n/=b;}while(n!=0);return Q(sum);',['ix']);
builtin('digit_count',3,'const int b=ix(y,2,36),d=ix(s,0,b-1);Z n=az(x.a);if(x.b!=1||n>Z("1000000000001000000000000"))throw runtime_error("invalid digit argument");long long sum=0;do{sum+=(n%b==d);n/=b;}while(n!=0);return Q(sum);',['ix']);
builtin('floor',1,'return Q(Z(x.a/x.b-(x.a<0&&x.a%x.b!=0?1:0)),1);');
builtin('ceil',1,'return Q(Z(x.a/x.b+(x.a>0&&x.a%x.b!=0?1:0)),1);');
builtin('_sigma_stride_last',3,`if(x.b!=1||y.b!=1||s.b!=1||s.a==0||az(s.a)>1000000000000LL)
 throw runtime_error("range endpoints and step must be integers, 1 <= abs(step) <= 10^12");
 Z distance=s.a>0?y.a-x.a:x.a-y.a;
 if(distance<=0)return Q(-1);
 return Q(Z((distance-1)/az(s.a)),1);`);
define('stride_clip_bound',`inline Q stride_clip_bound(const Q& x,const Q& y,const Q& s,const Q& l,const Q& r,bool first){
 if(l.b!=1||r.b!=1)throw runtime_error("range and filter endpoints must be integers");
 const Z last=fn_sigma_stride_last(x,y,s).a, mag=az(s.a);
 const Z near=s.a>0?l.a-x.a:x.a-r.a, far=s.a>0?r.a-x.a:x.a-l.a;
 if(last<0||l.a>r.a||far<0)return Q(first?0:-1);
 const Z a=near<=0?Z(0):Z((near+mag-1)/mag), stop=far/mag, b=stop<last?stop:last;
 return a<=b?Q(first?a:b,1):Q(first?0:-1);
}`,['fn_sigma_stride_last']);
for(const name of ['first','last']){
 const id='_sigma_stride_clip_'+name, key='fn'+id;
 define(key,'inline Q '+key+'(const Q& x,const Q& y,const Q& s,const Q& l,const Q& r){return stride_clip_bound(x,y,s,l,r,'+(name==='first')+');}',['stride_clip_bound']);
 catalog.set(id,{name:key,arity:5});
}
for(const name of ['first','last'])builtin('_sigma_residue_'+name,3,`if(x.b!=1||y.b!=1||s.b!=1||y.a<1||y.a>64||s.a<0||s.a>=y.a)
 throw runtime_error("integer residue bounds require 1 <= M <= 64 and 0 <= R < M");
 Z delta=x.a-s.a, t=delta/y.a, rem=delta%y.a;
 return Q(Z(t`+(name==='first'?'+(rem>0?1:0)':'-(rem<0?1:0)')+`),1);`);
for(const name of ['min','max']){
 builtin(name,2,'return x.a*y.b'+(name==='min'?'<':'>')+'y.a*x.b?x:y;');
 builtin('_sigma_clip_'+name,2,'if(x.b!=1||y.b!=1)throw runtime_error("range and filter endpoints must be integers");return x.a'+(name==='min'?'<':'>')+'y.a?x:y;');
}
for(const name of ['gcd','lcm'])
 builtin(name,2,'if(x.b!=1||y.b!=1)throw runtime_error("integer required");Z g=gz(x.a,y.a);return Q('+(name==='gcd'?'g':'g==0?Z(0):Z(az(x.a*y.a)/g)')+',1);');
for(const name of ['rising','falling'])
 builtin(name,2,'int k=ix(y,0,256);Q r(1);for(int i=0;i<k;i++)r=r*(x'+(name==='rising'?'+':'-')+'Q(i));return r;',['ix']);
builtin('binomial',2,'return Q(choose(ix(x,-512,512),ix(y,-512,512)),1);',['ix','choose']);
builtin('catalan',1,'int n=ix(x,0,256);return Q(choose(2*n,n)/(n+1),1);',['ix','choose']);
define('central_trinomial',`inline Q central_trinomial(const Q& x){
 if(x.b!=1)throw runtime_error("integer index required");if(x.a<0)return Q(0);
 int n=ix(x,0,1024);if(!n)return Q(1);Z p=1,c=1;
 for(long long i=2;i<=n;i++){Z next=((2*i-1)*c+3*(i-1)*p)/i;p=c;c=next;}return Q(c,1);
}`,['ix']);
builtin('fixed_points',2,`if(x.b!=1||y.b!=1||x.a<0||x.a>1000000000000LL||y.a < -1000000000000LL||y.a>1000000000000LL)
 throw runtime_error("fixed_points requires integers 0 <= n <= 10^12 and |k| <= 10^12");
 long long n=x.a.convert_to<long long>(),k=y.a.convert_to<long long>();
 if(k<0||k>n)return Q(0);long long m=n-k;
 if(m>1024)throw runtime_error("fixed_points exact requires n-k <= 1024");
 Z d=1;for(long long i=1;i<=m;++i){d*=i;d+=(i&1)?-1:1;}
 long long t=k<m?k:m;Z c=1;
 for(long long j=1;j<=t;++j){c*=n-t+j;c/=j;}
 return Q(Z(c*d),1);`);
builtin('eulerian',2,`if(x.b!=1||y.b!=1||x.a<0||x.a>1000000000000LL||y.a < -1000000000000LL||y.a>1000000000000LL)
 throw runtime_error("eulerian requires 0 <= n <= 10^12 and integer |k| <= 10^12");
 long long n=x.a.convert_to<long long>(),k=y.a.convert_to<long long>();
 if(!n)return Q(!k);if(k<0||k>=n)return Q(0);
 long long r=k<n-1-k?k:n-1-k;
 if(!r)return Q(1);if(n>4096||r>512)throw runtime_error("Eulerian exact requires n <= 4096 and reflected k <= 512");
 Z ans=0,c=1;for(long long j=0;j<=r;j++){Z pow=1,a=r+1-j;for(long long e=n;e;e>>=1,a*=a)if(e&1)pow*=a;
 if(j&1)ans-=c*pow;else ans+=c*pow;if(j<r){c*=n+1-j;c/=j+1;}}
 return Q(ans,1);`);
builtin('raney',3,`int p=ix(y,2,16),r=ix(s,1,64);
 if(x.b!=1||x.a < -1000000000000LL||x.a>1000000000000LL)throw runtime_error("Raney requires integer |n| <= 10^12");
 if(x.a<0)return Q(0);int n=ix(x,0,1024);long long m=(long long)p*n+r-1;
 Z c=1;for(int j=1;j<=n;j++){c*=m-n+j;c/=j;}
 return Q(Z(c-(p-1)*(c*n/(m-n+1))),1);`,['ix']);
builtin('narayana',2,`if(x.b!=1||y.b!=1||x.a<0||y.a<0||x.a>1000000000000LL||y.a>1000000000000LL)
 throw runtime_error("narayana requires integers 0 <= n,k <= 10^12");
 long long n=x.a.convert_to<long long>(),k=y.a.convert_to<long long>();
 if(!n)return Q(!k);if(!k||k>n)return Q(0);if(k==1||k==n)return Q(1);
 long long m=n-1,r=k-1,t=r<m-r?r:m-r;
 if(t>1024)throw runtime_error("narayana exact short edge exceeds 1024");
 Z c=1;for(long long j=1;j<=t;++j){c*=m-t+j;c/=j;}Z a=c*r/(m-r+1),b=c*(m-r)/(r+1);
 return Q(Z(c*c-a*b),1);`);
define('ordered_compositions',`inline Q ordered_compositions(const Q& x,std::initializer_list<Q> values){
 int n=ix(x,0,1024);bool seen[25]={};std::vector<int> parts;
 if(values.size()==0||values.size()>24)throw runtime_error("compositions requires 1..24 distinct parts");
 for(const Q& v:values){int p=ix(v,1,24);if(seen[p])throw runtime_error("duplicate composition part size");seen[p]=true;parts.push_back(p);}
 std::vector<Z> f(n+1);f[0]=1;for(int i=1;i<=n;i++)for(int p:parts)if(p<=i)f[i]+=f[i-p];return Q(f[n],1);
}`,['ix']);
define('weighted_binomial_square',`inline Q weighted_binomial_square(const Q& x,long long a,long long b){
 if(x.b!=1)throw runtime_error("integer index required");if(x.a<0)return Q(0);
 int n=ix(x,0,1024);if(!n)return Q(1);long long s=a+b;
 if(a==0||b==0){Z v=1,base=s;for(int e=n;e;e>>=1,base*=base)if(e&1)v*=base;return Q(v,1);}
 Z p=1,c=s;
 if(a==b){for(long long i=2;i<=n;i++){c*=(2*i-1)*s;c/=i;}return Q(c,1);}
 long long d=(a-b)*(a-b);
 for(long long i=2;i<=n;i++){Z next=((2*i-1)*s*c-(i-1)*d*p)/i;p=c;c=next;}return Q(c,1);
}`,['ix']);
builtin('franel',1,`int n=ix(x,0,1024);if(n==0)return Q(1);Z before=1,now=2;
for(long long k=1;k<n;++k){Z next=((7*k*(k+1)+2)*now+8*k*k*before)/((k+1)*(k+1));before=now;now=next;}return Q(now,1);`,['ix']);
builtin('factorial',1,'return Q(fact(ix(x,0,256)),1);',['ix','fact']);
builtin('_sigma_factorial_weight_prefix',1,'int n=ix(x,-512,512); if(n<0)return Q(0); return fn_factorial(x)*Q(n+1)-Q(1);',['ix','fn_factorial']);
builtin('doublefactorial',1,'Z r=1;for(int i=ix(x,-1,256);i>0;i-=2)r*=i;return Q(r,1);',['ix']);
builtin('lah',2,'int n=ix(x,0,256),k=ix(y,-256,256);if(n==0)return Q(k==0);if(k<=0||k>n)return Q(0);return Q(choose(n-1,k-1)*fact(n)/fact(k),1);',['ix','fact','choose']);
// Only columns 0..k are needed for a scalar query. Descending updates keep
// the entire previous DP row implicit, including its j=0 boundary.
for(const [name,cell] of Object.entries({
 stirling1:'left+row[j]*(i-1)',stirling1s:'left+row[j]*(1-i)',
 stirling2:'left+row[j]*j'
}))
 builtin(name,2,`int n=ix(x,0,256),k=ix(y,-256,256);if(k<0||k>n)return Q(0);
 vector<Z> row(k+1);row[0]=1;for(int i=1;i<=n;i++){for(int j=(i<k?i:k);j>=0;j--){
 Z left=j?row[j-1]:Z(0);row[j]=${cell};}}return Q(row[k],1);`,['ix']);
builtin('bell',1,`int n=ix(x,0,256);vector<Z> row(n+1);row[0]=1;
 for(int i=1;i<=n;i++){Z carry=row[i-1];for(int j=0;j<=i;j++){Z old=row[j];row[j]=carry;carry+=old;}}
 return Q(row[0],1);`,['ix']);
for(const [name,first,second,start,step] of [
 ['fibonacci',0,1,2,'p+q'],['lucas',2,1,2,'p+q'],
 ['derangement',1,0,2,'(p+q)*(i-1)'],['motzkin',1,1,2,'((2*i+1)*q+(3*i-3)*p)/(i+2)'],
 ['schroeder',1,2,2,'(3*(2*i-1)*q-(i-2)*p)/(i+1)']
])
 builtin(name,1,`int n=ix(x,0,256);Z p=${first},q=${second};
 if(n==0)return Q(p,1);for(int i=${start};i<=n;i++){Z t=${step};p=q;q=t;}return Q(q,1);`,['ix']);
builtin('partition',1,`int n=ix(x,0,256);vector<Z> dp(n+1);dp[0]=1;
 for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)dp[j]+=dp[j-i];return Q(dp[n],1);`,['ix']);
for(const name of ['bernoulli','euler'])
 builtin(name,1,`int n=ix(x,0,256);vector<Q> a(n+1);a[0]=Q(1);
 for(int i=1;i<=n;i++){ ${name==='euler'?'if(i&1)continue;':''}
 int top=${name==='euler'?'i':'i+1'};Z c=1;for(int j=0;j<i;j++){
 ${name==='euler'?'if(!(j&1))':''}a[i]=a[i]-Q(c,1)*a[j];c=c*(top-j)/(j+1);}
 ${name==='bernoulli'?'a[i]=a[i]/Q(top);':''}}return a[n];`,['ix']);
builtin('harmonic',1,'int n=ix(x,0,256);Q r;for(int j=1;j<=n;j++)r=r+Q(1,j);return r;',['ix']);
builtin('harmonic2',2,'int n=ix(x,0,256),k=ix(y,-256,256);Q r;for(int j=1;j<=n;j++)r=r+pw(Q(j),Q(-k));return r;',['ix','pw']);
builtin('totient',1,'int n=ix(x,1,256),r=0;for(int i=1;i<=n;i++)if(gz(i,n)==1)++r;return Q(r);',['ix']);
builtin('mobius',1,'int n=ix(x,1,256),r=1;for(int p=2;p<=n;p++)if(n%p==0){n/=p;r=-r;if(n%p==0)return Q(0);}return Q(r);',['ix']);
for(const name of ['divisors','divisorsum'])
 builtin(name,1,'int n=ix(x,1,256),r=0;for(int i=1;i<=n;i++)if(n%i==0)r+='+ (name==='divisors'?'1':'i')+';return Q(r);',['ix']);

function helpers(ids){
 const done=new Set(),lines=[];
 function visit(name){if(done.has(name))return;const def=defs.get(name);if(!def)throw Error('未対応の関数: '+name);
  done.add(name);def.deps.forEach(visit);lines.push(def.code);}
 for(const name of ids)visit(name);
 return lines.join('\n');
}
function literal(q){
 const a=String(q.a),b=String(q.b);
 if(b==='1'&&BigInt(a)>=-2147483647n&&BigInt(a)<=2147483647n)return 'Q('+a+')';
 return 'Q(Z("'+a+'"),Z("'+b+'"))';
}
function emit(a,needed,scope=new Map([['n','n']]),depth=0){
 const E=x=>emit(x,needed,scope,depth);
 if(a.name==='sum'||a.type==='bin'&&a.op==='*'&&(a.left.name==='sum'||a.right.name==='sum')){
  const B=root.SigmaBinomialRange||(typeof require==='function'?require('./sigma-binomial-range.js'):null),args=B?.fixedPoints?.sigmaArgs(a);
  if(args&&args.every(x=>x.type==='num'||scope.get(x.name)==='n')){
   const fn=catalog.get('fixed_points');needed.add(fn.name);return fn.name+'('+args.map(E).join(',')+')';
  }
 }
 if(a.type==='num')return literal(a.value);
 if(a.type==='var'){if(!scope.has(a.name))throw Error('未定義の変数: '+a.name);return scope.get(a.name);}
 if(a.type==='neg')return '(-'+E(a.x)+')';
 if(a.type==='bin'){
  if(a.op==='^'){needed.add('pw');return 'pw('+E(a.left)+','+E(a.right)+')';}
  if(!['+','-','*','/'].includes(a.op))throw Error('未対応の演算子: '+a.op);
  return '('+E(a.left)+a.op+E(a.right)+')';
 }
 if(a.type!=='call')throw Error('未対応の式です');
 if(a.name==='compositions'){needed.add('ordered_compositions');return 'ordered_compositions('+E(a.args[0])+',{'+a.args.slice(1).map(E).join(',')+'})';}
 if(a.name==='sum'||a.name==='prod'){
  const A=root.SigmaEulerianCoefficients||(typeof require==='function'?require('./sigma-eulerian-coefficients.js'):null),desc=A?.sumArgs(a);
  if(desc&&desc.every(x=>x.type==='num'||scope.get(x.name)==='n')){
   const fn=catalog.get('eulerian');needed.add(fn.name);return fn.name+'('+desc.map(E).join(',')+')';
  }
  const T=root.SigmaCentralTrinomial||(typeof require==='function'?require('./sigma-central-trinomial.js'):null);
  const tn=T?.match(a);if(tn){needed.add('central_trinomial');return 'central_trinomial('+E(tn)+')';}
  const W=root.SigmaWeightedSquares||(typeof require==='function'?require('./sigma-weighted-squares.js'):null),w=W?.match(a);
  if(w){needed.add('weighted_binomial_square');return 'weighted_binomial_square('+E(a.args[3])+','+w[0]+','+w[1]+')';}
  needed.add('range');const [body,v,lo,hi]=a.args,b='bound'+depth;
  return 'range('+String(a.name==='prod')+','+E(lo)+','+E(hi)+',[&](Q '+b+'){return '+
    emit(body,needed,new Map(scope).set(v.name,b),depth+1)+';})';
 }
 const fn=catalog.get(a.name);if(!fn||fn.arity!==a.args.length)throw Error('厳密モードでは未対応の関数: '+a.name);
 needed.add(fn.name);return fn.name+'('+a.args.map(E).join(',')+')';
}
// Embed only the initial window after which the recurrence exactly reproduces
// every supplied term. A vanishing leading coefficient or a disagreement
// keeps the observed value (and its prefix), even for a guessed recurrence.
function recurrenceSeeds(seq,g,start){
 const r=g.order;if(r<=0||seq.length<=r||seq.length*r*(g.degree+1)>20000)return seq;
 const abs=x=>x<0n?-x:x;
 function gcd(a,b){a=abs(a);b=abs(b);while(b)[a,b]=[b,a%b];return a;}
 function lcm(a,b){return a/gcd(a,b)*b;}
 let denomin=1n;
 for(const p of g.p)for(const v of p)denomin=lcm(denomin,BigInt(v.b));
 const polynomials=g.p.map(p=>p.map(v=>BigInt(v.a)*(denomin/BigInt(v.b))));
 let keep=r;
 for(let i=0;i+r<seq.length;i++){
  const t=BigInt(start+i),a=seq.slice(i,i+r+1);
  const coeff=polynomials.map(p=>p.reduceRight((x,c)=>x*t+c,0n));
  if(coeff[r]===0n){keep=i+r+1;continue;}
  let d=1n;for(const v of a)d=lcm(d,BigInt(v.b));
  if(a.reduce((z,v,j)=>z+coeff[j]*BigInt(v.a)*(d/BigInt(v.b)),0n)!==0n)keep=i+r+1;
 }
 return seq.slice(0,keep);
}
// A sampled recurrence starts from its fitted seed index; it does not
// compute any earlier indices. Keep the exact iteration budget relative
// to that start, and keep the existing absolute limit for formula mode.
function exactRecurrenceEnd(result){return (result.mode==='samples'?result.start:0)+10000;}
// Only claim a pole we can prove exactly and which is not embedded in
// the original observations. A singular observed step is already seeded.
function exactRecurrencePole(result){
 const g=result.g,lead=g?.p[g.order];
 if(lead?.length!==2||lead[1].zero())return null;
 const root=lead[0].neg().div(lead[1]);
 if(root.b!==1n)return null;
 const n=root.a+BigInt(g.order);
 const first=BigInt(result.start+result.seq.length);
 return n>=first&&n<=BigInt(exactRecurrenceEnd(result))?n:null;
}
function generateRecurrence(result){
 if(!result.g)throw Error('漸化式がありません');let g=result.g,start=result.start,end=exactRecurrenceEnd(result);
 let source='// C++17, exact rational recurrence; requires Boost headers.\n// '+(g.proven?'Certified from known recurrences.':'WARNING: GUESSED — NOT MATHEMATICALLY PROVEN.')+'\n// Initial terms are embedded; no function-name dispatcher.\n// Index domain: '+start+' <= N <= '+end+'.\n'+'#include <vector>\n'+basic;
 source+='\nQ coefficient(int N){if(N<'+start+'||N>'+end+')throw runtime_error("N out of range");static const vector<Q> initial={'+recurrenceSeeds(result.seq,g,start).map(literal).join(',')+'};static const vector<vector<Q>> p={'+g.p.map(p=>'{'+p.map(literal).join(',')+'}').join(',')+'};if(N-'+start+'<(int)initial.size())return initial[N-'+start+'];static thread_local vector<Q> a=initial;for(int t='+start+'+(int)a.size();t<=N;t++){vector<Q> c;for(auto& poly:p){Q v;for(int j=(int)poly.size()-1;j>=0;j--)v=v*Q(t-'+g.order+')+poly[j];c.push_back(v);}if(c.back().iszero())throw runtime_error("unresolved recurrence singularity");Q s;for(int j=0;j<'+g.order+';j++)s=s+c[j]*a[t-'+g.order+'+j-'+start+'];a.push_back(-s/c.back());}return a[N-'+start+'];}\n';
 source+='int main(){try{int N;if(!(cin>>N)||N<'+start+'||N>'+end+')throw runtime_error("N out of range");for(int n='+start+';n<=N;n++)cout<<n<<" "<<coefficient(n).str()<<"\\n";}catch(const exception& e){cerr<<e.what()<<"\\n";return 1;}}\n';return source;
}
function build(result,mode,compact){
 if(mode==='recurrence')return generateRecurrence(result);
 if(mode!=='direct')throw Error('未対応の厳密モード: '+mode);
 const needed=new Set(),expression=emit(result.simple,needed),support=helpers(compact?needed:defs.keys());
 let source='// C++17 | exact rational arithmetic | Boost headers required\n';
 if(support.includes('vector<'))source+='#include <vector>\n';
 if(support.includes('initializer_list<'))source+='#include <initializer_list>\n';
 source+=basic+support+'\nQ direct(Q n){return '+expression+';}\n';
 return source+'int main(){try{int N;if(!(cin>>N)||N<'+result.start+'||N>256)throw runtime_error("N out of range");for(int n='+result.start+';n<=N;n++)cout<<n<<" "<<direct(Q(n)).str()<<"\\n";}catch(const exception& e){cerr<<e.what()<<"\\n";return 1;}}\n';
}
// generate keeps the full helper catalog for callers that assemble many
// expressions into one translation unit; the website uses generateCompact.
const generate=(result,mode='direct')=>build(result,mode,false);
const generateCompact=(result,mode='direct')=>build(result,mode,true);
root.SigmaCPP={generate,generateCompact,exactRecurrenceEnd,exactRecurrencePole};if(typeof module!=='undefined')module.exports=root.SigmaCPP;
})(typeof globalThis!=='undefined'?globalThis:this);
