'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'samples.js'))?__dirname:'./.verify-helper/docs/static/sigma'));
const S=require(path.join(base,'samples.js')),V=require(path.join(base,'sigma-sample-eval.js')),E=require(path.join(base,'engine.js'));
const p=998244353n;
const sample=(values,mod,opts)=>S.analyze(values.join(' '),{sampleFormat:'values',sampleMod:String(mod),...opts});
const checkError=(f,code)=>A.throws(f,e=>e.code===code);
function fib(n,p){
 // Fast doubling, independent from the candidate's forward elimination.
 if(!n)return [0n,1n];
 const [a,b]=fib(n>>1n,p),c=a*((2n*b-a+p)%p)%p,d=(a*a+b*b)%p;
 return n%2n?[d,(c+d)%p]:[c,d];
}
async function main(){
 for(const mod of [2n,101n,p,1000000007n,2147483647n]){
  const vals=Array.from({length:36},(_,i)=>fib(BigInt(7+i),mod)[0]-mod*10n**65n);
  const model=sample(vals,mod,{sampleStart:7});
  const point=S.candidateEvaluator(model,'modular'),view=V.scalarEvaluator(model);
  checkError(()=>S.candidateEvaluator(model,'exact'),'field-only');
  for(const n of [7,8,15,42,43,255,256,511,5000]){
   const want=fib(BigInt(n),mod)[0];
   A.equal(point(n),want);A.equal(await point.async(String(n)),want);
   A.deepEqual(view(n),{scope:n<43?'observed':'extrapolation',field:{value:String(want)}});
  }
  A.equal(view('00x').error.code,'invalid-index');A.equal(view(6).error.code,'index-out-of-range');
  checkError(()=>point('9223372036854775807'),'point-work-limit');
  checkError(()=>point(String(point.maxN+1)),'point-work-limit');
  A.equal((await view.async(15999,()=>true)).field.code,'point-cancelled');
 }
 // Small prime: valid observed values, then an actual zero leading coefficient.
 const inv=Array.from({length:16},(_,i)=>Array.from({length:17},(_,j)=>j).find(x=>x*(i+1)%17===1));
 const r=sample(inv,17),pole=S.candidateEvaluator(r,'modular');
 A.equal(pole(15),16n);
 for(const n of [16,17,59])A.throws(()=>pole(n),e=>e.code==='recurrence-pole'&&e.message.includes('n = 16'));
 // Variable leading terms, an initial singularity bridged by explicitly
 // observed seeds, and an order-one BSGS-generated C++ model. Binomial product
 // evaluation is independent of the predictor, including after many blocks.
 const choose=(n,k)=>{let x=1n;for(let j=1;j<=k;j++)x=x*BigInt(n-j+1)/BigInt(j);return x;};
 const seeds=Array.from({length:16},(_,n)=>E.q(n===15?1:0));
 const plan={kind:'p-recursive',p:[[-1,-1],[-14,1]].map(a=>a.map(E.q)),order:1,start:0,seeds};
 const b=S.candidateEvaluator({mode:'samples',fast:plan,modulus:Number(p)},'modular');
 for(const n of [0,14,15,16,256,729,169231,200000])A.equal(await b.async(n),choose(n,15)%p);
 // A high-cost model gets a tighter cap; rejection is before any advancement.
 const costly={...plan,p:plan.p.map(row=>row.concat(Array(120).fill(E.q(1))))};
 const limited=S.candidateEvaluator({mode:'samples',modulus:Number(p),fast:costly},'modular');
 A.ok(limited.maxN<b.maxN);checkError(()=>limited(200000),'point-work-limit');
}
main().then(()=>console.log('PASS: bounded/cooperative prime-field point forecasts over five primes, poles, seeds, large indices and cancellation')).catch(e=>{console.error(e);process.exitCode=1;});
