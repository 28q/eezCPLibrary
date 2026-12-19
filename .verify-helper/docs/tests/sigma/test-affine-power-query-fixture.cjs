'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),F=load('sigma-query-fixture.js');
const p='affine-input-power-sum',ordinary='sum((a*i+b)^(e-1),i,-l,r)',names='a b e l r';
const check=(source,queries,variables=names)=>Q.run(source,{mode:'queries',queries,variables});
const fixture=(res,withMain=true,plan=res.choices[0])=>F.build(res,{plan,withMain});
const code=(result,name='affine_power')=>C.queries(result,'auto','queries',true,name).code;
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
let checked=0;
for(const s of [
 ordinary,
 String.raw`\[\displaystyle\sum\limits_{-l\leqslant i\leqslant r}\Bigl(a\cdot i+b\Bigr)^{e-1}\]`,
 String.raw`\sum_{i\in[-l,r]}{(a\cdot i+b)^{e-1}}`,
 String.raw`\sum_{i\in\{-l,\ldots,r\}}{(a\cdot i+b)^{e-1}}`,
 'sum((a*i+b)**(e-1) for i in range(-l,r+1))',
]){
 const r=check(s,'2 3 0 1 2\n2 3 1 1 2\n2 3 0 1 2\n2 3 2 1 2');
 A.equal(r.choices[0]?.id,p);A.deepEqual(r.ast,check(ordinary,'2 3 0 1 2').ast);
 A.deepEqual(r.values.map(x=>String(x.value)),['176/105','4','176/105','16']);
 A.ok(r.values.every(x=>!x.error));
 A.equal(clean(code(r)),clean(code(check(ordinary,'2 3 1 1 2'))));
 A.match(code(r),/affine power sum requires a nonnegative exponent/);
 for(const withMain of [false,true]){
  const f=fixture(r,withMain);
  A.equal(f.status,'unavailable');A.match(f.message,/生成 C\+\+ の対象外/);
  A.match(f.message,/1件目（べき和の指数は非負整数が必要です）.*3件目/);
  A.doesNotMatch(f.message,/[24]件目/);A.equal(f.output,undefined);checked+=5;
 }
 checked+=6;
}
const good=check(ordinary,'2 3 1 1 2\n2 3 2 1 2');
A.deepEqual(fixture(good),{status:'ready',input:'2\n2 3 1 1 2\n2 3 2 1 2\n',output:'4\n16\n'});
A.match(fixture(good,false).message,/main を付ける/);
const empty=check(ordinary.replace('i,-l,r','i,l,-r'),'2 3 0 1 2');
A.equal(fixture(empty).output,'0\n');
const tooLarge=check(ordinary.replace('^(e-1)','^(e+a)'),'2 3 1000000000000 1 2');
A.match(fixture(tooLarge).message,/1件目.*10¹²/);
const capped=check(ordinary,'2 3 66 3 8');
A.match(capped.values[0].error,/E≤64/);A.match(fixture(capped).message,/有効な厳密値/);
A.doesNotMatch(fixture(capped).message,/生成 C\+\+ の対象外/);checked+=7;
const mirrored=check(ordinary,'1 0 524290 100000000 100000000');
A.deepEqual(fixture(mirrored),{status:'ready',input:'1\n1 0 524290 100000000 100000000\n',output:'0\n'});checked++;
for(const [form,choice,ans] of [
 [ordinary+'+2','compose','386/105'],
 [ordinary.replace('e-1','e-1-0*i'),'rewrite-0-affine-input-power-sum','176/105'],
]){
 const r=check(form,'2 3 0 1 2');A.equal(r.choices[0]?.id,choice);A.equal(String(r.values[0].value),ans);
 A.match(fixture(r,false).message,/1件目.*指数は非負/);A.match(code(r),/requires a nonnegative exponent/);checked+=4;
}
const [short,long]=[1n,10n**12n];let seed=5731;
const rand=m=>BigInt((seed=(Math.imul(seed,1664525)+1013904223)>>>0)%m);
const S=[ordinary,String.raw`\sum_{-l\le i\le r}{(a\cdot i+b)^{e-1}}`,String.raw`\sum_{i\in[-l,r]}{(a\cdot i+b)^{e-1}}`];
const rows=Array.from({length:60},()=>[rand(10),rand(13),rand(10)+1n,rand(26),rand(24)]);
rows.push([0n,short,9n,long,long]);
function oracle([a,b,e,l,r]){if(!a)return (l+r+1n)*b**(e-1n);let z=0n;for(let i=-l;i<=r;i++)z+=(a*i+b)**(e-1n);return z;}
for(const form of S){
 const r=check(form,rows.map(row=>row.join(' ')).join('\n'));A.equal(r.choices[0]?.id,p);
 for(const [i,row] of rows.entries()){
  A.equal(String(r.values[i].value),String(oracle(row)));checked++;
 }
 A.equal(fixture(r).status,'ready');checked+=2;
}
for(const s of [
 'sum((a*i+b)^(e-1) for i in range(-l,r+1,2))',
 'Σ_{-l≤i≤r,i≡0(mod 2)}{(a*i+b)^(e-1)}',
 'sum((a*i+b)^(e+0*(1/i)),i,-l,r)',
]){
 const r=check(s,'2 3 2 1 2');A.ok(!r.choices.some(x=>x.id.includes(p)));checked++;
 if(s.includes('1/i'))A.match(r.values[0].error,/ゼロ除算/);
}
console.log('PASS',checked,'affine-power notation, differential values, copied-code parity and real generated-domain fixture checks');
