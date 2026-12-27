(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine.js'):null),O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize.js'):null);
const num=x=>({type:'num',value:E.q(x)}),v=name=>({type:'var',name}),bin=(op,left,right)=>({type:'bin',op,left,right});
const isVar=(a,name)=>a&&a.type==='var'&&a.name===name,isNum=(a,x)=>a&&a.type==='num'&&a.value.eq(x),same=(a,b)=>E.format(a)===E.format(b);
function parameters(text=''){const out={};for(const item of text.split(/[,;\n]/).map(x=>x.trim()).filter(Boolean)){const match=/^([a-zA-Z_][\w]*)\s*=\s*(-?\d+)(?:\s*\/\s*(\d+))?$/.exec(item);if(!match)throw Error('固定パラメータは a=2, b=3 の形式で入力してください');const name=match[1].toLowerCase();if(name==='__proto__'||name==='constructor'||name==='prototype')throw Error('このパラメータ名は使えません: '+name);if(Object.hasOwn(out,name))throw Error('パラメータが重複しています: '+name);out[name]=new E.Q(match[2],match[3]||1);}return out;}
function bind(source,params={},query=false){let ast=E.parse(source,query?null:['n',...Object.keys(params)]);for(const [name,value] of Object.entries(params))ast=O.substitute(ast,name,num(value));return E.specializeIntegerRanges(ast);}
function variables(ast,order=''){let found=E.freeVariables(ast);if(!found.length)found=['n'];if(!order.trim())return found;const names=order.trim().toLowerCase().split(/[\s,]+/);if(names.length!==found.length||new Set(names).size!==names.length||names.some(x=>!found.includes(x)))throw Error('列順には自由変数 '+found.join(', ')+' を1回ずつ指定してください');return names;}
function points(text,names=['n','m']){let lines=text.trim().split(/\n/).filter(x=>x.trim());if(!lines.length||lines.length>128)throw Error('画面で検算するクエリは1〜128行です');return lines.map((line,i)=>{let a=line.trim().split(/[\s,]+/).map(Number);if(a.length!==names.length||a.some(x=>!Number.isSafeInteger(x)||x<0||x>1000000000000))throw Error((i+1)+'行目は '+names.length+' 個の非負整数を '+names.join(', ')+' の順に入力してください（各10^12以下）');return a;});}

