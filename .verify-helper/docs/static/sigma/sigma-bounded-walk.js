(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const ID='bounded-walk', NAME='bounded_walk', LIMIT=1000000000000n;
function match(ast,scalar){
 if(ast?.type!=='call'||ast.name!==NAME||ast.args.length!==4||!ast.args.every(scalar))return null;
 return {id:ID,name:'高さ制限付きの ±1 歩道 → DP・特性多項式・反射',proven:true,args:ast.args,
  cost:'整列 O(Q log Q)。小規模なDPは O(NW)、W は到達し得る高さの幅。高さの種類数 D≤64 では特性多項式の二分累乗 O(D² log(N+2))。反射では二項係数の非零候補を列挙し、小さい N は階乗表を共有。同じ N,H,A の終点は計算を共有し、反射では同じ終点の結果を再利用。メモリはクエリと使用した表の大きさに比例。',
  condition:'整数 0 ≤ A,B ≤ H ≤ 10¹²、0 ≤ N ≤ 10¹²。高さは両端を含みます。C++ は1呼出し1200万ステップを上限とします。画面は1行70万DPセルまたは9万積項以下、各項と結果4万bitまで。',
  definition:'高さ A から出発し、+1 または −1 を N 回選んで B に到達する列数を求めます。途中の全ての高さは 0..H です。',
  derivation:'帯の隣接行列を T とすると、経路数は T^N の対応成分。幅 D の道グラフでは P_D(x)=xP_(D−1)(x)−P_(D−2)(x) が特性多項式。広い帯では、上下の壁の交互反射で非制限歩道の二項係数を足し引きします。'};
}
const bigMin=(a,b)=>a<b?a:b, bigMax=(a,b)=>a>b?a:b;
function evalArgs(args,shared) {
 if(args.length!==4||args.some(q=>q.b!==1n||q.a<0n||q.a>LIMIT)||args[2].a>args[1].a||args[3].a>args[1].a)
  throw Error('bounded_walk は整数 0 ≤ a,b ≤ h ≤ 10¹² と 0 ≤ n ≤ 10¹² が必要です');
 function account(x){
  if(shared&&(shared.steps+=Number(x))>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 }
 const [n,h,a,b]=args.map(q=>q.a),delta=b-a;
 if(n < (delta<0n?-delta:delta)||(n+delta)%2n)return E.q(0);
 if(!n||h===1n)return E.q(1);
 if(!h)return E.q(0);
 const lo=bigMax(0n,a-n),hi=bigMin(h,a+n),w=hi-lo+1n;
 if(n<=20000n&&n*w<=700000n){
  account(n*w);
  const last=Number(w)-1;
  let p=Array(last+1).fill(0n),q=Array(last+1).fill(0n);
  p[Number(a-lo)]=1n;
  for(let i=0;i<Number(n);++i){
   for(let j=0;j<=last;++j)q[j]=(j>0?p[j-1]:0n)+(j<last?p[j+1]:0n);
   [p,q]=[q,p];
  }
  return E.q(p[Number(b-lo)]);
 }
 const d=h+2n,first=(n+delta)/2n%d,other=(n+a+b+2n)/2n%d;
 if(first===other)return E.q(0);
 let budget=90000n;
 const count=r=>r>n?0n:1n+(n-r)/d;
 if(count(first)+count(other)>budget)throw Error('画面の厳密検算は9万項までです。生成C++には別の上限があります');
 function sum(r){
  let x=0n;
  for(let k=r;k<=n;k+=d){
   const side=bigMin(k,n-k);
   budget-=side+1n;account(side+1n);
   if(budget<0n)throw Error('画面の厳密検算は9万項までです。生成C++には別の上限があります');
   // C(n,k) >= (n/k)^k; the margin protects the advisory floating estimate.
   if(side&&Number(side)*Math.log2(Number(n)/Number(side))>40001)throw Error('画面の厳密検算は1項4万bitまでです');
   let c=1n;
   for(let j=1n;j<=side;++j){
    c=c*(n+1n-j)/j;
    if(j%128n===0n&&c.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
   }
   if(c.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
   x+=c;
  }
  return x;
 }
 return E.q(sum(first)-sum(other));
}
function evalAt(plan,env) {
 const scope=Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)]));
 return evalArgs(plan.args.map(a=>E.evaluate(a,0,{steps:0},scope)));
}
const defs=String.raw`
constexpr long long BW_WORK=12000000;
void bw_spend_walk(long long& left,long long cost){
 if(cost>left)throw runtime_error("bounded walk: 12000000 step budget exceeded");
 left-=cost;
}
long long bw_saturate(__int128 value){return (long long)min<__int128>(value,BW_WORK+1);}
Poly bw_direct_walk(int n,int w,int a){
 Poly from(w),to(w);from[a]=1;
 for(int i=0;i<n;++i){
  for(int j=0;j<w;++j)to[j]=(j?from[j-1]:mint(0))+(j+1<w?from[j+1]:mint(0));
  from.swap(to);
 }
 return from;
}
template<class T>void bw_path_square(const Poly& x,int parity,Poly& square){
 const int d=(int)x.size();
 T raw[64]={};
 for(int i=parity;i<d;i+=2)if(x[i].v){
  uint64_t v=x[i].v;
  raw[i]+=v*v;
  for(int j=parity;j<i;j+=2)if(x[j].v)raw[(i+j)/2]+=2*v*x[j].v;
 }
 for(int j=0;j<d;++j)square[j]=mint((long long)(raw[j]%MOD));
}
Poly bw_path_power(long long n,int d){
 Poly prev{1},pol{0,1};
 for(int i=2;i<=d;++i){
  Poly next(i+1);
  for(int j=0;j<i;++j)next[j+1]=pol[j];
  for(int j=0;j<i-1;++j)next[j]-=prev[j];
  prev.swap(pol);pol.swap(next);
 }
 vector<pair<int,mint>> nonzero;
 for(int j=0;j<d;++j)if(pol[j].v)nonzero.push_back({j,pol[j]});
 Poly x(d),square(d);x[0]=1;int parity=0;
 for(int bit=39;bit>=0;--bit){
  if(bit>0&&(n>>bit)==0)continue;
  // P_d contains only powers of parity d; reduction preserves parity.
  // Each square has even degrees, stored with index = degree / 2.
  // At most ceil(d/2) ordered products land in one coefficient;
  // 18*(MOD-1)^2 fits uint64_t, but 19*(MOD-1)^2 does not.
  if(d<=36)bw_path_square<uint64_t>(x,parity,square);
  else bw_path_square<__uint128_t>(x,parity,square);
  for(int j=d-1;j>=(d+1)/2;--j)if(square[j].v)
   for(auto [k,c]:nonzero)square[j-(d-k)/2]-=square[j]*c;
  parity=int(n>>bit&1);
  for(int j=parity;j<d;j+=2)x[j]=square[j/2];
  // Only odd d allows an x^(d-1) term in the even square to overflow.
  if(parity&&(d&1)){
   const mint overflow=square[d/2];
   for(auto [k,c]:nonzero)x[k]-=overflow*c;
  }
 }
 for(int i=1-parity;i<d;i+=2)x[i]=0;
 return x;
}
Poly bw_apply_path_power(const Poly& power,int a){
 int d=(int)power.size(),parity=a&1;Poly value(d),from(d),to(d);from[a]=1;
 for(int i=0;i<d;++i){
  // After i steps, only heights of parity a+i are reachable.
  if(power[i].v)for(int j=parity;j<d;j+=2)value[j]+=power[i]*from[j];
  parity^=1;
  for(int j=parity;j<d;j+=2)to[j]=(j?from[j-1]:mint(0))+(j+1<d?from[j+1]:mint(0));
  from.swap(to);
 }
 return value;
}
pair<long long,long long> bw_images(long long n,long long h,long long a,long long b){
 const long long d=h+2;
 return {(n+b-a)/2%d,(n+b+a+2)/2%d};
}
long long bw_image_count(long long n,long long d,long long r){return r>n?0:1+(n-r)/d;}
int bw_edge_cost(long long n,long long k){
 int a[2]={int(n%MOD),int(n/MOD)},b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 int out=0;
 for(int j=0;j<2;++j)out+=min({b[j],a[j]-b[j],MOD-1-a[j]});
 return out;
}
mint bw_choose_walk(long long n,long long k,long long& left){
 int a[2]={int(n%MOD),int(n/MOD)},b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 mint num=1,den=1;
 for(int i=0;i<2;++i){
  int side=min(b[i],a[i]-b[i]), reflected=MOD-1-a[i];
  bool flip=reflected<side;int len=flip?reflected:side, top=flip?reflected+b[i]:a[i];
  if(flip&&(b[i]&1))num=-num;
  bw_spend_walk(left,len);
  for(int j=1;j<=len;++j){num*=top-j+1;den*=j;}
 }
 return den.v==1?num:num/den;
}
mint bw_reflect_walk(long long n,long long h,long long a,long long b,bool table,Comb& comb,long long& left){
 const auto [r,s]=bw_images(n,h,a,b);
 if(r==s)return 0;
 const long long d=h+2;
 bw_spend_walk(left,bw_image_count(n,d,r)+bw_image_count(n,d,s));
 mint value=0;
 auto choose=[&](long long k){return table?comb.choose(n,k):bw_choose_walk(n,k,left);};
 for(long long k=r;k<=n;k+=d)value+=choose(k);
 for(long long k=s;k<=n;k+=d)value-=choose(k);
 return value;
}
`;
function cpp(plan,{integer,bindings}){
 const args=plan.args.map(x=>'(long long)checked_nonnegative('+integer(x)+')').join(',');
 const body='long long budget=BW_WORK;Comb comb;'+
  'struct Work{long long n,h,a,b;int id;};vector<Work> rows;rows.reserve(qs.size());'+
  'for(auto q:qs){'+bindings+'const long long args[]={'+args+'};long long N=args[0],H=args[1],A=args[2],B=args[3];'+
  'if(A>H||B>H)throw runtime_error("bounded walk: endpoints must be in 0..H");'+
  'if(N<llabs(B-A)||((N+B-A)&1))continue;if(!N||H==1){answer[q.id]=1;continue;}if(!H)continue;'+
  'rows.push_back({N,H,A,B,q.id});}'+
  'sort(rows.begin(),rows.end(),[](const Work& a,const Work& b){if(a.n!=b.n)return a.n<b.n;if(a.h!=b.h)return a.h<b.h;if(a.a!=b.a)return a.a<b.a;return a.b<b.b;});'+
  'long long cached_n=-1,cached_h=-1;Poly cached;'+
  'for(size_t i=0;i<rows.size();){const auto [N,H,A,B,id]=rows[i];size_t end=i;long long total_images=0,estimated=0;'+
  'for(;end<rows.size()&&rows[end].n==N&&rows[end].h==H&&rows[end].a==A;++end){'+
  'if(end>i&&rows[end-1].b==rows[end].b)continue;const auto [r,s]=bw_images(N,H,A,rows[end].b);if(r==s)continue;long long d=H+2, images=bw_image_count(N,d,r)+bw_image_count(N,d,s);'+
  'total_images=bw_saturate(__int128(total_images)+images);'+
  'if(estimated>BW_WORK)continue;'+
  'if(images>64)estimated=bw_saturate(__int128(estimated)+128*__int128(images));'+
  'else{estimated+=images;for(long long j=r;j<=N;j+=d)estimated+=bw_edge_cost(N,j);for(long long j=s;j<=N;j+=d)estimated+=bw_edge_cost(N,j);}}'+
  'long long L=max(0LL,A-N),R=min(H,A+N),W=R-L+1;long long direct=bw_saturate(__int128(N)*W);'+
  'long long poly=BW_WORK+1;bool reuse=N==cached_n&&H==cached_h;'+
  'if(H<64){int bits=0;for(long long t=N;t;t>>=1)++bits;poly=(H+1)*(H+1)*(reuse?2:bits+3);}'+
  'long long table=N<(1LL<<21)?bw_saturate(__int128(total_images)+(N<(long long)comb.fac.size()?0:2*N)):BW_WORK+1;'+
  'if(direct<=min({poly, max(64LL,estimated), max(64LL,table),budget})){'+
  'bw_spend_walk(budget,direct);auto value=bw_direct_walk((int)N,(int)W,(int)(A-L));for(;i<end;++i)answer[rows[i].id]=value[rows[i].b-L];'+
  '}else if(poly<=min({estimated,table,budget})){'+
  'bw_spend_walk(budget,poly);if(!reuse){cached=bw_path_power(N,(int)(H+1));cached_n=N;cached_h=H;}'+
  'auto value=bw_apply_path_power(cached,(int)A);for(;i<end;++i)answer[rows[i].id]=value[rows[i].b];'+
  '}else{bool use=table<=estimated&&table<=budget;if(use&&N>=(long long)comb.fac.size()){bw_spend_walk(budget,2*N);comb.ensure(N);}'+
  'long long prior=-1;mint value=0;for(;i<end;++i){const long long target=rows[i].b;'+
  'if(target!=prior){value=bw_reflect_walk(N,H,A,target,use,comb,budget);prior=target;}answer[rows[i].id]=value;}}}';
 return {defs,body};
}
// The complete binomial transform inserts stay steps without changing
// heights. In a fixed strip, (sI+tP)^N is a polynomial in the path matrix P.
const STAY_ID='weighted-stay-binomial-walk';
function stayedMatch(ast,scalar){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,k,lo,N]=ast.args;
 if(k.type!=='var'||lo.type!=='num'||!lo.value.eq(0))return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k.name)||
    [...vars,k.name].some(x=>Object.hasOwn(Object.prototype,x)||x==='prototype'))return null;
 const same=(a,b)=>E.format(a)===E.format(b);
 const outer=x=>scalar(x)&&E.freeVariables(x).every(v=>vars.includes(v));
 const flatten=x=>x.type==='bin'&&x.op==='*'?[...flatten(x.left),...flatten(x.right)]:[x];
 const factors=flatten(body);
 if(factors.length<2||factors.length>4||!outer(N))return null;
 const pick=factors.find(x=>x.type==='call'&&x.name==='binomial'&&x.args.length===2&&same(x.args[0],N)&&same(x.args[1],k));
 const walk=factors.find(x=>x.type==='call'&&x.name===NAME&&x.args.length===4&&same(x.args[0],k));
 if(!pick||!walk)return null;
 const [,H,a,b]=walk.args;
 if(H.type!=='num'||H.value.b!==1n||H.value.a<0n||H.value.a>63n||!outer(a)||!outer(b))return null;
 let stay=null,move=null;
 const remaining={type:'bin',op:'-',left:N,right:k};
 for(const x of factors)if(x!==pick&&x!==walk){
  if(x.type!=='bin'||x.op!=='^'||!outer(x.left))return null;
  if(!stay&&same(x.right,remaining))stay=x.left;
  else if(!move&&same(x.right,k))move=x.left;
  else return null;
 }
 const one={type:'num',value:E.q(1)};
 return {id:STAY_ID,proven:true,height:Number(H.value.a),n:N,a,b,stay:stay||one,move:move||one,
  name:'滞在・移動に重みを持つ高さ制限歩道 → 二項変換と特性多項式',
  cost:'同じ N と重みの行を共有する整列 O(Q log Q)。D=H+1 とし、小さい N は同じ開始点ごとに O(ND)。大きい N は1組 O(D² log(N+2)) で特性多項式を用いて累乗し、開始点ごとに O(D²)。追加メモリ O(D+Q)。',
  condition:'Σ[m=0..N] C(N,m)·s^(N−m)·t^m·bounded_walk(m,H,A,B)。固定 H=0..63、整数 0≤A,B≤H、整数 N,s,t は絶対値10¹²以下。N<0 は空和0。C++ は法998244353・1呼出し推定1200万ステップまで。画面は70万DPセル・4万bit以下（零や定数の場合の短絡あり）。',
  definition:'各歩で高さを保つ（重み s）か ±1 だけ動く（重み t）。高さ 0..H から出ず A から B に達する長さ N の列について、歩ごとの重みの積を合計する。',
  derivation:'実移動が m 回の列では N 回中 m 回の場所を選べる。隣接行列 P に対して答えは (sI+tP)^N の要素。道グラフの特性多項式 P_D=xP_(D−1)−P_(D−2) を使い、(s+t x)^N を次数 D−1 以下に還元する。'};
}
class StayedInputError extends RangeError {}
function stayedInputs(p,get){
 const n=get(p.n,'長さ N');if(n<0n)return null;
 const a=get(p.a,'開始高さ A'),b=get(p.b,'終了高さ B'),h=BigInt(p.height);
 if(a<0n||a>h||b<0n||b>h)throw new StayedInputError('高さは 0 ≤ A,B ≤ H が必要です');
 return {n,a,b,h,s:get(p.stay,'滞在重み s'),t:get(p.move,'移動重み t')};
}
function stayedInputIssue(p,env){
 function get(x,label){
  const bounded=v=>{
   if(v < -LIMIT||v>LIMIT)throw new StayedInputError(label+' の途中値・最終値の絶対値は10¹²以下が必要です');
   return v;
  };
  // These nodes are the scalar grammar accepted by stayedMatch. Generated
  // checked_signed calls guard each +/-/* result before the parent uses it.
  function value(a){
   if(a.type==='num')return bounded(a.value.a);
   if(a.type==='var')return BigInt(env[a.name]);
   if(a.type==='neg')return -value(a.x);
   if(a.type==='call'&&['min','max'].includes(a.name))return (a.name==='min'?bigMin:bigMax)(value(a.args[0]),value(a.args[1]));
   if(a.type==='bin'&&['+','-','*'].includes(a.op)){
    const l=value(a.left),r=value(a.right);
    return bounded(a.op==='+'?l+r:a.op==='-'?l-r:l*r);
   }
   throw new TypeError('invalid weighted-walk scalar');
  }
  return bounded(value(x));
 }
 try{stayedInputs(p,get);return '';}
 catch(error){if(error instanceof StayedInputError)return error.message;throw error;}
}
function stayedEval(p,env){
 const scope=Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)]));
 const inputs=stayedInputs(p,x=>{
  const y=E.evaluate(x,0,{steps:0},scope);
  if(y.b!==1n||y.a < -LIMIT||y.a>LIMIT)throw new StayedInputError('歩道の入力は絶対値10¹²以下の整数が必要です');
  return y.a;
 });
 if(!inputs)return E.q(0);
 const {n,a,b,h,s,t}=inputs,abs=y=>y<0n?-y:y;
 if(!n)return E.q(a===b?1:0);
 if(abs(a-b)>n)return E.q(0);
 const fail=()=>Object.assign(new RangeError('画面の重み付き歩道は70万DPセル・4万bitまでです。生成C++は別の上限です。'),{code:'SIGMA_EXACT_PREVIEW_BUDGET'});
 const bits=x=>abs(x).toString(2).length;
 const limit=x=>{if(bits(x)>40000)throw fail();return x;};
 function power(x){
  if(!x)return 0n;
  if(abs(x)===1n)return x<0n&&n%2n?-1n:1n;
  if(n*BigInt(bits(x)-1)>=40000n)throw fail();
  return limit(x**n);
 }
 if(!t||!h)return E.q(a===b?power(s):0n);
 if(!s){
  const w=evalArgs([n,h,a,b].map(E.q)).a;
  return E.q(w?limit(w*power(t)):0n);
 }
 const D=p.height+1;
 if(n*BigInt(D)>700000n)throw fail();
 let from=Array(D).fill(0n),next=Array(D).fill(0n);from[Number(a)]=1n;
 for(let i=0;i<Number(n);i++){
  for(let j=0;j<D;j++)next[j]=limit(s*from[j]+t*((from[j-1]??0n)+(from[j+1]??0n)));
  [from,next]=[next,from];
 }
 return E.q(from[Number(b)]);
}
function stayedDefs(d){
 const square=d<24?String.raw`  fill(tmp.begin(),tmp.end(),mint(0));
  for(int i=0;i<D;i++)if(x[i].v){
   tmp[2*i]+=x[i]*x[i];
   for(int j=0;j<i;j++)if(x[j].v)tmp[i+j]+=mint(2)*x[i]*x[j];
  }
`:String.raw`  // Each coefficient receives at most D ordered products of residues.
  // Accumulate them exactly before reducing, rather than for each term.
  __uint128_t raw[127]={};
  for(int i=0;i<D;i++)if(x[i].v){
   const uint64_t v=x[i].v;
   raw[2*i]+=v*v;
   for(int j=0;j<i;j++)if(x[j].v)raw[i+j]+=2*v*x[j].v;
  }
  for(int j=0;j<2*D-1;j++)tmp[j].v=int(raw[j]%MOD);
`;
 return String.raw`
void sw_spend(long long cost,long long& budget){
 if(cost>budget)throw runtime_error("weighted stay/move walk exceeds 12000000 estimated steps");
 budget-=cost;
}
int sw_bits(long long n){int bits=0;for(;n;n>>=1)++bits;return bits;}
Poly sw_characteristic(int d){
 Poly previous{1},current{0,1};
 for(int len=2;len<=d;len++){
  Poly next(len+1);
  for(int j=0;j<len;j++)next[j+1]+=current[j];
  for(int j=0;j<len-1;j++)next[j]-=previous[j];
  previous.swap(current);current.swap(next);
 }
 return current;
}
Poly sw_reduce_power(long long n,mint s,mint t,const Poly& characteristic){
 const int D=(int)characteristic.size()-1;
 vector<pair<int,mint>> nonzero;
 for(int j=0;j<D;j++)if(characteristic[j].v)nonzero.push_back({j,characteristic[j]});
 Poly x(D),tmp(2*D-1);x[0]=1;
 for(int bit=sw_bits(n)-1;bit>=0;bit--){
${square}  for(int j=2*D-2;j>=D;j--)if(tmp[j].v)
   for(auto [k,c]:nonzero)tmp[j-D+k]-=tmp[j]*c;
  if((n>>bit)&1){
   const mint carry=t*tmp[D-1];
   for(int j=0;j<D;j++)x[j]=s*tmp[j]+(j?t*tmp[j-1]:mint(0));
   if(carry.v)for(auto [j,c]:nonzero)x[j]-=carry*c;
  }else copy_n(tmp.begin(),D,x.begin());
 }
 return x;
}
Poly sw_from(int d,int a,long long n,mint s,mint t,const Poly* power){
 Poly from(d),next(d),out(d);from[a]=1;
 if(power){
  for(int j=0;j<d;j++){
   if((*power)[j].v)for(int i=0;i<d;i++)out[i]+=(*power)[j]*from[i];
   if(j+1<d){
    for(int i=0;i<d;i++)next[i]=(i?from[i-1]:mint(0))+(i+1<d?from[i+1]:mint(0));
    from.swap(next);
   }
  }
  return out;
 }
 for(long long j=0;j<n;j++){
  for(int i=0;i<d;i++)next[i]=s*from[i]+t*((i?from[i-1]:mint(0))+(i+1<d?from[i+1]:mint(0)));
  from.swap(next);
 }
 return from;
}
`;
}
function stayedCpp(p,{integer,bindings}){
 const form=a=>'checked_signed('+integer(a)+')';
 const body=String.raw`
constexpr int H=${p.height},D=H+1;
struct Row {long long n;mint s,t;int a,b,id;};
vector<Row> rows;long long budget=12000000;
for(auto q:qs){${bindings}
 const long long steps=${form(p.n)};if(steps<0)continue;
 const long long a=${form(p.a)},b=${form(p.b)};
 if(a<0||a>H||b<0||b>H)throw runtime_error("weighted walk requires 0 <= A,B <= H");
 const mint s=${form(p.stay)},t=${form(p.move)};
 if(!steps){answer[q.id]=a==b;continue;}
 if(!t.v||!H){if(a==b)answer[q.id]=s.pow(steps);continue;}
 if(llabs(a-b)>steps||(!s.v&&((steps+b-a)&1)))continue;
 rows.push_back({steps,s,t,int(a),int(b),q.id});
}
const auto less=[](Row a,Row b){return tuple(a.n,a.s.v,a.t.v,a.a)<tuple(b.n,b.s.v,b.t.v,b.a);};
if(!is_sorted(rows.begin(),rows.end(),less))sort(rows.begin(),rows.end(),less);
const Poly characteristic=sw_characteristic(D);
for(size_t i=0;i<rows.size();){
 const auto [n,s,t,a,b,id]=rows[i];
 size_t end=i;int sources=0;
 while(end<rows.size()&&rows[end].n==n&&rows[end].s.v==s.v&&rows[end].t.v==t.v){
  if(end==i||rows[end].a!=rows[end-1].a)++sources;
  ++end;
 }
 const long long direct_cost=4*n*D;
 const long long power_cost=2LL*D*(D+2)*sw_bits(n),vector_cost=2LL*D*D;
 const bool use_power=direct_cost*sources>power_cost+vector_cost*sources;
 Poly power;
 if(use_power){sw_spend(power_cost,budget);power=sw_reduce_power(n,s,t,characteristic);}
 for(;i<end;){
  const int a0=rows[i].a;
  sw_spend(use_power?vector_cost:direct_cost,budget);
  const auto values=sw_from(D,a0,n,s,t,use_power?&power:nullptr);
  do{answer[rows[i].id]=values[rows[i].b];++i;}while(i<end&&rows[i].a==a0);
 }
}
`;
 return {defs:stayedDefs(p.height+1),body};
}
const stayed={ID:STAY_ID,match:stayedMatch,evalAt:stayedEval,inputIssue:stayedInputIssue,cpp:stayedCpp};
const api={ID,NAME,match,evalArgs,evalAt,cpp,stayed};root.SigmaBoundedWalk=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);
