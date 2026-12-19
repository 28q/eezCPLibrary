'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const base=path.resolve(process.argv[2]||__dirname),load=name=>require(path.join(base,name));
const S=load('samples.js'),C=load('code-output.js'),X=load('sigma-explain.js'),V=load('sigma-result.js'),G=load('cpp.js'),Q=load('queries.js');
const encode=(start,m,skip=-1)=>Array.from({length:35},(_,i)=>[start+i,m**BigInt(i)].join(',')).filter((_,i)=>i!==skip).reverse().join('\n');
let code='',checks='',raw,withMain;
for(const [start,m] of [[123456,2n],[999966,3n]]){
 // 999966 + 34 has the largest valid input coordinate (1,000,000).
 const r=S.analyze(encode(start,m));assert.equal(r.g?.order,1);assert.equal(r.g.degree,0);assert.equal(r.g.proven,false);assert.equal(r.search.recurrenceReason,'holdout-match');
 const end=start+10000,name='term_'+start,out=C.sequence(r,'recurrence',false,name);
 assert.equal(G.exactRecurrenceEnd(r),end);assert.deepEqual(out.recurrenceRange,{start,end});assert.equal(out.directRange,null);
 assert.match(out.example,new RegExp('::'+name+'\\('+start+'\\)'));assert.match(out.code,/NOT MATHEMATICALLY PROVEN/);
 assert.match(out.code,new RegExp('Requires '+start+' <= n <= '+end));assert.throws(()=>C.sequence(r,'direct'));
 for(const n of [start,start+17,end]){
  const info=X.explain(r,{target:'recurrence',n});assert.equal(info.status,'guessed');
  assert.equal(info.selection,'');assert.match(info.conditions,new RegExp(start+' ≤ n ≤ '+end));
 }
 assert.match(X.explain(r,{target:'recurrence',n:end+1}).selection,/対応範囲外/);
 assert.match(X.explain(r,{target:'recurrence',n:start-1}).selection,/対応範囲外/);
 const point=V.view(r,{n:start+17,mode:'recurrence',output:out});
 assert.equal(point.exact,String(m**17n));assert.equal(point.proof,'guessed');assert.equal(point.call,'::'+name+'('+(start+17)+').str()');assert.equal(point.callValue,null);
 code+=out.code+'\n';
 for(const k of [0,1,17,34,35,64])checks+='assert('+name+'('+(start+k)+').str()=="'+m**BigInt(k)+'");\n';
 checks+='assert('+name+'('+end+').a==integer_power('+m+',10000));\n';
 checks+='throws([&]{ (void)'+name+'('+(start-1)+'); }); throws([&]{ (void)'+name+'('+(end+1)+'); });\n';
 if(start===123456){raw=G.generate(r,'recurrence');withMain=C.sequence(r,'recurrence',true,'answer').code;}
 const gaps=S.analyze(encode(start,m,10),{exactSearch:true,maxOrder:1,maxDegree:0});
 assert.equal(gaps.g,null);assert.equal(gaps.search.sampleReason,'nonconsecutive');assert.throws(()=>C.sequence(gaps,'recurrence'));
}
const formula=Q.run('n^2',{start:120,count:256});
assert.equal(G.exactRecurrenceEnd(formula),10000);assert.equal(C.sequence(formula,'recurrence').recurrenceRange,null);
assert.match(X.explain(formula,{target:'recurrence',n:10001}).selection,/対応範囲外/);
const direct=C.sequence(formula,'direct');assert.deepEqual(direct.directRange,{start:120,end:256});assert.equal(direct.recurrenceRange,null);
assert.match(direct.example,/::solve\(120\)/);
const boost=process.env.BOOST_INCLUDE,dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-exact-range-'));
try{
 function compile(name,src,extra=[]){
  const file=path.join(dir,name+'.cpp'),bin=path.join(dir,name);fs.writeFileSync(file,src);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',...(boost?['-I',boost]:[]),...extra,file,'-o',bin],{stdio:'inherit'});
  return bin;
 }
 const unit=code+'\n#include <cassert>\n'+
  'boost::multiprecision::cpp_int integer_power(int a,int k){boost::multiprecision::cpp_int v=1;for(int i=0;i<k;++i)v*=a;return v;}\n'+
  'template<class F> void throws(F call){try{call();}catch(const std::runtime_error&){return;}assert(false);}\n'+
  'int main(){\n'+checks+'}\n';
 cp.execFileSync(compile('api',unit));
 for(const [name,body,expected] of [['standalone_raw',raw,'123456 1\n123457 2\n123458 4\n123459 8\n'],['standalone_api',withMain,'8\n']]){
  const bin=compile(name,body);
  assert.equal(cp.execFileSync(bin,{input:'123459\n',encoding:'utf8'}),expected);
  assert.throws(()=>cp.execFileSync(bin,{input:'133457\n',stdio:['pipe','pipe','pipe']}),/out of range|outside supported range/);
 }
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS relative exact sample recurrence: two high starts, C++ API and both main forms, inclusive offset cap, rejection, display parity, no change to direct/mod fit eligibility');
