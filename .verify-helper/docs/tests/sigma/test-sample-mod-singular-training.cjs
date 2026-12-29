'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os');
const {execFileSync:run}=require('node:child_process');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'samples.js'))?__dirname:'./.verify-helper/docs/static/sigma'));
const S=require(path.join(base,'samples.js')),C=require(path.join(base,'code-output.js'));
// Product and exact integer divisions, independent of recurrence discovery
// and its modular arithmetic. Normalize only after computing C(n,k).
function choose(n,k){let b=1n;for(let j=1;j<=k;j++)b=b*BigInt(n-j+1)/BigInt(j);return b;}
const xs=(k,l,start=0,p=998244353)=>Array.from({length:l},(_,i)=>choose(start+i,k)%BigInt(p));
const opts={sampleMod:998244353,sampleFormat:'values'};
const analyze=(vals,extra={})=>S.analyze(vals.join(' '),{...opts,...extra});
const src=xs(15,48),model=analyze(src);
A.equal(model.g.order,1);A.equal(model.g.degree,1);A.equal(model.g.proven,false);
A.deepEqual(model.fast.seeds.map(s=>s.a),src.slice(0,16));
A.match(model.sampleNotice,/n = 15.*実測.*検算項は初期値に含みません/);
A.deepEqual(model.predictions.map(x=>x.value.a),xs(15,5,48));
for(const [p,k,offset,count] of [[101,8,3,38],[1000000007,17,6,52],[2147483647,21,0,62]]){
 const P=BigInt(p),canonical=xs(k,count,offset,p);
 const huge=canonical.map((v,i)=>v+(i%2?1n:-1n)*P*10n**80n);
 const r=analyze(huge,{sampleMod:p,sampleStart:offset});
 A.deepEqual([r.g.order,r.g.degree,r.fast.seeds.length],[1,1,k-offset+1]);
 A.deepEqual(r.predictions.map(x=>x.value.a),xs(k,5,offset+count,p));
}
const corrupt=src.slice();corrupt[42]++;
const bad=analyze(corrupt);A.equal(bad.g,null);A.equal(bad.search.attempts,model.search.attempts);
A.match(bad.sampleNotice,/n = 42 で検算に失敗/);
// A periodic singularity in the untouched suffix cannot be seeded. A
// future singularity cannot be crossed using guessed terms either.
const options={sampleMod:17,exactSearch:true,maxOrder:1,maxDegree:1};
const inHoldout=analyze(xs(5,24,0,17),options);
A.equal(inHoldout.g,null);A.match(inHoldout.sampleNotice,/n = 22.*0.*検算できません/);
const after=analyze(xs(5,20,0,17),options);
A.deepEqual(after.predictions.map(x=>x.n),[20,21]);A.match(after.sampleNotice,/n = 22.*停止/);
// (n-12)(a[n+1]-a[n])=0 would explain an arbitrary step by an all-zero
// equation at the boundary. Do not mistake this for a predictive law.
const step=analyze(Array.from({length:36},(_,i)=>i<13?1:2),{...options,sampleMod:998244353});
A.equal(step.g,null);
const zero=Array.from({length:25},(_,i)=>998244353n*BigInt(i-12));
const z=analyze(zero);A.equal(z.g.proven,false);A.match(z.g.method,/定数列 0.*一意には決まりません/);
A.deepEqual(z.predictions.map(x=>x.value.a),Array(5).fill(0n));
A.equal(analyze(zero,{exactSearch:true,maxOrder:1,maxDegree:0}).g,null);
zero[24]++;A.equal(analyze(zero).g,null);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-mod-singular-'));
try{
 for(const [mode,points] of [['fast-nth',[0,1,14,15,16,47,48,95,5100,200000]],['fast-prefix',[15,48,159]]]){
  const lib=C.sequence(model,mode,false,'term');
  const file=path.join(tmp,'generated.cpp'),bin=path.join(tmp,'generated');
  // Use the generated public API, not an internal recurrence helper.
  const name='::term';
  const expr=mode==='fast-nth'?'std::cout<<'+name+'(n)<<"\\n";':
   'for(auto x : '+name+'(n))std::cout<<x<<"\\n";';
  fs.writeFileSync(file,lib.code+'\nint main(){int n;while(std::cin>>n){'+expr+'}}');
  run('g++',['-std=c++17','-O2',file,'-o',bin]);
  const result=run(bin,[],{input:points.join('\n'),encoding:'utf8'}).trim().split(/\s+/).map(BigInt);
  const expected=mode==='fast-nth'?points.map(n=>choose(n,15)%998244353n):
   points.flatMap(n=>xs(15,n+1));
  A.deepEqual(result,expected);
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS modular singular seeds: trained prefix only, independent holdout, zero prior, large/shifted residues, generated nth/prefix');
