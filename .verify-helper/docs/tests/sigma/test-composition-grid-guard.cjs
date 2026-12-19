'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const Q=load('queries.js'),Query=load('query-cpp.js'),Output=load('code-output.js');
const expression='sum((-1)^j*C(n,j)*C(t-f*j+n-1,n-1),j,0,min(n,floor(t/f)))';
function report(expr,variables,queries,parameters=''){
 return Q.run(expr,{mode:'queries',variables,queries,parameters});
}
function guard(r,id){
 const plan=Query.resolvePlan(r,'auto');
 A.equal(plan.id,id);
 A.equal(Query.supportsGrid(plan),false);
 A.throws(()=>Output.queries(r,'auto','grid',true,'dice_grid'),/全表|クエリ列/);
}
guard(report(expression,'n f t','4 6 12'),'bounded-composition');
guard(report(expression,'f t','6 12','n=4'),'bounded-composition');
guard(report(expression,'n t','4 12','f=6'),'bounded-composition');
guard(report(expression+'+mahonian(n,2)','n f t','4 6 12'),'compose');
const fixed=report(expression,'t','12','n=4,f=6');
A.equal(fixed.choices[0]?.id,'bounded-composition');
A.equal(Query.supportsGrid(fixed.choices[0]),true);
const code=Output.queries(fixed,'auto','grid',true,'dice_valid_grid').code;
const folder=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-composition-grid-'));
try{
 const file=path.join(folder,'export.cpp'),exe=path.join(folder,'export');
 fs.writeFileSync(file,code);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 const expected=Array(25).fill(0);
 for(let a=0;a<6;++a)for(let b=0;b<6;++b)for(let c=0;c<6;++c)for(let d=0;d<6;++d)expected[a+b+c+d]++;
 const out=cp.execFileSync(exe,[],{input:'24\n',encoding:'utf8'}).trim().split('\n');
 A.deepEqual(out,expected.map((x,k)=>k+' '+x));
 console.log('PASS bounded composition grid: disables impossible zero-origin dimensions and exports 25 verified target rows for fixed N,F');
}finally{fs.rmSync(folder,{recursive:true,force:true});}
