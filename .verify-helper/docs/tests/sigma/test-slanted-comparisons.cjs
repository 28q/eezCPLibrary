'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const low='\\max\\{-d,b-r+|i-a|\\}',high='\\min\\{u,b+r-|i-a|\\}';
const assemble=(cmp,rev=false)=>{
 const a=rev?'h'+cmp+' i'+cmp+' -l':'-l'+cmp+' i'+cmp+' h';
 const b=rev?high+cmp+' j'+cmp+low:low+cmp+' j'+cmp+high;
 return '\\[\\sum_{'+a+'}{\\sum_{'+b+'}{1}}\\]';
};
const baseline=assemble('\\leq'),variants=[assemble('\\leqslant'),assemble('\\geqslant',true),assemble('⩽'),assemble('⩾',true)];
const plain=E.parse(baseline,null);
const cap=10n**12n,rows=[[2,1,3,6,4,5,7],[0,0,10,10,10,5,10]];
for(let i=0;i<79;i++)rows.push([i*37%11,i*17%13,i*23%15,i*31%13,i*19%13,i*41%15,i*47%13]);
const expected=rows.map(([a,b,d,h,l,r,u])=>{
 let count=0n;
 for(let x=-l;x<=h;x++)for(let y=-d;y<=u;y++)if(Math.abs(x-a)+Math.abs(y-b)<=r)count++;
 return String(count);
});
rows.push([0,0,cap,cap,cap,cap,cap]);expected.push(String(2n*cap*cap+2n*cap+1n));
const opts={mode:'queries',variables:'a b d h l r u',queries:rows.map(row=>row.join(' ')).join('\n')};
const first=Q.run(baseline,opts),sourceClean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const cpp=v=>sourceClean(D.queries(v,'auto','queries',true,'slanted_lattice').code);
let checked=0;
for(const source of variants){
 assert.deepEqual(E.parse(source,null),plain);
 const out=Q.run(source,opts);
 assert.deepEqual(out.ast,first.ast);
 assert.deepEqual(out.values.map(v=>String(v.value)),expected);
 assert.equal(out.choices[0].id,'piecewise-affine-polynomial');assert.ok(out.choices[0].proven);
 assert.equal(cpp(out),cpp(first));checked+=5+rows.length;
}
for(const [text,equiv] of [
 ['Π_{-3⩽k⩽n}{k+4}','Π_{-3≤k≤n}{k+4}'],
 ['\\sum_{n\\geqslant k>0}{k}','\\sum_{n\\ge k>0}{k}'],
 ['sum(k*k for k in range(-4,n+1) if 1\\leqslant k⩽n-2)','sum(k*k for k in range(-4,n+1) if 1<=k<=n-2)'],
 ['\\sum_{\\substack{-4\\leqslant k\\leqslant n\\\\ k\\equiv 2\\mod 5}}{k^2}','\\sum_{\\substack{-4\\le k\\le n\\\\ k\\equiv 2\\pmod{5}}}{k^2}'],
]){
 const a=E.parse(text),b=E.parse(equiv);assert.deepEqual(a,b);checked++;
 for(let n=0;n<21;n++){assert.equal(String(E.evaluate(a,n)),String(E.evaluate(b,n)));checked++;}
}
for(const [source,token,hint] of [
 ['\\sum_{0\\leqslant k\\geqslant n}{k}','\\geqslant',/同じ向き/],
 ['\\sum_{0⩽k⩾n}{k}','⩾',/同じ向き/],
 ['n\\leqslant 4','\\leqslant',/余分/],
 ['\\sum_{0\\leqslanted k\\le n}{k}','\\leqslanted',/未対応/],
 ['\\sum_{0\\lesssim k\\le n}{k}','\\lesssim',/未対応/],
 ['\\sum_{0≲k\\le n}{k}','≲',/読み取れない/],
 ['\\sum_{0\\not\\leqslant k\\le n}{k}','\\not',/未対応/],
 ['\\sum_{0\\leqslant k\\leqslant ｘ}{k}','ｘ',/未定義の変数/],
]){
 const at=source.indexOf(token);
 assert.throws(()=>E.parse(source),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(source,e).token===token,source);checked++;
}
console.log('PASS '+checked+' slanted inequality AST aliases, exact brute lattice/\u226415 and radius 10^12 values, and unchanged proven C++ source (not recompiled).');
