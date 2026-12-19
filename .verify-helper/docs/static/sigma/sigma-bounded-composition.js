(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const ID='bounded-composition', PREFIX_ID='bounded-composition-prefix', LIMIT=1000000000000n;
const num=x=>({type:'num',value:E.q(x)}), bin=(op,left,right)=>({type:'bin',op,left,right});
const same=(a,b)=>E.format(a)===E.format(b), is=(a,f)=>a?.type==='call'&&a.name===f;
const integer=(a,n)=>a?.type==='num'&&a.value.eq(n);
const validName=k=>!Object.hasOwn(Object.prototype,k)&&k!=='prototype';
const numeric=(a,k)=>a.type==='num'?a.value.b===1n&&a.value.a>=0n&&a.value.a<=LIMIT:
 a.type==='var'&&a.name!==k&&validName(a.name);
const flat=a=>a.type==='bin'&&a.op==='*'?[...flat(a.left),...flat(a.right)]:[a];
function polynomial(a){
 function safe(a){
  if(a.type==='num')return a.value.b===1n&&a.value.a>=-LIMIT&&a.value.a<=LIMIT;
  if(a.type==='var')return validName(a.name);
  if(a.type==='neg')return safe(a.x);
  return a.type==='bin'&&['+','-','*'].includes(a.op)&&safe(a.left)&&safe(a.right);
 }
 if(!safe(a))return null;
 return O.multivariate(a,E.freeVariables(a));
}
function equalPoly(a,b){
 const x=polynomial(a),y=polynomial(b);
 if(!x||!y||x.length!==y.length)return false;
 const key=t=>Object.entries(t.powers).sort(([a],[b])=>a.localeCompare(b)).map(([k,n])=>k+':'+n).join(',');
 const m=new Map(y.map(t=>[key(t),t.coefficient]));
 return x.every(t=>m.has(key(t))&&t.coefficient.eq(m.get(key(t))));
}

function targetForm(target,binder){
 if(O.free(target,binder))return null;
 const terms=polynomial(target);
 if(!terms||terms.length>32||terms.some(t=>t.coefficient.b!==1n||t.coefficient.a < -LIMIT||
   t.coefficient.a>LIMIT||Object.values(t.powers).reduce((a,b)=>a+b,0)>1))return null;
 return terms;
}
function shape(ast,prefix=false){
 if(!is(ast,'sum'))return null;
 const [body,k,lo,hi]=ast.args;
 if(!validName(k.name)||!integer(lo,0))return null;
 const factors=flat(body),choose=factors.filter(a=>is(a,'binomial'));
 const sign=factors.find(a=>a.type==='bin'&&a.op==='^'&&same(a.right,k)&&
  (integer(a.left,-1)||a.left.type==='neg'&&integer(a.left.x,1)));
 if(factors.length!==3||choose.length!==2||!sign)return null;
 const first=choose.find(a=>numeric(a.args[0],k.name)&&same(a.args[1],k));
 if(!first)return null;
 const n=first.args[0],second=choose.find(a=>a!==first);
 let f=hi;
 if(is(hi,'min')){
  if(same(hi.args[0],n))f=hi.args[1];
  else if(same(hi.args[1],n))f=hi.args[0];
  else return null;
 }
 if(!is(f,'floor')||f.args[0].type!=='bin'||f.args[0].op!=='/')return null;
 const {left:target, right:width}=f.args[0];
 if(!numeric(width,k.name)||integer(width,0))return null;
 const terms=targetForm(target,k.name);
 if(!terms)return null;
 const height=prefix?n:bin('-',n,num(1));
 if(!equalPoly(second.args[1],height)||
    !equalPoly(second.args[0],bin('+',bin('-',target,bin('*',width,k)),height)))return null;
 return {n,width,terms};
}
function match(ast){
 const parsed=shape(ast);if(!parsed)return null;
 const {n,width,terms}=parsed;
 // A zero-based grid always includes input zero. Free N or F would
 // therefore make every grid violate the strictly positive dimensions.
 return {id:ID, proven:true, n, width, terms,
  grid:n.type==='num'&&n.value.a>0n&&width.type==='num'&&width.value.a>0n,
  name:'範囲付き整数列の総和の数え上げ → 包除原理・係数漸化式',
  cost:'同じ (N,F) を整列 O(Q log Q)、整列済みなら O(Q) の確認だけ。等価な目標和は結果を共有し、包除は異なる目標について項数と二項係数の積の長さに比例。漸化式と F=2 の二項係数の連続計算はまとめて O(U+Q)、追加メモリ O(U+Q)。U は対称性で小さくした最大の目標和。',
  condition:'長さ N、各要素 0..F−1。1 ≤ N,F ≤ 10¹²、目標和 T は絶対値 10¹² 以下の整数アフィン式。0始まりの全表は N,F を正の定数に固定したときだけ。漸化式は U < 2²¹。C++ は1呼出し1200万ステップまで。画面の厳密値は1行あたり9万ステップ・各項と結果4万bitまで。',
  definition:'N 個の 0..F−1 の整数の総和を T にする並べ方の数を求めます。1..F のサイコロは目標値を T−N に移します。範囲外の総和は0。',
  derivation:'(1+x+…+x^(F−1))^N=(1−x^F)^N(1−x)^(-N) の係数を包除で求めます。多点では対数微分を分母で払った係数漸化式を利用します。T と N(F−1)−T の値は等しくなります。'};
}

// Prefix separates the new bounded sum from the existing exact-target API.
// An added unbounded slack variable has generating series (1-z)^(-1).
function prefixMatch(ast){
 let parsed=shape(ast,true);
 if(!parsed&&is(ast,'sum')){
  const [body,t,lo,hi]=ast.args;
  const child=shape(body);
  if(!child||!validName(t.name)||!integer(lo,0)||t.name===body.args[1].name||
     O.free(child.n,t.name)||O.free(child.width,t.name)||
     E.freeVariables(ast).includes(t.name))return null;
  const [{coefficient,powers}={powers:{}}]=child.terms;
  if(child.terms.length!==1||!coefficient.eq(1)||powers[t.name]!==1||Object.keys(powers).length!==1)return null;
  const terms=targetForm(hi,t.name);
  if(!terms||O.free(hi,body.args[1].name))return null;
  parsed={...child,terms};
 }
 if(!parsed)return null;
 const {n,width}=parsed;
 return {...parsed,id:PREFIX_ID,proven:true,
  grid:n.type==='num'&&n.value.a>0n&&width.type==='num'&&width.value.a>0n,
  name:'範囲付き整数列の総和の上限 → 累積包除・係数漸化式',
  cost:'(N,F) と反転後の上限をまとめる整列 O(Q log Q)。包除は異なる目標について項数と二項係数の積の長さに比例。U<2²¹ の係数漸化式は1組 O(U+Q)、追加メモリ O(U+Q)。T が途中までなら U=min(T,N(F−1)−T−1)。全和を使う組ではべき乗 O(log(N+1)) を追加。',
  condition:'1 ≤ N,F ≤ 10¹²、上限 T は絶対値 10¹² 以下の整数アフィン式。T<0 は0、T≥N(F−1) は F^N。出力 C++ は法998244353・1呼出し1200万ステップまで。画面の厳密値は1行あたり9万ステップ・各項と結果4万bitまで。',
  definition:'N 個の 0..F−1 の整数を並べ、その総和が T 以下となる並べ方の数を求める。',
  derivation:'未使用の和を1個の無制限変数に割り当てると、(1−z^F)^N(1−z)^(-N−1) の z^T 係数になる。各要素を F−1−x に反転すると、T より大きい側を上限 N(F−1)−T−1 の累積へ移せる。'};
}

function evalAt(plan,env) {
 const read=a=>a.type==='num'?a.value.a:BigInt(env[a.name]);
 const n=read(plan.n),f=read(plan.width);
 let t=plan.terms.reduce((acc,u)=>acc+u.coefficient.a*Object.keys(u.powers).reduce((v,k)=>v*BigInt(env[k]),1n),0n);
 if(n<=0n||f<=0n||t < -LIMIT||t>LIMIT)throw Error('N,F は1以上、目標和の絶対値は10¹²以下が必要です');
 const max=n*(f-1n);
 const prefix=plan.id===PREFIX_ID;
 if(t<0n||!prefix&&t>max)return E.q(0);
 const cap=x=>{if(x.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');return x;};
 const full=()=>{
  if(f===1n)return 1n;
  // The lower bit bound rejects huge powers before BigInt exponentiation.
  if(n*BigInt(f.toString(2).length-1)>=40000n)throw Error('画面の厳密検算は1項4万bitまでです');
  return cap(f**n);
 };
 if(prefix&&t>=max)return E.q(full());
 const complement=prefix&&t>max-t-1n;
 if(complement)t=max-t-1n;
 if(!prefix&&t>max-t)t=max-t;
 const total=complement?full():0n,finish=x=>E.q(cap(complement?total-x:x));
 if(!t||n===1n)return finish(prefix?t+1n:1n);
 let budget=90000n;
 function select(N,K){
  if(K<0n||K>N)return 0n;
  if(K>N-K)K=N-K;
  budget-=K;if(budget<0n)throw Error('画面の厳密検算は9万ステップまでです。生成C++には別の上限があります');
  let c=1n;for(let i=1n;i<=K;++i){
   c=c*(N-i+1n)/i;
   if(i%128n===0n&&c.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
  }
  if(c.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
  return c;
 }
 if(!prefix&&f===2n)return E.q(select(n,t));
 const J=t/f<n?t/f:n;if(J>budget)throw Error('画面の厳密検算は9万ステップまでです。生成C++には別の上限があります');
 let result=0n;
 for(let j=0n;j<=J;++j){
  const offset=t-j*f;
  const v=select(n,j)*select(n+offset-(prefix?0n:1n),offset);
  if(v.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
  result+=(j%2n?-v:v);
 }
 return prefix?finish(result):E.q(result);
}

const defs=String.raw`
void bc_spend(long long& left,long long count){
 if(count>left)throw runtime_error("bounded composition: 12000000 step budget exceeded");
 left-=count;
}
// Exact count of factors the sparse digit product would multiply.
long long bc_binomial_cost(long long n,long long k){
 if(k<0||k>n)return 0;
 int a[2]={int(n%MOD),int(n/MOD)}, b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 long long work=0;
 for(int i=0;i<2;++i)work+=min({b[i],a[i]-b[i],MOD-1-a[i]});
 return work;
}
mint bc_binomial(long long n,long long k,long long& left){
 if(k<0||k>n)return 0;
 // n<2*10^12, so the two base-MOD digits suffice.
 int a[2]={int(n%MOD),int(n/MOD)}, b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 mint num=1,den=1;
 for(int i=0;i<2;++i){
  int side=min(b[i],a[i]-b[i]), reflected=MOD-1-a[i];
  bool use_reflection=reflected<side;
  int k0=use_reflection?reflected:side,N=use_reflection?reflected+b[i]:a[i];
  bc_spend(left,k0);
  if(use_reflection&&(b[i]&1))num=-num;
  for(int j=1;j<=k0;++j){num*=N-j+1;den*=j;}
 }
 return den.v==1?num:num/den;
}
template<bool prefix=false>
mint bc_sparse(long long n,long long f,long long t,long long& left){
 if constexpr(prefix){if(t<0)return 0;}
 if(!t||n==1)return prefix?mint(t+1):mint(1);
 if(!prefix&&f==2)return bc_binomial(n,t,left);
 long long count=1+min(n,t/f);
 bc_spend(left,count);
 mint value=0;
 for(long long j=0;j<count;++j){
  const long long offset=t-f*j;
  mint term=bc_binomial(n,j,left);
  if(term.v)term*=bc_binomial(n+offset-(prefix?0:1),offset,left);
  value+=(j&1)?-term:term;
 }
 return value;
}
void bc_grow_inverse(int u,Poly& inverse){
 int old_size=(int)inverse.size();
 if(u>=old_size){
  inverse.resize(u+1);
  for(int i=old_size;i<=u;++i)inverse[i]=-mint(MOD/i)*inverse[MOD%i];
 }
}
template<bool prefix=false>
Poly bc_dense(long long n,long long f,int u,Poly& inverse){
 bc_grow_inverse(u,inverse);
 Poly out(u+1);out[0]=1;
 // (1-z)(1-z^f)G'=[(n+prefix)-nf z^(f-1)+(nf-n-prefix)z^f]G.
 const mint denom_exp=n+prefix,n_times_f=mint(n)*mint(f);
 // Before z^f can contribute, there is only a single product.
 const int first=int(min<long long>(u,f-1));
 for(int i=1;i<=first;++i)out[i]=(denom_exp+mint(i-1))*out[i-1]*inverse[i];
 if(first==u)return out;
 const int F=int(f);
 out[F]=((denom_exp+mint(F-1))*out[F-1]-n_times_f)*inverse[F];
 int a=(denom_exp+mint(F)).v,b=(mint(1)-n_times_f).v,c=(n_times_f-denom_exp).v;
 // Accumulate three products of canonical residues, below 2^64;
 // u < 2^21 < MOD, and each coefficient changes by +1 or -1.
 for(int i=F+1,j=0;i<=u;++i,++j){
  const uint64_t value=uint64_t(a)*out[i-1].v+uint64_t(b)*out[j+1].v+uint64_t(c)*out[j].v;
  out[i].v=int((value%MOD)*inverse[i].v%MOD);
  if(++a==MOD)a=0;if(++b==MOD)b=0;if(--c<0)c=MOD-1;
 }
 return out;
}
`;

function cppTarget(plan,field){
 return plan.terms.map(t=>'__int128('+t.coefficient.a+'LL)'+
  Object.keys(t.powers).map(k=>'*__int128('+field(k)+')').join('')).join('+')||'0';
}
function cpp(plan,{integer,field,bindings}) {
 const target=cppTarget(plan,field);
 const body='struct Case{long long n,f,t;int id;};vector<Case> rows;rows.reserve(qs.size());'+
  'for(auto q:qs){'+bindings+'long long N=checked_signed('+integer(plan.n)+'),F=checked_signed('+integer(plan.width)+'),'+
  'T=checked_signed('+target+');if(N<1||F<1)throw runtime_error("bounded composition: N and F must be positive");'+
  '__int128 max_T=__int128(N)*(F-1);if(T<0||T>max_T)continue;if(T>max_T-T)T=(long long)(max_T-T);'+
  'rows.push_back({N,F,T,q.id});}'+
  // Rows are grouped by reflected target. Ordered or identical inputs
  // should not pay a comparison sort before reusing the result.
  'const auto row_less=[](const Case& a,const Case& b){if(a.n!=b.n)return a.n<b.n;if(a.f!=b.f)return a.f<b.f;return a.t<b.t;};'+
  'if(!is_sorted(rows.begin(),rows.end(),row_less))sort(rows.begin(),rows.end(),row_less);'+
  'long long budget=12000000;Poly inverse{0,1};'+
  'for(size_t i=0;i<rows.size();){const auto [N,F,_,id]=rows[i];size_t end=i;long long max_T=0,estimated=0;'+
  'for(;end<rows.size()&&rows[end].n==N&&rows[end].f==F;++end){long long t=rows[end].t;max_T=max(max_T,t);if((end==i||rows[end-1].t!=t)&&estimated<12000000)estimated+=F==2?bc_binomial_cost(N,t):(1+t/F)*min(2048LL,1+min(t,N));}'+
  // With F=2 the answer is C(N,T). For T<MOD only the low digit
  // matters once T exceeds N mod MOD; otherwise adjacent ratios are valid.
  'long long active=min(max_T,N%MOD),binary_cost=active+max(0LL,active+1-(long long)inverse.size());'+
  'if(F==2&&active>0&&max_T<(1LL<<21)&&binary_cost<=budget&&estimated>2*binary_cost){'+
  'bc_spend(budget,binary_cost);bc_grow_inverse((int)active,inverse);int j=0;mint value=1;'+
  'for(;i<end;++i){long long target=rows[i].t;if(target>active)continue;'+
  'while(j<target){++j;value*=mint(N-j+1)*inverse[j];}answer[rows[i].id]=value;}'+
  '}else if(N>1&&F>2&&max_T>0&&max_T<(1LL<<21)&&max_T<=budget&&estimated>2*max_T){'+
  'bc_spend(budget,max_T);auto values=bc_dense(N,F,(int)max_T,inverse);for(;i<end;++i)answer[rows[i].id]=values[rows[i].t];}'+
  'else{long long prior=-1;mint value=0;for(;i<end;++i){long long target=rows[i].t;'+
   'if(target!=prior){value=bc_sparse(N,F,target,budget);prior=target;}answer[rows[i].id]=value;}}}';
 return {defs,body};
}
function prefixCpp(plan,{integer,field,bindings}){
 const body=String.raw`
struct Case{long long n,f,t;int id;bool complement;};
vector<Case> rows;rows.reserve(qs.size());
for(auto q:qs){${bindings}
 const long long n=checked_signed(${integer(plan.n)}),f=checked_signed(${integer(plan.width)});
 const long long t=checked_signed(${cppTarget(plan,field)});
 if(n<1||f<1)throw runtime_error("bounded composition: N and F must be positive");
 if(t<0)continue;
 const __int128 m=__int128(n)*(f-1);
 if(t>=m){rows.push_back({n,f,-1,q.id,true});continue;}
 const __int128 tail=m-t-1;
 rows.push_back({n,f,tail<t?static_cast<long long>(tail):t,q.id,tail<t});
}
const auto row_less=[](const Case& a,const Case& b){
 if(a.n!=b.n)return a.n<b.n;
 if(a.f!=b.f)return a.f<b.f;
 return a.t<b.t;
};
if(!is_sorted(rows.begin(),rows.end(),row_less))sort(rows.begin(),rows.end(),row_less);
long long budget=12000000;Poly inverse{0,1};
for(size_t i=0;i<rows.size();){
 const long long n=rows[i].n,f=rows[i].f;
 size_t end=i;long long maximum=0,estimate=0;
 for(;end<rows.size()&&rows[end].n==n&&rows[end].f==f;++end){
  const long long t=rows[end].t;
  maximum=max(maximum,t);
  if(t>=0&&(end==i||rows[end-1].t!=t)&&estimate<12000000)
   estimate+=(1+min(n,t/f))*min(2048LL,1+min(t,n));
 }
 bool have_full=false;mint full=0;
 const auto store=[&](Case row,mint count){
  if(row.complement){
   if(!have_full){full=mint(f).pow(n);have_full=true;}
   count=full-count;
  }
  answer[row.id]=count;
 };
 const long long dense_cost=maximum+max(0LL,maximum+1-(long long)inverse.size());
 if(n>1&&maximum>0&&maximum<(1LL<<21)&&dense_cost<=budget&&estimate>2*dense_cost){
  bc_spend(budget,dense_cost);
  auto values=bc_dense<true>(n,f,(int)maximum,inverse);
  for(;i<end;++i)store(rows[i],rows[i].t<0?mint(0):values[rows[i].t]);
 }else{
  long long prior=-1;mint value=0;
  for(;i<end;++i){
   const auto row=rows[i];
   if(row.t!=prior){value=bc_sparse<true>(n,f,row.t,budget);prior=row.t;}
   store(row,value);
  }
 }
}
`;
 return {defs,body};
}
const prefix={ID:PREFIX_ID,match:prefixMatch,evalAt,cpp:prefixCpp};
const api={ID,match,evalAt,cpp,prefix};root.SigmaBoundedComposition=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
