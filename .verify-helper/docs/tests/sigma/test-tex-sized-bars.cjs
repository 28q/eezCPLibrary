'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),Diag=load('sigma-diagnostics.js');
const nBig=10n**12n,fs=['big','Big','bigg','Bigg'];
const sum=(left,right)=>String.raw`\[\sum_{i=0}^{n}${left}i\bmod m-t${right}\]`;
const canonical=sum(String.raw`\left|`,String.raw`\right|`);
const abs=x=>x<0n?-x:x;
const brute=(n,m,t)=>{let a=0n;for(let i=0n;i<=n;i++)a+=abs(i%m-t);return a};
const period=(n,m,t)=>{const u=n+1n;return (u/m)*brute(m-1n,m,t)+brute(u%m-1n,m,t)};
const gen=(r,main)=>C.queries(r,'auto','queries',main,'sized_abs_residues').code.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
let assertions=0;
for(const style of fs) for(const gap of ['', ' ', '\t\n']) for(const bar of ['|','｜']) {
 const left='\\'+style+'l'+gap+bar,right='\\'+style+'r'+gap+bar,formula=sum(left,right);
 A.deepEqual(E.parse(formula,null),E.parse(canonical,null));assertions++;
 const nested=`2${left}${String.raw`\Biggl|n-2\Biggr|`}-1${right}`;
 A.deepEqual(E.parse(nested),E.parse('2*abs(abs(n-2)-1)'));assertions++;
 const comprehension=`sum(${left}i-3${right} for i in range(n+1))`;
 A.deepEqual(E.parse(comprehension),E.parse('sum(abs(i-3) for i in range(n+1))'));assertions++;
 for(let i=0n;i<6n;i++) { A.equal(String(E.evaluate(E.parse(nested),i)),String(2n*abs(abs(i-2n)-1n)));assertions++; }
}
A.deepEqual(E.parse(String.raw`\bigl| |n|+1\bigr|`),E.parse('abs(abs(n)+1)'));assertions++;
A.deepEqual(E.parse('＼Ｂｉｇｌ｜ｎ－２＼Ｂｉｇｒ｜'),E.parse('abs(n-2)'));assertions++;
for(const [source,at,span,hint] of [
 [String.raw`\[\bigl|n\Bigr|\]`,'\\Bigr|','\\Bigr|',/\\bigr\|/],
 [String.raw`\Bigl|n\right|`,'\\right|','\\right',/\\Bigr\|/],
 [String.raw`\left|n\bigr|`,'\\bigr|','\\bigr|',/\\right\|/],
 [String.raw`\biggl|n|`,'|','|',/\\biggr\|/],
 [String.raw`\bigl|n\rvert`,'\\rvert','\\rvert',/\\bigr\|/],
 [String.raw`\bigr|n`,'\\bigr|','\\bigr|',/数・変数/],
 [String.raw`\bigl||n||`,'\\bigl','\\bigl',/区切りの直前/],
 [String.raw`\big|n|`,'\\big|','\\big|',/向き/],
 [String.raw`\bigl|\bigr|`,'\\bigr|','\\bigr|',/数・変数/],
 [String.raw`\[\Biggl| n`+'\n'+String.raw`＋ｘ\Biggr|\]`,'ｘ','ｘ',/未定義の変数/],
 ['＼Ｂｉｇｌ｜ｎ＼ｂｉｇｒ\n｜','＼ｂｉｇｒ','＼ｂｉｇｒ\n｜',/\\Bigr\|/],
 [String.raw`\bigl|n`,'','',/\\bigr\|/],
 [String.raw`|n|\bigl|n\bigr|`,'\\bigl|','\\bigl|',/\*/],
]){
 A.throws(()=>E.parse(source),e=>e instanceof SyntaxError&&e.position===source.lastIndexOf(at)&&hint.test(e.message)&&Diag.locate(source,e)?.token===span,source);assertions++;
}
let seed=713;
const next=m=>BigInt((seed=(Math.imul(seed,1664525)+1013904223)>>>0)%m);
const rows=[[12n,5n,2n],[nBig,10n,4n],[nBig,997n,98n],[0n,1n,0n],...Array.from({length:90},()=>{const m=next(30)+1n;return [next(190),m,next(Number(m)+1)]})];
const opts={mode:'queries',variables:'n m t',queries:rows.map(row=>row.join(' ')).join('\n')};
const normalized=Q.run(canonical,opts),want=rows.map(row=>String(row[0]<200n?brute(...row):period(...row)));
for(const style of fs){
 const sized=Q.run(sum('\\'+style+'l|','\\'+style+'r|'),opts);
 A.deepEqual(sized.ast,normalized.ast);A.equal(sized.choices[0]?.id,'clipped-affine-residue-sum');
 A.ok(sized.choices[0].proven); A.deepEqual(sized.values.map(x=>String(x.value)),want);
 for(const main of [false,true])A.equal(gen(sized,main),gen(normalized,main));
 assertions+=rows.length+5;
}
console.log('PASS',assertions,'sized absolute bars, exact residue oracles, raw diagnostic spans and byte-identical optimized C++ bodies');
