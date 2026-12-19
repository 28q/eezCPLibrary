(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const M=BigInt(O.MOD), LIMIT=1000000000000n, DEGREE=8, STRIDE=64;
const ID='binomial-progression';
const q=E.q, num=x=>({type:'num',value:q(x)}), bin=(op,left,right)=>({type:'bin',op,left,right});
const is=(a,name)=>a?.type==='call'&&a.name===name;
const same=(a,b)=>E.format(a)===E.format(b);
const integer=(a,n)=>a?.type==='num'&&a.value.eq(n);
const validName=k=>!Object.hasOwn(Object.prototype,k)&&k!=='prototype';
const variable=(a,k)=>a?.type==='var'&&a.name===k;
const natural=(a,k,limit=LIMIT)=>a.type==='var'?a.name!==k&&validName(a.name):
 a.type==='num'&&a.value.b===1n&&a.value.a>=0n&&a.value.a<=limit;
const factors=a=>a.type==='neg'?[num(-1),...factors(a.x)]:
 a.type==='bin'&&a.op==='*'?[...factors(a.left),...factors(a.right)]:[a];

function safeWeight(a,k) {
 if(a.type==='var')return a.name===k;
 if(a.type==='num')return a.value.b%M!==0n;
 if(a.type==='neg')return safeWeight(a.x,k);
 if(a.type!=='bin'||!safeWeight(a.left,k))return false;
 if(a.op==='/')return a.right.type==='num'&&a.right.value.a%M!==0n&&a.right.value.b%M!==0n;
 if(a.op==='^')return a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=BigInt(DEGREE);
 return ['+','-','*'].includes(a.op)&&safeWeight(a.right,k);
}

function match(ast){
 if(!is(ast,'sum'))return null;
 const [body,index,lo,hi]=ast.args,k=index.name;
 if(!validName(k)||!integer(lo,0))return null;
 let pick=null,base=null,weight=num(1);
 for(const f of factors(body)) {
  if(is(f,'binomial')){
   if(pick)return null;
   pick=f;
  } else if(f.type==='bin'&&f.op==='^'&&variable(f.right,k)&&!O.free(f.left,k)) {
   if(base)return null;
   if(f.left.type==='var'&&validName(f.left.name))base=f.left;
   else {
    if(!safeWeight(f.left,k)||E.freeVariables(f.left).length)return null;
    const c=O.polynomial(f.left);
    if(!c||c.length!==1||c[0].b%M===0n||c[0].b>LIMIT||c[0].a < -LIMIT||c[0].a>LIMIT)return null;
    base={type:'num',value:c[0]};
   }
  } else {
   if(!safeWeight(f,k))return null;
   weight=bin('*',weight,f);
  }
 }
 if(!pick)return null;
 const [n,arg]=pick.args;
 if(!natural(n,k))return null;
 function scale(a) {
  if(a.type!=='bin'||a.op!=='*')return null;
  if(variable(a.left,k))a=a.right;
  else if(variable(a.right,k))a=a.left;
  else return null;
  if(a.type!=='num'||a.value.b!==1n||a.value.a<2n||a.value.a>BigInt(STRIDE))return null;
  return a.value.a;
 }
 let stride=scale(arg),r=num(0);
 if(!stride&&arg.type==='bin'&&arg.op==='+'){
  stride=scale(arg.left);r=arg.right;
  if(!stride){stride=scale(arg.right);r=arg.left;}
 }
 if(!stride||!natural(r,k,stride-1n))return null;
 // Since 0<=r<s, k<0 is outside the binomial support. For k>=0,
 // k>floor((n-r)/s) is also outside. Only complete intervals qualify.
 const exactUpper=bin('/',integer(r,0)?n:bin('-',n,r),num(stride));
 if(!same(hi,n)&&!(is(hi,'floor')&&
   (same(hi.args[0],exactUpper)||integer(r,0)&&same(hi.args[0],bin('/',bin('-',n,r),num(stride))))))return null;
 const coeff=O.polynomial(O.substitute(weight,k,{type:'var',name:'n'}));
 if(!coeff||coeff.length>DEGREE+1||coeff.some(c=>c.b%M===0n))return null;
 return {id:ID, name:'サイズの剰余を指定した二項和 → 巡回多項式',proven:true,n,r,base:base||num(1),coeff,stride:Number(stride),
  cost:'入力 (N,a) が同じ行はべき乗を共有。1組につき O(s² log(N+2) + ds)、近い N への更新は O(s·差+ds)。各行 O(d²+1)、整列 O(Q log Q)。追加メモリ O((d+1)s+Q)。d は重みの次数。',
  condition:'Σ P(k)a^k C(N,sk+r)。固定整数 2 ≤ s ≤ 64、0 ≤ r < s、0 ≤ N ≤ 10¹²、P は8次以下。a は入力の非負整数か、分母が法で非零の固定有理数。初項 k=0 から全ての非零項を含む。画面の厳密値は N ≤ 2048（a=0 なら N ≤ 10¹²）、結果は4万bitまで。',
  definition:'条件 |X|≡r (mod s) を満たす部分集合 X に、k=(|X|−r)/s の重み P(k)a^k を掛けて合計します。出力するC++は法 998244353。',
  derivation:'x^s=a として (1+x)^N の x^r の係数を取ると、C(N,sk+r)a^k が集まります。P((j−r)/s) を C(j,h) の基底に展開し、C(j,h)C(N,j)=C(N,h)C(N−h,j−h) を使います。'};
}

function evalAt(plan,env) {
 const read=a=>a.type==='num'?a.value:q(env[a.name]);
 const N=read(plan.n).a,r=read(plan.r).a,s=BigInt(plan.stride),a=read(plan.base);
 if(r<0n||r>=s)throw Error('剰余 r は 0 ≤ r < '+s+' が必要です');
 if(r>N)return q(0);
 if(a.zero()){
  let c=1n;
  for(let j=1n;j<=r;++j)c=c*(N-j+1n)/j;
  return plan.coeff[0].mul(c);
 }
 if(N>2048n)throw Error('画面の厳密値は N ≤ 2048 までです。大きな入力は生成C++で法 998244353 の値を求めてください');
 // Independent exact display path: stream the row using adjacent ratios,
 // and accumulate only progression terms. No intermediate BigInt row.
 let c=1n,k=0n,aPower=q(1),result=q(0);
 for(let j=0n;j<=N;++j) {
  if(j===r+s*k){
   const w=plan.coeff.reduceRight((u,v)=>u.mul(k).add(v),q(0));
   result=result.add(w.mul(c).mul(aPower));
   if(j+s>N)break;
   ++k;aPower=aPower.mul(a);
  }
  c=c*(N-j)/(j+1n);
 }
 return result;
}

const defs=String.raw`
template<int S,int R=1> struct BpStorage {
 mint value[S][R];
 auto& operator[](int i){return value[i];}
 const auto& operator[](int i)const{return value[i];}
};
template<int S> struct BpPoly {
 mint value[S];
 mint& operator[](int i){return value[i];}
 const mint& operator[](int i)const{return value[i];}
};
template<int S>
BpPoly<S> bp_square(const BpPoly<S>& p,int size,mint base){
 // Fold coefficients once per output rather than reducing every product.
 // S<=64, so 128 bits suffice for the unreduced sum.
 __uint128_t convolution[2*S-1]={};
 for(int i=0;i<size;++i)if(p[i].v){
  const uint64_t v=p[i].v;
  convolution[2*i]+=v*v;
  for(int j=0;j<i;++j)if(p[j].v)convolution[i+j]+=2*v*p[j].v;
 }
 BpPoly<S> out{};
 for(int i=0;i<S;++i){
  out[i]=mint((uint64_t)(convolution[i]%MOD));
  if(i<S-1&&base.v)out[i]+=base*mint((uint64_t)(convolution[i+S]%MOD));
 }
 return out;
}
template<int S>
void bp_times_linear(BpPoly<S>& p,mint base){
 // Multiply by 1+x in R[x]/(x^S-base).
 const mint wrap=p[S-1]*base;
 for(int i=S-1;i>0;--i)p[i]+=p[i-1];
 p[0]+=wrap;
}
template<int S>
BpPoly<S> bp_power(long long n,mint base){
 BpPoly<S> p{};p[0]=1;
 int size=1;bool started=false;
 for(int i=39;i>=0;--i){
  if(!started&&!(n>>i&1))continue;
  if(started){
   p=bp_square<S>(p,size,base);
   size=min(S,2*size-1);
  }
  started=true;
  if(n>>i&1){bp_times_linear<S>(p,base);size=min(S,size+1);}
 }
 return p;
}
template<int S,int D>
BpStorage<D+1,S> bp_moment_table(long long n,mint base,const mint* small_inv,BpPoly<S> p){
 BpStorage<D+1,S> rows{};
 const int e=(int)min<long long>(n,D);
 mint choose[D+1];choose[0]=1;
 for(int h=1;h<=e;++h)choose[h]=choose[h-1]*mint(n-h+1)*small_inv[h];
 for(int h=e;h>=0;--h){
  // [x^r] x^h (1+x)^(n-h) mod x^S-base.
  mint shift=choose[h]*base.pow(h/S);
  int off=h%S;
  for(int i=0;i<S;++i){
   int j=i+off;
   rows[h][j<S?j:j-S]=p[i]*(j<S?shift:shift*base);
  }
  bp_times_linear<S>(p,base);
 }
 return rows;
}
template<int S,int D>
BpStorage<D+1,S> bp_moment_table(long long n,mint base,const mint* small_inv){
 return bp_moment_table<S,D>(n,base,small_inv,bp_power<S>(max(0LL,n-D),base));
}
`;

function cpp(p,{integer,bindings,lit}){
 const d=p.coeff.length-1,weight=p.coeff.map(lit).join(',');
 const inverse=Array.from({length:Math.max(d,p.stride-1)+1},(_,i)=>i?lit(q(1).div(i)):'0').join(',');
 const base=p.base.type==='num'?lit(p.base.value):integer(p.base),invStride=lit(q(1).div(p.stride));
 const order=p.base.type==='num'?'u.n<v.n':'u.a.v==v.a.v?u.n<v.n:u.a.v<v.a.v';
 const body='constexpr int S='+p.stride+', D='+d+';'+
  'const mint weight[D+1]={'+weight+'}, inv['+(Math.max(d,p.stride-1)+1)+']={'+inverse+'};'+
  'struct Work {long long n; int r,id; mint a;};vector<Work> work;work.reserve(qs.size());bool advance_possible=false;'+
  'for(auto q:qs){'+bindings+'long long N=checked_nonnegative('+integer(p.n)+');long long R=checked_nonnegative('+integer(p.r)+');'+
  'if(R>=S)throw runtime_error("binomial progression requires 0 <= r < stride");if(R>N)continue;mint A((long long)('+base+'));'+
  // If a=0 (including a divisible by MOD), only k=0 is relevant.
  'if(!A.v){mint result=weight[0];for(int j=1;j<=R;++j)result*=mint(N-j+1)*inv[j];answer[q.id]=result;continue;}'+
  'advance_possible|=N>=128+D;work.push_back({N,(int)R,q.id,A});}'+
  'if(advance_possible)sort(work.begin(),work.end(),[](const Work& u,const Work& v){return '+order+';});'+
  'else sort(work.begin(),work.end(),[](const Work& u,const Work& v){return u.n==v.n?u.a.v<v.a.v:u.n<v.n;});'+String.raw`
long long old_n=-1,previous_exponent=-1;mint old_a=0;BpStorage<D+1,S> rows{};BpPoly<S> power{};
for(auto v:work){
 if(v.n!=old_n||v.a.v!=old_a.v){
  const long long exponent=max(0LL,v.n-D),gap=exponent-previous_exponent;
  // Within one base group the same cyclic ring is used. The moment
  // builder takes this power by value, leaving it valid for later N.
  if(exponent<128){
   rows=bp_moment_table<S,D>(v.n,v.a,inv);
   previous_exponent=-1;
  }else{
   if(v.a.v==old_a.v&&0<=gap&&gap<=8){
    for(long long j=0;j<gap;++j)bp_times_linear<S>(power,v.a);
   }else power=bp_power<S>(exponent,v.a);
   rows=bp_moment_table<S,D>(v.n,v.a,inv,power);
   previous_exponent=exponent;
  }
  old_n=v.n;old_a=v.a;
 }
`+
  'mint values[D+1],ans=0;for(int i=0;i<=D;++i){mint x=mint(i-v.r)*mint('+invStride+');'+
  'mint value=0;for(int j=D;j>=0;--j)value=value*x+weight[j];values[i]=value;}'+
  'for(int h=0;h<=D;++h){ans+=values[0]*rows[h][v.r];for(int j=0;j<D-h;++j)values[j]=values[j+1]-values[j];}'+
  'answer[v.id]=ans;}';
 return {defs,body};
}
const api={ID,match,evalAt,cpp};
root.SigmaBinomialProgression=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
