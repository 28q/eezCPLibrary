'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const base=fs.existsSync(path.join(__dirname,'sigma-query-fixture.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const E=require(path.join(base,'engine.js')),Q=require(path.join(base,'queries.js')),C=require(path.join(base,'query-cpp.js')),D=require(path.join(base,'code-output.js'));
const F=require(path.join(base,'sigma-query-fixture.js'));
const first=Q.run('(n+10*m)/2',{mode:'queries',queries:'2 5\n1 4',variables:'m n'});
const second=Q.run('sum(array(k),k,n,m)',{mode:'queries',queries:'0 2\n1 3',array:'02, -7\t004 8'});
const fixtures=[
 {result:first,arrayText:'unrelated private input',input:'2\n2 5\n1 4\n',expected:'499122189\n7\n'},
 {result:second,arrayText:'02, -7\t004 8',input:'4\n2 -7 4 8\n2\n0 2\n1 3\n',expected:'998244352\n5\n'}
];
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-query-fixtures-'));
try{
 for(const [i,item] of fixtures.entries()){
  const {result,arrayText,input,expected}=item,plan=C.resolvePlan(result,'auto');
  const fixture=F.build(result,{plan,target:'queries',withMain:true,arrayText});
  assert.deepEqual(fixture,{status:'ready',input,output:expected});
  const source=path.join(dir,'case'+i+'.cpp'),output=path.join(dir,'case'+i);
  fs.writeFileSync(source,D.queries(result,'auto','queries',true,'fixture_fn').code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',source,'-o',output]);
  assert.equal(cp.execFileSync(output,{input:fixture.input,encoding:'utf8'}),fixture.output);
 }
}finally{fs.rmSync(dir,{recursive:true,force:true});}
const plan=C.resolvePlan(first,'auto'),options={plan,withMain:true,target:'queries'};
assert.match(F.build(first,{...options,target:'grid'}).message,/全表/);
assert.match(F.build(first,{...options,withMain:false}).message,/main/);
assert.match(F.build(first,{...options,plan:{id:'guessed',proven:false}}).message,/推測/);
assert.match(F.build(first,{...options,plan:{id:'child-guessed',parts:[{choice:{proven:false}}]}}).message,/推測/);
assert.equal(F.build({mode:'samples-nd'},options).status,'unavailable');
assert.equal(F.build({mode:'sequence'},options).status,'unavailable');
assert.match(F.build(first,{...options,plan:{id:'needs-array',array:true},arrayText:'2'}).message,/配列/);
assert.match(F.build({...first,values:[...first.values].reverse()},options).message,/列順/);
assert.match(F.build({...first,values:[{coords:first.queries[0],value:null,error:'x'},first.values[1]]},options).message,/有効な厳密値/);
assert.match(F.build({...first,values:[{coords:first.queries[0],value:new E.Q(1,998244353)},first.values[1]]},options).message,/定義できない/);
console.log('sigma query fixture sheets match compiled C++ main (ordered coordinates and validated array); unsafe cases hidden');
