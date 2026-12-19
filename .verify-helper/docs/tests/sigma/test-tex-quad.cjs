'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const outer='\\sum_{0\\leqslant i\\leqslant n}',inner='\\sum_{0\\leqslant j\\leqslant i}',body='a^j b^i';
const base=outer+inner+body;
const exprs=[
 outer+'\\quad '+inner+body,
 outer+'\\quad'+inner+'a^j\\quad b^i',
 '\\[\\displaystyle '+outer+'\\quad '+inner+'a^j\\quad b^i\\]',
 '\\quad '+outer+inner+body,
 'Σ_{0 ⩽ i ⩽ n}　Σ_{0 ⩽ j ⩽ i} a^j b^i',
 'Σ_{i∈{0,…,n}}{Σ_{j∈{0,…,i}}{a^j b^i}}',
 outer+'\\,'+inner+'a^j\\,b^i'
];
const cap=10n**12n,expected=['1085',String((cap+1n)*(cap+2n)/2n)];
const opts={mode:'queries',variables:'n a b',queries:'3 2 4\n1000000000000 1 1'};
const normal=Q.run(base,opts),clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const code=r=>clean(D.queries(r,'auto','queries',true,'quad_triangular').code);
let checked=0;
for(const expr of exprs){
 const run=Q.run(expr,opts);
 assert.deepEqual(run.ast,normal.ast);assert.deepEqual(run.values.map(x=>String(x.value)),expected);
 assert.ok(run.choices[0].proven);assert.equal(run.choices[0].id,'triangular-geometric');
 assert.equal(code(run),code(normal));checked+=6;
}
for(const [raw,plain] of [
 ['Σ_{i∈{0,…,n}}\\quad Σ_{i∈{i-2,…,i+1}} i','sum(sum(i,i,i-2,i+1),i,0,n)'],
 ['\\sum_{0\\leqslant k\\leqslant n,k\\equiv 2\\quad\\mod 5}{k}','Σ_{0≤k≤n,k≡2 (mod 5)}{k}'],
 ['\\frac\\quad{3}{2}+\\quad n','3/2+n'],
]){
 const a=E.parse(raw),b=E.parse(plain);assert.deepEqual(a,b);checked++;
 for(let n=0;n<22;n++){assert.equal(String(E.evaluate(a,n)),String(E.evaluate(b,n)));checked++;}
}
for(const [raw,span,hint] of [
 ['\\sum_{0\\leqslant k\\geqslant n}\\quad k','\\geqslant',/同じ向き/],
 ['Σ_{0 ⩽ k ⩾ n}　k','⩾',/同じ向き/],
 ['\\sum_{0 < = k < n}\\quad k','=',/添字変数/],
 ['Σ_{0 ≪ k ≤ n}\\quad k','≪',/読み取れない/],
 ['Σ_{0 ≤ k ≤ n ≤ m}　k','≤ n ≤',/必要/],
 ['\\sum_{\\substack{0\\leq i\\leq n\\\\0\\leq j\\leq i}}{a^j b^i}','0\\leq j',/添字変数/],
 ['\\sum\\quad\\limits_{k=0}^{n}{k}','\\limits',/の間/],
 ['\\quad\\displaystyle k','\\displaystyle',/先頭/],
 ['1\\quadrature 3','\\quadrature',/未対応/],
 ['1\\qquad 3','\\qquad',/未対応/],
 ['1+\\quad\\begin{aligned}3\\end{aligned}','\\begin',/未対応/],
 ['Σ_{k∈{0,2,…,n}}\\quad k','2',/連続する整数範囲/],
]){
 let at=raw.indexOf(span),token=span;
 if(span==='≤ n ≤'){at+=4;token='≤';}
 if(span==='0\\leq j')token='0';
 assert.throws(()=>E.parse(raw,null),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(raw,e).token===token,raw);
 checked++;
}
console.log('PASS '+checked+' TeX quad whitespace, exact nested/Unicode AST and unchanged optimized C++ bodies; negative raw-offset audit, no recompile.');
