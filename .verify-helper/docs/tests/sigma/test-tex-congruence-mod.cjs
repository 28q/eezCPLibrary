'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js')),Diag=require(path.join(d,'sigma-diagnostics.js'));
const mod=(v,m)=>(v%m+m)%m;
const tags=m=>['\\mod '+m,'\\mod{'+m+'}','\\pmod '+m];
const gen=(op,left,right,term,sub=false)=>op+'_{'+(sub?'\\substack{'+left+'\\\\ ':'')+(sub?'':left+', ')+right+(sub?'}':'')+'}{'+term+'}';
let checked=0;
for(const [n,m] of [[1,0],[2,1],[5,2],[64,63]])for(const op of ['\\sum','\\prod']){
 for(const [scope,sub] of [['k\\in[-5,n]',true],['-5\\le k<n',false]]){
  const base=gen(op,scope,'k\\equiv '+m+'\\pmod{'+n+'}','k+9',sub),expected=E.parse(base);
  for(const tag of tags(n)){
   const variant=gen(op,scope,'k\\equiv '+m+tag,'k+9',sub),actual=E.parse(variant);
   assert.deepEqual(actual,expected);checked++;
   for(let x=0;x<17;x++){
    let want=op==='\\sum'?0n:1n;
    for(let k=-5;k<x+Number(sub);k++)if(mod(k,n)===m){
     const v=BigInt(k+9);want=op==='\\sum'?want+v:want*v;
    }
    assert.equal(String(E.evaluate(actual,x)),String(want));checked++;
   }
  }
 }
}
const formula=tag=>'\\[\\sum\\limits_{\\substack{k\\in[-4,n]\\\\ k\\equiv 2'+tag+'}}{k^2}\\]';
const opts={mode:'queries',queries:'0\n2\n8\n53\n1000000000000'};
const baseline=Q.run(formula('\\pmod{5}'),opts);
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const cpp=x=>clean(D.queries(x,'auto','queries',true,'sum_congruence_style').code);
const kmax=10n**12n,rows=[0n,2n,8n,53n,kmax],ans=rows.map(n=>{
 const N=(n+3n)/5n+1n;return 9n*N-15n*N*(N-1n)+25n*N*(N-1n)*(2n*N-1n)/6n;
});
assert.deepEqual(baseline.values.map(v=>String(v.value)),ans.map(String));checked+=rows.length;
for(const tag of tags(5)){
 const actual=Q.run(formula(tag),opts);
 assert.ok(actual.choices[0].proven);assert.equal(actual.choices[0].id,'periodic-polynomial-sum');
 assert.deepEqual(actual.ast,baseline.ast);assert.deepEqual(actual.values,baseline.values);assert.equal(cpp(actual),cpp(baseline));
 checked+=5;
}
for(const [suffix,token,hint] of [
 ['\\mod ６５','６５',/1〜64/],
 ['\\mod{0}','0',/1〜64/],
 ['\\pmod 2.5','2.5',/1〜64/],
 ['\\mod{5+1}','+',/必要/],
 ['\\mod{-5}','-',/整数リテラル/],
 ['\\mod m','m',/整数リテラル/],
 ['\\pmod{m}','m',/整数リテラル/],
 ['\\bmod 5','\\bmod',/指定/],
 ['% 5','%',/指定/],
 ['\\pod 5','\\pod',/未対応/],
 ['\\modulus 5','\\modulus',/未対応/],
]){
 const raw=formula(suffix),at=raw.lastIndexOf(token);
 assert.throws(()=>E.parse(raw),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(raw,e).token===token,raw);checked++;
}
for(const raw of ['k\\equiv 2\\mod 5','\\sum_{k\\equiv 2\\mod 5}{k}','sum(k for k in range(n) if k%2=1)','\\begin{aligned}k\\equiv2\\mod 5\\end{aligned}']){
 assert.throws(()=>E.parse(raw,null),SyntaxError);checked++;
}
for(const [raw,plain] of [
 ['(-3)\\mod 5','(-3)%5'],['n\\mod{5}','n%5'],['n\\bmod 5','n%5'],
 ['sum(k^2 for k in range(n+1) if k\\mod 3==2)','sum(k^2 for k in range(n+1) if k%3==2)'],
]){
 assert.deepEqual(E.parse(raw),E.parse(plain));checked++;
}
console.log('PASS '+checked+' TeX scoped mod tags, raw offsets, signed exact residue evaluations and identical periodic C++; no recompile.');
