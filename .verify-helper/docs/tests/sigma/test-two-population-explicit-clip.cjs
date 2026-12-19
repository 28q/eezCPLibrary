'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js'));
const V=require(path.join(dir,'sigma-vandermonde.js')).partial;
const cap=10n**12n,p=998244353n;
const base='sum(C(a,j)*C(b,k-j),j,l,r)';
const expr=(lower,upper,body='\\dbinom{a}{j}\\tbinom{b}{k-j}')=>
 '\\[\\displaystyle \\sum_{'+lower+'\\leqslant j\\leqslant '+upper+'}{'+body+'}\\]';
const full=expr('\\max\\{l,\\max\\{0,k-b\\}\\}','\\min\\{r,\\min\\{a,k\\}\\}');
const variants=[
 full,
 expr('\\max\\{l,k-b\\}','\\min\\{r,a\\}'),
 expr('\\max\\{\\max\\{k-b,l\\},0\\}','\\min\\{k,\\min\\{a,r\\}\\}', '\\tbinom{b}{k-j}\\dbinom{a}{j}'),
 'Σ_{j∈[max(0,l),min(k,r)]}{C(a,j)*C(b,k-j)}',
 expr('l','\\min\\{a,r\\}'),
 expr('\\max\\{l,0\\}','r'),
];
const match=(text,params={})=>V.match(Q.bind(text,params,true));
const rows=[[5n,6n,4n,1n,2n],[0n,0n,0n,0n,0n],[7n,8n,4n,5n,1n]];
for(let i=0;i<89;i++)rows.push([BigInt(i%11),BigInt(i*3%13),BigInt(i*7%19),BigInt(i*13%16),BigInt(i*11%18)]);
const choose=(n,k)=>{if(k<0n||k>n)return 0n;let c=1n;for(let i=1n;i<=k;i++)c=c*(n-i+1n)/i;return c;};
function brute(a,b,k,l,r){let s=0n;for(let j=l;j<=r;j++)s+=choose(a,j)*choose(b,k-j);return s;}
const expected=rows.map(x=>String(brute(...x)));
rows.push([cap,cap,1n,0n,1n],[cap,cap,4n,2n,2n],[p,p+2n,2n,0n,2n]);
expected.push(String(2n*cap),String(choose(cap,2n)**2n),String(choose(2n*p+2n,2n)));
const vars='a b k l r',opts={mode:'queries',variables:vars,queries:rows.map(r=>r.join(' ')).join('\n')};
const baseline=Q.run(base,opts),normalPlan=match(base);
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const cpp=o=>clean(D.queries(o,'auto','queries',true,'clipped_population').code);
let checked=0;
for(const text of variants){
 const out=Q.run(text,opts),plan=match(text);
 assert.deepEqual(plan,normalPlan);assert.equal(out.source,text);
 assert.equal(out.choices[0].id,V.ID);assert.equal(out.choices[0].proven,true);checked+=4;
 assert.deepEqual(out.values.map(v=>String(v.value)),expected);assert.equal(cpp(out),cpp(baseline));checked+=rows.length+1;
 for(let i=0;i<34;i++){
  const args=rows[i].map(E.q),env=Object.fromEntries(vars.split(' ').map((x,j)=>[x,args[j]]));
  assert.equal(String(E.evaluate(E.parse(text,null),0,{steps:0},env)),expected[i]);checked++;
 }
}
const testSame=(raw,clipped,env,fail)=>{
 const r=match(raw),c=match(clipped);assert.deepEqual(c,r);assert.ok(c);
 for(const p of [r,c])assert.throws(()=>V.evalAt(p,env),fail);
 checked+=4;
};
testSame('sum(C(a,j)*C(b,k-j),j,l+1,r)',expr('\\max\\{l+1,k-b\\}','\\min\\{r,a\\}'),
 {a:1,b:1,k:1,l:cap,r:cap},/10¹²/);
testSame('sum(C(a,j)*C(b,k-j),j,l,r+1)',expr('\\max\\{l,0\\}','\\min\\{r+1,k\\}'),
 {a:1,b:1,k:1,l:0,r:cap},/10¹²/);
testSame('sum(C(a+1,j)*C(b,k-j),j,l,r)',expr('\\max\\{l,k-b\\}','\\min\\{r,a+1\\}',
 '\\binom{a+1}{j}\\binom{b}{k-j}'),{a:cap,b:1,k:0,l:0,r:0},/10¹²/);
testSame('sum(C(a-1,j)*C(b,k-j),j,l,r)',expr('\\max\\{l,k-b\\}','\\min\\{r,k\\}',
 '\\binom{a-1}{j}\\binom{b}{k-j}'),{a:0,b:2,k:1,l:0,r:2},/非負/);
assert.equal(match(full,{l:new E.Q(1,2)}),null);checked++;
assert.throws(()=>Q.run(full,{mode:'queries',variables:vars,queries:'1 1 0 -1 2'}),/非負整数/);checked++;
for(const t of [
 expr('\\min\\{l,k-b\\}','r'),expr('l','\\max\\{r,a\\}'),
 expr('\\max\\{l,a\\}','r'),expr('\\max\\{0,a\\}','r'),
 expr('l','\\min\\{r,k-b\\}'),expr('l','\\min\\{0,k\\}'),
 expr('\\max\\{l,k-b+1\\}','r'),expr('l','\\min\\{r,a-1\\}'),
 expr('\\max\\{l,\\max\\{0,0\\}\\}','r'),expr('l','\\min\\{r,\\min\\{a,a\\}\\}'),
 expr('\\max\\{0,k-b\\}','\\min\\{a,k\\}'),
 expr('\\max\\{l/2,0\\}','r'),expr('\\max\\{l+j,0\\}','r'),
 expr('\\max\\{l,l+1\\}','r'),
 expr('\\max\\{l,k-b\\}','\\min\\{r,a\\}','\\dbinom{a}{j}\\tbinom{b}{k+j}'),
]){
 assert.equal(match(t),null,t);checked++;
}
console.log('PASS '+checked+' clipped two-population exact/AST oracle checks; original affine/domain guards and generated C++ body untouched.');
