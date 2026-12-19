'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),F=load('sigma-query-fixture.js'),C=load('code-output.js');
const ID='affine-radix-digit-sum';
const run=(source,variables,queries)=>Q.run(source,{mode:'queries',variables,queries});
const fixture=(res,withMain=true)=>F.build(res,{plan:res.choices[0],withMain});
const emit=(res,name)=>C.queries(res,'auto','queries',false,name).code;
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
let checked=0;
const plain='sum(digit_sum(1000000000000*a*i,10),i,0,n)';
const latex=String.raw`\[\sum_{i=0}^{n}\operatorname{digit\_sum}(1\,000\,000\,000\,000\cdot a\cdot i,10)\]`;
const note=mode=>new RegExp(mode);
const canonical=run(plain,'a n','2 2\n1 2');
const aliases=[latex,'∑_{ｉ∈［０，ｎ］}ｄｉｇｉｔ＿ｓｕｍ（１＼，０００＼，０００＼，０００＼，０００＊ａ＊ｉ，１０）',
 'sum(digit_sum(1000000000000*a*i,10) for i in range(n+1))'];
for(const source of [plain,...aliases]){
 const res=run(source,'a n','2 2\n1 2');
 A.equal(res.choices[0]?.id,ID);A.deepEqual(res.ast,canonical.ast);
 A.deepEqual(res.values.map(x=>String(x.value)),['6','3']);A.ok(res.values.every(x=>!x.error));
 A.equal(clean(emit(res,'radix_test')),clean(emit(canonical,'radix_test')));checked+=5;
 for(const withMain of [false,true]){
  const f=fixture(res,withMain);
  A.equal(f.status,'unavailable');A.match(f.message,/生成 C\+\+ の対象外: 1件目.*傾き.*10\^12/);
  A.doesNotMatch(f.message,/2件目/);A.equal(f.output,undefined);checked+=4;
 }
}
const good=run(latex,'a n','1 2\n0 1000000000000');
A.deepEqual(fixture(good),{status:'ready',input:'2\n1 2\n0 1000000000000\n',output:'3\n0\n'});checked++;
const count=String.raw`\sum_{i\in\{l,\ldots,-r\}}{\operatorname{digit\_count}\!\left(\Bigl|1\,000\,000\,000\,000\cdot a\cdot i\Bigr|,g,s\right)}`;
const keys='a g l r s';
const emptyAndZero=run(count,keys,'2 1 2 0 8\n1 10 0 0 0');
A.equal(emptyAndZero.choices[0]?.id,ID);A.deepEqual(emptyAndZero.values.map(x=>String(x.value)),['0','1']);
A.equal(fixture(emptyAndZero).output,'0\n1\n');checked+=3;
const invalidDigits=run(count,keys,'0 10 0 0 10\n0 1 0 0 0\n0 36 0 0 36\n0 36 0 0 0');
const invalidMessage=fixture(invalidDigits,false).message;
A.match(invalidMessage,/1件目（指定の桁.*進法未満/);A.match(invalidMessage,/2件目（進法は2〜36/);A.match(invalidMessage,/3件目（指定の桁/);
A.doesNotMatch(invalidMessage,/4件目/); A.equal(String(invalidDigits.values[3].value),'1');checked+=5;
for(const [source,where] of [
 ['sum(digit_sum(i,1),i,1000000000000*a,0)','下限'],
 ['sum(digit_sum(1000000000000*a+i,10),i,0,n)','切片'],
]){
 const r=run(source,source.includes(',n)')?'a n':'a',source.includes(',n)')?'2 0':'2');
 A.equal(r.choices[0]?.id,ID);A.match(fixture(r).message,note('1件目.*'+where+'.*10\\^12'));checked+=2;
}
const compose=run(plain+'+7','a n','2 2');
A.equal(compose.choices[0]?.id,'compose');A.equal(String(compose.values[0].value),'13');
A.match(fixture(compose).message,/1件目.*傾き/);checked+=3;
const detector=source=>{try{E.parse(source,null);return false;}catch(e){return e.position===source.indexOf('digit')&&/引数は 3 個/.test(e.message);}};
A.ok(detector(String.raw`\sum_{k=0}^{n}\operatorname{digit\_count}(k,10)`));checked++;
for(const source of ['sum(digit_sum(i,10) for i in range(n+1,0,-2))',String.raw`\sum_{i=0}^{n}\operatorname{digit\_sum}(i,10+i)`]){
 A.ok(!run(source,'n','2').choices.some(x=>x.id.includes(ID)));checked++;
}
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const solve=emit(canonical,'test_radix_sum'),sc=emit(emptyAndZero,'test_radix_count');
 const main=String.raw`
int main(){
 if(::test_radix_sum({{1,2},{0,1000000000000LL}})!=std::vector<int>{3,0})return 1;
 if(::test_radix_count({{2,1,2,0,8},{1,10,0,0,0}})!=std::vector<int>{0,1})return 2;
 int guard=0;
 try{ ::test_radix_sum({{2,2}}); }catch(const std::runtime_error& e){ if(std::string(e.what()).find("outside supported range")!=std::string::npos)++guard; }
 try{ ::test_radix_count({{1,10,0,0,10}}); }catch(const std::runtime_error& e){ if(std::string(e.what()).find("valid digit")!=std::string::npos)++guard; }
 return guard==2?0:3;
}
`;
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-radix-domain-'));
 try{
  const src=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');fs.writeFileSync(src,solve+'\n'+sc+'\n'+main);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',src,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});checked+=4;
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS',checked,'radix TeX/Unicode exact and generated-code comparisons; range warnings, leading zero and empty-before-domain');
