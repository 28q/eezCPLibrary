'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const base=path.resolve(process.argv[2]||__dirname),load=name=>require(path.join(base,name));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),X=load('sigma-explain.js'),G=load('cpp.js');
const MOD=998244353n,opts={count:24,start:0,exactSearch:true,maxOrder:1,maxDegree:2};
const scalar=(source,extra)=>Q.run(source,{...opts,...extra});
const hidden=scalar('(n+998244293)*factorial(n)'),both=scalar('(n-60)*factorial(n)');
assert.equal(G.exactRecurrencePole(hidden),null);assert.equal(G.exactRecurrencePole(both),61n);
let code='',checks='';
const calcExact=(x,n)=>{let v=1n;for(let i=1n;i<=n;i++)v*=i;return (n+x)*v;};
const residue=x=>(x%MOD+MOD)%MOD;
const points=[0,1,23,24,59,60,61,62,127,200,513];
for(const [r,name,offset,pole] of [[hidden,'field_only',998244293n,false],[both,'both',-60n,true]]){
 assert.equal(r.g.proven,true);assert.equal(r.fast.proven,true);assert.equal(r.fast.kind,'hadamard');
 assert.equal(r.fast.avoidedModSingularity,61);
 const fast=X.explain(r,{target:'fast-nth',n:61});assert.match(fast.detail,/n = 61/);assert.equal(fast.selection,'');
 assert.match(fast.conditions,/n < 2097152/);
 assert.match(X.explain(r,{target:'fast-nth',n:2097152}).selection,/対応範囲外/);
 const ex=X.explain(r,{target:'recurrence',n:61});
 if(pole)assert.match(ex.selection,/n = 61 の特異点/);else assert.equal(ex.selection,'');
 assert.equal(X.explain(r,{target:'recurrence',n:59}).selection,'');
 code+=C.sequence(r,'fast-nth',false,name+'_mod').code+'\n'+C.sequence(r,'fast-prefix',false,name+'_prefix').code+
  '\n'+C.sequence(r,'recurrence',false,name+'_exact').code+'\n';
 checks+='const auto '+name+'='+name+'_prefix(513);assert('+name+'.size()==514);\n';
 for(const x of points){
  const expected=calcExact(offset,BigInt(x));
  checks+='assert('+name+'_mod('+x+')=='+residue(expected)+');\n';
  checks+='assert('+name+'['+x+']=='+residue(expected)+');\n';
  if(!pole||x<61)checks+='assert('+name+'_exact('+x+').str()=="'+expected+'");\n';
 }
 checks+='throws([&]{'+name+'_mod(2097152);});throws([&]{'+name+'_prefix(2097152);});\n';
 if(pole)checks+='throws([&]{'+name+'_exact(61);});throws([&]{'+name+'_exact(62);});\n';
}
const embedded=scalar('(n-36)*factorial(n)',{count:40});
assert.equal(G.exactRecurrencePole(embedded),null);assert.equal(embedded.fast.kind,'p-recursive');
const after=scalar('(n+998244293)*factorial(n)',{start:64});
assert.equal(after.fast.kind,'p-recursive');assert.equal(after.fast.start,64);
const far=scalar('(n-10000)*factorial(n)');
assert.equal(far.fast.kind,'p-recursive');assert.equal(G.exactRecurrencePole(far),null);
const noPrefix=scalar('(n-2097300)*factorial(n)');
assert.equal(noPrefix.fast.kind,'p-recursive');
const ordinary=Q.run('factorial(n)',{count:24});
assert.equal(ordinary.fast.kind,'p-recursive');assert.equal(G.exactRecurrencePole(ordinary),null);
const noField=scalar('((n-60)/998244353)*factorial(n)');
assert.equal(noField.g.proven,true);assert.equal(noField.fast.kind,'p-recursive');
assert.throws(()=>C.sequence(noField,'fast-nth'),/分母/);
code+=C.sequence(embedded,'fast-nth',false,'embedded_mod').code+'\n'+C.sequence(embedded,'recurrence',false,'embedded_exact').code+
 '\n'+C.sequence(after,'fast-nth',false,'after_mod').code+'\n';
checks+='assert(embedded_mod(48)=='+residue(calcExact(-36n,48n))+');assert(embedded_exact(48).str()=="'+calcExact(-36n,48n)+'");\n';
checks+='assert(after_mod(90)=='+residue(calcExact(998244293n,90n))+');\n';
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-field-pole-'));
try{
 const file=path.join(dir,'t.cpp'),bin=path.join(dir,'t'),include=process.env.BOOST_INCLUDE;
 fs.writeFileSync(file,code+'\n#include <cassert>\n'+
  'template<class F> void throws(F call){try{call();}catch(const std::runtime_error&){return;}assert(false);}\n'+
  'int main(){\n'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',...(include?['-I',include]:[]),file,'-o',bin],{stdio:'inherit'});
 cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS proven recurrence poles: exact vs modular-only singularities, safe series fallback and limits, seed coverage, preserved far-nth routes');
