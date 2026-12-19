(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q,ID='periodic-finite-product',LIMIT=1000000000000n,MOD=998244353n,MAX_PERIOD=64;
const abs=x=>x<0n?-x:x;
const mod=(x,m)=>(x%m+m)%m;
function gcd(a,b){while(b){const t=a%b;a=b;b=t;}return a<0n?-a:a;}
const bits=x=>abs(x).toString(2).length;
function literal(a){
 if(a.type==='num')return a.value;
 if(a.type==='neg'){const n=literal(a.x);return n===null?null:n.neg();}
 return null;
}
function bound(a){
 if(a.type==='num')return a.value.b===1n&&abs(a.value.a)<=LIMIT;
 if(a.type==='var')return true;
 if(a.type==='neg')return bound(a.x);
 if(a.type==='bin')return ['+','-','*'].includes(a.op)&&bound(a.left)&&bound(a.right);
 return a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2&&a.args.every(bound);
}
function endpoint(a,env){
 if(a.type==='num')return a.value.a;
 if(a.type==='var')return BigInt(env[a.name]);
 if(a.type==='neg')return -endpoint(a.x,env);
 if(a.type==='call'){
  const [l,r]=a.args.map(x=>endpoint(x,env));
  return (a.name==='min'?l<r:l>r)?l:r;
 }
 const l=endpoint(a.left,env),r=endpoint(a.right,env),x=a.op==='+'?l+r:a.op==='-'?l-r:l*r;
 if(abs(x)>LIMIT)throw Error('端点式の途中値と最終値の絶対値は10^12以下が必要です');
 return x;
}
function linearShape(a){
 if(a.type==='num')return a.value.b===1n;
 if(a.type==='var')return true;
 if(a.type==='neg')return linearShape(a.x);
 return a.type==='bin'&&['+','-','*'].includes(a.op)&&linearShape(a.left)&&linearShape(a.right);
}
function match(ast){
 if(ast.type!=='call'||ast.name!=='prod')return null;
 const [body,index,lo,hi]=ast.args,k=index.name,vars=E.freeVariables(ast);
 if(vars.length>8||vars.includes(k)||[...vars,k].some(x=>Object.hasOwn(Object.prototype,x))||!bound(lo))return null;
 const stride=literal(lo)?.eq(0)&&hi.type==='call'&&hi.name===E.strideLastName?hi.args:null;
 if(stride){
  const step=literal(stride[2]);
  if(!step||step.b!==1n||abs(step.a)<=1n||abs(step.a)>LIMIT||!bound(stride[0])||!bound(stride[1]))return null;
 }else if(!bound(hi))return null;
 const domain=[...vars,k],used=new Set(domain),byKey=new Map();
 let serial=0;
 function atom(ast,m,parity){
  if(!linearShape(ast)||E.freeVariables(ast).some(x=>!domain.includes(x)))return null;
  const terms=O.multivariate(ast,domain);
  if(!terms)return null;
  let slope=0n;const termsByCoord=[],slopeByCoord=[];
  for(const {powers,coefficient} of terms){
   const exps=Object.entries(powers).filter(([x])=>x!==k);
   const indexDegree=Object.hasOwn(powers,k)?powers[k]:0;
   if(coefficient.b!==1n||indexDegree>1||exps.length>1||exps.length&&exps[0][1]!==1)return null;
   const n=mod(coefficient.a,m);
   if(!n)continue;
   const name=exps.length?exps[0][0]:null;
   if(indexDegree){if(name===null)slope=n;else slopeByCoord.push([name,n]);}
   else termsByCoord.push([name,n]);
  }
  termsByCoord.sort(([a],[b])=>(a??'').localeCompare(b??''));
  slopeByCoord.sort(([a],[b])=>a.localeCompare(b));
  const key=[m,Number(parity),slope,...slopeByCoord.map(([x,c])=>'s:'+x+':'+c),...termsByCoord.map(([x,c])=>[x??'',c].join(':'))].join(',');
  if(!byKey.has(key)){
   if(byKey.size>=16)return null;
   let name;do{name='_periodic_product_'+serial++;}while(used.has(name));used.add(name);
   const common=slopeByCoord.reduce((g,[,c])=>gcd(g,c),gcd(m,slope));
   byKey.set(key,{name,m,parity,slope,slopeByCoord,terms:termsByCoord,period:m/common});
  }
  return {type:'var',name:byKey.get(key).name};
 }
 function formal(a){
  if(a.type==='var')return a.name===k?null:a;
  if(a.type==='num')return a;
  if(a.type==='neg'){const x=formal(a.x);return x?{...a,x}:null;}
  if(a.type==='call'){
   if(a.name!=='mod'||a.args.length!==2)return null;
   const m=literal(a.args[1]);
   return m&&m.b===1n&&m.a>0n&&m.a<=BigInt(MAX_PERIOD)?atom(a.args[0],m.a,false):null;
  }
  if(a.type!=='bin'||!['+','-','*','/','^'].includes(a.op))return null;
  if(a.op==='^'&&literal(a.left)?.eq(-1))return atom(a.right,2n,true);
  const left=formal(a.left);
  if(!left)return null;
  if(a.op==='/'||a.op==='^'){
   const n=literal(a.right);
   if(!n||a.op==='/'&&n.zero()||a.op==='^'&&(n.b!==1n||n.a<0n||n.a>8n))return null;
   return {...a,left,right:{type:'num',value:n}};
  }
  const right=formal(a.right);
  return right?{...a,left,right}:null;
 }
 const normalized=formal(body);
 if(!normalized)return null;
 const terms=O.multivariate(normalized,[...used]);
 if(!terms||terms.length>64)return null;
 const byName=new Map([...byKey.values()].map(a=>[a.name,a])),live=new Set(),groupMap=new Map();
 let denominator=1n;
 for(const {powers,coefficient} of terms){
  if(coefficient.zero())continue;
  if(coefficient.b%MOD===0n||bits(coefficient.a)>1024||Object.values(powers).reduce((s,d)=>s+d,0)>8)return null;
  denominator=denominator/gcd(denominator,coefficient.b)*coefficient.b;
  if(bits(denominator)>1024)return null;
  const coords=[],atoms=[];
  for(const pair of Object.entries(powers)){
   if(byName.has(pair[0])){atoms.push(pair);live.add(pair[0]);}else coords.push(pair);
  }
  atoms.sort(([a],[b])=>a.localeCompare(b));
  const key=atoms.map(p=>p.join(':')).join(',');
  if(!groupMap.has(key))groupMap.set(key,{atoms,poly:[]});
  groupMap.get(key).poly.push({coefficient,coords});
 }
 const factors=[...byName.values()].filter(f=>live.has(f.name)),groups=[...groupMap.values()];
 let period=1n;for(const f of factors)period=period/gcd(period,f.period)*f.period;
 if(period>BigInt(MAX_PERIOD))return null;
 const fixed=factors.every(f=>!f.slopeByCoord.length&&f.terms.every(([name])=>name===null))&&
  groups.every(g=>g.poly.every(t=>!t.coords.length));
 return {
  id:ID,name:'周期付きの区間積 → 1周期の積を二分累乗',
  cost:fixed?'1クエリ O(1+log(1+W/P))。生成時に O(P) 個の表を埋め込む。W は項数、P は周期。':
   '1クエリ O(T + S·min(W,P) + log(1+W/P)) 回の算術演算。T は係数の項数、S は剰余・べき因子の評価量、W は項数、P は周期。C++では連続する同一入力の結果を再利用。作業メモリ O(T+S)。',
  condition:'固定剰余法・合成周期≤64。添字は mod(Ak+B,m) または (−1)^(Ak+B) の中だけに現れ、A・B は入力の整数アフィン式。各因子はその値と入力の有理多項式（総次数≤8、展開後64項以下、分母は法998244353で可逆）。端点式の途中値の絶対値≤10¹²。空区間の積は1。'+(stride?'range の終点は含まない。':''),
  derivation:fixed?'因子は端点に依存しない。1周期の累積積と次の零因子までの距離をC++生成時に埋め込み、余り区間の積を定数時間で取得する。逆元は零因子を除いた積にだけ使う。':
   '先頭から1周期だけ各因子を評価する。全周期の積を繰り返し回数だけ累乗し、余った先頭部分の積を掛ける。0を含む周期も逆元を使わず計算する。',
  definition:'W=P·q+r のとき、答えは周期全体の積の q 乗 × 先頭 r 項の積。',
  lo,hi,stride,period,denominator,groups,factors,fixed,inputs:vars,proven:true
 };
}
const pow=(x,d)=>x**BigInt(d);
function prepare(p,env){
 const groups=p.groups.map(g=>g.poly.reduce((s,{coefficient,coords})=>{
  const value=coords.reduce((r,[name,d])=>r*pow(BigInt(env[name]),d),coefficient.a*(p.denominator/coefficient.b));
  return s+value;
 },0n));
 const offsets=p.factors.map(f=>mod(f.terms.reduce((s,[x,c])=>s+c*(x===null?1n:BigInt(env[x])),0n),f.m));
 const slopes=p.factors.map(f=>mod(f.slopeByCoord.reduce((s,[x,c])=>s+c*BigInt(env[x]),f.slope),f.m));
 const period=p.factors.reduce((before,f,i)=>{const current=f.m/gcd(f.m,slopes[i]);return before/gcd(before,current)*current;},1n);
 return {period,factor:k=>{
  const phases=Object.create(null);
  p.factors.forEach((f,i)=>{const x=mod(offsets[i]+slopes[i]*k,f.m);phases[f.name]=f.parity?(x?-1n:1n):x;});
  return p.groups.reduce((s,g,i)=>s+g.atoms.reduce((r,[name,d])=>r*pow(phases[name],d),groups[i]),0n);
 }};
}
function reduce(n,d){const g=gcd(n,d);return [n/g,d/g];}
function exactProduct(a,b,repeat,c,d){
 const error=()=>{throw Object.assign(new RangeError('厳密値が大きすぎます。生成C++では法998244353で計算できます'),{code:'SIGMA_EXACT_PREVIEW_BUDGET'});};
 if(a===0n&&repeat||c===0n)return q(0);
 if(repeat){
  if(repeat*BigInt(bits(a)-1)-BigInt(bits(d))>=40000n||repeat*BigInt(bits(b)-1)-BigInt(bits(c))>=40000n)error();
  c*=abs(a)===1n?(a<0n&&repeat%2n?-1n:1n):pow(a,repeat);
  if(b!==1n)d*=pow(b,repeat);
 }
 [c,d]=reduce(c,d);
 if(bits(c)>40000||bits(d)>40000)error();
 return new E.Q(c,d);
}
function evaluate(p,env){
 const lo=endpoint(p.lo,env),hi=p.stride
  ?E.strideLast(endpoint(p.stride[0],env),endpoint(p.stride[1],env),literal(p.stride[2]).a)
  :endpoint(p.hi,env);
 if(lo>hi)return q(1);
 const {period,factor:f}=prepare(p,env);
 const w=hi-lo+1n,repeats=w/period,extra=w%period,used=repeats?period:extra;
 let cycle=1n,tail=1n;
 for(let i=0n;i<used;++i){
  const x=f(lo+i);if(!x)return q(0);
  if(repeats)cycle*=x;
  if(i<extra)tail*=x;
 }
 const [a,b]=repeats?reduce(cycle,pow(p.denominator,period)):[1n,1n];
 const [c,d]=reduce(tail,pow(p.denominator,extra));
 return exactProduct(a,b,repeats,c,d);
}
function fixedCpp(p,{bindings,bounds,duplicate}){
 const {period,factor}=prepare(p,{});
 const len=Number(period),inverse=O.residue(new E.Q(1n,p.denominator));
 const values=Array.from({length:len},(_,i)=>mod(inverse*factor(BigInt(i)),MOD));
 const prefix=[1n],reciprocal=[],zeroLimit=[];
 // Ignore zero in the products; the independent zero-distance table
 // determines precisely whether the interval's product is zero modulo MOD.
 for(const x of values)prefix.push(prefix.at(-1)*(x||1n)%MOD);
 const cycle=prefix[len];
 reciprocal[len]=O.residue(new E.Q(1n,cycle));
 for(let i=len;i>0;--i)reciprocal[i-1]=reciprocal[i]*(values[i-1]||1n)%MOD;
 const hasZero=values.includes(0n);
 if(hasZero){
  let distance=len;
  for(let i=2*len-1;i>=0;--i){
   distance=values[i%len]?Math.min(len,distance+1):0;
   if(i<len)zeroLimit[i]=distance;
  }
 }
 const defs=String.raw`
constexpr int sigma_fixed_period=${len};
constexpr int sigma_fixed_prefix[]={${prefix.join(',')}};
constexpr int sigma_fixed_reciprocal[]={${reciprocal.slice(0,len).join(',')}};
${hasZero?'constexpr int sigma_fixed_until_zero[]={'+zeroLimit.join(',')+'};':''}
`;
 const body=String.raw`
for(const auto& q:qs){
 ${duplicate}
 ${bindings}
 ${bounds}
 const long long width=hi-lo+1,repeats=width/sigma_fixed_period;
 int cursor=int(lo%sigma_fixed_period);if(cursor<0)cursor+=sigma_fixed_period;
 ${hasZero?'if(width>sigma_fixed_until_zero[cursor]){answer[q.id]=0;continue;}':''}
 const int end=cursor+int(width%sigma_fixed_period);
 const mint cycle=sigma_fixed_prefix[sigma_fixed_period];
 mint tail=sigma_fixed_reciprocal[cursor];
 if(end>sigma_fixed_period)tail*=cycle*mint(sigma_fixed_prefix[end-sigma_fixed_period]);
 else tail*=mint(sigma_fixed_prefix[end]);
 answer[q.id]=!repeats||cycle.v==1?tail:repeats==1?cycle*tail:
              cycle.v==MOD-1?(repeats%2?-tail:tail):cycle.pow(repeats)*tail;
}
`;
 return {defs,body};
}
function cpp(p,{field,integer,lit,bindings}){
 const symbols=new Map(p.factors.map((f,i)=>[f.name,'phase_'+i]));
 const power=(symbol,n)=>n===1?symbol:symbol+'.pow('+n+')';
 const groups=p.groups.map((g,i)=>'const mint coef_'+i+'='+g.poly.map(({coefficient,coords})=>
  ['mint('+lit(coefficient)+')',...coords.map(([name,d])=>power('mint('+field(name)+')',d))].join('*')).join('+')+';').join('\n ');
 const offsets=p.factors.map((f,i)=>{
  const x=f.terms.map(([name,c])=>name===null?String(c):c+'*int('+field(name)+'%'+f.m+')').join('+')||'0';
  const slope=f.slopeByCoord.map(([name,c])=>c+'*int('+field(name)+'%'+f.m+')');
  return 'const int offset_'+i+'=('+x+')%'+f.m+';'+(slope.length?' const int slope_'+i+'=('+f.slope+'+'+slope.join('+')+')%'+f.m+';':'');
 }).join('\n ');
 const phases=p.factors.map((f,i)=>{
  const r='r_'+i,slope=f.slopeByCoord.length?'slope_'+i:f.slope,x='(offset_'+i+'+'+slope+'*int(k%'+f.m+'))%'+f.m;
  return 'int '+r+'='+x+'; if('+r+'<0)'+r+'+='+f.m+'; const mint '+symbols.get(f.name)+'='+ (f.parity?'('+r+'?-1:1)':r)+';';
 }).join('\n  ');
 const sum=p.groups.map((g,i)=>['coef_'+i,...g.atoms.map(([name,d])=>power(symbols.get(name),d))].join('*')).join('+')||'mint(0)';
 const bounds=p.stride?String.raw`const long long start=checked_signed(${integer(p.stride[0])}),stop=checked_signed(${integer(p.stride[1])});
 const long long distance=${literal(p.stride[2]).a>0n?'stop-start':'start-stop'};
 if(distance<=0){answer[q.id]=1;continue;}
 const long long lo=0,hi=(distance-1)/${abs(literal(p.stride[2]).a)}LL;`
 :String.raw`const long long lo=checked_signed(${integer(p.lo)}),hi=checked_signed(${integer(p.hi)});
 if(lo>hi){answer[q.id]=1;continue;}`;
 const adaptive=p.factors.some(f=>f.slopeByCoord.length);
 const periodCode=adaptive?'long long period=1;'+p.factors.map((f,i)=>
  'period=std::lcm(period,'+(f.slopeByCoord.length?f.m+'LL/std::gcd('+f.m+',slope_'+i+')':f.period+'LL')+');').join('\n '):
  'constexpr long long period='+p.period+';';
 // The generic query wrapper validates and assigns consecutive IDs.
 // This loop never reorders its queries, so the immediately prior row
 // can be reused without a hash table, sort or persistent state.
 const duplicate=Array.isArray(p.inputs)?String.raw`
 if(q.id){
  const auto& prev=qs[q.id-1];
  if(${p.inputs.map(name=>'prev.'+field(name)+'==q.'+field(name)).join('&&')||'true'}){
   answer[q.id]=answer[q.id-1];continue;
  }
 }`:'';
 if(p.fixed)return fixedCpp(p,{bindings,bounds,duplicate});
 const body=String.raw`
for(const auto& q:qs){
 ${duplicate}
 ${bindings}
 ${bounds}
 ${groups}
 ${offsets}
 const auto factor=[&](long long k)->mint{
  ${phases}
  return ${sum};
 };
 ${periodCode}
 const long long width=hi-lo+1;
 if(width<period){
  mint direct=1;
  for(long long i=0;i<width&&direct.v;++i)direct*=factor(lo+i);
  answer[q.id]=direct;
  continue;
 }
 const long long repeats=width/period,remaining=width%period;
 mint cycle=1,tail=1;
 for(long long i=0;i<period&&cycle.v;++i){
  const mint x=factor(lo+i);
  cycle*=x;
  if(i<remaining)tail*=x;
 }
 answer[q.id]=!cycle.v?mint(0):repeats==1?cycle*tail:cycle.v==1?tail:
              cycle.v==MOD-1?(repeats%2?-tail:tail):cycle.pow(repeats)*tail;
}
`;
 return {defs:'',body};
}
root.SigmaPeriodicProduct={match,evaluate,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaPeriodicProduct;
})(typeof globalThis!=='undefined'?globalThis:this);
