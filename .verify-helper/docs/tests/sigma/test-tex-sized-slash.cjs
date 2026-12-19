'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const S=require(path.join(dir,'sigma-power-product.js')).reciprocal;
const cap=10n**12n,p=998244353n;
const two='sum(c/((a*i+b)*(a*(i+1)+b)),i,-l,r)';
const denom='(a i+b)\\bigl(a(i+1)+b\\bigr)';
const body=slash=>'c'+slash+'\\Biggl('+denom+'\\Biggr)';
const visual=(slash,script='_{i=-l}^r')=>'\\[\\displaystyle \\sum\\limits'+script+'{'+body(slash)+'}\\]';
const opts={mode:'queries',variables:'a b c l r',queries:'1 3 2 1 4\n1 1 1 0 1000000000000\n0 3 2 1 4'};
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const output=x=>clean(D.queries(x,'auto','queries',true,'styled_reciprocal').code);
const normal=Q.run(two,opts),values=['3/4',(cap+1n)+'/'+(cap+2n),'4/3'];
// Directly multiply the affine factors, without using the optimizer identity.
function brute(a,b,c,L,R,first=0,step=1,h=2){
 let sum=new E.Q(0);
 for(let k=L;k<=R;k++){
  let denom=1n;
  for(let t=0;t<h;t++)denom*=BigInt(a*(k+first+step*t)+b);
  if(denom===0n)return null;
  sum=sum.add(new E.Q(c,denom));
 }
 return String(sum);
}
let checked=0;
for(const slash of ['\\big/','\\Big /','\\bigg/','\\Bigg　／','/']){
 for(const header of ['_{i=-l}^r','_{i\\in\\{-l,\\dots,r\\}}']){
  const raw=visual(slash,header),out=Q.run(raw,opts);
  assert.deepEqual(out.ast,normal.ast);assert.equal(out.source,raw);
  assert.equal(out.choices[0].id,S.ID);assert.ok(out.choices[0].proven);
  assert.deepEqual(out.values.map(r=>String(r.value)),values);assert.equal(output(out),output(normal));
  checked+=8;
 }
}
for(const frac of ['frac','dfrac','tfrac']){
 const raw='\\sum_{i=-l}^{r}\\'+frac+'{c}{'+denom+'}',out=Q.run(raw,opts);
 assert.deepEqual(out.ast,normal.ast);assert.deepEqual(out.values.map(r=>String(r.value)),values);
 assert.equal(output(out),output(normal));checked+=5;
}
const three='\\sum_{i=-l}^{r}\\dfrac{c}{(a i+b)(a(i+3)+b)(a(i+6)+b)}';
for(let j=0;j<68;j++){
 let env={a:j%8,b:120+j%9,c:j%6,l:j%5,r:j%13};
 const target=brute(env.a,env.b,env.c,-env.l,env.r,0,3,3);
 const standard=S.match(E.parse(three,null));assert.equal(standard.h,3);assert.equal(standard.step,3n);
 assert.equal(String(S.evalAt(standard,env)),target);checked+=3;
}
for(const raw of [
 'sum(c/((a*i+b)*(a*(i+33)+b)),i,-l,r)',
 'sum(c/((a*i+b)*(a*(i+t)+b)),i,-l,r)',
 'sum(c/((a*i+b)*(a*(i+2)+b)*(a*(i+5)+b)),i,-l,r)',
 'sum(c/((a*i+b)*(a*i+b)),i,-l,r)',
 'sum((c+i)/((a*i+b)*(a*(i+1)+b)),i,-l,r)',
 'sum(c/((a*i+b)*(a*(i+1)+b)),i,-l,r+i)',
]){
 assert.equal(S.match(E.parse(raw,null)),null,raw);checked++;
}
const pole=S.match(E.parse(two,null));
assert.throws(()=>S.evalAt(pole,{a:1,b:1,c:0,l:2,r:3}),/元の和の分母が0/);
assert.equal(String(S.evalAt(pole,{a:1,b:p,c:1,l:0,r:0})),'1/'+String(p*(p+1n)));
assert.match(output(normal),/retained denominator needs additional cancellation modulo/);checked+=3;
for(const [raw,token,hint] of [
 [visual('\\bigl/'),'\\bigl',/l・r のない/],
 [visual('\\bigr/'),'\\bigr',/l・r のない/],
 [visual('\\big//'),'\\big',/区切りの直前/],
 ['\\big/2','/',/必要/],
 ['\\sum\\limits_i^r\\frac{c}{(a i+b)(a(i+1)+b)}','_i',/間に指定/],
 ['\\sum_i^r\\frac{c}{(a i+b)(a(i+1)+b)}','_i',/添字/],
 ['\\sum_{i=-l}^r{c\\big/((a i+b)(a(i+1)+b)}','}',/必要/,'last'],
 ['\\sum_{i=-l}^r\\dfrac{c}{(ai+b)(a(i+1)+b)}','ai',/未定義/],
 ['\\sum_{i=-l}^r\\frac{c}{(a i+b)(a(i+1)+x)}','x',/未定義/],
]){
 const at=token.startsWith('\\big')?raw.indexOf(token+'/'):raw.lastIndexOf(token);
 assert.throws(()=>E.parse(raw,['a','b','c','l','r']),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(raw,e).token===token,raw);checked++;
}
assert.deepEqual(E.parse('n\\big/2m',null),E.parse('n/2m',null));++checked;
assert.deepEqual(E.parse('n//2'),E.parse('floor(n/2)'));++checked;
console.log('PASS '+checked+' reciprocal TeX paste/shift/denominator audits, raw offsets and unchanged C++ body; no recompile.');
