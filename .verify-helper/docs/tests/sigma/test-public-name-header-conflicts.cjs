'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const Q=load('queries.js'),C=load('code-output.js'),Plans=load('sigma-plan-compare.js');
const s=Q.analyze('stirling2(n,m)',{variables:'m n',queries:'0 0\n2 5\n3 6'});
for(const name of ['size_t','ptrdiff_t','int64_t','uint_least32_t','uintmax_t','SIZE_MAX','UINT64_MAX','INT_LEAST32_MIN','UINT32_C','CHAR_BIT','FLT_MAX','INFINITY','M_PI','errno']){
 A.throws(()=>C.queries(s,'auto','queries',true,name),/標準ヘッダー.*関数名/,name);
}
const plans=Plans.rows(s);
A.deepEqual(plans.map(p=>p.id),['auto','stirling-fps','row-dp']);
A.ok(plans.every(p=>p.grid));
const valid=plans.map(p=>C.queries(s,p.id,'grid',false,'stirling_'+p.id.replace('-','_')).code).join('\n');
const src=valid+'\nint main(){for(auto v:stirling_auto({5,8}))std::cout<<v.coordinates[0]<<" "<<v.coordinates[1]<<" "<<v.value<<"\\n";'+
 'for(auto v:stirling_stirling_fps({5,8}))std::cout<<v.value<<"\\n";'+
 'for(auto v:stirling_row_dp({5,8}))std::cout<<v.value<<"\\n";}\n';
const oracle=Array.from({length:9},()=>Array(6).fill(0));oracle[0][0]=1;
for(let n=1;n<=8;n++)for(let m=1;m<=5;m++)oracle[n][m]=oracle[n-1][m-1]+m*oracle[n-1][m];
const rows=[],vals=[];
for(let m=0;m<=5;m++)for(let n=0;n<=8;n++){rows.push(m+' '+n+' '+oracle[n][m]);vals.push(String(oracle[n][m]));}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-name-guard-'));
try{
 const file=path.join(dir,'check.cpp'),exe=path.join(dir,'check');
 fs.writeFileSync(file,src);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 const actual=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split('\n');
 A.deepEqual(actual,rows.concat(vals,vals));
 console.log('PASS public name guards:',14,'invalid standard header names blocked and',actual.length,'independently checked named plan/grid outputs');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
