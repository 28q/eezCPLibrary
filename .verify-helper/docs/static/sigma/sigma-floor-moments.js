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
const affineValue=(form,env)=>form.terms.reduce((s,[name,c])=>s+c*BigInt(env[name]),form.c);
function value(form,env){
 const x=affineValue(form,env);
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
function cppDefs(d,lit){
 const rows=a=>a.map(row=>'{'+row.join(',')+'}').join(',');
 const prefix=rows(prefixPolys.slice(0,d+1).map(row=>row.map(c=>lit(new E.Q(c,scale)))));
 const binomial=rows(choose.slice(0,d+1));
 const reciprocal=d>=4?String.raw`  for(int p=0;p<fm_degree;++p){
   // The projection depends on p,t but not the requested height power r.
   mint fm_projection[fm_degree];
   for(int t=0;t<fm_degree-p;++t){
    mint value=0;
    for(int k=1;k<=p+1;++k)if(fm_pref[p][k])value+=mint(fm_pref[p][k])*dual[t][k];
    fm_projection[t]=value;
   }
   for(int r=1;p+r<=fm_degree;++r){
    mint removed=0;
    for(int t=0;t<r;++t)removed+=mint(fm_choose[r][t])*fm_projection[t];
    out[p][r]=out[p][0]*hp[r]-removed;
   }
  }`:String.raw`  for(int p=0;p<fm_degree;++p)for(int r=1;p+r<=fm_degree;++r){
   mint removed=0;
   for(int t=0;t<r;++t){
    mint suffix=0;
    for(int k=1;k<=p+1;++k)if(fm_pref[p][k])suffix+=mint(fm_pref[p][k])*dual[t][k];
    removed+=mint(fm_choose[r][t])*suffix;
   }
   out[p][r]=out[p][0]*hp[r]-removed;
  }`;
 const translation=d>=4?String.raw` // Reuse the expansion coefficients for (qa*x+qb)^s across all p,r.
 FmTable kernel{};
 for(int s=1;s<=fm_degree;++s)for(int j=0;j<=s;++j)
  kernel[s][j]=mint(fm_choose[s][j])*ap[j]*bp[s-j];
 for(int r=fm_degree;r>0;--r)for(int p=0;p+r<=fm_degree;++p){
  mint value=out[p][r];
  for(int k=0;k<r;++k){
   const auto* row=kernel[r-k];
   mint shifted=0;
   for(int j=0;j<=r-k;++j)if(row[j].v)shifted+=row[j]*out[p+j][k];
   value+=mint(fm_choose[r][k])*shifted;
  }
  out[p][r]=value;
 }`:String.raw` for(int r=fm_degree;r>0;--r)for(int p=0;p+r<=fm_degree;++p){
  mint value=out[p][r];
  for(int k=0;k<r;++k)for(int j=0;j<=r-k;++j) {
   if(ap[j].v&&bp[r-k-j].v)value+=mint(fm_choose[r][k]*fm_choose[r-k][j])*ap[j]*bp[r-k-j]*out[p+j][k];
  }
  out[p][r]=value;
 }`;
 return String.raw`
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
${reciprocal}
 }
 const auto ap=fm_powers(fm_mod(qa)),bp=fm_powers(fm_mod(qb));
 if(!ap[1].v&&!bp[1].v)return out;
${translation}
 return out;
}
`;
}
function cpp(p,{field,lit}){
 const form=f=>'__int128('+f.c+'LL)'+f.terms.map(([name,c])=>'+__int128('+c+'LL)*query.'+field(name)).join('');
 const weights=p.weights.map(w=>{
  const c=p.negate&&w.r%2?w.coefficient.neg():w.coefficient;
  const moment=Array.from({length:w.p+1},(_,j)=>'mint('+choose[w.p][j]+')*shift['+(w.p-j)+']*table['+j+']['+w.r+']').join('+');
  return 'mint('+lit(c)+')'+Object.entries(w.coordinates).map(([x,k])=>'*mint(query.'+field(x)+').pow('+k+')').join('')+'*('+moment+')';
 }).join('+')||'mint(0)';
 const defs=cppDefs(p.degree,lit);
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
// With half-plane inputs n<=2*10^12+1, |a|,m<=10^12, |b|<=10^24+10^12.
// Radix callers permit larger m, with the shifted bounds documented there.
// The first signed contributions total <5*10^36 in either backend;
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

// For each lower/upper pair, keep only the columns where both are active
// (earliest index wins ties) and the real interval is nonempty. Floors/ceils
// preserve ordering, and if g<=h then floor(h)-ceil(g)+1 >= 0, so there is
// no need to split again when the number of integer points oscillates.
const STRIP_ID='rational-strip-lattice';
function stripMatch(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [inside,i,L,R]=ast.args;
 if(i.type!=='var'||inside?.type!=='call'||inside.name!=='sum'||inside.args.length!==4)return null;
 const [cell,j,lo,hi]=inside.args;
 if(j.type!=='var'||i.name===j.name||cell.type!=='num'||!cell.value.eq(1))return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(i.name)||vars.includes(j.name)||
    [...vars,i.name,j.name].some(k=>Object.hasOwn(Object.prototype,k)||k==='prototype'))return null;
 const ends=[L,R].map(x=>affine(x,vars));
 if(ends.some(x=>!x))return null;
 function boundary(expr,ext,round){
  const options=expr.type==='call'&&expr.name===ext?expr.args:[expr];
  if(options.length>2)return null;
  const isRound=x=>x.type==='call'&&x.name===round&&x.args.length===1;
  if(options.filter(isRound).length!==1)return null;
  const rows=[];
  for(const x of options){
   if(!isRound(x)){
    const f=affine(x,vars);
    if(!f)return null;
    rows.push({a:{c:1n,terms:[]},b:{c:0n,terms:[]},c:f[0]});
    continue;
   }
   const frac=x.args[0];
   if(frac.type!=='bin'||frac.op!=='/')return null;
   const d=affine(frac.right,vars),num=affine(frac.left,vars,i.name);
   if(!d||!num||(!d[0].terms.length&&d[0].c<=0n))return null;
   rows.push({a:d[0],b:num[1],c:num[0]});
  }
  return rows;
 }
 const lower=boundary(lo,'max','ceil'),upper=boundary(hi,'min','floor');
 if(!lower||!upper)return null;
 return {id:STRIP_ID,ends:ends.map(f=>f[0]),lower,upper,proven:true,
  name:'有理一次式で挟まれた格子点数 → 区間分割と floor_sum',
  cost:'1クエリ O(T + log(Aₗ+1) + log(Aᵤ+1)) 回の整数算術、追加メモリ O(1)。T は係数・端点・上下限の一次式の項数。実行時間は区間幅に依存しない。',
  condition:'左右端は両端を含む。ceil の下限と floor の上限を各1本指定し、それぞれ max / min で整数の水平境界を1本追加できる。分母 Aₗ,Aᵤ は正、各係数・水平境界・左右端は絶対値≤10¹²の整数一次式。L>R は0で上下限を評価しない。C++ は法998244353。',
  definition:'x∈[L,R] に対し、有理一次式の下限と上限に挟まれた整数点 (x,y) の個数を求める。指定があれば水平境界も満たす点に限る。',
  derivation:'実数として最大の下限と最小の上限がどの式かで最大4区間に分ける。同じ値なら先の式を採用。下限 g(x)≤上限 h(x) の範囲だけ、各列の点数 floor(h(x))+floor(−g(x))+1 を2つの床和に分ける。'+
   (lower.length+upper.length>2?' 生成 C++ では実行可能な列を先に求め、上下の境界を独立に合計する。':'')};
}
function stripEval(plan,env){
 const bound=f=>{
  const x=f.terms.reduce((s,[name,c])=>s+c*BigInt(env[name]),f.c);
  if(abs(x)>LIMIT)throw Error('有理一次式の係数と端点の絶対値は10¹²以下です');
  return x;
 };
 const [L,R]=plan.ends.map(bound);
 if(L>R)return q(0);
 const line=f=>{
  const a=bound(f.a),b=bound(f.b),c=bound(f.c);
  if(a<=0n)throw Error('上下限の分母は正の整数が必要です');
  return {a,b,c};
 };
 const lower=plan.lower.map(line),upper=plan.upper.map(line);
 let sum=0n;
 for(const [i,g] of lower.entries())for(const [j,h] of upper.entries()){
  let l=L,r=R,valid=true;
  // f(x)>=g(x), or f(x)>g(x) if an earlier bound would win equality.
  function requireGe(f,g,strict){
   const m=f.b*g.a-g.b*f.a,c=f.c*g.a-g.c*f.a-(strict?1n:0n);
   if(m>0n){const x=hpCeil(-c,m);if(x>l)l=x;}
   else if(m<0n){const x=hpFloor(c,-m);if(x<r)r=x;}
   else if(c<0n)valid=false;
  }
  for(const [k,x] of lower.entries())if(k!==i)requireGe(g,x,k<i);
  for(const [k,x] of upper.entries())if(k!==j)requireGe(x,h,k<j);
  requireGe(h,g,false);
  if(valid&&l<=r){
   const n=r-l+1n;
   sum+=hpFloorSum(n,h.a,h.b,h.b*l+h.c)+hpFloorSum(n,g.a,-g.b,-g.b*l-g.c)+n;
  }
 }
 return q(sum);
}
function stripCpp(plan,{field,bindings}){
 const raw=f=>'__int128('+f.c+'LL)'+f.terms.map(([name,c])=>'+__int128('+c+'LL)*'+field(name)).join('');
 const form=f=>'checked_signed('+raw(f)+')';
 const row=x=>'{'+[x.a,x.b,x.c].map(form).join(',')+'}';
 const lines=(name,a)=>name+'['+a.length+']={'+a.map(row).join(',')+'}';
 if(plan.lower.length>1||plan.upper.length>1){
  const lower=plan.lower.length===1?'range_sum(negate(lower[0]),l,end)':'envelope(negate(lower[0]),negate(lower[1]))';
  const upper=plan.upper.length===1?'range_sum(upper[0],l,end)':'envelope(upper[0],upper[1])';
  const body=String.raw`for(auto q:qs){${bindings}
 const hp_wide L=${form(plan.ends[0])},R=${form(plan.ends[1])};if(L>R)continue;
 struct Line {hp_wide a,b,c;};
 const Line ${lines('lower',plan.lower)},${lines('upper',plan.upper)};
 for(auto g:lower)if(g.a<=0)throw runtime_error("rational strip requires positive denominators");
 for(auto h:upper)if(h.a<=0)throw runtime_error("rational strip requires positive denominators");
 hp_wide l=L,r=R;bool valid=true;
 // max(lower) <= min(upper) iff every pair has lower <= upper.
 for(auto g:lower)for(auto h:upper){
  const hp_wide b=h.b*g.a-g.b*h.a,c=h.c*g.a-g.c*h.a;
  if(b>0)l=max(l,hp_ceil(-c,b));
  else if(b<0)r=min(r,hp_floor(c,-b));
  else if(c<0)valid=false;
 }
 if(!valid||l>r)continue;
 const hp_wide end=r+1;
 const auto range_sum=[](Line x,hp_wide from,hp_wide to)->hp_wide{
  if(from>=to)return 0;
  if(!x.b)return (to-from)*hp_floor(x.c,x.a);
  return hp_floor_sum(to-from,x.a,x.b,x.b*from+x.c);
 };
 const auto negate=[](Line x){return Line{x.a,-x.b,-x.c};};
 // A two-line minimum switches at most once, independent of the other envelope.
 const auto envelope=[&](Line x,Line y){
  const hp_wide b=y.b*x.a-x.b*y.a,c=y.c*x.a-x.c*y.a;
  if(!b)return range_sum(c>=0?x:y,l,end);
  // |b*l+c|, |b*r+c| <= 2*10^36+2*10^24. If the winner
  // changes, the integer switch lies in (l,r] without extra clipping.
  const bool first=b*l+c>=0,last=b*r+c>=0;
  if(first==last)return range_sum(first?x:y,l,end);
  const auto t=b>0?hp_ceil(-c,b):hp_floor(c,-b)+1;
  return first?range_sum(x,l,t)+range_sum(y,t,end):range_sum(y,l,t)+range_sum(x,t,end);
 };
 const hp_wide total=end-l+${lower}+${upper};
 answer[q.id]=mint(static_cast<long long>(total%MOD));
}`;
  return {defs:hpDefs,body};
 }
 const body=String.raw`for(auto q:qs){${bindings}
 const hp_wide L=${form(plan.ends[0])},R=${form(plan.ends[1])};if(L>R)continue;
 struct Line {hp_wide a,b,c;};
 const Line ${lines('lower',plan.lower)},${lines('upper',plan.upper)};
 for(auto g:lower)if(g.a<=0)throw runtime_error("rational strip requires positive denominators");
 for(auto h:upper)if(h.a<=0)throw runtime_error("rational strip requires positive denominators");
 hp_wide total=0;
 for(size_t i=0;i<size(lower);i++)for(size_t j=0;j<size(upper);j++){
  const auto g=lower[i],h=upper[j];
  hp_wide l=L,r=R;bool valid=true;
  // |m|,|c| <= 2*10^24+1. Only division, no endpoint product.
  const auto require_ge=[&](Line f,Line g,bool strict){
   const hp_wide m=f.b*g.a-g.b*f.a,c=f.c*g.a-g.c*f.a-strict;
   if(m>0)l=max(l,hp_ceil(-c,m));
   else if(m<0)r=min(r,hp_floor(c,-m));
   else if(c<0)valid=false;
  };
  for(size_t k=0;k<size(lower);k++)if(k!=i)require_ge(g,lower[k],k<i);
  for(size_t k=0;k<size(upper);k++)if(k!=j)require_ge(upper[k],h,k<j);
  require_ge(h,g,false);
  if(valid&&l<=r){
   const hp_wide n=r-l+1;
   // Reuse the signed floor_sum bounds. Each answer uses disjoint columns;
   // even two signed sums plus n over all columns have magnitude <10^37.
   total+=hp_floor_sum(n,h.a,h.b,h.b*l+h.c)+hp_floor_sum(n,g.a,-g.b,-g.b*l-g.c)+n;
  }
 }
 answer[q.id]=mint(static_cast<long long>(total%MOD));
}`;
 return {defs:hpDefs,body};
}
const rationalStrip={ID:STRIP_ID,match:stripMatch,evalAt:stripEval,cpp:stripCpp};

// A threshold on the affine residue is the difference of two floor heights:
// d=q−q'=[r<t]. Then q*d=(q²−q'²+d)/2, so moments of degree two suffice.
const RES_ID='clipped-affine-residue-sum';
function residueMatch(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,k,L,R]=ast.args;
 if(k.type!=='var'||body.type!=='call')return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k.name)||
    [...vars,k.name].some(x=>Object.hasOwn(Object.prototype,x)||x==='prototype'))return null;
 const rem=x=>x?.type==='call'&&x.name==='mod'&&x.args.length===2;
 const difference=x=>x?.type==='bin'&&x.op==='-';
 const zero=x=>x.type==='num'&&x.value.eq(0);
 const same=(x,y)=>E.format(x)===E.format(y);
 let atom,threshold,kind;
 if(body.name==='min'&&body.args.length===2){
  if(rem(body.args[0])===rem(body.args[1]))return null;
  const [u,v]=rem(body.args[0])?body.args:[...body.args].reverse();
  atom=u;
  if(difference(v)&&same(v.left,u.args[1])&&same(v.right,u))kind='circle';
  else{kind='min';threshold=v;}
 }else if(body.name==='max'&&body.args.length===2){
  const [u,v]=zero(body.args[0])?body.args:[...body.args].reverse();
  if(!zero(u)||!difference(v)||!rem(v.left))return null;
  atom=v.left;threshold=v.right;kind='excess';
 }else if(body.name==='abs'&&body.args.length===1&&difference(body.args[0])){
  const {left,right}=body.args[0];
  if(rem(left)===rem(right))return null;
  [atom,threshold]=rem(left)?[left,right]:[right,left];kind='distance';
 }else return null;
 const ordinary=[L,R,atom.args[1],...(threshold?[threshold]:[])].map(x=>affine(x,vars));
 const numer=affine(atom.args[0],vars,k.name);
 if(!numer||ordinary.some(x=>!x))return null;
 const label={min:'剰余の上限クリップ',excess:'剰余の上限超過分',distance:'剰余と目標値の絶対距離',circle:'円周上で原点までの距離'}[kind];
 const [lower,upper,m]=ordinary.map(parts=>parts[0]);
 // Every origin-based grid contains this cell. Only block when the existing
 // residue evaluator and generated C++ unconditionally reject that same cell.
 const gridBlocked=lower.c<=upper.c&&m.c<=0n;
 const gridReason=gridBlocked?'全表が必ず含む全座標0の点で、区間が空でなく剰余の法 M = '+m.c+' です。クエリ列で M > 0 の点を指定してください。':'';
 return {id:RES_ID,kind,lower,upper,m,grid:!gridBlocked,gridReason,
  t:threshold?ordinary[3][0]:null,a:numer[1],b:numer[0],proven:true,
  name:label+'の区間和 → 床関数の混合モーメント',
  cost:'1クエリ O(T + log(M+1)) 回の整数算術、再帰スタック O(log(M+1))。T は入力一次式の項数。区間幅・周期の全走査は不要。',
  condition:'r=mod(Ak+B,M)、L≤k≤R。L,R,A,B,M と目標値は絶対値10¹²以下の整数一次式。空区間は0、それ以外は M>0。C++ は法998244353。',
  definition:{min:'各剰余を目標値で上から切った min(r,t) を合計する。',excess:'各剰余の目標値を超えた分 max(0,r−t) を合計する。',distance:'各剰余と目標値の距離 |r−t| を合計する。',circle:'0 と r を円周 M の上に置き、短い弧の長さ min(r,M−r) を合計する。'}[kind],
  derivation:'0<t<M では q=⌊x/M⌋, q′=⌊(x−t)/M⌋ と置くと d=q−q′ は r<t の指示値。r·d=x·d−M(q²−q′²+d)/2 より、次数2までの床モーメントで閾値より小さい個数と和が求まる。'};
}
class ResidueModulusError extends Error {}
function residueEval(p,env){
 const L=value(p.lower,env),R=value(p.upper,env);
 if(L>R)return q(0);
 const m=value(p.m,env);
 if(m<=0n)throw new ResidueModulusError('剰余の法 M は正の整数が必要です（M = '+m+'）。');
 const A=value(p.a,env),B=value(p.b,env),n=R-L+1n;
 const a=split(A,m)[1],b=split(A*L+B,m)[1],t=p.t===null?(m+1n)/2n:value(p.t,env);
 if(!a||n<=8n){
  const score=r=>p.kind==='min'?(r<t?r:t):p.kind==='excess'?(r>t?r-t:0n):
   p.kind==='distance'?abs(r-t):(r<m-r?r:m-r);
  if(!a)return q(n*score(b));
  let out=0n;for(let i=0n;i<n;i++)out+=score((a*i+b)%m);
  return q(out);
 }
 const f=momentTable(n,a,b,m,2);
 const total=a*f[1][0]+b*n-m*f[0][1];
 let below=0n,minimum=n*t;
 if(t>=m){below=n;minimum=total;}
 else if(t>0n){
  const g=momentTable(n,a,b-t,m,2);
  below=f[0][1]-g[0][1];
  const belowSum=a*(f[1][1]-g[1][1])+b*below-m*((f[0][2]-g[0][2]+below)/2n);
  minimum=belowSum+t*(n-below);
 }
 return q(p.kind==='min'?minimum:p.kind==='excess'?total-minimum:
  p.kind==='distance'?total+n*t-2n*minimum:2n*minimum-total-(m%2n)*(n-below));
}
function residueCpp(p,{field,lit,bindings}){
 const form=f=>'fm_bound(__int128('+f.c+'LL)'+f.terms.map(([name,c])=>'+__int128('+c+'LL)*'+field(name)).join('')+')';
 const score={min:'min(r,t)',excess:'max(0LL,r-t)',distance:'llabs(r-t)',circle:'min(r,m-r)'}[p.kind];
 const result={min:'minimum',excess:'total-minimum',distance:'total+mint(n)*mint(t)-mint(2)*minimum',
  circle:'mint(2)*minimum-total-mint(m%2)*(mint(n)-below)'}[p.kind];
 // A residue is in [0,m); constant scores still follow all input checks.
 const trivial=p.kind==='min'?'if(t<=0){answer[q.id]=mint(n)*mint(t);continue;}':p.kind==='excess'?'if(t>=m-1)continue;':'';
 const body=String.raw`
const mint half=(MOD+1)/2;
for(auto q:qs){${bindings}
 const long long L=${form(p.lower)},R=${form(p.upper)};if(L>R)continue;
 const long long m=${form(p.m)};
 if(m<=0)throw runtime_error("affine residue sum requires positive modulus");
 const long long A=${form(p.a)},B=${form(p.b)},t=${p.t===null?'(m+1)/2':form(p.t)},n=R-L+1;
 ${trivial}
 const auto mod=[&](__int128 x){
  const long long r=static_cast<long long>(x%m);
  return r<0?r+m:r;
 };
 const long long a=mod(A),b=mod(__int128(A)*L+B);
 const auto score=[&](long long r){return ${score};};
 if(!a){answer[q.id]=mint(n)*mint(score(b));continue;}
 if(n<=8){
  mint total=0;for(long long i=0;i<n;i++)total+=mint(score((a*i+b)%m));
  answer[q.id]=total;continue;
 }
 const auto f=fm_moments(n,a,b,m);
 const mint total=mint(a)*f[1][0]+mint(b)*mint(n)-mint(m)*f[0][1];
 mint below=0,minimum=mint(n)*mint(t);
 if(t>=m){below=mint(n);minimum=total;}
 else if(t>0){
  const auto g=fm_moments(n,a,b-t,m);
  below=f[0][1]-g[0][1];
  const mint below_sum=mint(a)*(f[1][1]-g[1][1])+mint(b)*below-
   mint(m)*half*(f[0][2]-g[0][2]+below);
  minimum=below_sum+mint(t)*(mint(n)-below);
 }
 answer[q.id]=${result};
}
`;
 return {defs:cppDefs(2,lit),body};
}
const clippedResidue={ID:RES_ID,match:residueMatch,evalAt:residueEval,cpp:residueCpp,
 isInvalidModulus:error=>error instanceof ResidueModulusError};
