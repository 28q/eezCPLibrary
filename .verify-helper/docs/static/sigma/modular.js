(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine.js'):null),q=E.q;
const abs=x=>x<0n?-x:x,gcd=(a,b)=>{a=abs(a);b=abs(b);while(b)[a,b]=[b,a%b];return a},mod=(a,m)=>(a%m+m)%m;
const smallMul=(a,b,p)=>a*b%p;
function power(a,n,p,mul=smallMul){let r=1;for(;n;n=Math.floor(n/2),a=mul(a,a,p))if(n%2)r=mul(r,a,p);return r}
function primes(count){let out=[];for(let p=1000003;out.length<count;p+=2){let ok=true;for(let d=3;d*d<=p;d+=2)if(p%d===0){ok=false;break}if(ok)out.push(p)}return out}
const PRIMES=primes(48);
function sqrt(n){if(n<2n)return n;let x=1n<<BigInt(Math.ceil(n.toString(2).length/2));for(;;){let y=(x+n/x)/2n;if(y>=x)return x;x=y}}
function reconstruct(a,m){const bound=sqrt(m/2n);let r0=m,r1=mod(a,m),s0=0n,s1=1n;while(abs(r1)>bound){if(!r1)return null;let c=r0/r1;[r0,r1]=[r1,r0-c*r1];[s0,s1]=[s1,s0-c*s1]}if(!s1||abs(s1)>bound||gcd(r1,s1)!==1n||mod(r1-a*s1,m)!==0n)return null;return new E.Q(r1,s1)}
// For p <= 2^31-1 split the multiplier into 15-bit limbs. Each product
// and the sum before reduction stay below 2^53, including for 1e9+7.
function mulField(a,b,p){
 if(p<=94906265)return a*b%p;
 return ((a*(b>>>15)%p)*32768+a*(b&32767))%p;
}
function parsePrime(value){
 const s=String(value).trim(),p=Number(s);
 if(!/^\d+$/.test(s)||p<2||p>2147483647)throw Error('mod は 2〜2147483647 の素数を入力してください。');
 for(let d=2;d*d<=p;d++)if(p%d===0)throw Error('mod に合成数は使えません。素数を指定してください。');
 return p;
}
// A common invertible scale can make the congruence much easier to read.
// Keep centered residues if clearing denominators would inflate coefficients.
function compactCoefficients(x,P){
 const center=a=>{a=mod(a,P);return a>P/2n?a-P:a};
 const original=Array.from(x,a=>center(BigInt(a))),qs=original.map(a=>reconstruct(a,P));
 if(qs.some(v=>!v))return original;
 let lcm=1n;
 for(const v of qs){
  lcm=lcm/gcd(lcm,v.b)*v.b;
  if(lcm>P)return original;
 }
 const alt=original.map(a=>center(a*lcm));
 const size=v=>v.reduce((s,t)=>s+abs(t),0n);
 return size(alt)<size(original)?alt:original;
}
function fieldRecurrence(values,start,order,degree,p,deadline){
 const cols=(order+1)*(degree+1),rows=[];
 if(values.length-order<cols+2||cols>512||degree>=p)return null;
 for(let i=0;i<values.length-order;i++){
  const row=new Float64Array(cols),n=(start+i)%p;
  for(let j=0;j<=order;j++){
   let y=values[i+j];
   for(let k=0;k<=degree;k++){
    row[j*(degree+1)+k]=y;
    y=mulField(y,n,p);
   }
  }
  rows.push(row);
 }
 const ns=nullMod(rows,cols,p,deadline,mulField);
 if(!ns)return null;
 let v=compactCoefficients(ns.x,BigInt(p));
 if(v.findLast(x=>x!==0n)<0n)v=v.map(x=>-x);
 const polys=Array.from({length:order+1},(_,j)=>{
  const row=v.slice(j*(degree+1),(j+1)*(degree+1)).map(q);
  while(row.length>1&&row.at(-1).zero())row.pop();
  return row;
 });
 if(polys[0].every(c=>c.zero())||polys[order].every(c=>c.zero()))return null;
 return {order,degree,p:polys,unknowns:cols,proven:false,method:'mod '+p+' 上の連立方程式を解き、同じ法で検算。'};
}
// Restricted two-lag template A(n)y[n] + B(n)y[n+r] = 0 over F_p.
// Intermediate lags have no unknowns. Exact nullity one fixes the scale;
// a rank-deficient system never picks an arbitrary solution. The caller
// must also check predictive (not merely cross-multiplied) equality.
function fieldTwoLag(values,start,r,a,b,p,deadline){
 const cols=a+b+2,rows=[];
 if(r<1||a<0||b<0||Math.max(a,b)>=p||values.length-r<cols+2)return null;
 for(let i=0;i<values.length-r;i++){
  const row=new Float64Array(cols),n=(start+i)%p;
  for(const [offset,at,d] of [[0,i,a],[a+1,i+r,b]]){
   let y=values[at];
   for(let j=0;j<=d;j++){row[offset+j]=y;y=mulField(y,n,p);}
  }
  rows.push(row);
 }
 const sol=nullMod(rows,cols,p,deadline,mulField);
 if(!sol||!sol.x[a]||!sol.x[cols-1])return null; // require the advertised degrees
 let v=compactCoefficients(sol.x,BigInt(p));
 if(v.at(-1)<0n)v=v.map(x=>-x);
 const ps=Array.from({length:r+1},()=>[q(0)]);
 ps[0]=v.slice(0,a+1).map(q);ps[r]=v.slice(a+1).map(q);
 return {order:r,degree:Math.max(a,b),p:ps,unknowns:cols,proven:false,
  family:'field-two-lag',lagDegrees:[a,b],method:'両端の2項だけを使う法 '+p+' の漸化式を推定。'};
}
function nullMod(rows,cols,p,deadline,mul=smallMul){let pivots=[],r=0;for(let c=0;c<cols&&r<rows.length;c++){if(Date.now()>deadline)throw Error('漸化式探索の時間上限です。次数・階数・候補数を下げてください');let k=r;while(k<rows.length&&!rows[k][c])k++;if(k===rows.length)continue;[rows[r],rows[k]]=[rows[k],rows[r]];let row=rows[r],inv=power(row[c],p-2,p,mul);for(let j=c;j<cols;j++)row[j]=mul(row[j],inv,p);for(let i=r+1;i<rows.length;i++){let f=rows[i][c];if(!f)continue;rows[i][c]=0;for(let j=c+1;j<cols;j++){let x=(rows[i][j]-mul(f,row[j],p))%p;rows[i][j]=x<0?x+p:x;}}pivots.push(c);r++;}
 if(pivots.length!==cols-1)return null;let free=0;while(pivots.includes(free))free++;const x=new Float64Array(cols);x[free]=1;for(let i=pivots.length-1;i>=0;i--){let c=pivots[i],s=0;for(let j=c+1;j<cols;j++)s=(s+mul(rows[i][j],x[j],p))%p;x[c]=s?p-s:0;}return {x,profile:pivots.join(',')};
}
// Point queries from an already validated finite-field model, not another
// fit. Use a bounded circular window and one modular inverse per block.
function preparePoint(plan,p,parseIndex){
 const P=BigInt(p),start=plan.start??0,r=plan.order;
 const fail=(code,msg)=>Object.assign(Error(msg),{code});
 const limb=x=>Number(mod(x.a,P));
 const coeff=x=>{
  const b=Number(mod(x.b,P));
  if(!b)throw fail('field-coefficients','係数の分母が指定した法で 0 です。');
  return b===1?limb(x):mulField(limb(x),power(b,p-2,p,mulField),p);
 };
 const polys=plan.p.map(row=>row.map(coeff)),seeds=plan.seeds.map(coeff);
 const first=start+seeds.length,lead=polys[r];
 // Exact numerical cap for this evaluator. Bounds are intentionally much
 // lower than those of generated C++; requests outside are not guessed.
 const work=polys.reduce((s,a)=>s+a.length,0)+r+5;
 const maxN=first-1+Math.min(250000,Math.floor(12000000/work));
 const block=256,constant=lead.length===1&&lead[0]!==0?power(lead[0],p-2,p,mulField):null;
 function at(a,x){let y=a.at(-1);for(let i=a.length-2;i>=0;--i)y=(mulField(y,x,p)+a[i])%p;return y;}
 function* steps(input){
  const index=parseIndex(input);
  if(index>BigInt(maxN))throw fail('point-work-limit','ブラウザーでのこの候補の評価上限は n = '+maxN+' です。それより先は生成 C++ を利用してください。');
  const end=Number(index);
  if(end<first)return BigInt(seeds[end-start]);
  const ring=new Float64Array(r);
  for(let i=seeds.length-r;i<seeds.length;i++)ring[i%r]=seeds[i];
  const den=new Float64Array(block),pref=new Float64Array(block+1);pref[0]=1;
  for(let base=first;base<=end;base+=block){
   const size=Math.min(block,end-base+1);
   if(constant===null){
    for(let i=0;i<size;i++){
     den[i]=at(lead,(base+i-r)%p);
     if(!den[i])throw fail('recurrence-pole','n = '+(base+i)+' で次項の係数が mod '+p+' で 0 です。この項以降は予測できません。');
     pref[i+1]=mulField(pref[i],den[i],p);
    }
    let v=power(pref[size],p-2,p,mulField);
    for(let i=size-1;i>=0;i--){const a=den[i];den[i]=mulField(v,pref[i],p);v=mulField(v,a,p);}
   }
   for(let i=0;i<size;i++){
    const t=base+i,x=(t-r)%p;let sum=0;
    for(let j=0;j<r;j++)sum=(sum+mulField(at(polys[j],x),ring[(t-r+j-start)%r],p))%p;
    ring[(t-start)%r]=mulField(sum?p-sum:0,constant??den[i],p);
   }
   yield;
  }
  return BigInt(ring[(end-start)%r]);
 }
 function point(n){const it=steps(n);let s;do{s=it.next();}while(!s.done);return s.value;}
 // The UI gives up the main thread and discards obsolete results if a user
 // edits their query. The synchronous entry point shares identical arithmetic.
 point.async=async(n,cancelled=()=>false)=>{
  const it=steps(n);let until=Date.now()+12;
  for(;;){
   if(cancelled())throw fail('point-cancelled','計算を中断しました。');
   const s=it.next();if(s.done)return s.value;
   if(Date.now()>=until){await new Promise(resolve=>setTimeout(resolve,0));until=Date.now()+12;}
  }
 };
 point.maxN=maxN;
 return point;
}
function verify(g,seq,start,predictive=false){
 for(let i=0;i<seq.length-g.order;i++){
  const lead=E.polyEval(g.p[g.order],start+i);
  if(predictive&&lead.zero())return false; // a tautology cannot predict the next value
  let s=lead.mul(seq[i+g.order]);
  for(let j=0;j<g.order;j++)s=s.add(E.polyEval(g.p[j],start+i).mul(seq[i+j]));
  if(!s.zero())return false;
 }
 return true;
}
function fit(seq,start,order,degree,options={}){
 const cols=(order+1)*(degree+1),holdout=options.holdout||8,train=seq.length-holdout;if(cols>512||order<1||degree<0||train-order<cols+2)return null;
 // Data-driven dispatch may compare multiple (order, degree) candidates.
 // Leave validation values untouched until that caller freezes its choice.
 // Also require the lowest lag to be present in a data-mode template:
 // a nominally longer recurrence must not merely dodge bad early seeds.
 const trainOnly=options.trainOnly===true,checkedSequence=trainOnly?seq.slice(0,train):seq;
 function candidate(ints,used){let common=ints.reduce(gcd,0n);if(!common)return null;ints=ints.map(x=>x/common);if(ints.findLast(x=>x!==0n)<0n)ints=ints.map(x=>-x);const p=Array.from({length:order+1},(_,j)=>{let row=ints.slice(j*(degree+1),(j+1)*(degree+1)).map(q);while(row.length>1&&row.at(-1).zero())row.pop();return row});if(p[order].every(x=>x.zero())||(trainOnly&&p[0].every(x=>x.zero())))return null;const g={order,degree:Math.max(...p.map(a=>a.length-1)),p,train,holdout,method:'複数素数の線形方程式 → CRT → 整数・有理数復元 → 全項の厳密検算',primes:used.slice(),unknowns:cols,proven:false};return verify(g,checkedSequence,start,trainOnly)?g:null;}
 const deadline=options.deadline||Date.now()+90000;let residues=null,modulus=1n,profile=null,used=[],bad=0;
 for(const prime of PRIMES){if(Date.now()>deadline)throw Error('漸化式探索の時間上限です。指定範囲を狭めてください');let P=BigInt(prime),s=[];for(let v of seq.slice(0,train)){let b=Number(mod(v.b,P));if(!b){s=null;break}s.push(Number(mod(v.a,P))*power(b,prime-2,prime)%prime)}if(!s)continue;
  let rows=[];for(let i=0;i<Math.min(train-order,cols+3);i++){let row=new Float64Array(cols),powers=[1];for(let k=1;k<=degree;k++)powers.push(powers[k-1]*(start+i)%prime);for(let j=0;j<=order;j++)for(let k=0;k<=degree;k++)row[j*(degree+1)+k]=s[i+j]*powers[k]%prime;rows.push(row)}
  const ns=nullMod(rows,cols,prime,deadline);if(!ns){if(++bad>=2)return null;continue}if(profile&&profile!==ns.profile)continue;profile=ns.profile;
  if(!residues)residues=Array.from(ns.x,BigInt);else{let inv=BigInt(power(Number(modulus%P),prime-2,prime));residues=residues.map((a,i)=>a+mod((BigInt(ns.x[i])-a)*inv,P)*modulus)}modulus*=P;used.push(prime);if(used.length<3)continue;
  const centered=candidate(residues.map(x=>x>modulus/2n?x-modulus:x),used);if(centered){centered.reconstruction='整数への対称復元';return centered;}
  const coeff=residues.map(a=>reconstruct(a,modulus));if(coeff.some(x=>!x))continue;let den=1n;for(const x of coeff)den=den/gcd(den,x.b)*x.b;const recovered=candidate(coeff.map(x=>x.a*(den/x.b)),used);if(recovered){recovered.reconstruction='有理数復元';return recovered;}
 }
 return null;
}
root.SigmaModular={parsePrime,fieldRecurrence,fieldTwoLag,fit,verify,reconstruct,primes:PRIMES};if(typeof module!=='undefined')module.exports=root.SigmaModular;
root.SigmaModular.preparePoint=preparePoint;
})(typeof globalThis!=='undefined'?globalThis:this);
