'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const basedir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(basedir,'engine.js')),Q=require(path.join(basedir,'queries.js')),P=require(path.join(basedir,'sigma-piecewise.js'));
const C=require(path.join(basedir,'code-output.js')),QC=require(path.join(basedir,'query-cpp.js'));
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'pw-sigma-')),p=998244353n,abs=x=>x<0n?-x:x,min=(x,y)=>x<y?x:y,max=(x,y)=>x>y?x:y;
let state=0x2bc13b;const rand=n=>(state=(Math.imul(state,1664525)+1013904223)>>>0)%n;
function brute(l,r,term){let s=0n;for(let k=l;k<=r;k++)s+=term(k);return s;}
function residue(num,den){let a=(num%p+p)%p;while(a%den!==0n)a+=p;return a/den;}
const samples=Array.from({length:220},()=>[rand(16),rand(16),rand(24),rand(28)].map(BigInt)),snippets=[],checks=[];
let count=0;
function check(name,source,vars,rows,oracle,den=1n){
 let gen;
 for(let at=0;at<rows.length;at+=128){
  const block=rows.slice(at,at+128);
  const result=Q.run(source,{mode:'queries',variables:vars,queries:block.map(a=>a.join(' ')).join('\n')});
  assert.equal(QC.resolvePlan(result,'auto').id,PW,source);
  if(!gen){gen=C.queries(result,'auto','queries',false,name);snippets.push(gen.code);}
  const want=[];
  block.forEach((a,i)=>{
   const raw=oracle(...a);want.push(String(residue(raw,den)));
   assert.equal(result.values[i].error,null,result.values[i].error);
   assert.equal(String(result.values[i].value),String(new E.Q(raw,den)),source+' '+a);
   count++;
  });
  checks.push('if('+name+'({'+block.map(a=>'{'+a.join(',')+'}').join(',')+'})!=std::vector<int>{'+want.join(',')+'})return 1;');
 }
}
const PW='piecewise-affine-polynomial';
try{
 check('hinge','sum(abs(2*k-a)*max(0,k-b),k,l,r)','a b l r',[[3n,4n,0n,15n],...samples],
  (a,b,l,r)=>brute(l,r,k=>abs(2n*k-a)*max(0n,k-b)));
 check('nested','sum((k^2-3*k+1)*min(abs(-3*k+a),max(2*k-b,a-k))/3,k,-l,r)','a b l r',samples,
  (a,b,l,r)=>brute(-l,r,k=>(k*k-3n*k+1n)*min(abs(-3n*k+a),max(2n*k-b,a-k))),3n);
 check('slopes','sum(abs((a-3)*k+b)*min((b-3)*k+a,0),k,-l,r)','a b l r',samples,
  (a,b,l,r)=>brute(-l,r,k=>abs((a-3n)*k+b)*min((b-3n)*k+a,0n)));
 check('clamp','sum(min(max(0,a*k-b),b)^8,k,-l,r)','a b l r',samples,
  (a,b,l,r)=>brute(-l,r,k=>min(max(0n,a*k-b),b)**8n));
 check('negation','sum(max(-abs(k-a),b-2*k),k,-l,r)','a b l r',samples,
  (a,b,l,r)=>brute(-l,r,k=>max(-abs(k-a),b-2n*k)));
 check('constant_branch','sum(abs(a-b),k,l,r)','a b l r',samples,
  (a,b,l,r)=>abs(a-b)*max(0n,r-l+1n));
 const hi=10n**12n;
 check('triangle','sum(abs(k-a),k,0,n)','n a',[[hi,0n],[hi,hi],[hi,hi-1n],[hi,hi/2n],[hi-2n,hi],[0n,4n]],
  (n,a)=>a<=n?a*(a+1n)/2n+(n-a)*(n-a+1n)/2n:(n+1n)*a-n*(n+1n)/2n);
 check('wide','sum(abs(1000000000*a*k-999999999*b+1),k,n,n+1)','n a b',[[hi-1n,hi,hi],[0n,hi,hi],[hi-1n,0n,hi]],
  (n,a,b)=>brute(n,n+1n,k=>abs(1000000000n*a*k-999999999n*b+1n)));
 for(const bad of ['sum(abs(k^2-a),k,l,r)','sum(max(1,1/(k-a)),k,l,r)','sum(abs(k-a)^9,k,l,r)',
  'sum(max(k,a)*fibonacci(k),k,l,r)','sum(abs(k)/998244353,k,l,r)','sum(abs(1000000001*k),k,l,r)','sum(abs(k),k,1,n/2)']){
  assert.equal(P.match(E.parse(bad,null)),null,bad);
 }
 const invalid=Q.run('sum(abs(k),k,n*n,n*n)',{mode:'queries',queries:'1000000000000'});
 assert.match(invalid.values[0].error,/10¹²/);
 const wideGen=C.queries(invalid,'auto','queries',false,'guard');
 snippets.push(wideGen.code);checks.push('bool guarded=false;try{(void)guard({{1000000000000LL}});}catch(const std::exception&){guarded=true;}if(!guarded)return 2;');
 const src=path.join(dir,'compare.cpp'),exe=path.join(dir,'compare');
 fs.writeFileSync(src,snippets.join('\n')+'\nint main(){\n'+checks.join('\n')+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 cp.execFileSync(exe,[],{stdio:'inherit'});console.log('PASS piecewise-affine: '+count+' exact and compiled C++ comparisons; domain checks, signed slopes and width 10^12');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
