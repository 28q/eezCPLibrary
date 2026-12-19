(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const id='piecewise-affine-polynomial',MOD=998244353n,CAP=1000000000000n,MAX_DEGREE=8;
const abs=x=>x<0n?-x:x;
const floorDiv=(a,b)=>{const r=a%b;return a/b-(r!==0n&&((r<0n)!==(b<0n))?1n:0n);};
function endpoints(a){
 if(a.type==='num')return a.value.b===1n&&abs(a.value.a)<=CAP;
 if(a.type==='var')return true;
 if(a.type==='neg')return endpoints(a.x);
 if(a.type==='bin')return ['+','-','*'].includes(a.op)&&endpoints(a.left)&&endpoints(a.right);
 return a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2&&a.args.every(endpoints);
}
function endValue(a,env){
 if(a.type==='num')return a.value.a;
 if(a.type==='var')return BigInt(env[a.name]);
 if(a.type==='neg')return -endValue(a.x,env);
 if(a.type==='call'){
  const x=endValue(a.args[0],env),y=endValue(a.args[1],env);
  return (a.name==='min'?x<y:x>y)?x:y;
 }
 const x=endValue(a.left,env),y=endValue(a.right,env);
 const z=a.op==='+'?x+y:a.op==='-'?x-y:x*y;
 if(abs(z)>CAP)throw Error('端点式の途中値と最終値の絶対値は10¹²以下です');
 return z;
}
// Domains A(k)=s(x)k+t(x), where both s and t are integer-affine in the
// query coordinates. Restrict syntax before expanding: no hidden division,
// undefined operations or arbitrary functions may be erased by cancellation.
function lineSyntax(a){
 if(a.type==='num')return a.value.b===1n&&abs(a.value.a)<=1000000000n;
 if(a.type==='var')return true;
 if(a.type==='neg')return lineSyntax(a.x);
 return a.type==='bin'&&['+','-','*'].includes(a.op)&&lineSyntax(a.left)&&lineSyntax(a.right);
}
function match(ast){
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,index,lo,hi]=ast.args,k=index.name,vars=E.freeVariables(ast);
 if(vars.length>4||vars.includes(k)||[...vars,k].some(x=>Object.hasOwn(Object.prototype,x))||!endpoints(lo)||!endpoints(hi))return null;
 const n=vars.length+1,lines=[],lineKeys=new Map(),crossings=new Map();
 let budget=96,used=false;
 const stop=()=>{throw RangeError('outside piecewise family');};
 function intern(line){
  const key=line.join(',');if(lineKeys.has(key))return lineKeys.get(key);
  if(lines.length>=24)stop();
  lineKeys.set(key,lines.length);lines.push(line);return lines.length-1;
 }
 function affine(a){
  if(!lineSyntax(a))stop();
  const ts=O.multivariate(a,[...vars,k]);if(!ts)stop();
  const l=Array(2*n).fill(0n);
  for(const t of ts){
   if(t.coefficient.b!==1n||abs(t.coefficient.a)>1000000000n)stop();
   const powers=Object.entries(t.powers),exp=powers.find(([v])=>v===k)?.[1]||0;
   const outer=powers.filter(([v])=>v!==k);
   if(exp>1||outer.length>1||outer.some(([v,d])=>d!==1||!vars.includes(v)))stop();
   const j=outer.length?1+vars.indexOf(outer[0][0]):0;
   l[exp*n+j]=t.coefficient.a;
  }
  const i=intern(l);return {node:{op:'line',i},options:[i]};
 }
 function flip(i){return intern(lines[i].map(x=>-x));}
 function selector(a){
  if(--budget<0)stop();
  if(a.type==='neg'&&a.x.type==='call'){
   const s=selector(a.x);return {node:{op:'neg',x:s.node},options:s.options.map(flip)};
  }
  if(a.type!=='call')return affine(a);
  if(a.name==='abs'&&a.args.length===1){
   const s=selector(a.args[0]);return {node:{op:'abs',x:s.node},options:[...new Set([...s.options,...s.options.map(flip)])]};
  }
  if(!['min','max'].includes(a.name)||a.args.length!==2)stop();
  const x=selector(a.args[0]),y=selector(a.args[1]);
  return {node:{op:a.name,x:x.node,y:y.node},options:[...new Set([...x.options,...y.options])]};
 }
 function scalar(a){
  if(--budget<0)stop();
  if(a.type==='num'){if(a.value.b%MOD===0n)stop();return [{op:'const',v:a.value},0];}
  if(a.type==='var')return [a.name===k?{op:'k'}:{op:'var',v:a.name},a.name===k?1:0];
  if(a.type==='neg'){const [x,d]=scalar(a.x);return [{op:'neg',x},d];}
  if(a.type==='call'){
   const {node,options}=selector(a);
   for(let j=0;j<options.length;++j)for(let h=0;h<j;++h){
    const a=Math.min(options[h],options[j]),b=Math.max(options[h],options[j]);
    crossings.set(a+':'+b,[a,b]);if(crossings.size>96)stop();
   }
   used=true;
   const degree=options.some(i=>lines[i].slice(n).some(t=>t!==0n))?1:0;
   return [{op:'select',node},degree];
  }
  if(a.type!=='bin')stop();
  const [x,dx]=scalar(a.left);
  if(a.op==='^'){
   const e=a.right;if(e.type!=='num'||e.value.b!==1n||e.value.a<0n||e.value.a>8n)stop();
   const num=Number(e.value.a);if(dx*num>MAX_DEGREE)stop();return [{op:'pow',x,e:num},dx*num];
  }
  if(a.op==='/'){
   const divisor=a.right.type==='num'?a.right.value:a.right.type==='neg'&&a.right.x.type==='num'?a.right.x.value.neg():null;
   if(!divisor||divisor.a%MOD===0n||divisor.b%MOD===0n)stop();
   return [{op:'*',x,y:{op:'const',v:E.q(1).div(divisor)}},dx];
  }
  if(!['+','-','*'].includes(a.op))stop();
  const [y,dy]=scalar(a.right),d=a.op==='*'?dx+dy:Math.max(dx,dy);
  if(d>MAX_DEGREE)stop();return [{op:a.op,x,y},d];
 }
 try{
  const [expression,degree]=scalar(body);
  if(!used)return null;
  return {id,name:'絶対値・min/max の和 → 交点で分割',lo,hi,degree,vars,lines,pairs:[...crossings.values()],expression,proven:true,
   cost:'1クエリ O(B log(B+2) + (B+1)(d+1)(S+d)) 回の算術演算。Bは交点候補数、Sは式の長さ、dは区分ごとの次数。短区間は直接加算。',
   condition:'min・max・abs の各枝は添字の整数一次式。傾き・切片は各入力の整数一次式（係数の絶対値≤10⁹）。4変数、次数8、交点対96まで。端点の中間値の絶対値≤10¹²。C++ は mod 998244353。',
   derivation:'枝の大小が変わり得る整数境界だけを正確に求める。各区間では被加数が多項式なので、先頭の差分と二項係数の和で区間全体を評価する。'};
 }catch(e){if(e instanceof RangeError)return null;throw e;}
}
function selectorValue(a,lines,k){
 if(a.op==='line'){const [s,b]=lines[a.i];return s*k+b;}
 const x=selectorValue(a.x,lines,k);
 if(a.op==='abs')return abs(x);if(a.op==='neg')return -x;
 const y=selectorValue(a.y,lines,k);return (a.op==='min'?x<y:x>y)?x:y;
}
function evalBody(a,env,lines,k){
 if(a.op==='const')return a.v;if(a.op==='k')return E.q(k);if(a.op==='var')return E.q(env[a.v]);
 if(a.op==='select')return E.q(selectorValue(a.node,lines,k));
 const x=evalBody(a.x,env,lines,k);if(a.op==='neg')return x.neg();
 if(a.op==='pow'){let v=E.q(1);for(let i=0;i<a.e;++i)v=v.mul(x);return v;}
 const y=evalBody(a.y,env,lines,k);return a.op==='+'?x.add(y):a.op==='-'?x.sub(y):x.mul(y);
}
function evaluate(p,env){
 const lo=endValue(p.lo,env),hi=endValue(p.hi,env);
 if(lo>hi)return E.q(0);
 const coords=[1n,...p.vars.map(x=>BigInt(env[x]))],n=coords.length;
 const dot=(l,off)=>coords.reduce((s,c,j)=>s+c*l[off+j],0n);
 const lines=p.lines.map(l=>[dot(l,n),dot(l,0)]),cuts=[lo,hi+1n];
 if(hi-lo>BigInt(p.degree))for(const [i,j] of p.pairs){
  const [s,b]=lines[i],[t,c]=lines[j];if(s===t)continue;
  const cut=floorDiv(c-b,s-t)+1n;if(lo<cut&&cut<=hi)cuts.push(cut);
 }
 cuts.sort((x,y)=>x<y?-1:x>y?1:0);
 let ans=E.q(0);
 for(let h=1;h<cuts.length;h++){
  const start=cuts[h-1],len=cuts[h]-start;
  if(len<=BigInt(p.degree+1)){
   for(let j=0n;j<len;j++)ans=ans.add(evalBody(p.expression,env,lines,start+j));continue;
  }
  const ds=Array.from({length:p.degree+1},(_,j)=>evalBody(p.expression,env,lines,start+BigInt(j)));
  let c=1n;
  for(let j=0;j<=p.degree;j++){
   c=c*(len-BigInt(j))/BigInt(j+1);ans=ans.add(ds[0].mul(c));
   for(let v=0;v<p.degree-j;v++)ds[v]=ds[v+1].sub(ds[v]);
  }
 }
 return ans;
}
function cpp(p,{field,integer,lit,bindings}){
 const name=i=>'pw_line_'+i;
 const select=a=>a.op==='line'?name(a.i)+'(k)':a.op==='neg'?'(-'+select(a.x)+')':a.op==='abs'?'pw_abs('+select(a.x)+')':'std::'+a.op+'('+select(a.x)+','+select(a.y)+')';
 function expr(a){
  if(a.op==='const')return 'mint('+lit(a.v)+')';if(a.op==='k')return 'mint(k)';if(a.op==='var')return 'mint('+field(a.v)+')';
  if(a.op==='select')return 'mint(static_cast<long long>(('+select(a.node)+')%MOD))';
  const x=expr(a.x);if(a.op==='neg')return '(-'+x+')';if(a.op==='pow')return '('+x+').pow('+a.e+')';
  return '('+x+a.op+expr(a.y)+')';
 }
 const dot=v=>v.map((a,i)=>a===0n?null:i===0?'__int128('+a+'LL)':'__int128('+a+'LL)*'+field(p.vars[i-1])).filter(Boolean).join('+')||'__int128(0)';
 const n=p.vars.length+1,d=p.degree;
 const defs='__int128 pw_abs(__int128 x){return x<0?-x:x;}\n';
 let body='for(auto q:qs){'+bindings+'long long lo=checked_signed('+integer(p.lo)+'),hi=checked_signed('+integer(p.hi)+');if(lo>hi)continue;\n';
 body+='const __int128 slopes[]={'+p.lines.map(v=>dot(v.slice(n))).join(',')+'}, intercepts[]={'+p.lines.map(v=>dot(v.slice(0,n))).join(',')+'};\n';
 body+=p.lines.map((_,i)=>'const auto '+name(i)+'=[&](long long k){return slopes['+i+']*k+intercepts['+i+'];};').join('\n')+'\n';
 body+='const auto value=[&](long long k)->mint{return '+expr(p.expression)+';};\nmint ans=0;';
 body+='if(hi-lo<='+d+'){for(long long k=lo;k<=hi;++k)ans+=value(k);answer[q.id]=ans;continue;}\n';
 body+='long long cuts['+(2+p.pairs.length)+']={lo,hi+1};int used=2;';
 if(p.pairs.length){
  body+='static constexpr int pairs[][2]={'+p.pairs.map(pair=>'{'+pair+'}').join(',')+'};\n';
  body+='for(const auto& pair:pairs){int i=pair[0],j=pair[1];__int128 s=slopes[i]-slopes[j],b=intercepts[j]-intercepts[i];if(!s)continue;__int128 cut=b/s-((b%s!=0)&&((b<0)!=(s<0)))+1;if(lo<cut&&cut<=hi)cuts[used++]=(long long)cut;}\n';
 }
 body+='sort(cuts,cuts+used);const mint inv[]={'+Array.from({length:d+1},(_,i)=>lit(new E.Q(1,i+1))).join(',')+'};\n';
 body+='for(int h=1;h<used;++h){long long start=cuts[h-1],len=cuts[h]-start;if(len<='+String(d+1)+'){for(long long j=0;j<len;++j)ans+=value(start+j);continue;}mint dif['+(d+1)+'];for(int j=0;j<='+d+';++j)dif[j]=value(start+j);mint c=1;for(int j=0;j<='+d+';++j){c*=mint(len-j)*inv[j];ans+=c*dif[0];for(int v=0;v<'+d+'-j;++v)dif[v]=dif[v+1]-dif[v];}}answer[q.id]=ans;}';
 return {defs,body};
}
root.SigmaPiecewise={match,evaluate,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaPiecewise;
})(typeof globalThis!=='undefined'?globalThis:this);