// Score canonical radix digits on an integer arithmetic progression.
// Split off negative values first; each absolute-value block is monotone.
const DIGIT_ID='affine-radix-digit-sum';
function digitMatch(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,k,L,R]=ast.args;
 if(k.type!=='var'||body.type!=='call'||!['digit_sum','digit_count'].includes(body.name))return null;
 const count=body.name==='digit_count';
 if(body.args.length!==(count?3:2))return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k.name)||
    [...vars,k.name].some(name=>Object.hasOwn(Object.prototype,name)||name==='prototype'))return null;
 const [x,b,digit]=body.args;
 const argument=x.type==='call'&&x.name==='abs'&&x.args.length===1?x.args[0]:x;
 const forms=[L,R,b,...(count?[digit]:[])].map(y=>affine(y,vars));
 const ab=affine(argument,vars,k.name);
 if(!ab||forms.some(y=>!y))return null;
 return {id:DIGIT_ID,lower:forms[0][0],upper:forms[1][0],base:forms[2][0],
  digit:count?forms[3][0]:null,a:ab[1],b:ab[0],proven:true,
  name:count?'等差数列の指定桁の出現回数 → floor_sum':'等差数列の桁和の総和 → floor_sum',
  cost:'1クエリ O(T+D·log(|A|+2)) 回の整数算術、追加メモリ O(1)。D は |Ak+B| の最大桁数、T は入力一次式の項数。',
  condition:'2≤b≤36。指定の桁 d は 0≤d<b。L,R,A,B,b,d は絶対値10¹²以下の整数一次式。L>R は0。負の値は絶対値の桁を読み、0 は桁0を1個持つ。先頭の0は数えない。C++ は法998244353。',
  definition:count?'閉区間 L..R の各 k について、|Ak+B| の b 進表記に現れる桁 d の個数を合計する。':'閉区間 L..R の各 k について、|Ak+B| の b 進表記の桁和を合計する。',
  derivation:count?'符号で区切って非負の等差数列にする。桁位置 p=b^j の桁が d となる個数は、⌊(x−dp)/(bp)⌋−⌊(x−(d+1)p)/(bp)⌋ の和。上の桁では先頭の0を除く。':'符号で区切って非負の等差数列にする。桁和は x−(b−1)Σ_{j≥1}⌊x/b^j⌋。床和をユークリッド法でまとめて計算する。'};
}
class DigitInputError extends RangeError {}
function digitInputs(p,env){
 const read=(form,name)=>{
  const x=affineValue(form,env);
  if(abs(x)>LIMIT)throw new DigitInputError(name+'の絶対値は10^12以下が必要です');
  return x;
 };
 const L=read(p.lower,'下限'),R=read(p.upper,'上限');
 if(L>R)return null;
 const base=read(p.base,'進法'),digit=p.digit===null?null:read(p.digit,'指定の桁');
 if(base<2n||base>36n)throw new DigitInputError('進法は2〜36です');
 if(digit!==null&&(digit<0n||digit>=base))throw new DigitInputError('指定の桁は0以上、進法未満です');
 return {L,R,base,digit,A:read(p.a,'傾き'),B:read(p.b,'切片')};
}
function digitInputIssue(p,env){
 try{digitInputs(p,env);return '';}
 catch(error){if(error instanceof DigitInputError)return error.message;throw error;}
}
function digitEval(p,env){
 const inputs=digitInputs(p,env);
 if(!inputs)return q(0);
 const {L,R,base,digit,A,B}=inputs,w=R-L+1n,step=abs(A),start=A*(A<0n?R:L)+B;
 const single=x=>{
  let score=0n;
  do{const d=x%base;score+=digit===null?d:(d===digit?1n:0n);x/=base;}while(x);
  return score;
 };
 function block(n,x){
  if(!n)return 0n;
  if(!step)return n*single(x);
  if(n<=4n){let v=0n;for(let j=0n;j<n;j++)v+=single(x+step*j);return v;}
  const top=x+step*(n-1n);
  if(digit===null){
   let v=n*x+step*n*(n-1n)/2n;
   for(let pp=base;pp<=top;pp*=base)v-=(base-1n)*hpFloorSum(n,pp,step,x);
   return v;
  }
  let v=0n;
  for(let pp=1n;pp<=top||pp===1n;pp*=base){
   const m=pp*base;
   v+=hpFloorSum(n,m,step,x-digit*pp)-hpFloorSum(n,m,step,x-(digit+1n)*pp);
   if(digit===0n&&pp>1n&&x<pp){
    const before=hpCeil(pp-x,step);
    v-=before<n?before:n;
   }
  }
  return v;
 }
 if(start>=0n||!step)return q(block(w,abs(start)));
 const before=hpCeil(-start,step),neg=before<w?before:w;
 return q(block(neg,-(start+step*(neg-1n)))+block(w-neg,start+step*neg));
}
function digitCpp(p,{field,bindings}){
 const form=f=>'checked_signed(__int128('+f.c+'LL)'+f.terms.map(([name,c])=>'+__int128('+c+'LL)*'+field(name)).join('')+')';
 const count=p.digit!==null;
 const score=count?'score+=(x%base==digit);':'score+=static_cast<long long>(x%base);';
 const loop=count?String.raw`
  hp_wide out=0;
  for(hp_wide pp=1;pp<=top||pp==1;pp*=base){
   const hp_wide m=pp*base;
   out+=hp_floor_sum(n,m,step,x-digit*pp)-hp_floor_sum(n,m,step,x-(digit+1)*pp);
   if(!digit&&pp>1&&x<pp)out-=min(n,hp_ceil(pp-x,step));
  }
  return out;
 `:String.raw`
  hp_wide out=n*x+step*n*(n-1)/2;
  for(hp_wide pp=base;pp<=top;pp*=base)out-=(base-1)*hp_floor_sum(n,pp,step,x);
  return out;
 `;
 const body=String.raw`
for(auto q:qs){${bindings}
 const long long L=${form(p.lower)},R=${form(p.upper)};if(L>R)continue;
 const long long base=${form(p.base)};
 ${count?'const long long digit='+form(p.digit)+';':''}
 if(base<2||base>36${count?'||digit<0||digit>=base':''})throw runtime_error("digit range requires base 2..36 and a valid digit");
 const long long A=${form(p.a)},B=${form(p.b)};
 const hp_wide step=llabs(A),w=R-L+1,start=hp_wide(A)*(A<0?R:L)+B;
 const auto single=[&](hp_wide x){
  long long score=0;
  do{${score} x/=base;}while(x);
  return score;
 };
 const auto block=[&](hp_wide n,hp_wide x)->hp_wide{
  if(!n)return 0;
  if(!step)return n*single(x);
  if(n<=4){
   hp_wide out=0;
   for(hp_wide j=0;j<n;j++)out+=single(x+step*j);
   return out;
  }
  // x,top <= 10^24+10^12; pp*base <= 36*top. In hp_floor_sum
  // normalized numerator slopes are <= 10^12 before and after reciprocity.
  // n <= 2*10^12+1, and integer intermediate sums are <5*10^36.
  const hp_wide top=x+step*(n-1);
  ${loop}
 };
 hp_wide out;
 if(start>=0||!step)out=block(w,start<0?-start:start);
 else{
  const auto neg=min(w,hp_ceil(-start,step));
  out=block(neg,-(start+step*(neg-1)))+block(w-neg,start+step*neg);
 }
 answer[q.id]=mint(static_cast<long long>(out%MOD));
}
`;
 return {defs:hpDefs,body};
}
const radixDigits={ID:DIGIT_ID,match:digitMatch,evalAt:digitEval,inputIssue:digitInputIssue,cpp:digitCpp};
root.SigmaFloorMoments={match,evaluate,cpp,clippedHalfPlane,rationalStrip,clippedResidue,radixDigits};
if(typeof module!=='undefined')module.exports=root.SigmaFloorMoments;
})(typeof globalThis!=='undefined'?globalThis:this);
