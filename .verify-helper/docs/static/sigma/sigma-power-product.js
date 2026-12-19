(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q,ID='power-polynomial-product',LIMIT=1000000000000n,MOD=998244353n,PERIOD=MOD-1n,MAX=6;
const abs=x=>x<0n?-x:x;
const mod=(x,m)=>(x%m+m)%m;
const bits=x=>abs(x).toString(2).length;
function literal(a){
 if(a.type==='num')return a.value;
 if(a.type==='neg'){const x=literal(a.x);return x===null?null:x.neg();}
 return null;
}
function endpoint(a){
 if(a.type==='num')return a.value.b===1n&&abs(a.value.a)<=LIMIT;
 if(a.type==='var')return true;
 if(a.type==='neg')return endpoint(a.x);
 if(a.type==='bin')return ['+','-','*'].includes(a.op)&&endpoint(a.left)&&endpoint(a.right);
 return a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2&&a.args.every(endpoint);
}
function endValue(a,env){
 if(a.type==='num')return a.value.a;
 if(a.type==='var')return BigInt(env[a.name]);
 if(a.type==='neg')return -endValue(a.x,env);
 if(a.type==='call'){
  const [l,r]=a.args.map(x=>endValue(x,env));
  return (a.name==='min'?l<r:l>r)?l:r;
 }
 const l=endValue(a.left,env),r=endValue(a.right,env),x=a.op==='+'?l+r:a.op==='-'?l-r:l*r;
 if(abs(x)>LIMIT)throw Error('端点式の途中値と最終値の絶対値は10^12以下が必要です');
 return x;
}
function intPoly(a){
 if(a.type==='var')return true;
 if(a.type==='num')return a.value.b===1n;
 if(a.type==='neg')return intPoly(a.x);
 if(a.type!=='bin'||!intPoly(a.left))return false;
 if(a.op==='^'){
  const e=literal(a.right);
  return e!==null&&e.b===1n&&e.a>=0n&&e.a<=8n;
 }
 return ['+','-','*'].includes(a.op)&&intPoly(a.right);
}
function affine(a,vars,k=null){
 if(!intPoly(a))return null;
 const poly=O.multivariate(a,k===null?vars:[...vars,k]);
 if(!poly)return null;
 let c=0n,slope=0n;const terms=[];
 for(const {coefficient,powers} of poly){
  if(coefficient.b!==1n||abs(coefficient.a)>LIMIT)return null;
  const v=Object.entries(powers);
  if(!v.length){c=coefficient.a;continue;}
  if(v.length!==1||v[0][1]!==1)return null;
  const [[x]]=v;
  if(x===k)slope=coefficient.a;
  else if(vars.includes(x))terms.push([x,coefficient.a]);
  else return null;
 }
 return {c,slope,terms};
}
function basePlan(a,vars){
 const n=literal(a);
 if(n)return n.b%MOD===0n||bits(n.a)>1024||bits(n.b)>1024?null:{constant:n};
 if(a.type==='bin'&&a.op==='/'){
  const l=literal(a.left),r=literal(a.right);
  if(l&&r&&!r.zero()){
   try{const c=l.div(r);return c.b%MOD===0n||bits(c.a)>1024||bits(c.b)>1024?null:{constant:c};}
   catch{return null;}
  }
 }
 const shape=affine(a,vars);
 return shape?{shape}:null;
}
// Nonnegative on the complete interval if each affine leaf passes its
// endpoint test. An even power of an affine leaf needs no sign restriction.
// With all sign checks passed, evaluate zero/nonzero by Boolean arithmetic.
function certificate(a,vars,k){
 let budget=48;
 function go(x){
  if(--budget<0)return null;
  const f=affine(x,vars,k);
  if(f)return {op:'linear',form:f};
  if(x.type!=='bin')return null;
  if(x.op==='^'){
   const n=literal(x.right);
   if(!n||n.b!==1n||n.a<0n||n.a>8n)return null;
   if(!n.a)return {op:'one'};
   const y=go(x.left);
   if(!y)return null;
   if(y.op==='linear'&&n.a%2n===0n)return {...y,op:'even'};
   return y;
  }
  if(!['+','*'].includes(x.op))return null;
  const x1=go(x.left),x2=go(x.right);
  return x1&&x2?{op:x.op,x:x1,y:x2}:null;
 }
 return go(a);
}
function match(ast){
 if(ast.type!=='call'||ast.name!=='prod')return null;
 const [body,idx,l,r]=ast.args;
 if(body.type!=='bin'||body.op!=='^'||!endpoint(l)||!endpoint(r))return null;
 const vars=E.freeVariables(ast),k=idx.name;
 if(vars.length>8||vars.includes(k)||[...vars,k].some(x=>Object.hasOwn(Object.prototype,x)))return null;
 if(!intPoly(body.right)||E.freeVariables(body.left).some(x=>!vars.includes(x)))return null;
 const base=basePlan(body.left,vars),poly=O.multivariate(body.right,[...vars,k]);
 if(!base||!poly||poly.length>64)return null;
 const coefficients=Array.from({length:MAX+1},()=>[]);
 let degree=0;
 for(const {coefficient,powers} of poly){
  if(coefficient.zero())continue;
  const {[k]:d=0,...coords}=powers;
  if(coefficient.b!==1n||bits(coefficient.a)>1024||d>MAX||Object.values(powers).reduce((x,y)=>x+y,0)>8)return null;
  if(Object.keys(coords).some(x=>!vars.includes(x)))return null;
  degree=Math.max(degree,d);coefficients[d].push({c:coefficient.a,coords});
 }
 if(!degree&&E.freeVariables(body.right).length===0)return null;
 const sign=coefficients.every(cs=>!cs.length)?{op:'linear',form:{c:0n,slope:0n,terms:[]}}:certificate(body.right,vars,k);
 return {id:ID,name:'多項式指数の区間積 → 指数の差分和と1回の累乗',
  cost:'1クエリ O(T+(d+1)²+log MOD) 回の剰余演算。T は展開後の係数評価量、d は添字次数。区間幅には依存しない。',
  condition:'∏[k=L..R] a^P(k)。底 a は入力の整数アフィン式または有理定数。P は整数係数多項式（添字次数≤6、総次数≤8、展開後64項以下）。端点の途中値の絶対値≤10¹²、空積は1。底が0（C++ は法上の0を含む）の場合、全指数の非負性をアフィン式・偶数乗・和と積で証明できる区間のみ。',
  derivation:'積の共通の底 a を外に出し、指数の区間和を先頭の有限差分と二項係数で求める。C++ では a が可逆なら指数だけを法−1で計算。小さい二項係数の分母で割るために一時的に法を拡張し、法−1 上の逆元は使わない。',
  definition:'q=Σ P(k)、答えは a^q。全指数が非負の場合に限り、a=0 では正の指数が1個でもあれば0、なければ1。0^0=1。',
  proven:true,base,lo:l,hi:r,degree,sign,coefficients:coefficients.slice(0,degree+1)};
}
function affineValue(form,env,k=0n){
 return form.terms.reduce((x,[name,c])=>x+c*BigInt(env[name]),form.c+form.slope*k);
}
function nonnegative(cert,L,R,env){
 if(cert.op==='even'||cert.op==='one')return true;
 if(cert.op==='linear')return affineValue(cert.form,env,cert.form.slope<0n?R:L)>=0n;
 return nonnegative(cert.x,L,R,env)&&nonnegative(cert.y,L,R,env);
}
function zero(cert,k,env){
 if(cert.op==='one')return false;
 if(cert.op==='even'||cert.op==='linear')return affineValue(cert.form,env,k)===0n;
 return cert.op==='+'?zero(cert.x,k,env)&&zero(cert.y,k,env):zero(cert.x,k,env)||zero(cert.y,k,env);
}
function exactPow(base,e){
 const budget=()=>Object.assign(new RangeError('厳密値が大きすぎます。生成C++では法998244353で計算できます'),{code:'SIGMA_EXACT_PREVIEW_BUDGET'});
 if(!e)return q(1);
 const x=e<0n?base.b:base.a,y=e<0n?base.a:base.b,n=abs(e);
 if(n*BigInt(Math.max(bits(x),bits(y))-1)>=40000n)throw budget();
 const pow=v=>abs(v)===1n?(v<0n&&n%2n?-1n:1n):v**n;
 const a=pow(x),b=pow(y);
 if(bits(a)>40000||bits(b)>40000)throw budget();
 return new E.Q(a,b);
}
function evaluate(p,env){
 const L=endValue(p.lo,env),R=endValue(p.hi,env);
 if(L>R)return q(1);
 const d=p.degree,W=R-L+1n,base=p.base.constant??q(affineValue(p.base.shape,env));
 if(base.zero()){
  if(!p.sign||!nonnegative(p.sign,L,R,env))throw Error('底が0のときは各指数の非負性を証明できる形が必要です');
  for(let i=0n;i<W&&i<=BigInt(d);++i)if(!zero(p.sign,L+i,env))return q(0);
  return q(1);
 }
 if(base.eq(1))return base;
 const coef=p.coefficients.map(group=>group.reduce((s,{c,coords})=>s+
  Object.entries(coords).reduce((v,[name,e])=>v*BigInt(env[name])**BigInt(e),c),0n));
 const at=k=>coef.reduceRight((s,c)=>s*k+c,0n);
 if(W<=BigInt(d+1)){
  let total=0n;for(let k=L;k<=R;++k)total+=at(k);
  return exactPow(base,total);
 }
 const delta=Array.from({length:d+1},(_,i)=>at(L+BigInt(i)));
 let total=0n,choose=1n;
 for(let j=0;j<=d;++j){
  choose=choose*(W-BigInt(j))/BigInt(j+1);total+=choose*delta[0];
  for(let i=0;i<d-j;++i)delta[i]=delta[i+1]-delta[i];
 }
 return exactPow(base,total);
}
function cpp(p,{field,integer,lit,bindings}){
 const d=p.degree;
 const affineCpp=(f,k)=>'__int128('+f.c+'LL)'+(f.slope?' + __int128('+f.slope+'LL)*'+k:'')+
  f.terms.map(([name,c])=>' + __int128('+c+'LL)*'+field(name)).join('');
 function nonnegativeCpp(cert){
  if(cert.op==='even'||cert.op==='one')return 'true';
  if(cert.op==='linear')return '('+affineCpp(cert.form,cert.form.slope<0n?'R':'L')+'>=0)';
  return '('+nonnegativeCpp(cert.x)+'&&'+nonnegativeCpp(cert.y)+')';
 }
 function zeroCpp(cert){
  if(cert.op==='one')return 'false';
  if(cert.op==='even'||cert.op==='linear')return '('+affineCpp(cert.form,'k')+'==0)';
  return '('+zeroCpp(cert.x)+(cert.op==='+'?'&&':'||')+zeroCpp(cert.y)+')';
 }
 const base=p.base.constant?'mint('+lit(p.base.constant)+')':'mint(static_cast<long long>(('+affineCpp(p.base.shape,'0')+')%MOD))';
 const expr=group=>group.reduce((acc,{c,coords})=>{
  let term=mod(c,PERIOD)+'LL';
  for(const [name,k] of Object.entries(coords))term='gp_residue('+term+'*gp_coord('+field(name)+','+k+'))';
  return acc?'gp_residue('+acc+'+'+term+')':term;
 },'')||'0LL';
 const zeroBody=p.sign?String.raw`
  if(!(${nonnegativeCpp(p.sign)}))throw runtime_error("zero base requires nonnegative exponents");
  bool all_zero=true;
  for(long long k=L;k<=R&&k-L<=${d};++k)if(!(${zeroCpp(p.sign)})){all_zero=false;break;}
  answer[q.id]=mint(all_zero?1:0);
  continue;
 `:'throw runtime_error("nonnegative exponents cannot be certified for a zero base");';
 const defs=String.raw`
constexpr long long gp_period=MOD-1LL;
long long gp_residue(long long x){x%=gp_period;return x<0?x+gp_period:x;}
long long gp_coord(long long x,int e){
 x=gp_residue(x);long long r=1;
 for(int i=0;i<e;++i)r=r*x%gp_period;
 return r;
}
// If n divided by f is integral, n/f mod m = (n mod (m*f))/f.
long long gp_choose(long long width,int count){
 long long f=1;for(int k=2;k<=count;++k)f*=k;
 const long long lifted=gp_period*f;
 long long number=1;
 for(int k=0;k<count;++k)number=static_cast<long long>(__int128(number)*(width-k)%lifted);
 return number/f;
}
`;
 const body=String.raw`
for(const auto& q:qs){
 ${bindings}
 const long long L=checked_signed(${integer(p.lo)}),R=checked_signed(${integer(p.hi)});
 if(L>R){answer[q.id]=1;continue;}
 const mint base=${base};
 if(base.v==1){answer[q.id]=1;continue;}
 if(!base.v){${zeroBody}}
 const long long coef[]={${p.coefficients.map(expr).join(',')}};
 const long long width=R-L+1;
 const auto at=[&](long long k){
  const long long x=gp_residue(k);long long r=0;
  for(int d=${d};d>=0;--d)r=gp_residue(r*x+coef[d]);
  return r;
 };
 long long total=0;
 if(width<=${d+1}){
  for(long long k=L;k<=R;++k)total=gp_residue(total+at(k));
 }else{
  long long delta[${d+1}];
  for(int j=0;j<=${d};++j)delta[j]=at(L+j);
  for(int j=0;j<=${d};++j){
   total=gp_residue(total+delta[0]*gp_choose(width,j+1));
   for(int i=0;i<${d}-j;++i)delta[i]=gp_residue(delta[i+1]-delta[i]);
  }
 }
 answer[q.id]=base.v==MOD-1?mint(total%2?-1:1):base.pow(total);
}
`;
 return {defs,body};
}
// Translate and cancel whole ranges of the same linear factor, but
// reject zeros in the original denominator before canceling anything.
const TP_ID='telescoping-rational-product',TP_SHIFT=64n,TP_FACTORS=4;
function telescopeForm(a,vars,k=null){
 if(!intPoly(a))return null;
 const p=O.multivariate(a,k===null?vars:[...vars,k]);
 if(!p)return null;
 const forms=[new Map(),new Map()];
 for(const {coefficient,powers} of p){
  if(coefficient.b!==1n||abs(coefficient.a)>LIMIT)return null;
  const d=k===null?0:(Object.hasOwn(powers,k)?powers[k]:0);
  const rest=Object.entries(powers).filter(([x])=>x!==k);
  if(d>1||rest.length>1||(rest.length&&rest[0][1]!==1))return null;
  if(!coefficient.zero())forms[d].set(rest[0]?.[0]??'',coefficient.a);
 }
 return forms;
}
function telescopeMatch(ast){
 if(ast?.type!=='call'||ast.name!=='prod'||ast.args.length!==4)return null;
 const [body,k,lo,hi]=ast.args;
 if(k.type!=='var'||body.type!=='bin'||body.op!=='/')return null;
 const vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k.name)||
    [...vars,k.name].some(x=>Object.hasOwn(Object.prototype,x)||x==='prototype'))return null;
 const ends=[lo,hi].map(x=>telescopeForm(x,vars)?.[0]);
 if(ends.some(x=>!x))return null;
 function factors(x){
  const all=[],stack=[x];
  while(stack.length){
   const a=stack.pop();
   if(a.type==='bin'&&a.op==='*')stack.push(a.right,a.left);
   else{
    const p=telescopeForm(a,vars,k.name);
    if(!p||all.length>=TP_FACTORS)return null;
    all.push(p);
   }
  }
  return all;
 }
 const upper=factors(body.left),lower=factors(body.right);
 if(!upper||!lower||upper.length!==lower.length)return null;
 const get=(m,x)=>m.get(x)??0n;
 function shift([u,ua],[l,la]){
  if(ua.size!==la.size||[...la].some(([k,a])=>get(ua,k)!==a))return null;
  const keys=new Set([...u.keys(),...l.keys(),...la.keys()]);
  // A constant factor can be canceled with an identical constant only;
  // on a nonempty product its original denominator still must be nonzero.
  if(!la.size)return [...keys].every(k=>get(u,k)===get(l,k))?0n:null;
  const [k,a]=la.entries().next().value,b=get(u,k)-get(l,k);
  if(b%a)return null;
  const s=b/a;
  return abs(s)<=TP_SHIFT&&[...keys].every(k=>get(u,k)-get(l,k)===s*get(la,k))?s:null;
 }
 const shifts=lower.map(l=>upper.map(u=>shift(u,l)));
 let best=null,cost=TP_FACTORS*Number(TP_SHIFT)+1;
 function assign(j,used,at,total){
  if(total>=cost)return;
  if(j===lower.length){best=at;cost=total;return;}
  for(let i=0;i<upper.length;i++){
   const s=shifts[j][i];
   if(s!==null&&!(used&(1<<i)))assign(j+1,used|(1<<i),[...at,s],total+Number(abs(s)));
  }
 }
 assign(0,0,[],0);
 if(!best||!cost)return null;
 // Store cloneable plain arrays, not AST factors. A_i and B_i are each affine
 // in the query inputs. P_i(k) may include an input-dependent slope.
 const terms=m=>[...m.entries()];
 const lines=lower.map(([b,a],i)=>({a:terms(a),b:terms(b),s:best[i]}));
 return {id:TP_ID,ends:ends.map(terms),lines,proven:true,
  name:'有理式の区間積 → 望遠鏡積と端点の積',
  cost:'1クエリ O(T+H+Σ min(R−L+1,|sᵢ|)+log MOD) 回の剰余演算。T は入力一次式の評価量、H は一次因子数。幅の全走査はしない。追加メモリ O(H)。',
  condition:'∏[k=L..R] (∏ Pᵢ(k+sᵢ))/(∏ Pᵢ(k))。各 Pᵢ(k)=Aᵢk+Bᵢ、因子数H≤4、固定整数 |sᵢ|≤64。L,R,Aᵢ,Bᵢ は入力の整数一次式で絶対値≤10¹²。L>R は1。元の分母に整数として0があれば未定義。C++ は既約分母が法998244353の倍数なら未定義。',
  definition:'添字を一定量ずらした一次式を分子と分母に持つ有限積を求める。',
  derivation:'元の分母に0がないことを先に確認してから、分子と分母の区間で重なる因子を相殺する。C++ は残った因子の法998244353の因数も数え、約分後に逆元を取る。'};
}
class TelescopeOriginalPole extends Error {}
function telescopeEval(p,env){
 const value=f=>{
  const x=f.reduce((v,[name,c])=>v+c*(name?BigInt(env[name]):1n),0n);
  if(abs(x)>LIMIT)throw Error('端点と一次式係数の絶対値は10¹²以下です');
  return x;
 };
 const [L,R]=p.ends.map(value);
 if(L>R)return q(1);
 const lines=p.lines.map(({a,b,s})=>({a:value(a),b:value(b),s}));
 for(const {a,b} of lines){
  if(!a?!b:(b%a===0n&&L<=-b/a&&-b/a<=R))throw new TelescopeOriginalPole('元の積の分母が0になります');
 }
 let n=1n,d=1n;
 const width=R-L+1n;
 for(const {a,b,s} of lines){
  const count=abs(s)<width?abs(s):width;
  const num=s>0n?R+s-count+1n:L+s,den=s>0n?L:R-count+1n;
  for(let j=0n;j<count;++j){
   n*=a*(num+j)+b;if(!n)return q(0);
   d*=a*(den+j)+b;
  }
 }
 return new E.Q(n,d);
}
function telescopeCpp(p,{field,bindings}){
 const formula=f=>'checked_signed('+(f.map(([name,c])=>'__int128('+c+'LL)'+(name?'*'+field(name):'')).join('+')||'0')+')';
 const ls=p.lines.map(({a,b,s})=>'{'+[formula(a),formula(b),String(s)].join(',')+'}').join(',');
 const body=String.raw`
for(auto q:qs){${bindings}
 const long long L=${formula(p.ends[0])},R=${formula(p.ends[1])};
 if(L>R){answer[q.id]=1;continue;}
 struct Line{long long a,b,s;};
 const Line lines[]={${ls}};
 for(auto [a,b,s]:lines){
  if(!a?!b:(b%a==0&&L<=-b/a&&-b/a<=R))
   throw runtime_error("telescoping product: original denominator contains zero");
 }
 mint n=1,d=1;int valuation=0;bool zero=false;
 const auto collect=[&](mint& product,__int128 x,int delta){
  // x is nonzero, |x| < 1.1*10^24, so at most two exact divisions by MOD.
  while(x%MOD==0){x/=MOD;valuation+=delta;}
  product*=mint(static_cast<long long>(x%MOD));
 };
 const long long width=R-L+1;
 for(auto [a,b,s]:lines){
  const auto count=min(llabs(s),width);
  const long long first_num=s>0?R+s-count+1:L+s,first_den=s>0?L:R-count+1;
  for(long long j=0;j<count;++j){
   const __int128 x=__int128(a)*(first_num+j)+b;
   if(!x){zero=true;break;}
   collect(n,x,1);
   collect(d,__int128(a)*(first_den+j)+b,-1);
  }
  if(zero)break;
 }
 if(zero||valuation>0){answer[q.id]=0;continue;}
 if(valuation<0)throw runtime_error("telescoping product: reduced denominator is zero modulo 998244353");
 answer[q.id]=n/d;
}
`;
 return {defs:'',body};
}
const telescoping={ID:TP_ID,match:telescopeMatch,evalAt:telescopeEval,cpp:telescopeCpp,
 isOriginalPole:error=>error instanceof TelescopeOriginalPole};
root.SigmaPowerProduct={match,evaluate,cpp,telescoping};
if(typeof module!=='undefined')module.exports=root.SigmaPowerProduct;
})(typeof globalThis!=='undefined'?globalThis:this);
