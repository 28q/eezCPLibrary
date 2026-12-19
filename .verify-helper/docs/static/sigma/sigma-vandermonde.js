(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q, num=x=>({type:'num',value:q(x)}), bin=(op,left,right)=>({type:'bin',op,left,right});
const is=(t,f)=>t?.type==='call'&&t.name===f;
const same=(a,b)=>E.format(a)===E.format(b), integer=(a,n)=>a?.type==='num'&&a.value.eq(n);
const ID='weighted-vandermonde', keyBad=n=>Object.hasOwn(Object.prototype,n)||n==='prototype';
const FLIMIT=8, P=998244353n;
const factors=a=>a.type==='bin'&&a.op==='*'?[...factors(a.left),...factors(a.right)]:a.type==='neg'?[num(-1),...factors(a.x)]:[a];
const natural=(a,k)=>a.type==='var'?a.name!==k&&!keyBad(a.name):
 a.type==='num'&&a.value.b===1n&&a.value.a>=0n&&a.value.a<=1000000000000n;
function weightShape(a,k){
 if(a.type==='var')return a.name===k;
 if(a.type==='num')return a.value.b%P!==0n;
 if(a.type==='neg')return weightShape(a.x,k);
 if(a.type!=='bin'||!weightShape(a.left,k))return false;
 if(a.op==='/')return a.right.type==='num'&&!a.right.value.zero()&&a.right.value.a%P!==0n&&a.right.value.b%P!==0n;
 if(a.op==='^')return a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=BigInt(FLIMIT);
 return ['+','-','*'].includes(a.op)&&weightShape(a.right,k);
}
function match(ast){
 if(!is(ast,'sum'))return null;
 const [body,kv,lo,hi]=ast.args,k=kv.name;if(keyBad(k))return null;
 const w=[],bs=[];
 for(const f of factors(body)){
  if(is(f,'binomial'))bs.push(f);
  else if(f.type==='bin'&&f.op==='^'&&integer(f.right,2)&&is(f.left,'binomial'))bs.push(f.left,f.left);
  else w.push(f);
 }
 if(bs.length!==2||!w.length||!w.every(t=>weightShape(t,k)))return null;
 if(!bs.every(b=>natural(b.args[0],k)))return null;
 if(!same(bs[0].args[1],kv))bs.reverse();
 if(!same(bs[0].args[1],kv))return null;
 const n=bs[0].args[0],m=bs[1].args[0],other=bs[1].args[1];
 let r;
 if(same(other,kv))r=m; // C(m,k)=C(m,m-k) for m>=0.
 else if(other.type==='bin'&&other.op==='-'&&natural(other.left,k)&&same(other.right,kv))r=other.left;
 else return null;
 // The support of the summand lies in [max(0,r-m),min(n,r)].
 // Deliberately reject intervals that could drop a nonzero summand.
 const pair=(a,f,l,h)=>is(a,f)&&((same(a.args[0],l)&&same(a.args[1],h))||(same(a.args[1],l)&&same(a.args[0],h)));
 const reach=bin('-',r,m);
 if(!(integer(lo,0)||same(lo,reach)||pair(lo,'max',num(0),reach)))return null;
 if(!(same(hi,n)||same(hi,r)||pair(hi,'min',n,r)))return null;
 const poly=O.polynomial(O.substitute(w.reduce((a,b)=>bin('*',a,b)),k,{type:'var',name:'n'}));
 if(!poly||poly.length<2||poly.length>FLIMIT+1||poly.some(c=>c.b%P===0n))return null;
 // Discrete Newton coefficients: [k]_j has forward difference j! at zero.
 let vals=poly.map((_,i)=>poly.reduceRight((x,c)=>x.mul(i).add(c),q(0)));
 let fac=1n;const coeff=[];
 for(let j=0;vals.length;j++) {
  if(j)fac*=BigInt(j);
  coeff.push(vals[0].div(fac));
  vals=vals.slice(1).map((v,i)=>v.sub(vals[i]));
 }
 return {id:ID,n,m,r,coeff,proven:true,name:'重み付き Vandermonde 畳み込み',
  derivation:'P(k)=Σ cⱼ(k)ⱼ と展開し、(k)ⱼ C(n,k)=(n)ⱼ C(n−j,k−j) の後に Vandermonde を適用します。',
  definition:'Σ P(k)C(n,k)C(m,r−k) = Σ cⱼ(n)ⱼ C(n+m−j,r−j)。下側添字が範囲外の項は 0。',
  cost:'次数 d≤8。階乗表を使う行は前処理 O(U)、各クエリ O(d)。表を使わない行は Lucas の各桁の短い辺を積で計算し、長い積を求めた後は分母が非零の範囲で隣接項の比を使います。',
  condition:'n,m,r は非負整数（各10¹²以下）。全ての非零項を含む区間のみ。階乗表 U<2²¹。表外の積は1呼び出し合計400万項まで。画面は二項係数の短い辺1024以下、結果4万bitまで。'};
}
function evalAt(p,env){
 const arg=a=>a.type==='num'?a.value.a:BigInt(env[a.name]);
 const n=arg(p.n),m=arg(p.m),r=arg(p.r),u=n+m;
 if(r>u)return q(0);
 const s=r<u-r?r:u-r;
 if(s>1024n)throw Error('画面の厳密二項係数は短い辺1024以下です。生成C++の上限は計算法を参照してください');
 let c=1n;
 for(let i=1n;i<=s;i++)c=c*(u-s+i)/i;
 let fall=1n,result=q(0);
 for(let j=0;j<p.coeff.length;j++){
  const t=BigInt(j); if(t>n||t>r)break;
  if(!p.coeff[j].zero())result=result.add(p.coeff[j].mul(fall*c));
  if(t===u)break;
  fall*=n-t;c=c*(r-t)/(u-t);
 }
 return result;
}
const chooseDefs=String.raw`
long long vdm_cost(long long n,long long k) {
 if(k<0||k>n)return 0;
 long long work=0;
 while(k){int a=n%MOD,b=k%MOD;if(b>a)return 0;work+=min(b,a-b);k/=MOD;n/=MOD;}
 return work;
}
mint vdm_sparse_choose(long long n,long long k,long long& left){
 if(k<0||k>n)return 0;
 int a[2]={int(n%MOD),int(n/MOD)},b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 mint numerator=1,denominator=1;
 for(int i=0;i<2;i++){
  int t=min(b[i],a[i]-b[i]);
  if(t>left)throw runtime_error("Vandermonde: sparse product exceeds 4000000 terms");
  left-=t;
  for(int h=1;h<=t;h++){numerator*=a[i]-t+h;denominator*=h;}
 }
 return numerator/denominator;
}
`;
const defs=chooseDefs+String.raw`
constexpr int VDM_REUSE_FLOOR=32;
struct VdmSparseChain {
 int previous=-1;
 bool reuse=false;
 mint value=0;
 mint choose(long long n,long long k,int j,long long& left){
  const int gap=j-previous;
  // n C(n-1,k-1)=k C(n,k), valid as a ratio only across nonzero
  // denominators. At a Lucas digit boundary restart with the sparse product.
  if(previous>=0 && n%MOD+gap<MOD){
   previous=j;
   if(!value.v||(k+gap)%MOD<gap)return value=0;
   if(reuse){
    if(gap>left)throw runtime_error("Vandermonde: sparse product exceeds 4000000 terms");
    left-=gap;
    mint num=1,den=1;
    for(int h=1;h<=gap;++h){num*=mint(k+h);den*=mint(n+h);}
    return value=value*num/den;
   }
  }
  previous=j;
  const long long before=left;
  value=vdm_sparse_choose(n,k,left);
  // At most eight shifts remain. With a nonzero result in this digit
  // block, a later short side falls by at most eight, so reuse can't
  // charge more terms than the independent product it replaces.
  reuse=before-left>=VDM_REUSE_FLOOR;
  return value;
 }
};
`;
function cpp(p,{integer,bindings,lit}){
 const co=p.coeff.map(lit);
 const coords='long long N=(long long)('+integer(p.n)+'),M=(long long)('+integer(p.m)+'),S=(long long)('+integer(p.r)+'),U=N+M;';
 // Grow a shared table only if the estimated short products justify its setup.
 // Splitting at MOD digits avoids inversions of zero, including when a moment crosses MOD.
 let body='const mint coeff[]={'+co.map(c=>'mint('+c+')').join(',')+'};constexpr int D='+co.length+';long long small_max=0,sparse_work=0,remaining=4000000;'+
  'for(auto q:qs){'+bindings+coords+'if(S>U||U>=(1LL<<21))continue;small_max=max(small_max,U);if(sparse_work<(1LL<<21))for(int j=0;j<D&&j<=N&&j<=S;++j)if(coeff[j].v)sparse_work+=vdm_cost(U-j,S-j);}\n'+
  'Comb comb;const bool dense=small_max>0 && sparse_work>=max(1LL,small_max/3);if(dense)comb.ensure(small_max);\n'+
  'for(auto q:qs){'+bindings+coords+'if(S>U)continue;'+String.raw`
const auto emit=[&](const auto& choose){
 mint ans=0,fall=1;
 for(int j=0;j<D&&j<=N&&j<=S&&fall.v;++j){
  if(coeff[j].v)ans+=coeff[j]*fall*choose(U-j,S-j,j);
  fall*=mint(N-j);
 }
 answer[q.id]=ans;
};
if(dense&&U<=small_max)emit([&](long long n,long long k,int){return comb.choose(n,k);});
// The sum of digit short sides never exceeds the integer short side.
else if(min(S,U-S)<VDM_REUSE_FLOOR)emit([&](long long n,long long k,int){return vdm_sparse_choose(n,k,remaining);});
else{
 VdmSparseChain chain;
 emit([&](long long n,long long k,int j){return chain.choose(n,k,j,remaining);});
}
`+'}';
 return {defs,body};
}
// Unlike fixed-top Vandermonde, both of these upper indices vary with k.
// First form: choose the (r+1)-st item of an (r+s+1)-subset as the pivot.
// Second form: join weak compositions of k-L and R-k with r+1 and s+1 parts.
const REVERSE_ID='reversed-top-binomial-convolution',LIMIT=1000000000000n;
function reverseInt(a){
 if(a.type==='num')return a.value.b===1n&&a.value.a>=-LIMIT&&a.value.a<=LIMIT;
 if(a.type==='var')return !keyBad(a.name);
 if(a.type==='neg')return reverseInt(a.x);
 return a.type==='bin'&&['+','-','*'].includes(a.op)&&reverseInt(a.left)&&reverseInt(a.right);
}
function reverseMatch(ast){
 if(!is(ast,'sum')||ast.args.length!==4)return null;
 const [body,k,L,R]=ast.args;
 if(k.type!=='var'||keyBad(k.name)||body.type!=='bin'||body.op!=='*'||
    !is(body.left,'binomial')||!is(body.right,'binomial'))return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k.name)||vars.some(keyBad))return null;
 function form(a,nonnegative=false){
  if(!reverseInt(a)||O.free(a,k.name))return null;
  const p=O.multivariate(a,vars);
  if(!p||p.some(t=>t.coefficient.b!==1n||t.coefficient.a < -LIMIT||t.coefficient.a > LIMIT||
      Object.values(t.powers).reduce((a,b)=>a+b,0)>1))return null;
  if(nonnegative&&p.length===1&&!Object.keys(p[0].powers).length&&p[0].coefficient.a<0n)return null;
  return p;
 }
 const endpoints=[form(L),form(R)];
 if(endpoints.some(t=>!t))return null;
 const [ka,kr]=body.left.args,[kb,ks]=body.right.args;
 const supports=[form(kr,true),form(ks,true)];
 if(supports.some(t=>!t)||!reverseInt(ka)||!reverseInt(kb))return null;
 const equal=(x,y)=>O.multivariate(bin('-',x,y),[...vars,k.name])?.length===0;
 const left=bin('-',k,L),right=bin('-',R,k);
 for(const swap of [false,true]){
  const [ta,tb,ra,rb]=swap?[kb,ka,ks,kr]:[ka,kb,kr,ks];
  const weak=equal(ta,bin('+',left,ra))&&equal(tb,bin('+',right,rb));
  if(!(weak||equal(ta,left)&&equal(tb,right)))continue;
  return {id:REVERSE_ID,endpoints,supports,weak,proven:true,
   name:weak?'2つの弱組成の畳み込み → 仕切りの数え上げ':'2つの二項係数の畳み込み → 選択集合の境界点',
   cost:'階乗表を使う行は前処理 O(U)、各クエリ O(1)。表を使わない行は各クエリ O(1+W)、W は Lucas の各桁で掛ける項数。入力一次式の評価コストは別。追加メモリは表 O(U)、表なし O(1)。',
   condition:'L,R,r,s は絶対値10¹²以下の整数一次式。L>R は0で r,s を評価しない。それ以外では r,s≥0。階乗表 U<2²¹。C++ は法998244353、表外の積は1呼出し合計400万項まで。画面の厳密値は二項係数の短い側1024以下。',
   definition:weak?'区間 k∈[L,R] で、C(k−L+r,r)C(R−k+s,s) を合計する。':'区間 k∈[L,R] で、C(k−L,r)C(R−k,s) を合計する。',
   derivation:weak?'k−L を r+1 個、R−k を s+1 個の非負整数へ分け、連結した弱組成を数える。仕切りの数え上げより C(R−L+r+s+1,r+s+1)。':'区間 [L,R] から r+s+1 個を選び、昇順で r+1 番目の位置を k とする。k より左から r 個、右から s 個を選ぶため、和は C(R−L+1,r+s+1)。'};
 }
 return null;
}
function reverseEval(plan,env){
 const read=terms=>{
  const x=terms.reduce((acc,t)=>acc+t.coefficient.a*Object.keys(t.powers).reduce((v,k)=>v*BigInt(env[k]),1n),0n);
  if(x < -LIMIT||x>LIMIT)throw Error('二項畳み込みの各引数の絶対値は10¹²以下です');
  return x;
 };
 const [L,R]=plan.endpoints.map(read);
 if(L>R)return q(0);
 const [r,s]=plan.supports.map(read);
 if(r<0n||s<0n)throw Error('二項畳み込みでは r,s は非負整数が必要です');
 const k=r+s+1n,n=R-L+(plan.weak?k:1n);
 if(k>n)return q(0);
 const side=k<n-k?k:n-k;
 if(side>1024n)throw Error('画面の厳密二項係数は短い辺1024以下です。生成C++の上限は計算法を参照してください');
 let x=1n;
 for(let i=1n;i<=side;i++)x=x*(n-side+i)/i;
 return q(x);
}
function reverseCpp(plan,{field,bindings}){
 const expr=terms=>'checked_signed('+(
  terms.map(t=>'__int128('+t.coefficient.a+'LL)'+Object.keys(t.powers).map(k=>'*'+field(k)).join('')).join('+')||'0')+')';
 const [L,R]=plan.endpoints.map(expr),[r,s]=plan.supports.map(expr);
 const body=String.raw`
const auto size_args=[&](Query q)->pair<long long,long long>{
 ${bindings}
 const long long L=${L},R=${R};
 if(L>R)return {0,1};
 const long long r=${r},s=${s};
 if(r<0||s<0)throw runtime_error("reversed-top binomial convolution requires nonnegative r and s");
 // Each individual argument is bounded by 10^12; hence n <= 4*10^12+1 and k < MOD^2.
 const long long k=r+s+1,n=R-L+${plan.weak?'k':'1'};
 return {n,k};
};
long long upto=0,estimated=0,budget=4000000;
for(auto q:qs){
 const auto [n,k]=size_args(q);
 if(k>n||n>=(1LL<<21))continue;
 upto=max(upto,n);if(estimated<(1LL<<21))estimated+=vdm_cost(n,k);
}
Comb comb;const bool dense=upto>0&&estimated>=max(1LL,upto/3);
if(dense)comb.ensure(upto);
for(auto q:qs){
 const auto [n,k]=size_args(q);
 if(k>n)continue;
 answer[q.id]=dense&&n<=upto?comb.choose(n,k):vdm_sparse_choose(n,k,budget);
}
`;
 return {defs:chooseDefs,body};
}
const reverse={ID:REVERSE_ID,match:reverseMatch,evalAt:reverseEval,cpp:reverseCpp};
const api={ID,match,evalAt,cpp,reverse};root.SigmaVandermonde=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
