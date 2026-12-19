(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q, LIMIT=1000000000000n, MOD=998244353n, ID='triangular-geometric';
const abs=x=>x<0n?-x:x;
const isSum=a=>a.type==='call'&&a.name==='sum';
const flatten=a=>a.type==='bin'&&a.op==='*'?[...flatten(a.left),...flatten(a.right)]:[a];
const times=(left,right)=>({type:'bin',op:'*',left,right});
const product=factors=>factors.reduce(times,{type:'num',value:q(1)});
// Restrict to operations whose simplification cannot erase an undefined value.
function shape(a,integer){
 if(a.type==='var')return true;
 if(a.type==='num')return !integer||a.value.b===1n;
 if(a.type==='neg')return shape(a.x,integer);
 if(a.type!=='bin'||!shape(a.left,integer))return false;
 if(a.op==='/')return !integer&&a.right.type==='num'&&!a.right.value.zero();
 if(a.op==='^')return !integer&&a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=4n;
 return ['+','-','*'].includes(a.op)&&shape(a.right,integer);
}
function affine(a,names,outer){
 if(!shape(a,true)||E.freeVariables(a).some(x=>!names.includes(x)&&x!==outer))return null;
 const terms=O.multivariate(a,outer?[...names,outer]:names);
 if(!terms)return null;
 let c=0n,s=0n;const termsByName=[];
 for(const {powers,coefficient} of terms){
  if(coefficient.b!==1n||abs(coefficient.a)>LIMIT)return null;
  const entries=Object.entries(powers);
  if(!entries.length){c=coefficient.a;continue;}
  const [[name,d]]=entries;
  if(entries.length!==1||d!==1)return null;
  if(name===outer)s=coefficient.a;else termsByName.push([name,coefficient.a]);
 }
 return {c,s,terms:termsByName};
}
function fixedBases(a,b){
 if(a.terms.length||b.terms.length)return null;
 const A=O.residue(a.c),B=O.residue(b.c);
 return A>1n&&B?{A,B,AB:A*B%MOD}:null;
}
// Recognize W * b^i * a^j on a triangle or a clipped, shifted triangle.
// b^i may be written inside or outside the inner sum.
function match(ast){
 if(!isSum(ast))return null;
 const [body,i,L,R]=ast.args;
 const factors=flatten(body), sums=factors.filter(isSum);
 if(sums.length!==1)return null;
 const [[cell,j,l,h]]=sums.map(x=>x.args);
 const vars=E.freeVariables(ast);
 if(i.name===j.name||vars.length>8||vars.includes(i.name)||vars.includes(j.name))return null;
 const lower=affine(L,vars),upper=affine(R,vars),innerLower=affine(l,vars),innerUpper=affine(h,vars,i.name);
 if(!lower||!upper||!innerLower||innerUpper?.s!==1n)return null;
 const outside=factors.filter(x=>!isSum(x));
 if(outside.some(x=>E.freeVariables(x).includes(j.name)))return null;
 const a=[],b=[],w=[];
 for(const x of [...outside,...flatten(cell)]){
  const power=x.type==='bin'&&x.op==='^'&&x.right.type==='var';
  if(power&&(x.right.name===i.name||x.right.name===j.name)){
   (x.right.name===i.name?b:a).push(x.left);
  }else w.push(x);
 }
 if(!a.length&&!b.length)return null;
 const aForm=affine(product(a),vars),bForm=affine(product(b),vars);
 const weight=product(w);
 if(!aForm||!bForm||!shape(weight,false)||E.freeVariables(weight).some(x=>!vars.includes(x)))return null;
 const terms=O.multivariate(weight,vars);
 if(!terms||terms.some(x=>x.coefficient.b%MOD===0n||Object.values(x.powers).reduce((s,k)=>s+k,0)>4))return null;
 const fixed=fixedBases(aForm,bForm);
 return {
  id:ID,name:fixed?'三角形の二重等比和 → 固定底の等比和':'三角形の二重等比和 → 区間の倍化',
  cost:'1クエリ O(T + log(U+2)) 回の算術演算、計算用メモリ O(1)。T は端点・底・重みの展開後の項数、U は非空区間での最大添字。',
  condition:'Σ[i=L..R] Σ[j=l..i+c] W·b^i·a^j。端点 L,R,l,c と底 a,b は入力の整数アフィン式。W は入力の有理多項式（総次数≤4、分母は法998244353で可逆）。端点式の値は絶対値10¹²以下。空でない区間の添字は0〜10¹²。空区間は0、0^0=1。',
  derivation:'最初に i+c≥l を満たす外側の区間だけを残す。'+(fixed?
   '固定底の生成 C++ では内側の等比和を先に計算し、外側を底 b と ab の等比和に分ける。底が1の和は項数に等しく、べき乗には共通の表を使う。':
   '共通する長方形と幅が1ずつ増える三角形を分け、区間を連結して右側の和を左の長さだけずらす。a−1 や b−1 で割らない。'),
  definition:'G_a(t)=Σ[0≤j<t] a^j、T(t)=Σ[0≤i<t] b^i G_a(i)。T(x+y)=T(x)+b^x G_a(x)G_b(y)+(ab)^x T(y)。',
  proven:true,lower,upper,innerLower,shift:innerUpper,aForm,bForm,terms
 };
}
function affineValue(f,env){return f.terms.reduce((s,[x,c])=>s+c*BigInt(env[x]),f.c);}
function bound(f,env){
 const result=affineValue(f,env);
 if(abs(result)>LIMIT)throw Error('端点式の値の絶対値は10^12以下が必要です');
 return result;
}
function finiteTerms(terms,env){
 return terms.reduce((s,{coefficient,powers})=>s.add(Object.entries(powers).reduce((c,[x,k])=>c.mul(BigInt(env[x])**BigInt(k)),coefficient)),q(0));
}
function guard(a,maxA,b,maxB){
 const bits=x=>abs(x)<=1n?0n:BigInt(abs(x).toString(2).length);
 if(maxA*bits(a)+maxB*bits(b)>36000n)throw Error('厳密値が大きすぎます。生成C++では法998244353で計算できます');
}
function geometric(a,n){
 let power=1n,sum=0n,v=a,g=1n;
 for(;n;n>>=1n){
  if(n&1n){sum+=power*g;power*=v;}
  if(n>1n){g+=v*g;v*=v;}
 }
 return [power,sum];
}
// Each block holds a^t, b^t, G_a(t), G_b(t), and the strict triangle T(t).
function triangle(a,b,n){
 let u=1n,v=1n,g=0n,h=0n,t=0n,A=a,B=b,G=1n,H=1n,T=0n;
 for(;n;n>>=1n){
  if(n&1n){t+=v*(g*H+u*T);g+=u*G;h+=v*H;u*=A;v*=B;}
  if(n>1n){T+=B*(G*H+A*T);G+=A*G;H+=B*H;A*=A;B*=B;}
 }
 return [h,t];
}
function evaluate(p,env){
 let L=bound(p.lower,env);const R=bound(p.upper,env);
 if(L>R)return q(0);
 if(L<0n)throw Error('空でない外側区間の添字は0以上が必要です');
 const l=bound(p.innerLower,env),c=bound(p.shift,env);
 if(L<l-c)L=l-c;
 if(L>R)return q(0);
 if(l<0n||R+c>LIMIT)throw Error('空でない内側区間の添字は0〜10^12が必要です');
 const b=affineValue(p.bForm,env),a=affineValue(p.aForm,env);
 if(b===0n&&L>0n||a===0n&&l>0n)return q(0);
 const weight=finiteTerms(p.terms,env);
 if(weight.zero())return weight;
 if(a===0n){guard(1n,0n,b,R+1n);return weight.mul(b**L*geometric(b,R-L+1n)[1]);}
 if(b===0n){guard(a,c+1n,1n,0n);return weight.mul(a**l*geometric(a,c-l+1n)[1]);}
 const n=R-L+1n,y=L+c-l+1n;
 if(a===1n&&b===1n)return weight.mul(n*y+n*(n-1n)/2n);
 guard(a,R+c+1n,b,R+1n);
 const [advance,rectangle]=geometric(a,y),[g,t]=triangle(a,b,n);
 return weight.mul(a**l*b**L*(rectangle*g+advance*t));
}
function cpp(p,{field,lit}){
 const form=f=>'__int128('+f.c+'LL)'+f.terms.map(([name,k])=>'+__int128('+k+'LL)*query.'+field(name)).join('');
 const poly=p.terms.map(({coefficient,powers})=>'mint('+lit(coefficient)+')'+Object.entries(powers).map(([x,k])=>'*mint(query.'+field(x)+').pow('+k+')').join('')).join('+')||'mint(0)';
 const bound=String.raw`
long long sigma_tri_bound(__int128 x) {
 if(x < -1000000000000LL || x > 1000000000000LL) throw runtime_error("triangular geometric bound exceeds 10^12");
 return static_cast<long long>(x);
}
`;
 const fixed=fixedBases(p.aForm,p.bForm);
 let defs=bound;
 if(fixed){
  const {A,B,AB}=fixed;
  const inv=x=>String(O.residue(q(1).div(x)));
  const geom=(v,table)=>v===1n?'mint(n)':'('+table+'(n)-mint(1))*mint('+inv(v-1n)+')';
  defs+=String.raw`
struct SigmaTriPower {
 int window[10][16]{};
 constexpr explicit SigmaTriPower(int a){
  for(int i=0;i<10;++i){
   window[i][0]=1;
   for(int j=1;j<16;++j)window[i][j]=int(1LL*window[i][j-1]*a%MOD);
   a=int(1LL*window[i][15]*a%MOD);
  }
 }
 mint operator()(long long n)const{
  // All exponents are nonnegative and at most 10^12+1 < 2^40.
  uint64_t r=1;
  for(int i=0;n;n>>=4,++i)if(n&15)r=r*window[i][n&15]%MOD;
  mint value;value.v=int(r);return value;
 }
};
mint sigma_tri_fixed(long long L,long long R,long long l,long long c){
 static constexpr SigmaTriPower a(${A}),b(${B}),ab(${AB});
 const long long n=R-L+1;
 const mint gb=${geom(B,'b')},gab=${geom(AB,'ab')};
 // Sum the inner progression first, then sum bases b and ab.
 return ${B===1n?'mint(1)':'b(L)'}*(a(L+c+1)*gab-a(l)*gb)*mint(${inv(A-1n)});
}
`;
 }else defs+=String.raw`
pair<mint,mint> sigma_tri_geometric(mint a,long long n) {
 if(n<=8){
  mint power=1,sum=0;
  for(;n;--n){sum+=power;power*=a;}
  return {power,sum};
 }
 mint power=1,sum=0,unit_sum=1;
 for(;n;n>>=1){
  if(n&1){sum+=power*unit_sum;power*=a;}
  if(n>1){unit_sum+=a*unit_sum;a*=a;}
 }
 return {power,sum};
}
// Concatenate a prefix and a power-of-two block; no division by a-1 or b-1.
pair<mint,mint> sigma_tri_block(mint A,mint B,long long n) {
 if(n<=8){
  mint a=1,b=1,g=0,h=0,t=0;
  for(;n;--n){t+=b*g;g+=a;h+=b;a*=A;b*=B;}
  return {h,t};
 }
 mint u=1,v=1,g=0,h=0,t=0,G=1,H=1,T=0;
 for(;n;n>>=1){
  if(n&1){t+=v*(g*H+u*T);g+=u*G;h+=v*H;u*=A;v*=B;}
  if(n>1){T+=B*(G*H+A*T);G+=A*G;H+=B*H;A*=A;B*=B;}
 }
 return {h,t};
}
mint sigma_tri_value(mint a,mint b,long long L,long long R,long long l,long long c) {
 if((!b.v && L) || (!a.v && l))return 0;
 if(!a.v)return b.pow(L)*sigma_tri_geometric(b,R-L+1).second;
 if(!b.v)return a.pow(l)*sigma_tri_geometric(a,c-l+1).second;
 const long long n=R-L+1,y=L+c-l+1;
 if(a.v==1&&b.v==1)return mint(n)*(mint(y)+mint(n-1)*mint((MOD+1)/2));
 const auto [advance,rectangle]=sigma_tri_geometric(a,y);
 const auto [g,t]=sigma_tri_block(a,b,n);
 return a.pow(l)*b.pow(L)*(rectangle*g+advance*t);
}
`;
 const body=String.raw`
for(const auto& query:qs){
 long long L=sigma_tri_bound(${form(p.lower)});
 const long long R=sigma_tri_bound(${form(p.upper)});
 if(L>R)continue;
 if(L<0)throw runtime_error("nonempty outer interval requires nonnegative indices");
 const long long l=sigma_tri_bound(${form(p.innerLower)}),c=sigma_tri_bound(${form(p.shift)});
 L=max(L,l-c);
 if(L>R)continue;
 if(l<0||R+c>1000000000000LL)throw runtime_error("nonempty inner interval requires indices in [0,10^12]");
 ${fixed?'':'const mint a=static_cast<long long>(('+form(p.aForm)+')%MOD),b=static_cast<long long>(('+form(p.bForm)+')%MOD);'}
 answer[query.id]=(${poly})*${fixed?'sigma_tri_fixed(L,R,l,c)':'sigma_tri_value(a,b,L,R,l,c)'};
}
`;
 return {defs,body};
}
root.SigmaTriGeometric={match,evaluate,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaTriGeometric;
})(typeof globalThis!=='undefined'?globalThis:this);
