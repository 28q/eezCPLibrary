'use strict';
// Direct inclusion of the generated C++ functions; compare against the original finite sums.
const Q=require('./queries'),C=require('./code-output'),assert=require('node:assert/strict'),fs=require('node:fs'),cp=require('node:child_process'),os=require('node:os'),path=require('node:path');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-finite-query-'));let code='',cases='';
try {
 const jobs=[
  ['sum(C(s+k,r),k,a-2,b-3)','hockey_inc'],
  ['sum(C(s-k,r),k,a-2,b-3)','hockey_dec'],
  ['sum(C(n,k)*(a-2)^k*(b-2)^(n-k)*(k^2+k+1),k,0,n)','weighted']
 ];
 const p=998244353n;let checks=0;
 for(const [src,name] of jobs) {
   const res=Q.analyze(src),plan=res.choices.find(p=>p.kind==='rewrite'&&p.child.id==='direct');assert.ok(plan,src);
   const fn=C.queries(res,plan.id,'queries',false,name);code+=fn.code+'\n';
   const rows=[],out=[];let all={};
   function build(i){if(i===res.variables.length){rows.push('{'+res.variables.map(x=>all[x]).join(',')+'}');let v=Q.evaluateAt(res.ast,all,[]);assert.equal(v.b,1n);out.push(String((v.a%p+p)%p));++checks;return;}
    const x=res.variables[i];for(let j=0;j<=(x==='n'?7:4);++j){all[x]=j;build(i+1);}}
   build(0);
   cases+='if('+name+'({'+rows.join(',')+'})!=std::vector<int>{'+out.join(',')+'})return 1;\n';
 }
 const src=path.join(dir,'test.cpp'),bin=path.join(dir,'test');fs.writeFileSync(src,code+'int main(){'+cases+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',src,'-o',bin],{timeout:120000});cp.execFileSync(bin,[],{timeout:120000});console.log('PASS: compiled multivariable finite-sum rewrites, '+checks+' exact comparisons (including negative binomial top and empty interval).');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
