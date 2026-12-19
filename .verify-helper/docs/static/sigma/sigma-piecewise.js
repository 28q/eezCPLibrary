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
function match(ast,maxVariables=4){
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,index,lo,hi]=ast.args,k=index.name,vars=E.freeVariables(ast);
 if(maxVariables===4&&body.type==='call'&&body.name==='sum')return matchColumns(ast);
 if(vars.length>maxVariables||vars.includes(k)||[...vars,k].some(x=>Object.hasOwn(Object.prototype,x))||!endpoints(lo)||!endpoints(hi))return null;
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
// For total integer-affine branches, min and max distribute over addition;
// subtraction reverses the requested extremum on its right. A positive
// absolute value is a maximum of its two signed branches. Keep the
// expansion small enough for the existing exact crossing solver.
const colBin=(op,left,right)=>({type:'bin',op,left,right});
const colNum=x=>({type:'num',value:E.q(x)});
const colNeg=x=>({type:'neg',x});
const colCall=(name,...args)=>({type:'call',name,args});
const COL_BRANCHES=12,COL_VARS=8;
function colEnvelope(ast,mode){
 let fuel=96;
 const other=op=>op==='min'?'max':'min';
 const unique=parts=>{
  const out=[...new Map(parts.map(x=>[E.format(x),x])).values()];
  return out.length<=COL_BRANCHES?out:null;
 };
 function walk(a,op){
  if(--fuel<0)return null;
  if(lineSyntax(a))return [a];
  if(a.type==='neg'){
   const b=walk(a.x,other(op));return b&&unique(b.map(colNeg));
  }
  if(a.type==='call'&&a.name==='abs'&&a.args.length===1&&op==='max'&&lineSyntax(a.args[0]))
   return unique([a.args[0],colNeg(a.args[0])]);
  if(a.type==='call'&&a.name===op&&a.args.length===2){
   const l=walk(a.args[0],op),r=walk(a.args[1],op);
   return l&&r&&unique(l.concat(r));
  }
  if(a.type!=='bin')return null;
  if(a.op==='+'||a.op==='-'){
   const l=walk(a.left,op),r=walk(a.right,a.op==='-'?other(op):op);
   return l&&r&&l.length*r.length<=COL_BRANCHES?unique(l.flatMap(x=>r.map(y=>colBin(a.op,x,y)))):null;
  }
  if(a.op==='*'){
   const get=x=>x.type==='num'&&x.value.b===1n?x.value.a:
    x.type==='neg'&&x.x.type==='num'&&x.x.value.b===1n?-x.x.value.a:null;
   const l=get(a.left),r=get(a.right),v=l!==null?l:r,x=l!==null?a.right:a.left;
   if(v===null||abs(v)>1000000000n)return null;
   const b=walk(x,v<0n?other(op):op);
   return b&&unique(b.map(t=>colBin('*',colNum(v),t)));
  }
  return null;
 }
 return walk(ast,mode);
}
function colWeight(a){
 // Only total operations on integers/rationals (no arbitrary calls, index
 // errors, or variable denominators that could be hidden by an empty column).
 if(a.type==='num'||a.type==='var')return true;
 if(a.type==='neg')return colWeight(a.x);
 if(a.type==='call')return (a.name==='abs'&&a.args.length===1||['min','max'].includes(a.name)&&a.args.length===2)&&a.args.every(colWeight);
 if(a.type!=='bin'||!colWeight(a.left))return false;
 if(a.op==='^')return a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=8n;
 if(a.op==='/'){
  const d=a.right.type==='num'?a.right.value:a.right.type==='neg'&&a.right.x.type==='num'?a.right.x.value.neg():null;
  return !!d&&!d.zero();
 }
 return ['+','-','*'].includes(a.op)&&colWeight(a.right);
}
function matchColumns(ast){
 const [inner,i,lo,hi]=ast.args;
 if(inner?.type!=='call'||inner.name!=='sum'||inner.args.length!==4||i.type!=='var')return null;
 const [weight,j,L,R]=inner.args;
 if(j.type!=='var'||j.name===i.name||[weight,L,R].some(a=>E.freeVariables(a).includes(j.name))||!colWeight(weight))return null;
 if(lineSyntax(L)&&lineSyntax(R))return null; // keep purely affine sums with the preexisting nested planner
 const lower=colEnvelope(L,'max'),upper=colEnvelope(R,'min');
 if(!lower||!upper||lower.length*upper.length>COL_BRANCHES)return null;
 // min U − max L = min_{u,l}(u−l). Add one for closed integer intervals
 // and clip at zero before multiplying by the column's weight.
 const widths=upper.flatMap(u=>lower.map(l=>colBin('+',colBin('-',u,l),colNum(1))));
 function minimum(from,to){
  if(to-from===1)return widths[from];
  const mid=(from+to)>>1;return colCall('min',minimum(from,mid),minimum(mid,to));
 }
 const count=colCall('max',colNum(0),minimum(0,widths.length));
 const body=weight.type==='num'&&weight.value.eq(1)?count:colBin('*',weight,count);
 const reduced=colCall('sum',body,i,lo,hi),plan=match(reduced,COL_VARS);
 if(!plan)return null;
 return {...plan,nestedColumns:true,name:'折れ線の上下限で切った格子点の和',
  condition:'外側は整数閉区間。内側の下限は整数一次式の最大、上限は最小に展開できること。内側の上下限・重みは内側の添字に依存しない。外部変数8、区間幅の枝12、交点対96、次数8まで。一次式の係数の絶対値≤10⁹、外側端点の中間値の絶対値≤10¹²。C++ は mod 998244353。',
  definition:'外側の整数 i ごとに、内側の閉区間 L(i)..R(i) に入る整数 j を数え、i ごとの重みを掛けて合計する。空の列は0。',
  derivation:'上限を min U、下限を max L とし、列の点数を max(0,min_{u,l}(u−l+1)) に変換。候補の一次式の交点で分割し、各区間内の多項式の和を差分で計算。'};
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
function cpp(p,{field,integer,lit,bindings,guard='',accumulate=false}){
 const store='answer[q.id]'+(accumulate?'+=':'=')+'ans;';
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
 let body='for(auto q:qs){'+bindings+guard+'long long lo=checked_signed('+integer(p.lo)+'),hi=checked_signed('+integer(p.hi)+');if(lo>hi)continue;\n';
 body+='const __int128 slopes[]={'+p.lines.map(v=>dot(v.slice(n))).join(',')+'}, intercepts[]={'+p.lines.map(v=>dot(v.slice(0,n))).join(',')+'};\n';
 body+=p.lines.map((_,i)=>'const auto '+name(i)+'=[&](long long k){return slopes['+i+']*k+intercepts['+i+'];};').join('\n')+'\n';
 body+='const auto value=[&](long long k)->mint{return '+expr(p.expression)+';};\nmint ans=0;';
 body+='if(hi-lo<='+d+'){for(long long k=lo;k<=hi;++k)ans+=value(k);'+store+'continue;}\n';
 body+='long long cuts['+(2+p.pairs.length)+']={lo,hi+1};int used=2;';
 if(p.pairs.length){
  body+='static constexpr int pairs[][2]={'+p.pairs.map(pair=>'{'+pair+'}').join(',')+'};\n';
  body+='for(const auto& pair:pairs){int i=pair[0],j=pair[1];__int128 s=slopes[i]-slopes[j],b=intercepts[j]-intercepts[i];if(!s)continue;__int128 cut=b/s-((b%s!=0)&&((b<0)!=(s<0)))+1;if(lo<cut&&cut<=hi)cuts[used++]=(long long)cut;}\n';
 }
 body+='sort(cuts,cuts+used);const mint inv[]={'+Array.from({length:d+1},(_,i)=>lit(new E.Q(1,i+1))).join(',')+'};\n';
 body+='for(int h=1;h<used;++h){long long start=cuts[h-1],len=cuts[h]-start;if(len<='+String(d+1)+'){for(long long j=0;j<len;++j)ans+=value(start+j);continue;}mint dif['+(d+1)+'];for(int j=0;j<='+d+';++j)dif[j]=value(start+j);mint c=1;for(int j=0;j<='+d+';++j){c*=mint(len-j)*inv[j];ans+=c*dif[0];for(int v=0;v<'+d+'-j;++v)dif[v]=dif[v+1]-dif[v];}}'+store+'}';
 return {defs,body};
}
// Split the box with a sum-band cut by which coordinate is the selector.
// Equality belongs to the first branch. Transpose the second branch so that
// its selected coordinate is also the outer variable of a weighted column.
const TRI_SEL_ID='correlated-two-coordinate-selector';
function correlatedMatch(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [inner,x,xlo,xhi]=ast.args;
 if(inner?.type!=='call'||inner.name!=='sum'||inner.args.length!==4||x.type!=='var')return null;
 const [weight,y,lower,upper]=inner.args;
 if(y.type!=='var'||x.name===y.name)return null;
 const vars=E.freeVariables(ast),indices=[x.name,y.name];
 if(vars.length>8||indices.some(k=>vars.includes(k))||
    [...vars,...indices].some(k=>Object.hasOwn(Object.prototype,k)||k==='prototype'))return null;
 function linear(a,withX=false){
  const allowed=withX?[...vars,x.name]:vars;
  if(!lineSyntax(a)||E.freeVariables(a).some(k=>!allowed.includes(k)))return null;
  const terms=O.multivariate(a,allowed);
  if(!terms||terms.some(t=>t.coefficient.b!==1n||abs(t.coefficient.a)>1000000000n||
     Object.values(t.powers).reduce((u,v)=>u+v,0)>1))return null;
  if(!withX)return a;
  const slope=terms.find(t=>t.powers[x.name]===1)?.coefficient.a;
  return slope===-1n?O.substitute(a,x.name,colNum(0)):null;
 }
 if(!linear(xlo)||!linear(xhi))return null;
 function parseEdge(a,op){
  if(linear(a))return {edge:a,limit:null};
  if(a.type!=='call'||a.name!==op||a.args.length!==2)return null;
  for(const i of [0,1]){
   const edge=linear(a.args[i]),limit=linear(a.args[1-i],true);
   if(edge&&limit)return {edge,limit};
  }
  return null;
 }
 const lo=parseEdge(lower,'max'),hi=parseEdge(upper,'min');
 if(!lo||!hi||!lo.limit&&!hi.limit)return null;
 let placeholder='_triangle_selector';while(vars.includes(placeholder)||indices.includes(placeholder))placeholder+='_';
 const z={type:'var',name:placeholder},same=(a,b)=>E.format(a)===E.format(b);
 let orientation=null,remaining=64;
 function replace(a){
  if(--remaining<0)return null;
  if(a.type==='num'||a.type==='var')return a;
  if(a.type==='call'){
   if(!['min','max'].includes(a.name)||a.args.length!==2||
      !(same(a.args[0],x)&&same(a.args[1],y)||same(a.args[0],y)&&same(a.args[1],x))||
      orientation&&orientation!==a.name)return null;
   orientation=a.name;return z;
  }
  if(a.type==='neg'){const v=replace(a.x);return v?{...a,x:v}:null;}
  if(a.type!=='bin')return null;
  const left=replace(a.left),right=replace(a.right);
  return left&&right?{...a,left,right}:null;
 }
 const formal=replace(weight);
 if(!formal||!orientation||!colWeight(formal)||E.freeVariables(formal).some(k=>k!==placeholder&&!vars.includes(k)))return null;
 function branch(outer,inner,L,R,baseLo,baseHi,second){
  let a=lo.limit?colCall('max',baseLo,colBin('-',lo.limit,outer)):baseLo;
  let b=hi.limit?colCall('min',baseHi,colBin('-',hi.limit,outer)):baseHi;
  if(orientation==='max')b=colCall('min',b,second?colBin('-',outer,colNum(1)):outer);
  else a=colCall('max',a,second?colBin('+',outer,colNum(1)):outer);
  const w=O.substitute(formal,placeholder,outer);
  return matchColumns(colCall('sum',colCall('sum',w,inner,a,b),outer,L,R));
 }
 const children=[branch(x,y,xlo,xhi,lo.edge,hi.edge,false),branch(y,x,lo.edge,hi.edge,xlo,xhi,true)];
 if(children.some(x=>!x))return null;
 return {id:TRI_SEL_ID,edges:[xlo,xhi,lo.edge,hi.edge],bottom:lo.limit,top:hi.limit,children,proven:true,
  name:'和の制約付きの二次元 min/max → 三角分割と折れ線の列和',
  cost:'両方向の列和を合計。1クエリは交点候補の整列、区間ごとの有限差分（次数8以下）。端点の幅や格子点数の全走査はしない。',
  condition:'符号付き整数箱 [Lx,Ux]×[Ly,Uy] と、x+yの上限または下限（両方も可）。独立端点と閾値は係数の絶対値≤10⁹の整数一次式、端点式の途中値・結果の絶対値≤10¹²。外部変数8。重みは min(x,y) または max(x,y) の一方と外部変数から作る多項式。各列和の次数8以下で、法998244353における定数分母が非零。',
  definition:'指定した長方形と総和の半平面／帯内にある全格子点について、小さい方または大きい方に対する多項式重みを合計する。',
  derivation:'大小関係で格子点を重複のない2領域に分ける。同じ値は最初の領域にだけ含める。第2領域は軸を入れ替え、両領域とも選ばれた座標が外側の和になるようにする。内側は整数一次式の min/max の列幅としてまとめる。'};
}
function correlatedEval(p,env){
 const checked=a=>{
  const v=endValue(a,env);
  if(abs(v)>CAP)throw Error('端点式の途中値と最終値の絶対値は10¹²以下です');
  return v;
 };
 const [Xlo,Xhi]=p.edges.slice(0,2).map(checked);
 if(Xlo>Xhi)return E.q(0);
 const [Ylo,Yhi]=p.edges.slice(2).map(checked);
 const S=p.bottom?checked(p.bottom):null,T=p.top?checked(p.top):null;
 if(Ylo>Yhi||S!==null&&T!==null&&S>T)return E.q(0);
 return evaluate(p.children[0],env).add(evaluate(p.children[1],env));
}
function correlatedCpp(p,opts){
 const {integer}=opts;
 const f=a=>'checked_signed('+integer(a)+')';
 const [xlo,xhi,ylo,yhi]=p.edges;
 const guard='const long long tx_l='+f(xlo)+',tx_u='+f(xhi)+';if(tx_l>tx_u)continue;\n'+
  'const long long ty_l='+f(ylo)+',ty_u='+f(yhi)+';\n'+
  (p.bottom?'const long long ts='+f(p.bottom)+';\n':'')+
  (p.top?'const long long tt='+f(p.top)+';\n':'')+
  'if(ty_l>ty_u'+(p.bottom&&p.top?'||ts>tt':'')+')continue;\n';
 const sub=p.children.map(child=>cpp(child,{...opts,guard,accumulate:true}));
 return {defs:sub[0].defs,body:sub[0].body+'\n'+sub[1].body};
}
const correlatedSelector={ID:TRI_SEL_ID,match:correlatedMatch,evalAt:correlatedEval,cpp:correlatedCpp};
root.SigmaPiecewise={match,evaluate,cpp,correlatedSelector};
if(typeof module!=='undefined')module.exports=root.SigmaPiecewise;
})(typeof globalThis!=='undefined'?globalThis:this);
