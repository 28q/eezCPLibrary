'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),F=load('sigma-query-fixture.js'),C=load('code-output.js');
const ID='independent-interval-selector-sum',T=10n**12n;
const run=(source,variables,queries)=>Q.run(source,{mode:'queries',variables,queries});
const check=(r,withMain=true)=>F.build(r,{plan:r.choices[0],withMain});
const gen=(r,name)=>C.queries(r,'auto','queries',false,name).code;
const clean=x=>x.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const score=(i,j,k)=>Math.max(i,Math.min(j,k));
function brute(a,b,c,d){let s=0;for(let i=-a;i<=b;i++)for(let j=0;j<=c;j++)for(let k=0;k<=d;k++)s+=score(i,j,k);return String(s);}
const canonical='sum(sum(sum(max(i,min(j,k)),k,0,d),j,0,c),i,-a,b)';
const natural=String.raw`\[\sum_{-a\leqslant i\leqslant b}{\sum_{j\in[0,c]}{\sum_{k\in\{0,\ldots,d\}}{\max\left\{i,\min\left(j,k\right)\right\}}}}\]`;
const mixed=String.raw`∑_{−ａ≤ｉ≤ｂ}{Σ_{ｊ∈［０，ｃ］}{\sum_{0≤k<d+1}{ｍａｘ（i，\operatorname{min}（j，k））}}}`;
const rows=Array.from({length:30},(_,i)=>[i%7,Math.floor(i/6),i%5,Math.floor(i/4)]);
const recurrence=(N)=>N*(N+1n)**3n-2n*(N+1n)*N*(N+1n)*(2n*N+1n)/6n+(N*(N+1n)/2n)**2n;
const allRows=rows.map(x=>x.join(' ')).concat(['0 '+[T,T,T].join(' ')]).join('\n');
const base=run(canonical,'a b c d',allRows);let checked=0;
for(const s of [canonical,natural,mixed]){
 const r=run(s,'a b c d',allRows);A.equal(r.choices[0]?.id,ID);A.ok(r.choices[0].proven);
 A.deepEqual(r.ast,base.ast);A.deepEqual(r.values.map(x=>String(x.value)),rows.map(x=>brute(...x)).concat(String(recurrence(T))));
 A.equal(clean(gen(r,'selector')),clean(gen(base,'selector')));A.equal(check(r).status,'ready');checked+=rows.length+6;
}
const dependent=run(String.raw`\sum_{i=0}^{n}{\sum_{j=0}^{i}{\sum_{k=0}^{m}{\max\{i,\min\{j,k\}\}}}}`,'n m','3 2');
A.ok(!dependent.choices.some(x=>x.id.includes(ID)));A.equal(String(dependent.values[0].value),'60');checked+=2;
A.throws(()=>E.parse('max(i,j,k)',null),/引数は 2 個/);checked++;
const cap=String.raw`\sum_{i=0}^{n}{\sum_{j=0}^{n}{\sum_{k=0}^{m}{\max\{i,\min\{j,1\,000\,000\,000\,000+u\}\}}}}`;
const withBad=run(cap,'n m u','3 2 1\n3 2 0');
A.equal(withBad.choices[0]?.id,ID);A.deepEqual(withBad.values.map(x=>String(x.value)),['102','102']);
A.ok(withBad.values.every(x=>!x.error));checked+=3;
for(const withMain of [false,true]){
 const f=check(withBad,withMain);A.equal(f.status,'unavailable');A.match(f.message,/生成 C\+\+ の対象外: 1件目.*定数側の式.*10\^12/);
 A.doesNotMatch(f.message,/2件目/);A.equal(f.output,undefined);checked+=4;
}
const restored=run(cap,'n m u','3 2 0');
A.equal(check(restored).output,'102\n');A.equal(clean(gen(restored,'cap_guard')),clean(gen(withBad,'cap_guard')));checked+=2;
const intermediate=run(cap.replace('+u','+u-1000000000000'),'n m u','3 2 1');
A.equal(String(intermediate.values[0].value),'81');A.match(check(intermediate).message,/定数側の式.*途中値/);checked+=2;
const emptyBox='sum(sum(sum(max(i,min(j,1000000000000+u)),k,0,1000000000000+u),j,0,n),i,a,b)';
const empty=run(emptyBox,'u n b a','1 3 1 2');
A.equal(empty.choices[0]?.id,ID);A.equal(String(empty.values[0].value),'0');A.equal(check(empty).output,'0\n');checked+=3;
const badAxis=run(emptyBox,'u n b a','1 3 1 0');
const axisNote=check(badAxis).message;A.match(axisNote,/k の上限.*10\^12/);A.doesNotMatch(axisNote,/定数側の式/);checked+=2;
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const main=String.raw`
int main(){
 if(::cap_guard({{3,2,0}})!=std::vector<int>{102})return 1;
 if(::empty_guard({{1,3,1,2}})!=std::vector<int>{0})return 2;
 int guard=0;
 try{::cap_guard({{3,2,1}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)++guard;}
 try{::empty_guard({{1,3,1,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)++guard;}
 return guard==2?0:3;
}
`;
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-selector-domain-'));
 try{
  const src=path.join(tmp,'check.cpp'),bin=path.join(tmp,'check');fs.writeFileSync(src,gen(withBad,'cap_guard')+'\n'+gen(empty,'empty_guard')+main);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',src,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});checked+=4;
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS',checked,'selector native TeX, independent brute, strict dependent/variadic rejection and current-row C++ limits');
