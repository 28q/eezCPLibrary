'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const Q=load('queries.js'),C=load('code-output.js'),F=load('sigma-query-fixture.js');
const ID='weighted-stay-binomial-walk';let checked=0;
const run=(source,variables,queries)=>Q.run(source,{mode:'queries',variables,queries});
const fixture=(r,withMain=true)=>F.build(r,{plan:r.choices[0],withMain});
const emit=(r,name)=>C.queries(r,'auto','queries',false,name).code;
const codeBody=x=>x.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const T=String.raw`1\,000\,000\,000\,000`,weight=`(${T}+u-${T})`;
const form=(S=weight,K='t',N='n',choose='m',H=3)=>String.raw`\[\sum_{m=0}^{${N}}{\binom{${N}}{${choose}}${S}^{${N}-m}${K}^m\operatorname{bounded\_walk}(m,${H},a,b)}\]`;
const vars='n a b t u',source=form(),mixed=run(source,vars,'3 0 1 2 1\n3 0 1 2 0\n0 0 0 2 1');
A.equal(mixed.choices[0]?.id,ID);A.deepEqual(mixed.values.map(r=>String(r.value)),['22','16','1']);
A.ok(mixed.values.every(r=>!r.error));checked+=3;
for(const withMain of [false,true]){
 const f=fixture(mixed,withMain);
 A.equal(f.status,'unavailable');A.match(f.message,/生成 C\+\+ の対象外: 1件目.*滞在重み s.*途中値.*3件目/);
 A.doesNotMatch(f.message,/2件目/);A.equal(f.output,undefined);checked+=4;
}
const good=run(source,vars,'3 0 1 2 0\n0 0 0 2 0');
A.deepEqual(fixture(good),{status:'ready',input:'2\n3 0 1 2 0\n0 0 0 2 0\n',output:'16\n1\n'});
A.equal(codeBody(emit(good,'weighted')),codeBody(emit(mixed,'weighted')));checked+=2;
const empty=run(form(weight,'t','(n-1)'),vars,'0 90 90 9 1');
A.equal(empty.choices[0]?.id,ID);A.equal(String(empty.values[0].value),'0');A.equal(fixture(empty).output,'0\n');checked+=3;
const endpoint=run(source,vars,'3 0 4 2 1');
A.match(fixture(endpoint).message,/高さは 0 ≤ A,B ≤ H/);A.doesNotMatch(fixture(endpoint).message,/滞在重み/);checked+=2;
const move=run(form('s',weight,'n','m',0),'n a b s u','3 0 0 2 1');
A.equal(String(move.values[0].value),'8');A.match(fixture(move).message,/移動重み t/);checked+=2;
const scalarMin=run(form(String.raw`\min\{${T}+u,1,2\}`),vars,'3 0 1 2 1');
A.equal(scalarMin.choices[0]?.id,ID);A.equal(String(scalarMin.values[0].value),'22');A.match(fixture(scalarMin).message,/滞在重み s.*途中値/);checked+=3;
for(const [f,tp,want] of [
 [form(weight,'t','n','n-m'),'rewrite','22'],
 [source.replace('\\[','\\[3+'),'compose','25'],
]){
 const r=run(f,'u t n b a','1 2 3 1 0');
 A.ok(r.choices[0]?.id.startsWith(tp));A.equal(String(r.values[0].value),want);A.match(fixture(r,false).message,/1件目.*滞在重み s/);checked+=3;
}
const recursive=run(form('s','t',`(n+${T}-${T})`),'n a b s t','3 0 1 1 2');
A.equal(String(recursive.values[0].value),'22');A.match(fixture(recursive).message,/長さ N.*途中値/);checked+=2;
const safe=run(form('s','t'),'n a b s t','3 0 1 1 2');
A.equal(safe.choices[0]?.id,ID);A.equal(fixture(safe).output,'22\n');checked+=2;
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const main=String.raw`
int main(){
 if(::test_stayed({{3,0,1,2,0},{0,0,0,2,0}})!=std::vector<int>{16,1})return 1;
 if(::test_empty({{0,90,90,9,1}})!=std::vector<int>{0})return 2;
 int guards=0;
 try{::test_stayed({{3,0,1,2,1}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)++guards;}
 try{::test_stayed({{0,0,0,2,1}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)++guards;}
 try{::test_stayed({{3,0,4,2,1}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("0 <= A,B <= H")!=std::string::npos)++guards;}
 return guards==3?0:3;
}
`;
 const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-stayed-domain-'));
 try{
  const source=path.join(dir,'check.cpp'),bin=path.join(dir,'check');
  fs.writeFileSync(source,emit(mixed,'test_stayed')+'\n'+emit(empty,'test_empty')+main);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',source,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});checked+=5;
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
}
console.log('PASS',checked,'weighted-walk exact/C++ parity, row warnings, checked intermediates, rewrites and empty/zero-step order');
