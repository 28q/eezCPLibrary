'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const telescope=require(path.join(dir,'sigma-power-product.js')).telescoping;
const cap=10n**12n,base='prod((k+2)/(k+1),k,0,n)',qopts={mode:'queries',queries:'0\n5\n1000000000000'};
const original=Q.run(base,qopts),clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const code=out=>clean(D.queries(out,'auto','queries',true,'telescoping_tex').code);
let checked=0;
for(const src of [
 '\\prod_{k=0}^n\\frac{k+2}{k+1}',
 '\\prod\\limits_{k=0}^{n}\\Biggl(\\frac{k+2}{k+1}\\Biggr)',
 '\\[\\displaystyle \\prod_{k\\in\\{0,\\dots,n\\}}\\dfrac{k+2}{k+1}\\]',
 '\\prod_{0\\leqslant k\\leqslant n}\\tfrac{k+2}{k+1}',
 'Π_{k∈{0,…,n}}{(k+2)/(k+1)}',
 'Product[(k+2)/(k+1),{k,0,n}]',
 '\\prod((k+2)/(k+1),k,0,n)',
]){
 const out=Q.run(src,qopts);
 assert.deepEqual(out.ast,original.ast);assert.deepEqual(E.freeVariables(out.ast),['n']);
 assert.equal(out.choices[0].id,telescope.ID);assert.ok(out.choices[0].proven);
 assert.deepEqual(out.values.map(v=>String(v.value)),['2','7',String(cap+2n)]);
 assert.equal(code(out),code(original));checked+=8;
 for(let n=0;n<14;n++){
  let want=new E.Q(1);for(let k=0;k<=n;k++)want=want.mul(new E.Q(k+2,k+1));
  assert.equal(String(E.evaluate(E.parse(src),n)),String(want));checked++;
 }
}
for(const [src,token,why] of [
 ['\\prod_k^n\\frac{k+2}{k+1}','_k',/添字/],
 ['\\prod_0^n\\frac{k+2}{k+1}','_0',/添字/],
 ['\\[\\prod\\quad_k^n\\frac{k+2}{k+1}\\]','_k',/添字/],
 ['\\sum_i^n(i+1)','_i',/添字/],
 ['\\prod^n\\frac{k+2}{k+1}','^',/添字/],
 ['\\prod','',/添字/],
 ['\\[\\prod\\]','\\]',/添字/],
 ['\\prod_{k=0}^{n}\\frac{k+2}{k+1','',/必要/],
 ['\\prod_{k=0}^n\\frac{k+2}(k+1)','(',/第2引数/],
 ['\\prod_{k=0}^n\\frac{k+2}{k+ｘ}','ｘ',/未定義/],
 ['\\prod_{k=0}^n\\left(\\frac{k+2}{k+1}','',/必要/],
]){
 const at=token?src.indexOf(token):src.length;
 assert.throws(()=>E.parse(src),e=>e instanceof SyntaxError&&e.position===at&&why.test(e.message)&&Diag.locate(src,e).token===token,src);checked++;
}
for(const src of ['prod_k^n+1','prod+sum+2','x*sum_i^n']){
 assert.ok(E.freeVariables(E.parse(src,null)).length>=1);checked++;
}
const pole=Q.run('\\prod_{k=-l}^{r}\\frac{k+2}{k+1}',{mode:'queries',variables:'l r',queries:'0 4\n2 4'});
assert.equal(pole.choices[0].id,telescope.ID);
assert.equal(String(pole.values[0].value),'6');assert.match(pole.values[1].error,/ゼロ除算|元の積の分母が0/);
assert.throws(()=>telescope.evalAt(pole.choices[0],{l:2,r:4}),/元の積の分母が0/);checked+=4;
const symbolic='\\prod_{k=0}^n\\frac{a(k+s)+b}{a k+b}';
assert.ok(!telescope.match(Q.bind(symbolic,{},true)));
assert.ok(telescope.match(Q.bind(symbolic,{s:E.q(3)},true)));
assert.ok(!telescope.match(Q.bind(symbolic,{s:E.q(65)},true)));
assert.ok(!telescope.match(Q.bind(symbolic,{s:new E.Q(3,2)},true)));checked+=4;
for(const src of ['\\prod_{k=0}^n\\frac{k^2+2}{k+1}','\\prod_{k=0}^n\\frac{k+66}{k+1}','\\prod_{k=0}^n\\frac{k+1}{k+1}']){
 assert.ok(!telescope.match(Q.bind(src,{},true)));checked++;
}
console.log('PASS '+checked+' TeX aggregate guard, raw positions, valid telescoping value/shift/pole audits and identical optimized C++; no recompile.');
