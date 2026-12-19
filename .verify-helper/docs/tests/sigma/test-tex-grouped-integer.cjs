'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const cap=10n**12n,plain='1000000000000';
const full='1\\,000\\,000\\,000\\,000';
const fullwide='１＼，０００＼，０００＼，０００＼，０００';
const expression=upper=>'\\[\\displaystyle \\sum_{i=0}^{'+upper+'}{\\min\\{i\\bmod m,m-(i\\bmod m)\\}}\\]';
const opts={mode:'queries',queries:'1\n7\n10\n4999\n1000000000000'};
const normal=Q.run(expression(plain),opts);
const cp=x=>{let all=0n,tail=0n;for(let i=0n;i<x;i++){
 const v=i<x-i?i:x-i;all+=v;if(i<(cap+1n)%x)tail+=v;
}return String(all*((cap+1n)/x)+tail);};
const expected=[1n,7n,10n,4999n].map(cp).concat(String(cap*cap/4n));
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const code=v=>clean(D.queries(v,'auto','queries',true,'grouped_circle').code);
let checked=0;
for(const s of [full,fullwide]){
 const raw=expression(s),out=Q.run(raw,opts);
 assert.equal(out.source,raw);assert.deepEqual(out.ast,normal.ast);
 assert.equal(out.choices[0].id,'clipped-affine-residue-sum');assert.equal(out.choices[0].kind,'circle');
 assert.ok(out.choices[0].proven);assert.equal(code(out),code(normal));
 assert.deepEqual(out.values.map(v=>String(v.value)),expected);checked+=6+expected.length;
}
for(const [src,plain] of [
 ['1\\,234','1234'],['123\\,456\\,789','123456789'],
 ['-12\\,345','-12345'],['+7\\,000','+7000'],['０＼，００９','9'],
 ['2\\,n','2*n'],['n\\,m','n*m'],['a\\,\\lfloor n/3\\rfloor','a*floor(n/3)'],
 ['1\\,000\\,n','1000*n'],['1\\,000n','1000*n'],
 ['\\frac{n}{1\\,000}','n/1000'],
 ['\\max\\{1\\,000,001\\}','max(1000,1)'],
 ['Σ_{i∈{0,…,1\\,001}}{i}','sum(i,i,0,1001)'],
 ['2\\,000^3','2000^3'],
 ['1\\,000\\\\frac{1}{n}',null], // two literal backslashes are not a spacing alias
]){
 if(plain===null){assert.throws(()=>E.parse(src,null),SyntaxError);checked++;continue;}
 assert.deepEqual(E.parse(src,null),E.parse(plain,null),src);checked++;
}
for(const [raw,at,span,hint] of [
 ['1\\,00',3,'00',/3桁/],
 ['1\\,000\\,23',8,'23',/3桁/],
 ['1\\,000\\,12345',8,'12345',/3桁/],
 ['1.2\\,345',0,'1.2',/整数/],
 ['1234\\,567',0,'1234',/先頭/],
 ['1\\,000.5',6,'.5',/整数/],
 ['1\\, 000',4,'000',/演算子/],
 ['1 000',2,'000',/演算子/],
 ['1 000',2,'000',/演算子/],
 ['1,000',1,',',/余分/],
 ['1\\;000',3,'000',/演算子/],
 ['1\\,000\\quad 123',12,'123',/演算子/],
]){
 assert.throws(()=>E.parse(raw),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(raw,e).token===span,raw);checked++;
}
for(const tag of ['1\\,000','１＼，０００']){
 const raw='Σ_{0≤k≤n,k≡1\\pmod{'+tag+'}}{k}';
 assert.throws(()=>E.parse(raw),e=>e.position===raw.indexOf(tag)&&/1〜64/.test(e.message)&&Diag.locate(raw,e).token===tag,raw);checked++;
}
const out=Q.run(expression('1\\,000\\,000\\,000\\,001'),{mode:'queries',queries:'10'});
assert.ok(!out.choices.some(p=>p.id==='clipped-affine-residue-sum'));checked++;
assert.throws(()=>E.parse(' '.repeat(2996)+'1\\,000'),e=>e.position===3000&&/3,000/.test(e.message));checked++;
console.log('PASS '+checked+' explicit TeX integer grouping, validation/source spans, unchanged math spacing and circular C++ body; no recompile.');