function dataset(text){if(!text.trim())return [];const a=text.trim().split(/[\s,]+/).map(x=>{if(!/^-?\d+$/.test(x)||BigInt(x)<-1000000000000n||BigInt(x)>1000000000000n)throw Error('配列は絶対値10^12以下の整数を入力してください');return x;});if(a.length>10000)throw Error('画面の配列は10,000要素までです');return a;}
function arrayFunctions(data){const index=q=>{if(q.b!==1n||q.a<0||q.a>=data.length)throw Error('配列の添字が範囲外です');return Number(q.a)};const range=(l,r)=>{let a=index(l),b=index(r);if(a>b)throw Error('配列の区間は n ≤ m が必要です');return data.slice(a,b+1).map(E.q)};return {array:x=>E.q(data[index(x)]),distinct:(l,r)=>E.q(new Set(range(l,r).map(String)).size),range_min:(l,r)=>range(l,r).reduce((a,b)=>a.sub(b).a<0n?a:b),range_max:(l,r)=>range(l,r).reduce((a,b)=>a.sub(b).a>0n?a:b),range_gcd:(l,r)=>range(l,r).reduce((a,b)=>E.fn('gcd',[a,b]),E.q(0))};}
function evaluateAt(ast,env,data=[]){return E.evaluate(ast,0,{steps:0,functions:arrayFunctions(data)},Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)])));}
function evaluate(ast,n,m,data=[]){return evaluateAt(ast,{n,m},data);}
function flatten(a){return a.type==='bin'&&a.op==='*'?[...flatten(a.left),...flatten(a.right)]:[a]}
const product=a=>a.reduce((x,y)=>x?bin('*',x,y):y,null)||num(1);
function scalar(a){return a.type==='num'&&a.value.b===1n||a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2&&a.args.every(scalar)||a.type==='var'||a.type==='neg'&&scalar(a.x)||a.type==='bin'&&['+','-','*'].includes(a.op)&&scalar(a.left)&&scalar(a.right);}
function direct(a){if(a.type==='num'||a.type==='var')return true;if(a.type==='neg')return direct(a.x);if(a.type==='bin')return direct(a.left)&&direct(a.right)&&(a.op!=='^'||scalar(a.right));return a.type==='call'&&['binomial','factorial','rising','falling','gcd','lcm','min','max','abs','mod'].includes(a.name)&&a.args.every(scalar);}
function sequence(ast,index){let a=O.substitute(ast,index,v('n'));try{return O.seriesPlan(O.simplify(a))}catch{return null}}
const choice=(id,name,cost,condition,extra={})=>({id,name,cost,condition,...extra});
function independentSeries(a){
 if(a.type==='num')return {kind:'constant',value:a.value};
 if(direct(a))return {kind:'direct',ast:a};
 for(const name of E.freeVariables(a))if(E.freeVariables(a).length===1){const p=sequence(a,name);if(p)return {kind:'lookup',variable:name,sequence:p};}
 if(a.type==='neg'){let child=independentSeries(a.x);return child&&{kind:'neg',child};}
 if(a.type==='bin'&&['+','-','*','/'].includes(a.op)){let left=independentSeries(a.left),right=independentSeries(a.right);if(left&&right)return {kind:'combine',op:a.op,left,right};}
 return null;
}
// Treat array(k) as a fresh formal variable, then split by its power and that of k.
function polynomialArrayMoments(ast){
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,index,lo,hi]=ast.args,k=index.name;
 if(!scalar(lo)||!scalar(hi)||body.type==='call'&&body.name==='array')return null;
 const names=E.freeVariables(ast);
 let cell='_sigma_array_cell';
 while(cell===k||names.includes(cell))cell+='_';
 let array=false;
 function formal(a){
  if(a.type==='num'||a.type==='var')return a;
  if(a.type==='call'){
   if(a.name!=='array'||a.args.length!==1||!isVar(a.args[0],k))return null;
   array=true;return v(cell);
  }
  if(a.type==='neg'){const x=formal(a.x);return x?{...a,x}:null;}
  if(a.type!=='bin'||!['+','-','*','/','^'].includes(a.op))return null;
  if(a.op==='^'&&(a.right.type!=='num'||a.right.value.b!==1n||a.right.value.a<0n||a.right.value.a>8n))return null;
  const left=formal(a.left),right=formal(a.right);
  return left&&right?{...a,left,right}:null;
 }
 const poly=formal(body);if(!poly||!array)return null;
 const terms=O.multivariate(poly,[...names,k,cell]);if(!terms||terms.length>64)return null;
 const groups=new Map();
 for(const {powers,coefficient} of terms){
  if(coefficient.b%BigInt(O.MOD)===0n||Object.values(powers).reduce((a,b)=>a+b,0)>8)return null;
  // Powers is a serialized record; an absent exponent is 0 even when the
  // bound index uses a name such as constructor.
  const i=Object.hasOwn(powers,k)?powers[k]:0,a=Object.hasOwn(powers,cell)?powers[cell]:0;
  const coordinates={...powers};delete coordinates[k];delete coordinates[cell];
  const key=i+':'+a;
  if(!groups.has(key))groups.set(key,{indexPower:i,valuePower:a,terms:[]});
  groups.get(key).terms.push({coefficient,powers:coordinates});
 }
 return choice('array-polynomial-moments','配列の多項式モーメント＋短区間の直接計算',
   'O(L+Q+K min(U,W)+TQ)、メモリ O(Q+U)。Lは配列長、Uは必要な添字の上限+1、Wは区間幅の総和、Kはモーメント数、Tは単項式数。',
   '静的配列。P(k,A[k],変数) の総次数8以下、単項式64個以下、係数の分母は998244353で割り切れないこと。両端を含み、空区間は0。非空区間は配列内。W ≤ Uなら直接走査、そうでなければモーメントごとに累積和。',{array:true,lo,hi,moments:[...groups.values()]});
}
// Signed affine sums. For the body, the index may multiply a free
// coordinate, but neither the index nor the free variables can have degree 2.
const affineFloorLimit=1000000000000n;
function signedAffineFloorPlan(ast){
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,k,lo,hi]=ast.args;
 if(body.type!=='call'||!['floor','ceil'].includes(body.name))return null;
 const fraction=body.args[0];if(fraction.type!=='bin'||fraction.op!=='/')return null;
 function smallIntegerLiteral(a){
  const neg=a.type==='neg',leaf=neg?a.x:a;
  if(leaf.type!=='num'||leaf.value.b!==1n)return null;
  const x=neg?-leaf.value.a:leaf.value.a;
  return x>=-affineFloorLimit&&x<=affineFloorLimit?x:null;
 }
 function integerPolynomial(a){
  if(a.type==='num')return a.value.b===1n?a:null;
  if(a.type==='var')return a;
  // Normalize only this recognizer's view. Literal integer extrema are
  // exactly the chosen operand; never evaluate or fold a general call.
  if(a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2){
   const [l,r]=a.args.map(smallIntegerLiteral);
   if(l===null||r===null)return null;
   return num((a.name==='min'?l<=r:l>=r)?l:r);
  }
  if(a.type==='neg'){const x=integerPolynomial(a.x);return x?{...a,x}:null;}
  if(a.type!=='bin'||!['+','-','*'].includes(a.op))return null;
  const left=integerPolynomial(a.left),right=integerPolynomial(a.right);
  return left&&right?{...a,left,right}:null;
 }
 function split(a,index){
  a=integerPolynomial(a);if(!a)return null;
  const terms=O.multivariate(a,E.freeVariables(a));if(!terms||terms.length>64)return null;
  const parts=[{constant:0n,coefficients:[]},{constant:0n,coefficients:[]}];
  for(const {coefficient,powers} of terms){
   if(coefficient.b!==1n||coefficient.a < -affineFloorLimit||coefficient.a>affineFloorLimit)return null;
   const entries=Object.entries(powers);let degree=0;const free=[];
   for(const [name,d] of entries){if(name===index)degree=d;else free.push([name,d]);}
   if(degree>1||free.length>1||free.some(([,d])=>d!==1))return null;
   if(free.length)parts[degree].coefficients.push({name:free[0][0],coefficient:coefficient.a});
   else parts[degree].constant=coefficient.a;
  }
  return parts;
 }
 if(O.free(fraction.right,k.name))return null;
 const bodySplit=split(fraction.left,k.name),d=split(fraction.right),l=split(lo),r=split(hi);
 if(!bodySplit||!d||!l||!r)return null;
 return choice('signed-affine-floor-sum','符号付きアフィン床和・天井和',
  '1クエリ O(T + log(|D|+1))、計算用メモリ O(1)。T はアフィン式の項数。',
  '閉区間 L..R。A, B, D, L, R は入力の整数アフィン式で、各値の絶対値は10^12以下。L > R なら0、それ以外では D ≠ 0。',
  {rounding:body.name,slope:bodySplit[1],offset:bodySplit[0],divisor:d[0],lower:l[0],upper:r[0],
   derivation:'k = L + i として区間を0始まりに移す。ceil(x) = −floor(−x)。係数の整数部分を分離し、格子点の数え方を転置してユークリッド法で計算。'});
}
function evaluateSignedAffineFloor(p,env){
 function affine(form){
  const x=form.coefficients.reduce((x,t)=>x+t.coefficient*BigInt(env[t.name]),form.constant);
  if(x < -affineFloorLimit||x>affineFloorLimit)throw Error('A, B, D, L, R の絶対値は10^12以下が必要です');
  return x;
 }
 const lo=affine(p.lower),hi=affine(p.upper);
 if(lo>hi)return E.q(0);
 let m=affine(p.divisor),a=affine(p.slope),b=affine(p.offset);
 if(!m)throw Error('ゼロ除算です');
 const sign=p.rounding==='ceil'?-1n:1n;
 if(m<0n){m=-m;a=-a;b=-b;}
 a*=sign;b=b*sign+a*lo;
 let ans=0n,n=hi-lo+1n;
 for(;;){
  const ar=(a%m+m)%m,br=(b%m+m)%m;
  ans+=n*(n-1n)/2n*((a-ar)/m)+n*((b-br)/m);
  const top=ar*n+br;
  if(top<m)return E.q(sign*ans);
  n=top/m;b=top%m;a=m;m=ar;
 }
}

