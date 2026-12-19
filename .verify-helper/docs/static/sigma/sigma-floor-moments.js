(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q, ID='affine-floor-moments', LIMIT=1000000000000n, MOD=998244353n, MAX=6;
const abs=x=>x<0n?-x:x;
const isRound=a=>a.type==='call'&&['floor','ceil'].includes(a.name);
const choose=Array.from({length:MAX+1},(_,n)=>Array.from({length:n+1},(_,k)=>{
 let v=1n;for(let i=0;i<k;++i)v=v*BigInt(n-i)/BigInt(i+1);return v;
}));
const fact=Array.from({length:MAX+2},(_,n)=>{let v=1n;for(let i=2;i<=n;++i)v*=BigInt(i);return v;});
const scale=fact[MAX+1];
// Scaled power-sum polynomial P_p(x)=sum_{0<=i<x} i^p, derived by
// Newton interpolation of the first p+2 values. All denominators divide scale.
const prefixPolys=Array.from({length:MAX+1},(_,p)=>{
 const row=[0n];for(let i=1;i<=p+1;++i)row.push(row[i-1]+BigInt(i-1)**BigInt(p));
 const coefficients=Array(p+2).fill(0n);let falling=[1n];
 for(let k=0;k<=p+1;++k){
  const s=row[0]*scale/fact[k];
  for(let i=0;i<falling.length;++i)coefficients[i]+=s*falling[i];
  for(let i=0;i<p+1-k;++i)row[i]=row[i+1]-row[i];
  if(k===p+1)break;
  const next=Array(k+2).fill(0n);
  falling.forEach((x,i)=>{next[i]-=BigInt(k)*x;next[i+1]+=x;});
  falling=next;
 }
 return coefficients;
});
function integerShape(a){
 if(a.type==='var')return true;
 if(a.type==='num')return a.value.b===1n;
 if(a.type==='neg')return integerShape(a.x);
 return a.type==='bin'&&['+','-','*'].includes(a.op)&&integerShape(a.left)&&integerShape(a.right);
}
function affine(a,vars,index=null){
 const allowed=index===null?vars:[...vars,index];
 if(!integerShape(a)||E.freeVariables(a).some(x=>!allowed.includes(x)))return null;
 const values=O.multivariate(a,allowed);
 if(!values)return null;
 const parts=[{c:0n,terms:[]},{c:0n,terms:[]}];
 for(const {coefficient,powers} of values){
  if(coefficient.b!==1n||abs(coefficient.a)>LIMIT)return null;
  const idx=index!==null&&Object.hasOwn(powers,index)?powers[index]:0;
  const outside=Object.entries(powers).filter(([name])=>name!==index);
  if(idx>1||outside.length>1||(outside.length&&outside[0][1]!==1))return null;
  if(outside.length)parts[idx].terms.push([outside[0][0],coefficient.a]);
  else parts[idx].c=coefficient.a;
 }
 return parts;
}
// Match a polynomial in k, its free coordinates, and one identical
// floor((A*k+B)/D) or ceil atom. No heuristic fitting is involved.
function match(ast){
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,k,lo,hi]=ast.args;
 if(isRound(body))return null; // The degree-one Euclidean implementation is smaller.
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k.name))return null;
 let atomName='_floor_atom';while(vars.includes(atomName)||atomName===k.name)atomName+='_';
 let round=null,signature='';
 function formal(a){
  if(a.type==='num'||a.type==='var')return a;
  if(isRound(a)){
   const now=E.format(a);
   if(round&&signature!==now)return null;
   round=a;signature=now;
   return {type:'var',name:atomName};
  }
  if(a.type==='neg'){const x=formal(a.x);return x?{...a,x}:null;}
  if(a.type!=='bin'||!['+','-','*','/','^'].includes(a.op))return null;
  if(a.op==='/'&&(a.right.type!=='num'||a.right.value.zero()))return null;
  if(a.op==='^'&&(a.right.type!=='num'||a.right.value.b!==1n||a.right.value.a<0n||a.right.value.a>BigInt(MAX)))return null;
  const left=formal(a.left),right=formal(a.right);
  return left&&right?{...a,left,right}:null;
 }
 const poly=formal(body),f=round?.args[0];
 if(!poly||!f||f.type!=='bin'||f.op!=='/')return null;
 const lower=affine(lo,vars),upper=affine(hi,vars),divisor=affine(f.right,vars),numerator=affine(f.left,vars,k.name);
 if(!lower||!upper||!divisor||!numerator)return null;
 const terms=O.multivariate(poly,[...vars,k.name,atomName]);
 if(!terms||terms.length>64)return null;
 let degree=0;
 const weights=[];
 for(const {coefficient,powers} of terms){
  if(coefficient.b%MOD===0n||Object.values(powers).reduce((s,d)=>s+d,0)>8)return null;
  const {[k.name]:p=0,[atomName]:r=0,...coordinates}=powers;
  if(coefficient.zero())continue;
  degree=Math.max(degree,p+r);weights.push({coefficient,p,r,coordinates});
 }
 if(degree>MAX||!weights.some(w=>w.r))return null;
 return {
  id:ID,name:'床・天井関数の混合モーメント → ユークリッド型再帰',
  cost:'1クエリ O(T(d+1) + (d+1)⁴ log(|D|+2))、追加メモリ O((d+1)² log(|D|+2))。T は展開後の項数、d は添字と丸め値の合計次数。',
  condition:'Σ[k=L..R] P(k,⌊(Ak+B)/D⌋) または ceil 版。P は入力座標を含む有理係数多項式（総次数≤8、添字と丸め値の合計次数≤6、展開後64項以下）。A,B,D,L,R は絶対値10¹²以下の整数アフィン式。L>R は0、それ以外では D≠0。C++ は法998244353。',
  derivation:'k=L+i に移し、係数と定数の整数商を多項式に展開する。0≤A,B<D に直すと床値は単調。高さごとに「床値がその高さを超える最初の添字」を求め、添字と高さの役割を交換する。分母が D から A に減るためユークリッド法と同じ回数で止まる。',
  definition:'基礎モーメントは Σ i^p⌊(Ai+B)/D⌋^q。差分 (t+1)^q−t^q と累積べき和で高さ別に足す。ceil(x)=−floor(−x)。',
  proven:true,lower:lower[0],upper:upper[0],divisor:divisor[0],slope:numerator[1],offset:numerator[0],negate:round.name==='ceil',degree,weights
 };
}
function split(x,m){const remainder=(x%m+m)%m;return [(x-remainder)/m,remainder];}
function powers(x,d){const out=[1n];for(let k=1;k<=d;++k)out.push(out[k-1]*x);return out;}
function momentTable(n,a,b,m,d){
 const [qa,aa]=split(a,m),[qb,bb]=split(b,m);
 const mat=Array.from({length:d+1},()=>Array(d+1).fill(0n));
 const sp=powers(n,d+1),pref=Array.from({length:d+1},(_,p)=>prefixPolys[p].reduce((s,c,k)=>s+c*sp[k],0n)/scale);
 for(let p=0;p<=d;++p)mat[p][0]=pref[p];
 const h=n&&aa?(aa*(n-1n)+bb)/m:0n;
 if(h){
  // y_i > t iff i >= floor((m*t+m-bb+aa-1)/aa). Exchange i with t.
  const dual=momentTable(h,m,m-bb+aa-1n,aa,d),hp=powers(h,d);
  for(let p=0;p<d;++p)for(let r=1;p+r<=d;++r){
   let removed=0n;
   for(let t=0;t<r;++t)for(let k=1;k<=p+1;++k)removed+=choose[r][t]*prefixPolys[p][k]*dual[t][k];
   mat[p][r]=pref[p]*hp[r]-removed/scale;
  }
 }
 if(!qa&&!qb)return mat;
 const ap=powers(qa,d),bp=powers(qb,d);
 // Descending r is safe: terms read only column k<=r, and k==r reads exactly this cell.
 for(let r=d;r>0;--r)for(let p=0;p+r<=d;++p){
  let value=mat[p][r];
  for(let k=0;k<r;++k)for(let j=0;j<=r-k;++j)value+=choose[r][k]*choose[r-k][j]*ap[j]*bp[r-k-j]*mat[p+j][k];
  mat[p][r]=value;
 }
 return mat;
}
function value(form,env){
 const x=form.terms.reduce((s,[name,c])=>s+c*BigInt(env[name]),form.c);
 if(abs(x)>LIMIT)throw Error('A, B, D, L, R の絶対値は10^12以下が必要です');
 return x;
}
function evaluate(p,env){
 const L=value(p.lower,env),R=value(p.upper,env);
 if(L>R)return q(0);
 let a=value(p.slope,env),b=value(p.offset,env),m=value(p.divisor,env);
 if(!m)throw Error('ゼロ除算です');
 if(m<0n){m=-m;a=-a;b=-b;}
 if(p.negate){a=-a;b=-b;}
 const table=momentTable(R-L+1n,a,b+a*L,m,p.degree),shift=powers(L,p.degree);
 return p.weights.reduce((sum,w)=>{
  let c=w.coefficient;
  for(const [x,d] of Object.entries(w.coordinates))c=c.mul(BigInt(env[x])**BigInt(d));
  let moment=0n;
  for(let j=0;j<=w.p;++j)moment+=choose[w.p][j]*shift[w.p-j]*table[j][w.r];
  return sum.add(c.mul(p.negate&&w.r%2?-moment:moment));
 },q(0));
}
function cpp(p,{field,lit}){
 const form=f=>'__int128('+f.c+'LL)'+f.terms.map(([name,c])=>'+__int128('+c+'LL)*query.'+field(name)).join('');
 const rows=a=>a.map(row=>'{'+row.join(',')+'}').join(',');
 const d=p.degree,prefix=rows(prefixPolys.slice(0,d+1).map(row=>row.map(c=>lit(new E.Q(c,scale)))));
 const binomial=rows(choose.slice(0,d+1));
 const weights=p.weights.map(w=>{
  const c=p.negate&&w.r%2?w.coefficient.neg():w.coefficient;
  const moment=Array.from({length:w.p+1},(_,j)=>'mint('+choose[w.p][j]+')*shift['+(w.p-j)+']*table['+j+']['+w.r+']').join('+');
  return 'mint('+lit(c)+')'+Object.entries(w.coordinates).map(([x,k])=>'*mint(query.'+field(x)+').pow('+k+')').join('')+'*('+moment+')';
 }).join('+')||'mint(0)';
 const defs=String.raw`
constexpr int fm_degree=${d};
constexpr int fm_choose[fm_degree+1][fm_degree+1]={${binomial}};
constexpr int fm_pref[fm_degree+1][fm_degree+2]={${prefix}};
using fm_wide=__int128;
struct FmTable{
 mint a[fm_degree+1][fm_degree+1];
 mint* operator[](int i){return a[i];}
 const mint* operator[](int i)const{return a[i];}
};
struct FmPowers{
 mint a[fm_degree+1];
 const mint& operator[](int i)const{return a[i];}
};
mint fm_mod(fm_wide x){return static_cast<long long>(x%MOD);}
long long fm_bound(fm_wide x){
 if(x < -1000000000000LL || x > 1000000000000LL)throw runtime_error("floor moment parameters must have abs <= 10^12");
 return static_cast<long long>(x);
}
fm_wide fm_floor(fm_wide x,long long m){return x/m-(x%m<0);}
FmPowers fm_powers(mint x){
 FmPowers out{{1}};
 for(int i=1;i<=fm_degree;++i)out.a[i]=out.a[i-1]*x;
 return out;
}
FmTable fm_moments(long long n,fm_wide a,fm_wide b,long long m) {
 FmTable out{};
 if(n<=8){
  for(long long i=0;i<n;++i){
   const auto ip=fm_powers(i),yp=fm_powers(fm_mod(fm_floor(a*i+b,m)));
   for(int p=0;p<=fm_degree;++p)for(int r=0;p+r<=fm_degree;++r)out[p][r]+=ip[p]*yp[r];
  }
  return out;
 }
 const fm_wide qa=fm_floor(a,m),qb=fm_floor(b,m);
 const long long aa=static_cast<long long>(a-qa*m),bb=static_cast<long long>(b-qb*m);
 for(int p=0;p<=fm_degree;++p){
  mint v=0;
  for(int k=p+1;k>=1;--k)v=v*mint(n)+mint(fm_pref[p][k]);
  out[p][0]=v*mint(n);
 }
 const long long h=static_cast<long long>((fm_wide(aa)*(n-1)+bb)/m);
 if(h){
  // The reciprocal cut preserves p+r and the denominator strictly decreases.
  const auto dual=fm_moments(h,m,m-bb+aa-1,aa);
  const auto hp=fm_powers(h);
  for(int p=0;p<fm_degree;++p)for(int r=1;p+r<=fm_degree;++r){
   mint removed=0;
   for(int t=0;t<r;++t){
    mint suffix=0;
    for(int k=1;k<=p+1;++k)if(fm_pref[p][k])suffix+=mint(fm_pref[p][k])*dual[t][k];
    removed+=mint(fm_choose[r][t])*suffix;
   }
   out[p][r]=out[p][0]*hp[r]-removed;
  }
 }
 const auto ap=fm_powers(fm_mod(qa)),bp=fm_powers(fm_mod(qb));
 if(!ap[1].v&&!bp[1].v)return out;
 for(int r=fm_degree;r>0;--r)for(int p=0;p+r<=fm_degree;++p){
  mint value=out[p][r];
  for(int k=0;k<r;++k)for(int j=0;j<=r-k;++j) {
   if(ap[j].v&&bp[r-k-j].v)value+=mint(fm_choose[r][k]*fm_choose[r-k][j])*ap[j]*bp[r-k-j]*out[p+j][k];
  }
  out[p][r]=value;
 }
 return out;
}
`;
 const body=String.raw`
for(const auto& query:qs){
 const long long L=fm_bound(${form(p.lower)}),R=fm_bound(${form(p.upper)});
 if(L>R)continue;
 long long A=fm_bound(${form(p.slope)}),B=fm_bound(${form(p.offset)}),D=fm_bound(${form(p.divisor)});
 if(!D)throw runtime_error("floor moment division by zero");
 if(D<0){D=-D;A=-A;B=-B;}
 ${p.negate?'A=-A;B=-B;':''}
 const auto table=fm_moments(R-L+1,A,fm_wide(B)+fm_wide(A)*L,D);
 const auto shift=fm_powers(L);
 answer[query.id]=${weights};
}
`;
 return {defs,body};
}
// Count integer points in [L,R]×[D,U] with A*y <= B*x+C, A>0.
// With B>0, the column grows from empty to partial at
// ceil((A*D−C)/B) and to full at ceil((A*U−C)/B). The partial
// column count is floor((B*x+C)/A)−D+1. Mirror x for B<0.
const HP_ID='clipped-half-plane-lattice';
function hpMatch(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [inside,i,L,R]=ast.args;
 if(i.type!=='var'||inside?.type!=='call'||inside.name!=='sum'||inside.args.length!==4)return null;
 const [cell,j,D,min]=inside.args;
 if(j.type!=='var'||i.name===j.name||cell.type!=='num'||!cell.value.eq(1)||
    min.type!=='call'||min.name!=='min'||min.args.length!==2)return null;
 const [x,y]=min.args;
 const isFloor=a=>a.type==='call'&&a.name==='floor'&&a.args.length===1;
 if(isFloor(x)===isFloor(y))return null;
 const rounded=isFloor(x)?x:y,U=isFloor(x)?y:x,frac=rounded.args[0];
 if(frac.type!=='bin'||frac.op!=='/')return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(i.name)||vars.includes(j.name)||
    [...vars,i.name,j.name].some(k=>Object.hasOwn(Object.prototype,k)||k==='prototype'))return null;
 const endpoints=[L,R,D,U,frac.right].map(a=>affine(a,vars));
 const numerator=affine(frac.left,vars,i.name);
 if(!numerator||endpoints.some(x=>!x))return null;
 const divisor=endpoints[4][0];
 if(!divisor.terms.length&&divisor.c<=0n)return null;
 return {id:HP_ID,forms:[...endpoints.map(p=>p[0]),numerator[1],numerator[0]],proven:true,
  name:'長方形と有理一次不等式の格子点数 → floor_sum',
  cost:'1クエリ O(T + log(A+1)) 回の整数算術、追加メモリ O(1)。T は係数と端点の一次式の項数。幅や高さには依存しない。',
  condition:'x∈[L,R]、y∈[D,U] の両端を含む。L,R,D,U,A,B,C は入力の整数一次式で各値の絶対値≤10¹²。L>R は0で分母を評価しない。それ以外では A>0、D>U は0。C++ は法998244353。',
  definition:'閉長方形にあり、A·y ≤ B·x+C を満たす整数点 (x,y) の個数を求める。',
  derivation:'B<0 なら x→−x、B=0 なら全列が同じ。B>0 なら B·x+C が A·D と A·U に達する添字で空・途中・全高に分ける。途中の列だけ床和をユークリッド法で計算する。'};
}
const hpFloor=(x,d)=>x/d-(x%d<0n?1n:0n);
const hpCeil=(x,d)=>x/d+(x%d>0n?1n:0n);
function hpFloorSum(n,m,a,b){
 let ans=0n;
 for(;;){
  const qa=hpFloor(a,m),qb=hpFloor(b,m);
  ans+=n*(n-1n)/2n*qa+n*qb;
  a-=qa*m;b-=qb*m;
  const y=a*n+b;if(y<m)return ans;
  n=y/m;b=y%m;[a,m]=[m,a];
 }
}
function hpEval(plan,env){
 const bound=f=>{
  const x=f.terms.reduce((s,[name,c])=>s+c*BigInt(env[name]),f.c);
  if(abs(x)>LIMIT)throw Error('長方形の端点と A, B, C の絶対値は10¹²以下です');
  return x;
 };
 let [L,R]=plan.forms.slice(0,2).map(bound);
 if(L>R)return q(0);
 let [D,U,A,B,C]=plan.forms.slice(2).map(bound);
 if(A<=0n)throw Error('半平面の分母 A は正の整数が必要です');
 if(D>U)return q(0);
 if(B===0n){const h=hpFloor(C,A);return q(h<D?0n:(R-L+1n)*((h<U?h:U)-D+1n));}
 if(B<0n){[L,R]=[-R,-L];B=-B;}
 const end=R+1n,clip=x=>x<L?L:x>end?end:x;
 const l=clip(hpCeil(A*D-C,B)),r=clip(hpCeil(A*U-C,B)),n=r-l;
 return q((end-r)*(U-D+1n)+(n?hpFloorSum(n,A,B,B*l+C)+n*(1n-D):0n));
}
const hpDefs=String.raw`
using hp_wide=__int128;
hp_wide hp_floor(hp_wide x,hp_wide d){return x/d-(x%d<0);}
hp_wide hp_ceil(hp_wide x,hp_wide d){return x/d+(x%d>0);}
// n <= 2*10^12+1, a,m <= 10^12, |b| <= 10^24+10^12.
// The first signed contributions total <5*10^36 in absolute value;
// after normalization the nonnegative residual is at most n*(n−1)/2.
hp_wide hp_floor_sum(hp_wide n,hp_wide m,hp_wide a,hp_wide b){
 hp_wide ans=0;
 for(;;){
  const hp_wide qa=hp_floor(a,m),qb=hp_floor(b,m);
  ans+=n*(n-1)/2*qa+n*qb;
  a-=qa*m;b-=qb*m;
  const hp_wide y=a*n+b;
  if(y<m)return ans;
  n=y/m;b=y%m;swap(a,m);
 }
}
`;
function hpCpp(plan,{field,bindings}){
 const raw=f=>'__int128('+f.c+'LL)'+f.terms.map(([name,c])=>'+__int128('+c+'LL)*'+field(name)).join('');
 const arg=(name,i)=>name+'=checked_signed('+raw(plan.forms[i])+')';
 const body=String.raw`for(auto q:qs){${bindings}
 hp_wide ${[arg('L',0),arg('R',1)].join(',')};if(L>R)continue;
 hp_wide ${['D','U','A','B','C'].map((name,i)=>arg(name,i+2)).join(',')};
 if(A<=0)throw runtime_error("clipped half-plane requires A > 0");
 if(D>U)continue;
 hp_wide answer_count=0;
 if(!B){
  const auto y=hp_floor(C,A);
  if(y>=D)answer_count=(R-L+1)*(min(U,y)-D+1);
 }else{
  if(B<0){swap(L,R);L=-L;R=-R;B=-B;}
  const hp_wide end=R+1;
  const auto clip=[&](hp_wide x){return min(end,max(L,x));};
  const hp_wide l=clip(hp_ceil(A*D-C,B)),r=clip(hp_ceil(A*U-C,B)),n=r-l;
  answer_count=(end-r)*(U-D+1);
  if(n)answer_count+=hp_floor_sum(n,A,B,B*l+C)+n*(1-D);
 }
 answer[q.id]=mint(static_cast<long long>(answer_count%MOD));
}`;
 return {defs:hpDefs,body};
}
const clippedHalfPlane={ID:HP_ID,match:hpMatch,evalAt:hpEval,cpp:hpCpp};

root.SigmaFloorMoments={match,evaluate,cpp,clippedHalfPlane};
if(typeof module!=='undefined')module.exports=root.SigmaFloorMoments;
})(typeof globalThis!=='undefined'?globalThis:this);
