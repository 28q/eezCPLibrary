(function(root) {
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const cap=1000000000000n, maxDegree=12, q=E.q;
const choose=Array.from({length:maxDegree+1},(_,j)=>Array.from({length:j+1},(_,i)=>{
 let c=1; for(let t=0;t<i;t++)c=c*(j-t)/(t+1); return c;
}));
const flat=a=>a.type==='bin'&&a.op==='*'?[...flat(a.left),...flat(a.right)]:[a];
const mul=(left,right)=>({type:'bin',op:'*',left,right});
const one={type:'num',value:q(1)};
const abs=x=>x<0n?-x:x;
function isEndpoint(a) {
 if(a.type==='var')return true;
 if(a.type==='num')return a.value.b===1n&&abs(a.value.a)<=cap;
 if(a.type==='neg')return isEndpoint(a.x);
 if(a.type==='bin')return ['+','-','*'].includes(a.op)&&isEndpoint(a.left)&&isEndpoint(a.right);
 return a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2&&a.args.every(isEndpoint);
}
function isPolynomial(a) {
 if(a.type==='num'||a.type==='var')return true;
 if(a.type==='neg')return isPolynomial(a.x);
 if(a.type!=='bin'||!isPolynomial(a.left))return false;
 if(a.op==='/')return a.right.type==='num'&&!a.right.value.zero();
 if(a.op==='^')return a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=12n;
 return ['+','-','*'].includes(a.op)&&isPolynomial(a.right);
}
function match(ast) {
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,k,lo,hi]=ast.args;
 if(!isEndpoint(lo)||!isEndpoint(hi))return null;
 try{
  if([lo,hi].some(a=>!E.freeVariables(a).length&&endpoint(a,{})<0n))return null;
 }catch{return null;}
 const f=flat(body), pos=f.findIndex(x=>x.type==='bin'&&x.op==='^'&&x.right.type==='var'&&x.right.name===k.name&&!O.free(x.left,k.name)&&isPolynomial(x.left));
 if(pos<0)return null;
 const base=O.multivariate(f[pos].left,E.freeVariables(ast)), weight=f.filter((_,i)=>i!==pos).reduce(mul,one);
 if(!base||!isPolynomial(weight))return null;
 const w=O.multivariate(weight,[...E.freeVariables(ast),k.name]);
 if(!w||[...w,...base].some(t=>t.coefficient.b%998244353n===0n))return null;
 const degree=Math.max(0,...w.map(t=>Object.hasOwn(t.powers,k.name)?t.powers[k.name]:0));
 if(degree>maxDegree)return null;
 const coeff=Array.from({length:degree+1},()=>[]);
 for(const t of w){
  const powers={...t.powers}, d=Object.hasOwn(powers,k.name)?powers[k.name]:0;
  delete powers[k.name]; coeff[d].push({powers,coefficient:t.coefficient});
 }
 return {
  id:'geometric-moments',name:degree>=2?'多項式×等比数列の区間和 → 端点評価・ブロック倍化':'多項式×等比数列の区間和 → ブロックの倍化',
  cost:(degree>=2?'長い区間で a ≠ 0,1（法998244353）なら O(d²+log(r+2))。それ以外は O((d+1)² log(r+2))。':'1クエリ O((d+1)² log(r+2))。')+' 底・係数の評価を除く。追加メモリ O(d+1)（固定の二項係数表を除く）。',
  condition:'Σ[k=l..r] P(k)·a^k。添字次数 d ≤ 12、底 a は添字に依存しない多項式。端点は整数で 0〜10¹²、端点式の途中値の絶対値も10¹²以下。l>r は 0。定数分母は法 998244353 で可逆。',
  derivation:(degree>=2?'生成C++は、長い区間で a ≠ 0,1（法998244353）なら a·G(k+1)−G(k)=P(k) を係数の高い方から解く。差が打ち消し合うため、区間の両端だけを評価する。それ以外は ':'')+'M_j(t)=Σ[0≤i<t] i^j·a^i をブロックの倍化で求める。短い区間は直接加算し、底が 0 の場合は最初の項だけを判定する。',
  proven:true,lo,hi,base,coeff,degree
 };
}
function qp(x,n) {
 let r=q(1);
 for(;n;n/=2n){if(n%2n)r=r.mul(x);if(n>=2n)x=x.mul(x);}
 return r;
}
function exact(poly,env){
 let result=q(0);
 for(const t of poly){
  let v=t.coefficient;
  for(const [name,degree] of Object.entries(t.powers))v=v.mul(qp(q(env[name]),BigInt(degree)));
  result=result.add(v);
 }
 return result;
}
function endpoint(a,env) {
 if(a.type==='var')return BigInt(env[a.name]);
 if(a.type==='num')return a.value.a;
 if(a.type==='neg')return -endpoint(a.x,env);
 if(a.type==='call'){
  const [x,y]=a.args.map(b=>endpoint(b,env));
  return (a.name==='min'?x<y:x>y)?x:y;
 }
 const l=endpoint(a.left,env),r=endpoint(a.right,env);
 const x=a.op==='+'?l+r:a.op==='-'?l-r:l*r;
 if(abs(x)>cap)throw Error('端点の途中値は絶対値10^12以下が必要です');
 return x;
}
// Exact rational preview. Keep the bit budget separate from the modular C++.
// Linked Q operations already check the numerator; this checks the denominator, too.
function evaluate(p,env){
 const l=endpoint(p.lo,env),r=endpoint(p.hi,env),d=p.degree;
 if(l<0n||l>cap||r<0n||r>cap)throw Error('端点は0〜10^12の整数が必要です');
 if(l>r)return q(0);
 const a=exact(p.base,env),c=p.coeff.map(t=>exact(t,env)),width=r-l+1n;
 if(a.zero())return l===0n?c[0]:q(0);
 const bits=Math.max(abs(a.a).toString(2).length,a.b.toString(2).length);
 if(abs(a.a)!==a.b&&(r+1n)*BigInt(bits)>20000n)throw Error('厳密値が大きすぎます。生成C++では法998244353で計算できます');
 const w=Array.from({length:d+1},(_,j)=>c.slice(j).reduce((s,v,k)=>s.add(v.mul(choose[j+k][j]).mul(qp(q(l),BigInt(k)))),q(0)));
 function append(x,y){
  if(!x.n)return y;
  if(!y.n)return x;
  const shift=Array.from({length:d+1},(_,j)=>qp(q(x.n),BigInt(j)));
  const m=x.m.map((v,j)=>{
   let translated=q(0);
   for(let i=0;i<=j;i++)translated=translated.add(y.m[i].mul(choose[j][i]).mul(shift[j-i]));
   return v.add(x.rate.mul(translated));
  });
  return {n:x.n+y.n,rate:x.rate.mul(y.rate),m};
 }
 let x={n:0n,rate:q(1),m:[]}, y={n:1n,rate:a,m:Array.from({length:d+1},(_,j)=>q(j===0?1:0))};
 for(let t=width;t;t/=2n){
  if(t%2n)x=append(x,y);
  if(t>=2n)y=append(y,y);
 }
 const result=x.m.reduce((s,v,j)=>s.add(v.mul(w[j])),q(0)).mul(qp(a,l));
 if(result.b.toString(2).length>40000)throw Error('厳密値の分母が大きすぎます');
 return result;
}
function cpp(p,{field,integer,lit,bindings}){
 const polynomial=terms=>terms.map(t=>'mint('+lit(t.coefficient)+')'+Object.entries(t.powers).map(([x,k])=>'*mint('+field(x)+').pow('+k+')').join('')).join('+')||'mint(0)';
 const d=p.degree, table=choose.slice(0,d+1).map(row=>'{'+row.join(',')+'}').join(',');
 const antidifference=d<2?'':String.raw`
// Solve a*G(k+1)-G(k)=P(k) from highest to lowest coefficient.
// Multiply by a^k and telescope; a-1 is invertible on this branch.
mint geo_shifted_antidifference(long long l,long long r,mint a,mint initial,const mint* p){
 const mint inv=(a-mint(1)).inv(),left=l,right=r+1;
 mint scaled[GEO_DEGREE+1],lv=0,rv=0;
 for(int j=GEO_DEGREE;j>=0;--j){
  mint coeff=p[j];
  for(int i=j+1;i<=GEO_DEGREE;++i)coeff-=mint(geo_binomial[i][j])*scaled[i];
  coeff*=inv;
  scaled[j]=a*coeff;
  lv=lv*left+coeff;rv=rv*right+coeff;
 }
 return initial*(a.pow(r-l+1)*rv-lv);
}
`;
 const defs=String.raw`
constexpr int GEO_DEGREE = ${d};
constexpr int geo_binomial[GEO_DEGREE+1][GEO_DEGREE+1] = {${table}};
struct GeoBlock {
 long long length;
 mint ratio, moments[GEO_DEGREE+1];
};
// Concatenate sets of weights a^i; translate the right moments by x.length.
GeoBlock geo_append(const GeoBlock& x, const GeoBlock& y) {
 if(!x.length)return y;
 if(!y.length)return x;
 GeoBlock z{x.length+y.length,x.ratio*y.ratio,{}};
 mint shifts[GEO_DEGREE+1]={1};
 for(int i=1;i<=GEO_DEGREE;i++)shifts[i]=shifts[i-1]*mint(x.length);
 for(int j=0;j<=GEO_DEGREE;j++){
  mint v=0;
  for(int i=0;i<=j;i++)v+=mint(geo_binomial[j][i])*shifts[j-i]*y.moments[i];
  z.moments[j]=x.moments[j]+x.ratio*v;
 }
 return z;
}
${antidifference}
mint geometric_moments(long long l, long long r, mint a, const mint* p) {
 if(l>r)return 0;
 if(!a.v)return l?mint(0):p[0];
 long long width=r-l+1;
 mint initial=a.pow(l);
 if(width<=16){
  mint value=0, weight=initial;
  for(long long k=l;k<=r;k++,weight*=a){
   mint v=0;
   for(int d=GEO_DEGREE;d>=0;d--)v=v*mint(k)+p[d];
   value+=weight*v;
  }
  return value;
 }
 ${d>=2?'if(width>=128 && a.v!=1)return geo_shifted_antidifference(l,r,a,initial,p);':''}
 // The concatenation formula also works when a == 1 mod MOD.
 GeoBlock x{0,1,{}}, y{1,a,{1}};
 for(;width;width=width/2){
  if(width%2)x=geo_append(x,y);
  if(width>=2)y=geo_append(y,y);
 }
 mint shifts[GEO_DEGREE+1]={1};
 for(int i=1;i<=GEO_DEGREE;i++)shifts[i]=shifts[i-1]*mint(l);
 mint value=0;
 for(int j=0;j<=GEO_DEGREE;j++){
  mint v=0;
  for(int i=0;i<=j;i++)v+=mint(geo_binomial[j][i])*shifts[j-i]*x.moments[i];
  value+=p[j]*v;
 }
 return initial*value;
}
`;
 const body='for(auto q:qs){'+bindings+'long long l=checked_signed('+integer(p.lo)+'),r=checked_signed('+integer(p.hi)+');'
  +'if(l<0||r<0)throw runtime_error("geometric endpoints must be nonnegative");'
  +'if(l>r){answer[q.id]=0;continue;}'
  +'const mint coefficients[]={'+p.coeff.map(polynomial).join(',')+'};'
  +'answer[q.id]=geometric_moments(l,r,'+polynomial(p.base)+',coefficients);}';
 return {defs,body};
}
root.SigmaGeometric={match,evaluate,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaGeometric;
})(typeof globalThis!=='undefined'?globalThis:this);
