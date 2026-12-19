'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),D=require(path.join(sigma,'code-output.js')),V=require(path.join(sigma,'sigma-math-display.js'));
const mod=(x,m)=>(x%m+m)%m,modulus=998244353n;
const q=E.q,ev=(ast,env)=>String(E.evaluate(ast,0,{steps:0},Object.fromEntries(Object.entries(env).map(([k,v])=>[k,q(v)]))));
let checked=0;
for(const m of [1n,2n,5n,64n])for(const r of new Set([0n,m/2n,m-1n]))for(const strict of [false,true]){
 const cond=strict?'a<k≤b':'a≤k<b',rev=strict?'b\\ge k>a':'b>k\\ge a';
 const unicode='Σ_{'+cond+', k≡'+r+' (mod '+m+')}{k^2+3*k-7}';
 const tex='\\sum_{'+rev+',\\ k\\equiv '+r+'\\pmod{'+m+'}}{k^2+3*k-7}';
 const gen='sum(k^2+3*k-7 for k in range('+(strict?'a+1':'a')+','+(strict?'b+1':'b')+') if k%'+m+'=='+r+')';
 const [u,t,g]=[unicode,tex,gen].map(s=>Q.bind(s,{},true));
 assert.equal(E.format(u),E.format(g),unicode);assert.equal(E.format(t),E.format(g),tex);checked+=2;
 const rendered=V.label(V.project(u)),again=E.parse(rendered,null);
 assert.match(rendered,/if [a-z]+%\d+==\d+/);
 for(let a=-8n;a<=8n;a++)for(let b=-8n;b<=8n;b++){
  let want=0n;
  for(let k=a+BigInt(strict);strict?k<=b:k<b;k++)if(mod(k,m)===r)want+=k*k+3n*k-7n;
  assert.equal(ev(u,{a,b}),String(want));assert.equal(ev(t,{a,b}),String(want));
  assert.equal(ev(again,{a,b}),String(want));checked+=3;
 }
}
for(const [formula,include] of [
 ['Σ_{a≤k<b,k≡1 (mod 4)}{k^2}',(k,a,b)=>a<=k&&k<b],
 ['Σ_{b≥k>a,k≡1 (mod 4)}{k^2}',(k,a,b)=>a<k&&k<=b],
]){
 for(let a=-13;a<=13;a++)for(let b=-13;b<=13;b++){
  const variables={a:new E.Q(a,2),b:new E.Q(b,2)},ast=Q.bind(formula,variables,true);
  let want=0;for(let k=-8;k<=8;k++)if(include(k,a/2,b/2)&&mod(BigInt(k),4n)===1n)want+=k*k;
  assert.equal(ev(ast,{}),String(want));
  const rendered=V.label(V.project(ast));
  assert.equal(ev(E.parse(rendered),{}),String(want));checked+=2;
 }
}
const nested=E.parse('Σ_{-4≤k<n,k≡0 (mod 2)}{Σ_{k-3≤k≤k+1, k≡1 (mod 3)}{k^2}}');
assert.deepEqual(E.freeVariables(nested),['n']);++checked;
for(let n=0;n<24;n++){
 let want=0n;for(let outer=-4n;outer<BigInt(n);outer++)if(mod(outer,2n)===0n)
  for(let inner=outer-3n;inner<=outer+1n;inner++)if(mod(inner,3n)===1n)want+=inner*inner;
 assert.equal(ev(nested,{n}),String(want));++checked;
}
for(const [source,hint] of [
 ['Σ_{0≤k<n, j≡1 (mod 2)}{k}',/同じ添字/],
 ['Σ_{0≤k<n, k=1 (mod 2)}{k}',/≡/],
 ['Σ_{0≤k<n, k≡r (mod 2)}{k}',/R.*整数リテラル/],
 ['Σ_{0≤k<n, k≡1 (mod 0)}{k}',/1〜64/],
 ['Σ_{0≤k<n, k≡1 (mod 65)}{k}',/1〜64/],
 ['Σ_{0≤k<n, k≡2.5 (mod 5)}{k}',/0 ≤ R < M/],
 ['Σ_{0≤k<n, k≡5 (mod 5)}{k}',/0 ≤ R < M/],
 ['Σ_{0≤k<n, k≡1 (mod m)}{k}',/M.*整数リテラル/],
 ['Σ_{0≤k<n, k≡1}{k}',/mod/],
 ['Σ_{0≤k<n, k≡1 (mod 2), k≡2 (mod 3)}{k}',/必要/],
 ['Σ_{k≡1 (mod 2)}{k}',/不等号/],
 ['Σ_{0≤k>n, k≡1 (mod 2)}{k}',/同じ向き/],
 ['k≡1 (mod 2)',/余分/],
]){
 assert.throws(()=>E.parse(source,null),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&e.position<source.length&&hint.test(e.message),source);++checked;
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-math-residue-'));
try{
 let serial=0;
 function compile(source){
  const exe=path.join(dir,'bin'+serial++),src=exe+'.cpp';fs.writeFileSync(src,source);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const text=String.raw`\sum_{a\le k<n+1,\ k\equiv 2\pmod{5}}{k^2}`,parameters='a=-7/2';
 const cap=1000000000000n,rows=[0n,2n,5n,8n,70n,100n,cap];
 const out=Q.run(text,{mode:'queries',parameters,queries:rows.join('\n')});
 assert.ok(out.choices[0].proven&&out.choices[0].residueFilter);
 const expected=rows.map(n=>{const N=(n+3n)/5n+1n;return 9n*N-15n*N*(N-1n)+25n*N*(N-1n)*(2n*N-1n)/6n;});
 assert.deepEqual(out.values.map(x=>String(x.value)),expected.map(String));
 const queries=compile(D.queries(out,'auto','queries',true,'sigma_residue').code);
 assert.deepEqual(queries(rows.length+'\n'+rows.join('\n')+'\n'),expected.map(x=>String(mod(x,modulus))));checked+=2*rows.length+1;
 const product='∏_{-4≤k<n,k≡2 (mod 5)}{k+8}';
 const sequence=Q.run(product,{mode:'sequence',count:24});
 const prod=compile(D.sequence(sequence,'direct',true,'pi_residue_exact').code);
 for(let n=0;n<24;n++){
  let want=1n;for(let k=-4n;k<BigInt(n);k++)if(mod(k,5n)===2n)want*=k+8n;
  assert.equal(String(sequence.seq[n]),String(want));assert.deepEqual(prod(String(n)+'\n'),[String(want)]);checked+=2;
 }
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS '+checked+' mathematical residue forms, exact scope/rounding and generated C++17 comparisons.');