const Eulerian=root.SigmaEulerianCoefficients||(typeof require!=='undefined'?require('./sigma-eulerian-coefficients.js'):null);
const BW=root.SigmaBinomialRange||(typeof require!=='undefined'?require('./sigma-binomial-range.js'):null);
const VDM=root.SigmaVandermonde||(typeof require!=='undefined'?require('./sigma-vandermonde.js'):null);
const PW=root.SigmaPiecewise||(typeof require!=='undefined'?require('./sigma-piecewise.js'):null);
const Periodic=root.SigmaPeriodic||(typeof require!=='undefined'?require('./sigma-periodic.js'):null);
const G=root.SigmaGeometric||(typeof require!=='undefined'?require('./sigma-geometric.js'):null);
const Tri=root.SigmaTriGeometric||(typeof require!=='undefined'?require('./sigma-tri-geometric.js'):null);
const FM=root.SigmaFloorMoments||(typeof require!=='undefined'?require('./sigma-floor-moments.js'):null);
const RD=root.SigmaRectangleDifferences||(typeof require!=='undefined'?require('./sigma-rectangle-differences.js'):null);
const PP=root.SigmaPeriodicProduct||(typeof require!=='undefined'?require('./sigma-periodic-product.js'):null);
const POWP=root.SigmaPowerProduct||(typeof require!=='undefined'?require('./sigma-power-product.js'):null);
const RQ=root.SigmaRationalQuery||(typeof require!=='undefined'?require('./sigma-rational-query.js'):null);
const N=root.SigmaNested||(typeof require!=='undefined'?require('./sigma-nested.js'):null);
// Weighted floor-quotient moments; recognize remainders by their exact
// identity A-k*floor(A/k), not by evaluating examples.
function quotientMoments(ast) {
 if(ast.type!=='call'||ast.name!=='sum')return null;
 const [body,k,lo,hi]=ast.args,kn=k.name;
 if(!scalar(lo)||!scalar(hi))return null;
 if(body.type==='call'&&['divisors','divisorsum'].includes(body.name)&&isVar(body.args[0],kn)){
  const weighted=body.name==='divisorsum';
  return choice('quotient-moments',weighted?'約数和の区間和 → 双曲線法':'約数個数の区間和 → 双曲線法',
   'O(√R+1)、追加メモリ O(1)。',
   '空でない区間は 1 ≤ L ≤ R ≤ 10¹²。法 998244353。',
   {lo,hi,divisorAggregate:true,exponent:1,coefficients:weighted?[E.q(0),E.q(1)]:[E.q(1)],
    derivation:'d·q が R 以下の整数対を、d≤⌊√R⌋ または q≤⌊√R⌋ に分け、重複分を引く。L−1 でも同様に計算し差を取る。1回の C++ 関数呼び出し内では、引数が4096以上の全和を64枠のキャッシュで再利用する。',
    definition:weighted?'各整数対の重みは d。':'各整数対の重みは 1。'});
 }

 const isK=a=>isVar(a,kn),freeK=a=>O.free(a,kn);
 const lowerFloor=a=>{
  const f=a?.args?.[0];
  return a?.type==='call'&&a.name==='floor'&&f?.type==='bin'&&f.op==='/'&&isK(f.right)&&
    scalar(f.left)&&!freeK(f.left)?f.left:null;
 };
 let numerator=null,exponent=0,remainder=false,weights=[];
 for(const item of flatten(body)){
  const power=item.type==='bin'&&item.op==='^',floor=lowerFloor(power?item.left:item);
  if(floor){
   const e=power&&item.right.type==='num'?item.right.value:power?null:E.q(1);
   if(!e||e.b!==1n||e.a<1n||e.a>4n||remainder||numerator&&!same(numerator,floor))return null;
   numerator=floor;exponent+=Number(e.a);if(exponent>4)return null;continue;
  }
  if(item.type==='bin'&&item.op==='-'&&scalar(item.left)&&!freeK(item.left)){
   const fs=flatten(item.right);
   const f=fs.length===2&&(isK(fs[0])?lowerFloor(fs[1]):isK(fs[1])?lowerFloor(fs[0]):null);
   if(f&&same(f,item.left)){
    if(numerator)return null;
    remainder=true;numerator=f;continue;
   }
  }
  if(E.freeVariables(item).some(x=>x!==kn))return null;
  weights.push(item);
 }
 if(!numerator)return null;
 const coefficients=O.polynomial(O.substitute(product(weights),kn,v('n')));
 if(!coefficients||coefficients.length>5||coefficients.some(c=>c.b%BigInt(O.MOD)===0n))return null;
 return choice('quotient-moments',
   remainder?'剰余の重み付き区間和 → 商ごとにまとめる':'床関数の重み付き区間和 → 商ごとにまとめる',
   '商が変わる区間数 B に対して O(B+1)。B ≤ min(区間幅, 2√A)（A≥1）。追加メモリ O(1)。',
   'A ≥ 0。空でない区間は 1 ≤ L ≤ R。整数式の値は絶対値 10¹² 以下。重み w(k) は4次以下。法 998244353。',
   {numerator,lo,hi,exponent,remainder,coefficients,
    derivation:remainder?'A mod k = A − k⌊A/k⌋ を使い、重み w(k) と k w(k) を足し上げる。':'q=⌊A/l⌋ が正なら、r=min(R,⌊A/q⌋) まで q が共通。区間の重み和に q の累乗を掛ける。',
    definition:'連続区間の多項式重み和は、両端の累積和の差で求める。'+(!remainder&&exponent===1?' [1,A] をすべて含む場合は双曲線法を使う。1回の C++ 関数呼び出し内では、引数が4096以上の全和を64枠のキャッシュで再利用する。':'')});
}
const BP=root.SigmaBinomialProgression||(typeof require!=='undefined'?require('./sigma-binomial-progression.js'):null);
const BC=root.SigmaBoundedComposition||(typeof require!=='undefined'?require('./sigma-bounded-composition.js'):null);
const BWALK=root.SigmaBoundedWalk||(typeof require!=='undefined'?require('./sigma-bounded-walk.js'):null);
const MH=root.SigmaMahonian||(typeof require!=='undefined'?require('./sigma-mahonian.js'):null);
function basePlan(ast){const geo=G&&G.match(ast);let choices=geo?[geo]:[],terms=O.multivariate(ast,E.freeVariables(ast));const nested=!terms&&N?.match(ast);if(nested)choices.push(nested);const boxTotal=N?.boxTotal?.match(ast);if(boxTotal)choices.unshift(boxTotal);const quotient=quotientMoments(ast);if(quotient)choices.push(quotient);if(terms)choices.push(choice('polynomial','多変数多項式の和の消去','1クエリ O(Td)、追加メモリ O(T)','多項式・有限和。Tは単項式数、dは次数。',{terms}));
 const weightedV=VDM?.match(ast);if(weightedV)choices.unshift(weightedV);
 const partialV=VDM?.partial?.match(ast);if(partialV)choices.unshift(partialV);
 const reversedV=VDM?.reverse?.match(ast);if(reversedV)choices.unshift(reversedV);
 const piecewise=PW?.match(ast);if(piecewise)choices.unshift(piecewise);
 const correlated=PW?.correlatedSelector?.match(ast);if(correlated)choices.unshift(correlated);
 const triangular=Tri?.match(ast);if(triangular)choices.unshift(triangular);
 const floorMoments=FM?.match(ast);if(floorMoments)choices.unshift(floorMoments);
 const residues=FM?.clippedResidue?.match(ast);if(residues)choices.unshift(residues);
 const digits=FM?.radixDigits?.match(ast);if(digits)choices.unshift(digits);
 const halfPlane=FM?.clippedHalfPlane?.match(ast);if(halfPlane)choices.unshift(halfPlane);
 const strip=FM?.rationalStrip?.match(ast);if(strip)choices.unshift(strip);
 const rectangle=RD?.match(ast);if(rectangle)choices.unshift(rectangle);
 const selector=RD?.latticeSelector?.match(ast);if(selector)choices.unshift(selector);
 const periodicProduct=PP?.match(ast);if(periodicProduct)choices.unshift(periodicProduct);
 const powerProduct=POWP?.match(ast);if(powerProduct)choices.unshift(powerProduct);
 const telescoping=POWP?.telescoping?.match(ast);if(telescoping)choices.unshift(telescoping);
 const reciprocal=POWP?.reciprocal?.match(ast);if(reciprocal)choices.unshift(reciprocal);
 const powerSum=POWP?.affinePowerSum?.match(ast);if(powerSum)choices.unshift(powerSum);
 const periodic=Periodic?.match(ast);if(periodic)choices.unshift(periodic);
 const arrayMoments=polynomialArrayMoments(ast);if(arrayMoments)choices.push(arrayMoments);
 if(ast.type==='call'&&['distinct','range_min','range_max','range_gcd'].includes(ast.name)&&isVar(ast.args[0],'n')&&isVar(ast.args[1],'m')){
  if(ast.name==='distinct'){
   choices.push(choice('distinct-fenwick','右端でソート＋最終出現位置＋Fenwick tree','O((L+Q) log L)、メモリ O(L+Q)','静的配列、0 ≤ n ≤ m < L。値を座標圧縮。',{array:true}));
   choices.push(choice('distinct-mo','Mo’s algorithm＋座標圧縮','O((L+Q)√L + L log L + Q log Q)、メモリ O(L+Q)','静的配列、端点を動かして頻度を更新。',{array:true}));
  }else {const op=ast.name.slice(6);choices.push(choice('sparse','Sparse table','前処理 O(L log L)、クエリ O(1)','結合的かつ冪等な min / max / gcd。',{array:true,op}));choices.push(choice('segment','Segment tree','構築 O(L)、クエリ・点代入 O(log L)','生成クラスの set() で更新可能。画面とmainは静的クエリ。',{array:true,op}));}
 }
 if(ast.type==='call'&&['stirling1','stirling1s','stirling2','eulerian'].includes(ast.name)&&isVar(ast.args[0],'n')&&isVar(ast.args[1],'m')){
  if(ast.name==='stirling2')choices.push(choice('stirling-fps','スターリング第二種の行をNTTで一括生成','O(D(V log V + V log U) + Q)','同じnをまとめ、各行 S(n,0..V) を畳み込み。V < 2²¹。',{function:ast.name}));
  choices.push(choice('row-dp','行を共有するDP＋オフライン整列','O(UV+Q log Q)、メモリ O(V+Q)','U=max n、V=min(max m,U)。UV ≤ 3×10^7。',{function:ast.name}));
 }
 if(ast.type==='call'&&['sum','prod'].includes(ast.name)){
  const [body,k,lo,hi]=ast.args,kn=k.name;
  if(scalar(lo)&&scalar(hi)&&!(isVar(lo,'n')&&isVar(hi,'m'))&&E.freeVariables(body).every(x=>x===kn)){const array=body.type==='call'&&body.name==='array'&&same(body.args[0],k),sp=array?null:sequence(body,kn);if(array||sp)choices.push(choice('expression-prefix','式の端点を評価 → 累積'+(ast.name==='sum'?'和':'積'),'数列生成＋O(U+Q × 端点の演算数)、メモリ O(U+Q)','下限・上限は整数の算術式。下限は非負、必要な最大添字U < 2²¹。空区間の和は0、積は1。',{lo,hi,array,sequence:sp,op:ast.name==='sum'?'sum':'product'}));}
  if(ast.name==='sum'&&isNum(lo,0)&&isVar(hi,'m')&&!['n','m'].includes(kn)){
   const factors=flatten(body),isCat=x=>x.type==='call'&&x.name==='catalan';
   if(factors.length===2&&factors.every(isCat)&&factors.some(x=>same(x.args[0],k))&&factors.some(x=>same(x.args[0],bin('-',v('n'),k))))choices.push(choice('catalan-convolution-prefix','カタラン数の部分畳み込み → 望遠和',
    '前処理 O(U)、各クエリ O(1)、追加メモリ O(U)、U=max n',
    'Σₖ₌₀ᵐ Cₖ Cₙ₋ₖ、0 ≤ m ≤ n < 2²¹。Cₖ はカタラン数。',
    {grid:false,derivation:'A(k)−B(k)=(n+1)(n+2)、A(k)Tₖ=B(k+1)Tₖ₊₁。',definition:'Tₖ=CₖCₙ₋ₖ、A(k)=(2k+1)(n−k+1)(2k−n+1)、B(k)=A(k)−(n+1)(n+2)。和は [A(m)Tₘ−B(0)T₀]/[(n+1)(n+2)]。'}));
  }
  if(kn!=='n'&&ast.name==='sum'&&isNum(lo,0)&&isVar(hi,'m')&&body.type==='call'&&body.name==='binomial'&&isVar(body.args[0],'n')&&same(body.args[1],k))choices.push(choice('binomial-mo','二項係数の部分和をMo’s algorithmで処理','O(U + Q log Q + (U+Q)√U)、メモリ O(U+Q)','S(n,m)=Σₖ₌₀ᵐ C(n,k)。n方向とm方向にO(1)で遷移。U < 2²¹。'));
  if(isVar(lo,'n')&&isVar(hi,'m')&&!O.free(body,'n')&&!O.free(body,'m')){
   const array=body.type==='call'&&body.name==='array'&&same(body.args[0],k),sp=array?null:sequence(body,kn);
   if(array||sp){let op=ast.name==='sum'?'sum':'product';choices.push(choice(op==='sum'?'prefix':'product-prefix',op==='sum'?'累積和':'累積積＋逆元＋ゼロ個数','前処理は数列生成＋O(U)、クエリ O(1)','0 ≤ n ≤ m の静的区間。積は法上のゼロを別管理。',{array,sequence:sp,op}));if(array){choices.push(choice('segment','Segment tree','構築 O(L)、クエリ・点代入 O(log L)','set() で更新可能。画面とmainは静的クエリ。',{array:true,op}));if(op==='sum')choices.push(choice('fenwick','Fenwick tree','構築 O(L)、クエリ・点加算 O(log L)','add() で更新可能。画面とmainは静的クエリ。',{array:true,op}));}}
  }
  if(kn!=='m'&&ast.name==='sum'&&isNum(lo,0)&&same(hi,bin('-',v('n'),num(1)))&&body.type==='call'&&body.name==='floor'&&body.args[0].type==='bin'&&body.args[0].op==='/'&&isVar(body.args[0].right,'m')){
   let p=E.freeVariables(body.args[0].left).every(x=>x===kn)&&O.polynomial(O.substitute(body.args[0].left,kn,v('n')));if(p&&p.length<=2&&p.every(x=>x.b===1n&&x.a>=0n&&x.a<=1000000000000n))choices.push(choice('floor-sum','Euclidean floor_sum','1クエリ O(log(m+a+1))、メモリ O(1)','Σₖ₌₀ⁿ⁻¹ floor((ak+b)/m)。m ≥ 1、固定 a,b ≥ 0。',{a:p[1]||E.q(0),b:p[0]}));
  }
  if(!choices.some(p=>p.id==='floor-sum')){const affine=signedAffineFloorPlan(ast);if(affine)choices.push(affine);}
  if(!['n','m'].includes(kn)&&ast.name==='sum'&&isNum(lo,1)&&hi.type==='call'&&hi.name==='min'&&isVar(hi.args[0],'n')&&isVar(hi.args[1],'m')){
   let factors=flatten(body),weight='one',seen=new Set(),ok=true;for(let f of factors){if(f.type==='call'&&f.name==='floor'&&f.args[0].type==='bin'&&f.args[0].op==='/'&&same(f.args[0].right,k)&&f.args[0].left.type==='var'&&['n','m'].includes(f.args[0].left.name)&&!seen.has(f.args[0].left.name))seen.add(f.args[0].left.name);else if(weight==='one'&&f.type==='call'&&['totient','mobius'].includes(f.name)&&same(f.args[0],k))weight=f.name;else ok=false;}if(ok&&seen.size===2)choices.push(choice('quotient','商が一定の区間でまとめる'+(weight==='one'?'':'＋線形篩'),'1クエリ O(√n+√m)'+(weight==='one'?'':'、篩 O(U)'),'Σ w(k) floor(n/k) floor(m/k)。w=1, φ, μ。',{weight}));
  }
  if(ast.name==='sum'&&isNum(lo,0)&&isVar(hi,'n')&&body.type==='call'&&body.name==='sum'&&isNum(body.args[2],0)&&isVar(body.args[3],'m')&&kn!==body.args[1].name){
   let [cell,j]=body.args;const jn=j.name;if(!O.free(cell,'n')&&!O.free(cell,'m')){
    let left=[],right=[],separable=true;for(let f of flatten(cell)){if(!O.free(f,jn))left.push(f);else if(!O.free(f,kn))right.push(f);else separable=false;}
    if(separable){let a=sequence(product(left),kn),b=sequence(product(right),jn);if(a&&b)choices.push(choice('separable','変数分離＋一次元累積和','数列生成＋O(U+V+Q)、メモリ O(U+V)','被加数が f(i)g(j) に分離できる矩形和。',{left:a,right:b}));}
    cell=O.substitute(O.substitute(cell,kn,v('_row')),jn,v('_col'));cell=O.substitute(O.substitute(cell,'_row',v('i')),'_col',v('j'));if(direct(cell))choices.push(choice('prefix2d','二次元累積和 → 要求矩形の和集合','O(Q+C × セル評価)。Q はクエリ数、C は計算するセル数。追加メモリは通常 O(C)、階段状なら O(Q+U+V)（U,V は最大添字）。','矩形 [0,n]×[0,m]。余白を含め最大4,000,000セル。',{cell,derivation:'大きな階段状の和集合では、後続のクエリに必要な幅だけを各行で計算し、累積和を1行分ずつ更新する。小さい矩形や右上隅まで必要な場合は通常の二次元累積和。'}));
   }
  }
 }
 const independent=independentSeries(ast);if(independent&&!choices.length&&!direct(ast)){const rationalQuery=RQ?.match(independent);if(rationalQuery)choices.push(rationalQuery);choices.push(choice('sequence-expression','独立な数列の一括生成＋参照','各数列の生成コスト＋O(Q × 式の大きさ)','各変数だけに依存する部分式をFPS等で前計算。各最大添字 < 2²¹。',{expression:independent}));}
 if(direct(ast)&&!choices.some(x=>x.id==='polynomial'))choices.push(choice('direct','式専用の算術・階乗テーブル','前処理 O(F)、1クエリは式の演算数（累乗はlog）','階乗表 F < 2²¹。二項係数の上側が負なら C(n,k)=(−1)^k C(k−n−1,k) を使用。階乗・上昇／下降階乗は非負整数。',{expression:ast}));
 const progression=BP?.match(ast);if(progression)choices.unshift(progression);
 const composition=BC?.match(ast)||BC?.prefix?.match(ast);if(composition)choices.unshift(composition);
 const boundedWalk=BWALK?.match(ast,scalar);if(boundedWalk)choices.unshift(boundedWalk);
 const stayedWalk=BWALK?.stayed?.match(ast,scalar);if(stayedWalk)choices.unshift(stayedWalk);
 const mahonian=MH?.match(ast,scalar);if(mahonian)choices.unshift(mahonian);
 const binomialRange=BW?.match(ast,scalar);if(binomialRange)choices.push(binomialRange);
 const subset=BW?.subsetChain?.match(ast);if(subset)choices.push(subset);
 const peaks=BW?.narayana?.match(ast);if(peaks)choices.push(peaks);
 const forest=BW?.raney?.match(ast);if(forest)choices.push(forest);
 const fixed=BW?.fixedPoints?.match(ast);if(fixed)choices.unshift(fixed);
 const desc=Eulerian?.match(ast);if(desc)choices.unshift(desc);
 return choices;
}
function minBinomial(ast){
 if(ast.type!=='call'||ast.name!=='sum'||!isNum(ast.args[2],0))return null;
 const [inside,j,,upperJ]=ast.args;
 if(inside.type!=='call'||inside.name!=='sum'||!isNum(inside.args[2],0))return null;
 const [cell,i,,upperI]=inside.args;if(i.name===j.name||[i.name,j.name].some(x=>['n','m'].includes(x)))return null;
 const factors=flatten(cell);if(factors.length!==3)return null;
 const ci=factors.find(f=>f.type==='call'&&f.name==='binomial'&&same(f.args[1],i));
 const cj=factors.find(f=>f.type==='call'&&f.name==='binomial'&&same(f.args[1],j));
 const weight=factors.find(f=>f.type==='call'&&f.name==='min'&&((same(f.args[0],i)&&same(f.args[1],j))||(same(f.args[1],i)&&same(f.args[0],j))));
 if(!ci||!cj||!weight||!isVar(ci.args[0],'n')||!isVar(cj.args[0],'m')||!isVar(upperI,'n')||!(isVar(upperJ,'n')||isVar(upperJ,'m')))return null;
 const truncated=isVar(upperJ,'n');return choice('binomial-min-mo','二項係数×minの二重和 → 部分和へ変形＋Mo', 'O(U + Q log Q + (U+Q)√U)、メモリ O(U+Q)、U=max(n+m)', 'n,m ≥ 0、n+m < 2²¹。外側上限は '+(truncated?'n（切り詰めを補正）':'m（全範囲）')+'。',{truncated,derivation:truncated?'F(n,m)=H(n,m)−n·2^(n−1)·(2^m−S(m,n))':'F(n,m)=H(n,m)',definition:'S(a,b)=Σₖ₌₀ᵇ C(a,k), H(n,m)=m·2^(n+m−1)+(n−m)S(n+m,m)/2−(n+m)C(n+m−1,m)/2。n=m=0ではH=0。'});
}
function rawPlan(ast,depth=0){
 if(depth>40)return [];
 let names=E.freeVariables(ast),special=minBinomial(ast),choices=special?[special]:basePlan(ast);
 // Reuse two-coordinate algorithms under arbitrary variable names, capture-free.
 if(names.length===2)for(const coordinates of [names,[...names].reverse()]){
  if(coordinates[0]==='n'&&coordinates[1]==='m')continue;
  let prefix='_projection_';while(names.some(x=>x.startsWith(prefix)))prefix+='_';
  let canonical=ast;for(let t=0;t<2;t++)canonical=O.substitute(canonical,coordinates[t],v(prefix+t));for(let t=0;t<2;t++)canonical=O.substitute(canonical,prefix+t,v(t?'m':'n'));
  let pair=minBinomial(canonical),sub=pair?[pair]:basePlan(canonical);
  for(const p of sub)if(!['polynomial','direct','sequence-expression'].includes(p.id)&&!choices.some(x=>x.id===p.id||x.id==='project-'+p.id))choices.push({...p,id:'project-'+p.id,kind:'project',coordinates,child:p,childAst:canonical,condition:'内部座標 n='+coordinates[0]+', m='+coordinates[1]+'。'+p.condition});
 }
 // Arbitrary-dimensional rectangular prefix sums, when the cell has a direct evaluator.
 let cur=ast,axes=[],indices=[];
 while(cur.type==='call'&&cur.name==='sum'&&isNum(cur.args[2],0)&&cur.args[3].type==='var'){
  const index=cur.args[1].name,axis=cur.args[3].name;
  if(axes.includes(axis)||indices.includes(index)||indices.includes(axis)||axes.includes(index)||index===axis)break;
  axes.push(axis);indices.push(index);cur=cur.args[0];
 }
 if(axes.length>=2&&new Set(indices).size===indices.length&&E.freeVariables(cur).every(x=>indices.includes(x))&&direct(cur)&&!choices.some(x=>['prefix2d','project-prefix2d','separable','project-separable'].includes(x.id)))choices.push(choice('prefix-nd','多次元累積和','前処理 O(D×Π(Uᵢ+1) + セル評価)、クエリ O(D)','Dは次元数。全表は最大4,000,000セル。全ての和は0から各座標まで。',{axes,indices,cell:cur}));
 if(!choices.length&&(ast.type==='bin'&&['+','-','*','/'].includes(ast.op)||ast.type==='neg')){
  const children=ast.type==='neg'?[ast.x]:[ast.left,ast.right],parts=children.map(a=>({ast:a,variables:variables(a),choice:plan(a,depth+1)[0]}));
  if(parts.every(x=>x.choice))choices.push(choice('compose','部分式ごとに高速化して合成','各部分式の計算量の合計＋O(Q)','各部分式の適用条件をすべて満たす必要があります。',{op:ast.type==='neg'?'neg':ast.op,parts,array:parts.some(x=>x.choice.array)}));
 }
 return choices;
}
function plan(ast,depth=0){let choices=rawPlan(ast,depth);if(depth>10||!E.format(ast).includes('sum(')||choices.some(p=>p.id==='polynomial'))return choices;const R=root.SigmaRewrite||(typeof require!=='undefined'?require('./rewrite.js'):null);if(!R)return choices;let serial=0;const variants=R.variants(ast);for(const candidate of variants){if(E.format(candidate.ast)===E.format(ast))continue;for(const child of rawPlan(candidate.ast,depth+1)){const method=p=>p.child&&(p.kind==='project'||p.kind==='rewrite')?method(p.child):p.id;if(choices.some(p=>method(p)===method(child)))continue;if(choices.some(p=>p.kind==='rewrite'&&p.child.id===child.id&&E.format(p.childAst)===E.format(candidate.ast)))continue;const variables=E.freeVariables(candidate.ast);if(!variables.length)variables.push('n');const p={...child,id:'rewrite-'+serial+++'-'+child.id,kind:'rewrite',child,childAst:candidate.ast,coordinates:variables,name:child.name+'（恒等変形後）',derivation:candidate.steps.map(s=>s.reason+'\n'+s.after).join('\n'),rewriteSteps:candidate.steps};if((E.format(candidate.ast).match(/sum\(/g)||[]).length<(E.format(ast).match(/sum\(/g)||[]).length)choices.unshift(p);else choices.push(p);}}return choices;}
const ExactTree=root.SigmaQueryExactTree||(typeof require!=='undefined'?require('./sigma-query-exact-tree.js'):null);
function exactQueryTree(choices,data){
 const correlated=PW?.correlatedSelector,cs=choices.find(p=>p.id===correlated?.ID);
 if(cs)return env=>correlated.evalAt(cs,env);
 const stayedWalk=BWALK?.stayed,sw=choices.find(p=>p.id===stayedWalk?.ID);
 if(sw)return env=>stayedWalk.evalAt(sw,env);
 const selector=RD?.latticeSelector,sl=choices.find(p=>p.id===selector?.ID);
 if(sl)return env=>selector.evalAt(sl,env);
 const powerSum=POWP?.affinePowerSum,aps=choices.find(p=>p.id===powerSum?.ID);
 if(aps)return env=>powerSum.evalAt(aps,env);
 const digits=FM?.radixDigits,dr=choices.find(p=>p.id===digits?.ID);
 if(dr)return env=>digits.evalAt(dr,env);
 const residues=FM?.clippedResidue,cr=choices.find(p=>p.id===residues?.ID);
 if(cr)return env=>residues.evalAt(cr,env);
 const reciprocal=POWP?.reciprocal,rs=choices.find(p=>p.id===reciprocal?.ID);
 if(rs)return env=>reciprocal.evalAt(rs,env);
 const partialV=VDM?.partial,pv=choices.find(p=>p.id===partialV?.ID);
 if(pv)return env=>partialV.evalAt(pv,env);
 const boxTotal=N?.boxTotal,box=choices.find(p=>p.id===boxTotal?.ID);
 if(box)return env=>boxTotal.evalAt(box,env);
 const telescope=POWP?.telescoping,tp=choices.find(p=>p.id===telescope?.ID);
 if(tp)return env=>telescope.evalAt(tp,env);
 const reversedV=VDM?.reverse,vr=choices.find(p=>p.id===reversedV?.ID);
 if(vr)return env=>reversedV.evalAt(vr,env);
 const strip=FM?.rationalStrip,band=choices.find(p=>p.id===strip?.ID);
 if(band)return env=>strip.evalAt(band,env);
 const halfPlane=FM?.clippedHalfPlane,clip=choices.find(p=>p.id===halfPlane?.ID);
 if(clip)return env=>halfPlane.evalAt(clip,env);
 const fixedPoints=BW?.fixedPoints,fixed=choices.find(p=>p.id===fixedPoints?.ID);
 if(fixed)return env=>fixedPoints.evalAt(fixed,env);
 const desc=choices.find(p=>p.id===Eulerian?.ID);
 if(desc)return env=>Eulerian.evalAt(desc,env);
 const raney=BW?.raney,forest=choices.find(p=>p.id===raney?.ID);
 if(forest)return env=>raney.evalAt(forest,env);
 const nar=BW?.narayana,peaks=choices.find(p=>p.id===nar?.ID);
 if(peaks)return env=>nar.evalAt(peaks,env);
 const subset=BW?.subsetChain,marked=choices.find(p=>p.id===subset?.ID);
 if(marked)return env=>subset.evalAt(marked,env);
 // Reuse the same certified point kernels as the standalone query plans.
 const array=ExactTree?.arrayProduct(data);
 return ExactTree?.compile(choices,{
  'product-prefix':array,
  'expression-prefix':array,
  'signed-affine-floor-sum':evaluateSignedAffineFloor,
  'piecewise-affine-polynomial':PW?.evaluate,
  'correlated-two-coordinate-selector':correlated?.evalAt,
  'periodic-polynomial-sum':Periodic?.evaluate,
  'geometric-moments':G?.evaluate,
  'nested-affine-clip':N?.evaluate,
  'heterogeneous-box-total':boxTotal?.evalAt,
  'triangular-geometric':Tri?.evaluate,
  'affine-floor-moments':FM?.evaluate,
  'clipped-half-plane-lattice':halfPlane?.evalAt,
  'rational-strip-lattice':strip?.evalAt,
  'clipped-affine-residue-sum':residues?.evalAt,
  'affine-radix-digit-sum':digits?.evalAt,
  'rectangle-difference-kernel':RD?.evaluate,
  'independent-interval-selector-sum':selector?.evalAt,
  'power-polynomial-product':POWP?.evaluate,
  'telescoping-rational-product':telescope?.evalAt,
  'reciprocal-affine-progression-sum':reciprocal?.evalAt,
  'affine-input-power-sum':powerSum?.evalAt,
  'weighted-vandermonde':VDM?.evalAt,
  'two-population-selection-range':partialV?.evalAt,
  'reversed-top-binomial-convolution':reversedV?.evalAt,
  'marked-subset-chain':subset?.evalAt,
  'narayana-peaks':nar?.evalAt,
  'raney-forests':raney?.evalAt,
  'fixed-point-permutations':fixedPoints?.evalAt,
  'eulerian-coefficients':Eulerian?.evalAt,
  'binomial-progression':BP?.evalAt,
  'bounded-composition':BC?.evalAt,
  'bounded-composition-prefix':BC?.prefix?.evalAt,
  'bounded-walk':BWALK?.evalAt,
  'weighted-stay-binomial-walk':stayedWalk?.evalAt,
  'mahonian-inversions':MH?.evalAt,
  'periodic-finite-product':PP?.evaluate
 });
}
function analyze(source,options={}){const params=parameters(options.parameters||''),ast=bind(source,params,true),names=variables(ast,options.variables||''),queries=points(options.queries||[Array(names.length).fill(0).join(' '),Array(names.length).fill(2).join(' ')].join('\n'),names),data=dataset(options.array||''),choices=plan(ast),affine=choices.find(p=>p.id==='signed-affine-floor-sum'),piecewise=choices.find(p=>p.id==='piecewise-affine-polynomial'),geo=choices.find(p=>p.id==='geometric-moments'),periodic=choices.find(p=>p.id==='periodic-polynomial-sum'),triangular=choices.find(p=>p.id==='triangular-geometric'),floorMoments=choices.find(p=>p.id==='affine-floor-moments'),rectangle=choices.find(p=>p.id==='rectangle-difference-kernel'),periodicProduct=choices.find(p=>p.id==='periodic-finite-product'),powerProduct=choices.find(p=>p.id==='power-polynomial-product'),nested=choices.find(p=>p.id==='nested-affine-clip'),exactTree=exactQueryTree(choices,data);let values=queries.map(coords=>{const env=Object.fromEntries(names.map((name,i)=>[name,coords[i]]));try{const weightedV=choices.find(p=>p.id==='weighted-vandermonde');if(weightedV)return {...env,coords,value:VDM.evalAt(weightedV,env),error:null};if(piecewise)return {...env,coords,value:PW.evaluate(piecewise,env),error:null};if(periodic)return {...env,coords,value:Periodic.evaluate(periodic,env),error:null};if(affine)return {...env,coords,value:evaluateSignedAffineFloor(affine,env),error:null};if(triangular)return {...env,coords,value:Tri.evaluate(triangular,env),error:null};if(floorMoments)return {...env,coords,value:FM.evaluate(floorMoments,env),error:null};if(rectangle)return {...env,coords,value:RD.evaluate(rectangle,env),error:null};if(periodicProduct)return {...env,coords,value:PP.evaluate(periodicProduct,env),error:null};if(powerProduct)return {...env,coords,value:POWP.evaluate(powerProduct,env),error:null};if(nested)return {...env,coords,value:N.evaluate(nested,env),error:null};if(geo){try{return {...env,coords,value:G.evaluate(geo,env),error:null}}catch(error){if(coords.some(x=>x>256))throw error}}const progression=choices.find(p=>p.id===BP?.ID);if(progression)return {...env,coords,value:BP.evalAt(progression,env),error:null};const composition=choices.find(p=>p.id===BC?.ID||p.id===BC?.prefix?.ID);if(composition)return {...env,coords,value:BC.evalAt(composition,env),error:null};const boundedWalk=choices.find(p=>p.id===BWALK?.ID);if(boundedWalk)return {...env,coords,value:BWALK.evalAt(boundedWalk,env),error:null};const mahonian=choices.find(p=>p.id===MH?.ID);if(mahonian)return {...env,coords,value:MH.evalAt(mahonian,env),error:null};if(exactTree){try{return {...env,coords,value:exactTree(env),error:null}}catch(error){if(POWP?.telescoping?.isOriginalPole?.(error)||FM?.clippedResidue?.isInvalidModulus?.(error)||ExactTree.isExactBudgetError?.(error)||coords.some(x=>x>256))throw error}}if(coords.some(x=>x>256))throw Error('画面の直接検算は各座標256以下。'+(choices.length?'生成 C++ の範囲は選んだ手法の適用条件を確認してください。':'この式に対応する生成 C++ はありません。'));return {...env,coords,value:evaluateAt(ast,env,data),error:null}}catch(e){return {...env,coords,value:null,error:e.message}}});return {mode:'queries',source,ast,params,variables:names,choices,values,queries,dataLength:data.length};}

const catalog=[
 ['転倒数を指定した順列数','実装済み','長さと転倒数から、滑動和DPや母関数を使って順列数を求めます。'],
 ['高さ制限付きの ±1 歩道','実装済み','開始・終了・歩数・通過できる高さを指定して経路を数えます。'],
 ['範囲付きの総和の数え上げ','実装済み','要素の範囲がそろった整数列を包除原理または係数漸化式で数えます。'],
 ['サイズの剰余を指定した二項和','実装済み','部分集合サイズの剰余を指定し、重み付きで数えます。多項式の剰余で長い和を畳み込みます。'],
 ['床・天井関数の混合モーメント','実装済み','添字と床・天井の多項式重みを高さ別に足し、分母をユークリッド法と同じ回数で縮めます。'],
 ['長方形と有理一次不等式の格子点数','実装済み','列を空・途中・全高に分け、途中だけで床和を計算します。'],
 ['折れ線の上下限で切った格子点','実装済み','上下限を最小・最大の包絡に展開し、列ごとの点数と重みを合計します。'],
 ['区間どうしの二重和・重なり','実装済み','位置の差が同じ組をまとめ、重なりの長さや距離を両区間の幅に依存せず足します。'],
 ['周期付きの区間積','実装済み','周期の積と余った先頭部分の積に分けて二分累乗。0を含む周期や負の添字にも対応。'],
 ['多項式指数の区間積','実装済み','共通の底を持つ指数の積を、指数の差分和と1回の累乗に変換。'],
 ['有理母関数の離散クエリ','実装済み','先頭の係数列の前計算・飛び飛びの添字の単項計算を使い分けます。遠方で十分に長い連続区間は、初期項を求めて漸化式で進めます。'],
 ['三角形の二重等比和','実装済み','底が0や1でも割り算せず、長方形と三角形に分けて二分累乗で計算。'],
 ['区間が空になる二重和','実装済み','内側が空になる点を不等式で除き、多項式の原始差分で区間をまとめます。'],
 ['重み付き二項係数の区間和','実装済み','多項式・固定の等比重みを下降階乗と Lucas 分解で処理。短い区間と補集合を使い分けます。'],
 ['絶対値・min/max の区間和','実装済み','整数直線の交点で区間を分け、多項式の差分和で計算。'],
 ['固定点の個数を指定した順列','実装済み','固定する場所を先に選び、残りの完全順列数を共有前計算で求めます。'],
 ['降下数別の順列数','実装済み','Eulerian 数を交代二項和として計算し、同じ長さをまとめて係数列を共有します。'],
 ['完全 p 分木の順序森','実装済み','各内部頂点に p 個の子を持つ森を、内部頂点数と根の個数を指定して数えます。森の畳み込みも処理します。'],
 ['山の個数を指定した Dyck 路','実装済み','上り・下りの区切り位置の二項係数から、山の個数を指定して数えます。'],
 ['使えるサイズを指定した順序付き分割','実装済み','正の固定サイズを何度でも使い、合計が指定された順序付きの列を数えます。通常母関数の係数を抽出します。'],
 ['印付き部分集合の区間和','実装済み','印を付ける要素を先に選び、残りを通常または交代二項和で数えます。'],
 ['重み付き Vandermonde 畳み込み','実装済み','二項係数2個の畳み込み・二乗和に多項式重みを付け、和を有限個の二項係数に変換。'],
 ['周期付き多項式の区間和','実装済み','固定周期の剰余や交代符号を含む和。長い区間は等差数列に分けて多項式の差分で処理。'],
 ['符号付き floor_sum','実装済み','整数アフィン式の床・天井関数の区間和。負の係数・分母を正規化し、ユークリッド法でまとめます。'],
 ['変数底の等比モーメント','実装済み','多項式で重み付けした等比和。底が0や1（またはmodで1）でも割り算せず、区間を二分累乗します。'],
 ['間引き Fibonacci／Lucas','実装済み','非負固定ストライドと多項式重みから、証明済みの有理型母関数を構成。大きい第N項はBostan–Moriなど。'],
 ['カタラン数の部分畳み込み','実装済み','望遠鏡和で、共有前処理 O(max n) の後は各クエリ O(1)。入力は 0 ≤ m ≤ n < 2²¹。'],
 ['商のモーメント・約数関数の和','実装済み','一定の商を持つ区間をまとめ、約数個数・約数和の総和では双曲線法を使います。'],
 ['配列の多項式モーメント','実装済み','添字と配列値に多項式で重みを付けた区間和。短い区間は直接、広い区間は累積モーメント。'],
 ["添字変換・和の順序交換","実装済み","添字の移動・反転、独立矩形と対応する三角形領域。"],
 ["重み付き二項和・有限差分","実装済み","多項式重みを落下階乗で展開。交代二項和の有限台母関数。"],
 ["多項式×等比数列の母関数","実装済み","Euler作用素から有理型母関数を構成し、高速C++へ接続。"],
 ["超幾何項の多項式原始差分","限定対応","数値係数、階乗と定数底の累乗。次数12以下の多項式証明書を探索。一般のGosper法ではありません。"],
 ["複数素数によるP-recursive探索","実装済み","最大512未知係数。CRTと有理数復元後に厳密検算。有限値だけの一致は未証明。"],
 ["漸化式→母関数の微分方程式","実装済み","初期項の補正を含めて形式的に変換。方程式の一般的な解法は未実装。"],
 ['床関数・剰余の重み付き和','実装済み','商が一定の区間をまとめる。約数個数・約数和の累積には双曲線法。'],
 ["gcdの矩形和→φの商和","実装済み","正の領域をφの重み付き商和へ変換。0を含む軸も補正。"],
 ['多変数多項式・Faulhaber','実装済み','複数の有限和を厳密に消去。固定パラメータも代入可能。'],
 ['Horner法','実装済み','多項式の単項・全項評価。'],['NTT畳み込み','実装済み','通常畳み込み、二項畳み込み、二項変換。'],['FPS inverse / log / exp','実装済み','ベル数・ベルヌーイ数・Euler数・分割数。'],['FPS Newton法','実装済み','非特異な2次代数的母関数。推測は未証明と表示。'],['Berlekamp–Massey','実装済み','有限列から定数係数候補を推定し厳密検算。'],['Bostan–Mori','実装済み','有理型母関数の第N項。'],['P-recursive行列BSGS','実装済み','4階以下の単項計算。'],['多点評価・部分積木','実装済み','多項式行列BSGSの内部で使用。'],['分母の一括反転','実装済み','漸化式による列の生成。'],['累積和・累積積','実装済み','静的区間クエリ。積のゼロも処理。'],['多次元累積和','実装済み','複数の独立な上限を持つ矩形和。'],['変数分離','実装済み','二重和を独立した一次元列へ変換。'],['Mo’s algorithm','実装済み','二項係数の部分和、min重みの二重和、配列のdistinct。'],['オフライン整列＋Fenwick','実装済み','右端順に処理するdistinct。'],['座標圧縮','実装済み','負数・大きい値を含む配列のdistinct。'],['Fenwick tree','実装済み','区間和。生成クラスは点加算APIを持つ。'],['Segment tree','実装済み','和・積・min・max・gcd。生成クラスは点代入APIを持つ。'],['Sparse table','実装済み','静的なmin・max・gcd。'],['商の区間分割','実装済み','floor(n/k)floor(m/k)とφ・μの重み。'],['線形篩・Möbius反転の形','実装済み','φとμの重み付き商和、互いに素な組数など。'],['Euclidean floor_sum','実装済み','線形分子の床関数和。'],['DPの行共有・ローリング配列','実装済み','スターリング数・Eulerian数の複数クエリ。'],['スターリング第二種の行NTT','実装済み','同じnをまとめて全kを畳み込みで取得。'],
 ['遅延Segment tree・双対Segment tree','未実装','区間更新の操作列・作用素の定義が必要。'],['永続Segment tree・Wavelet matrix','未実装','区間k番目・頻度など。'],['Disjoint sparse table・SWAG','未実装','一般の結合的演算・移動窓。'],['更新付きMo・木上Mo','未実装','時刻軸や木の入力が必要。'],['CDQ分割統治・オフライン二次元BIT','未実装','順序制約と座標を持つクエリ。'],['Convex hull trick・Li Chao tree','未実装','線形遷移・最小値DPの証明条件が必要。'],['分割統治DP・Knuth最適化・SMAWK','未実装','Monge性や最適位置の単調性を証明する必要。'],['subset / superset zeta・Möbius変換','未実装','集合添字の入力形式が必要。'],['FWHT・部分集合畳み込み','未実装','XOR / AND / ORや部分集合添字。'],['Relaxed convolution・CDQ畳み込み','未実装','オンラインの相互依存漸化式。'],['Kitamasa・汎用行列累乗','未実装','定数係数単項にはBostan–Moriを使用。'],['Lucas・素数冪の二項係数・CRT','未実装','大きい階乗添字や別の法への拡張。'],['Min_25・杜教篩・商集合DP','未実装','巨大な算術関数の和。'],['多変数母関数・creative telescoping','未実装','任意の多変数式の自動漸化式証明。'],['木DP・rerooting・HLD・binary lifting','未実装','木・グラフの入力形式が必要。'],['FFT任意mod・多項式補間・Taylor shift','未実装','専用の式認識と生成APIが必要。']
];
function run(source,options={}){if(options.mode==='samples'){const S=root.SigmaSamples||(typeof require!=='undefined'?require('./samples.js'):null);return S.analyze(options.samples||'',options);}if(options.mode==='queries')return analyze(source,options);const params=parameters(options.parameters||''),ast=bind(source,params,false);const r=E.analyze(E.format(ast),options,ast);r.originalSource=source;r.parameters=params;return r;}
root.SigmaQueries={run,variables,evaluateAt,parameters,bind,points,dataset,evaluate,plan,analyze,catalog};if(typeof module!=='undefined')module.exports=root.SigmaQueries;
})(typeof globalThis!=='undefined'?globalThis:this);
