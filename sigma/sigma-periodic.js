(function(root) {
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q,cap=1000000000000n,maxPeriod=64,maxDegree=8;
const abs=x=>x<0n?-x:x;
const gcd=(a,b)=>b?gcd(b,a%b):a;
const mod=(x,m)=>(x%m+m)%m;
const chooseInverse=Array.from({length:maxDegree+1},(_,i)=>new E.Q(1n,BigInt(i+1)));
const one=q(1);
const isClip=a=>a.type==='call'&&Object.hasOwn(E.clipFns,a.name);
const minmax=a=>isClip(a)?E.clipFns[a.name]:a.name;

function literal(a) {
 if(a.type==='num'&&a.value.b===1n)return a.value.a;
 if(a.type==='neg'){const x=literal(a.x);return x===null?null:-x;}
 return null;
}
function bound(a) {
 const n=literal(a);if(n!==null)return abs(n)<=cap;
 if(a.type==='var')return true;
 if(a.type==='neg')return bound(a.x);
 if(a.type==='bin')return ['+','-','*'].includes(a.op)&&bound(a.left)&&bound(a.right);
 return a.type==='call'&&['min','max'].includes(minmax(a))&&a.args.length===2&&a.args.every(bound);
}
// A strided comprehension reaches ordinal 0..last, where last is
// computed from the exact half-open range, independently of the summand.
function strideBound(a){
 if(a.type!=='call'||a.name!==E.strideLastName||a.args.length!==3)return null;
 const [start,stop,stepNode]=a.args,step=literal(stepNode);
 return step!==null&&abs(step)>1n&&abs(step)<=cap&&bound(start)&&bound(stop)?{start,stop,step}:null;
}
function filteredStride(lo,hi){
 if(lo.type!=='call'||hi.type!=='call'||lo.name!=='_sigma_stride_clip_first'||hi.name!=='_sigma_stride_clip_last'||
  lo.args.length!==5||hi.args.length!==5||!lo.args.every((x,i)=>E.format(x)===E.format(hi.args[i])))return null;
 const [start,stop,stepNode,lower,upper]=lo.args,step=literal(stepNode);
 return step!==null&&abs(step)>1n&&abs(step)<=cap&&[start,stop,lower,upper].every(bound)
  ?{start,stop,step,filter:{lower,upper}}:null;
}
function residueBounds(lo,hi){
 if(lo.type!=='call'||hi.type!=='call'||lo.name!=='_sigma_residue_first'||hi.name!=='_sigma_residue_last'||
    lo.args.length!==3||hi.args.length!==3)return null;
 const [lower,M,R]=lo.args,[upper,m,r]=hi.args,modulus=literal(M),residue=literal(R);
 if(modulus===null||residue===null||modulus<1n||modulus>E.residueCap||residue<0n||residue>=modulus||
    literal(m)!==modulus||literal(r)!==residue||!bound(lower)||!bound(upper))return null;
 return {lower,upper,modulus,residue};
}
function endpoint(a,env){
 const n=literal(a);if(n!==null)return n;
 const check=x=>{if(abs(x)>cap)throw Error('端点式の途中値と最終値の絶対値は10¹²以下です');return x;};
 if(a.type==='var')return check(BigInt(env[a.name]));
 if(a.type==='neg')return -endpoint(a.x,env);
 if(a.type==='call'){const [l,r]=a.args.map(x=>endpoint(x,env));return (minmax(a)==='min'?l<r:l>r)?l:r;}
 const l=endpoint(a.left,env),r=endpoint(a.right,env);
 return check(a.op==='+'?l+r:a.op==='-'?l-r:l*r);
}
// This is syntactic proof, not sampling. A divisor may simplify to a nonzero
// rational constant, but a partial operation in the exponent is never moved.
function match(ast) {
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,index,lo,hi]=ast.args,k=index.name,vars=E.freeVariables(ast);
 const stride=filteredStride(lo,hi)||(literal(lo)===0n?strideBound(hi):null),clipped=Boolean(stride?.filter)||isClip(lo)||isClip(hi);
 const residueFilter=residueBounds(lo,hi);
 if(!stride&&!residueFilter&&(!bound(lo)||!bound(hi)))return null;
 const domain=[...vars,k],used=new Set(domain),factors=new Map();
 let period=1,serial=0;
 function factor(argument,m,sign){
  const poly=O.multivariate(argument,domain);
  if(!poly||poly.some(({powers,coefficient})=>coefficient.b!==1n||Object.values(powers).reduce((x,y)=>x+y,0)>1))return null;
  const terms=poly.map(({powers,coefficient})=>[Object.keys(powers)[0]??null,Number(mod(coefficient.a,BigInt(m)))]).filter(([,a])=>a);
  const slope=terms.find(([x])=>x===k)?.[1]??0,phase=terms.filter(([x])=>x!==k);
  phase.sort(([a],[b])=>a===b?0:a===null?-1:b===null?1:a.localeCompare(b));
  const key=JSON.stringify([m,sign,slope,phase]);
  if(factors.has(key))return {type:'var',name:factors.get(key).name};
  if(factors.size>=16)return null;
  const step=m/gcd(slope,m),next=period*step/gcd(period,step);
  if(next>maxPeriod)return null;
  period=next;
  let name;do{name='_sigma_periodic_'+serial++;}while(used.has(name));used.add(name);
  factors.set(key,{name,m,sign,slope,phase});return {type:'var',name};
 }
 function normalize(a){
  if(a.type==='num'||a.type==='var')return a;
  if(a.type==='neg'){const x=normalize(a.x);return x?{...a,x}:null;}
  if(a.type==='call'){
   if(a.name!=='mod'||a.args.length!==2)return null;
   const p=literal(a.args[1]);
   return p!==null&&p>0n&&p<=BigInt(maxPeriod)?factor(a.args[0],Number(p),false):null;
  }
  if(a.type!=='bin'||!['+','-','*','/','^'].includes(a.op))return null;
  if(a.op==='^'){
   if(literal(a.left)===-1n)return factor(a.right,2,true);
   const e=literal(a.right);
   if(e===null||e<0n||e>BigInt(maxDegree))return null;
  }
  const left=normalize(a.left),right=normalize(a.right);
  return left&&right?{...a,left,right}:null;
 }
 const formal=normalize(body);if(!formal||(!factors.size&&!stride&&!clipped&&!residueFilter))return null;
 const terms=O.multivariate(formal,[...used]);
 if(!terms||terms.length>64||terms.some(({powers,coefficient})=>coefficient.b%BigInt(O.MOD)===0n||Object.values(powers).reduce((x,y)=>x+y,0)>maxDegree))return null;
 const degree=Math.max(0,...terms.map(({powers})=>Object.hasOwn(powers,k)?powers[k]:0));
 const coefficients=Array.from({length:degree+1},()=>[]);
 for(const t of terms){
  const exponents={...t.powers},d=Object.hasOwn(exponents,k)?exponents[k]:0;
  delete exponents[k];coefficients[d].push({powers:exponents,coefficient:t.coefficient});
 }
 const cutoff=period*Math.max(2,(degree+1)**2);
 return {id:'periodic-polynomial-sum',name:residueFilter?'剰余条件付きの多項式和 → 等差数列・差分':stride?(clipped?'刻み・条件付き範囲の多項式和 → 共通区間・差分':'刻み付き範囲の多項式和 → 添字変換・差分'):clipped?'条件付き範囲の多項式和 → 共通区間・差分':'周期付き多項式の区間和 → 剰余類・差分',
  cost:'係数評価を除き、各クエリ O(min(W(d+1), P(d+1)²))、追加メモリ O(d+1)。Wは項数、dは添字次数、Pは周期。',
  condition:'固定正の剰余法≤64、合成周期≤64、周期因子は整数アフィン式の剰余または (−1) の整数アフィン乗。多項式総次数≤8、単項式≤64。端点と端点式の途中値の絶対値≤10¹²。空区間は0。'+(stride?'range の刻みは '+stride.step+'、終点は含めない。':'')+ (clipped?'range と if の共通部分のみ。両方の端点は整数。':'')+(residueFilter?'剰余条件は法 '+residueFilter.modulus+'、剰余 '+residueFilter.residue+'。元の範囲の端点は整数。':''),
  derivation:(residueFilter?'k = R + M·t と置き、ceil((L−R)/M) ≤ t ≤ floor((H−R)/M) に変換。\n':'')+(stride?'k = 始点 + '+stride.step+'·t に置き換える。t は 0 から floor((向き付き距離−1)/|刻み|) まで。距離が0以下なら空。'+(stride.filter?'if の端点も t の下限・上限に直して交差を取る。':'')+'\n':'')+(clipped?'範囲を閉区間に変換し、下限の最大値と上限の最小値を取る。\n':'')+'周期 P='+period+' ごとの等差数列に分解。添字を k₀+Pi と置くと周期因子が定数になり、多項式の差分と Σ C(i,j)=C(個数,j+1) で一括加算。項数が '+cutoff+' 以下なら直接加算。',
  lo,hi,stride,clipped,residueFilter,period,degree,cutoff,coefficients,factors:[...factors.values()],proven:true};
}
function power(base,n){let r=one;for(;n;n>>=1,base=base.mul(base))if(n&1)r=r.mul(base);return r;}
function evalCoefficients(p,env,k){
 const sub=Object.create(null);
 for(const f of p.factors){
  let r=BigInt(f.slope)*k;
  for(const [v,b] of f.phase)r+=BigInt(b)*(v===null?1n:BigInt(env[v]));
  r=mod(r,BigInt(f.m));sub[f.name]=f.sign?(r===0n?1n:-1n):r;
 }
 return p.coefficients.map(terms=>terms.reduce((acc,t)=>{
  let x=t.coefficient;
  for(const [name,d] of Object.entries(t.powers))x=x.mul(power(q(Object.hasOwn(sub,name)?sub[name]:env[name]),d));
  return acc.add(x);
 },q(0)));
}
function horner(c,k){return c.reduceRight((x,a)=>x.mul(k).add(a),q(0));}
function evaluate(p,env){
 const {stride,residueFilter}=p;
 let lo,hi;
 if(stride){
  const a=endpoint(stride.start,env),b=endpoint(stride.stop,env),s=stride.step;
  if(stride.filter)[lo,hi]=E.strideClip(a,b,s,endpoint(stride.filter.lower,env),endpoint(stride.filter.upper,env));
  else{lo=0n;hi=E.strideLast(a,b,s);}
 }else if(residueFilter){
  const {lower,upper,modulus,residue}=residueFilter;
  lo=E.residueOrdinal(endpoint(lower,env),modulus,residue,true);
  hi=E.residueOrdinal(endpoint(upper,env),modulus,residue,false);
 }else{lo=endpoint(p.lo,env);hi=endpoint(p.hi,env);}
 const width=hi-lo+1n;
 let answer=q(0);if(width<=0n)return answer;
 if(width<=BigInt(p.cutoff)){
  for(let k=lo;k<=hi;k++)answer=answer.add(horner(evalCoefficients(p,env,k),k));return answer;
 }
 const step=BigInt(p.period);
 for(let offset=0n;offset<step;offset++){
  const k=lo+offset,n=(hi-k)/step+1n,c=evalCoefficients(p,env,k);
  const diffs=Array.from({length:p.degree+1},(_,j)=>horner(c,k+step*BigInt(j)));
  let comb=one;
  for(let j=0;j<=p.degree;j++){
   comb=comb.mul(n-BigInt(j)).mul(chooseInverse[j]);
   answer=answer.add(comb.mul(diffs[0]));
   for(let h=0;h<p.degree-j;h++)diffs[h]=diffs[h+1].sub(diffs[h]);
  }
 }
 return answer;
}
function cpp(p,{field,integer,lit,bindings}){
 // match() has already proved these bound operands are integers. No clip
 // checks are lost by emitting the same checked integer min/max expressions.
 function plain(a){
  if(a.type==='neg')return {...a,x:plain(a.x)};
  if(a.type==='bin')return {...a,left:plain(a.left),right:plain(a.right)};
  if(a.type==='call')return {...a,name:minmax(a),args:a.args.map(plain)};
  return a;
 }
 const intBound=a=>integer(plain(a));
 const d=p.degree,period=p.period;
 const factors=p.factors.map((f,i)=>({...f,symbol:'sigma_phase_'+i}));
 const lookup=new Map(factors.map(f=>[f.name,f.symbol]));
 const monomial=({coefficient,powers})=>['mint('+lit(coefficient)+')',...Object.entries(powers).map(([name,e])=>{
  const base=lookup.get(name)??'mint('+field(name)+')';return e===1?base:base+'.pow('+e+')';
 })].join('*');
 const defs='mint sigma_periodic_horner(const mint (&coeff)['+(d+1)+'],long long x){mint val=0;for(int i='+d+';i>=0;--i)val=val*mint(x)+coeff[i];return val;}\n';
 const phase=factors.map(f=>{
  // Reduce coordinate inputs before multiplying or adding; all phase arithmetic fits int.
  const offset=f.phase.map(([name,a])=>name===null?String(a):a+'*int('+field(name)+'%'+f.m+')');
  const r='sigma_periodic_residue_'+f.symbol;
  return 'int '+r+'=int(('+f.slope+'*(k%'+f.m+')'+(offset.length?'+'+offset.join('+'):'')+')%'+f.m+');if('+r+'<0)'+r+'+='+f.m+';mint '+f.symbol+'='+(f.sign?r+'?-1:1':r)+';';
 }).join('\n');
 let body='for(auto q:qs){'+bindings;
 if(p.stride){
  const {start,stop,step,filter}=p.stride,mag=abs(step)+'LL';
  body+='const long long sigma_start=checked_signed('+intBound(start)+'),sigma_stop=checked_signed('+intBound(stop)+');\n';
  // Every evaluated endpoint fits ±10^12. Directed differences and
  // positive ceil numerators (difference + |step| - 1) fit signed 64-bit.
  if(filter)body+='const long long sigma_l=checked_signed('+intBound(filter.lower)+'),sigma_r=checked_signed('+intBound(filter.upper)+');\n';
  body+='const long long sigma_distance='+(step>0n?'sigma_stop-sigma_start':'sigma_start-sigma_stop')+';if(sigma_distance<=0)continue;\n';
  if(filter){
   const near=step>0n?'sigma_l-sigma_start':'sigma_start-sigma_r',far=step>0n?'sigma_r-sigma_start':'sigma_start-sigma_l';
   body+='const long long sigma_near='+near+',sigma_far='+far+';if(sigma_l>sigma_r||sigma_far<0)continue;\n';
   body+='const long long lo=sigma_near<=0?0:(sigma_near+'+mag+'-1)/'+mag+',hi=min((sigma_distance-1)/'+mag+',sigma_far/'+mag+');if(lo>hi)continue;\n';
  }else body+='const long long lo=0,hi=(sigma_distance-1)/'+mag+';\n';
 }else if(p.residueFilter){
  const {lower,upper,modulus,residue}=p.residueFilter,m=modulus+'LL',r=residue+'LL';
  body+='const long long sigma_low=checked_signed('+intBound(lower)+')-'+r+',sigma_high=checked_signed('+intBound(upper)+')-'+r+';\n';
  body+='const long long lo=sigma_low/'+m+'+(sigma_low%'+m+'>0),hi=sigma_high/'+m+'-(sigma_high%'+m+'<0);if(lo>hi)continue;\n';
 }else body+='long long lo=checked_signed('+intBound(p.lo)+'),hi=checked_signed('+intBound(p.hi)+');if(lo>hi)continue;\n';
 body+='const auto set_coefficients=[&](long long k,mint (&coeff)['+(d+1)+']){'+phase+p.coefficients.map((terms,i)=>'coeff['+i+']='+ (terms.map(monomial).join('+')||'mint(0)')+';').join('')+'};\n';
 body+='mint coeff['+(d+1)+'];mint ans=0;long long width=hi-lo+1;\n';
 body+='if(width<='+p.cutoff+') {for(long long k=lo;k<=hi;++k){set_coefficients(k,coeff);ans+=sigma_periodic_horner(coeff,k);}}else{\n';
 body+='constexpr long long period='+period+';const mint inv[]={' + chooseInverse.slice(0,d+1).map(x=>lit(x)).join(',')+'};\n';
 body+='mint binom[2]['+(d+1)+'];const long long base=width/period; const int extra=int(width%period);\n';
 body+='for(int t=0;t<2;++t){mint b=1;for(int j=0;j<='+d+';++j){b*=mint(base+t-j)*inv[j];binom[t][j]=b;}}\n';
 body+='for(int t=0;t<period;++t){long long k=lo+t;set_coefficients(k,coeff);mint diffs['+(d+1)+'];\n';
 body+='for(int j=0;j<='+d+';++j)diffs[j]=sigma_periodic_horner(coeff,k+period*j);\n';
 body+='for(int j=0;j<='+d+';++j){ans+=binom[t<extra][j]*diffs[0];for(int h=0;h<'+d+'-j;++h)diffs[h]=diffs[h+1]-diffs[h];}}}answer[q.id]=ans;}';
 return {defs,body};
}
root.SigmaPeriodic={match,evaluate,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaPeriodic;
})(typeof globalThis!=='undefined'?globalThis:this);
