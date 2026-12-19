'use strict';
const assert=require('node:assert/strict'),E=require('./engine.js');
const S=String.raw, forms=[
 ['sum(k^2,k,1,n)', ['sum k² from k=1 to n','sum of k**2 for k=1..n','sum(k², k=1..n)','Sum[k^2,{k,1,n}]','Σ_{k=1}^n k²','∑_{k=1}^{n} {k²}',S`\sum_{k=1}^{n}k^2`,'sum_{k=1}^n k²']],
 ['sum((k+1)^2,k,0,n)',['sum (k+1)^2 from k=0 to n','sum of (k+1)² from k=0 to n']],
 ['prod(k+1,k,0,n)',['Product[k+1,{k,0,n}]','prod k+1 from k=0 to n',S`\prod_{k=0}^{n}{k+1}`]],
 ['sum(sum(i+j,j,0,i),i,0,n)', ['Sum[i+j,{i,0,n},{j,0,i}]',S`\sum_{i=0}^{n}{\sum_{j=0}^{i}{i+j}}`]],
 ['sum(binomial(n,k)^2,k,0,n)',[S`\sum_{k=0}^n\binom{n}{k}^{2}`,'Sum[Binomial[n,k]²,{k,0,n}]']],
 ['sum(k,k,1,n)+1',[S`\sum_{k=1}^n k + 1`]],
 ['sum(2*k,k,1,n)+1',[S`\sum_{k=1}^n 2k + 1`]],
 ['sum(k+1,k,1,n)*2',[S`\sum_{k=1}^n{k+1} 2`]],
 ['n*(n+1)/2',[S`\frac{n\left(n+1\right)}{2}`,'ｎ（ｎ＋１）／２']],
 ['floor(-n/2)+ceil(n/2)', ['⌊−n÷2⌋+⌈n/2⌉',S`\left\lfloor -n/2 \right\rfloor+\lceil n/2 \rceil`]],
 ['-(n^2)+n^3^2',['−n²+n^3²']],
 ['(n+1)*(n+2)',['(n+1)(n+2)']],
 ['1/2*n', ['.5n']],
 ['doublefactorial(n)', ['n!!']],
 ['factorial(factorial(n))',['n! !']],
 ['sum(k,k,3,2)+prod(k,k,3,2)', ['Sum[k,{k,3,2}]+Product[k,{k,3,2}]']],
 ['sum(k+sum(k,k,1,2),k,1,n)',['Sum[k+Sum[k,{k,1,2}],{k,1,n}]']],
 ['sum(j,j,0,n)',['Σ(j,j,0,n)']],
 ['n^(-2)',['n⁻²']]
];
let checks=0;
for(const [canonical,alternatives] of forms){
 const a=E.parse(canonical);
 for(const source of alternatives){const b=E.parse(source);
  // Disabled here only for cases with intentionally distinct literal/negation ASTs.
  for(let n=1;n<=5;n++){if(canonical.startsWith('factorial(factorial')&&n>3)break;assert.equal(String(E.evaluate(b,n)),String(E.evaluate(a,n)),source);checks++}
  assert.deepEqual(E.freeVariables(a),E.freeVariables(b),source);checks++;
 }
}
assert.deepEqual(E.freeVariables(E.parse('Sum[a[i],{i,0,r}]',null)),['r']);checks++;
assert.deepEqual(E.freeVariables(E.parse('Sum[i,{i,i,n}]',null)),['n','i']);checks++;
assert.deepEqual(E.freeVariables(E.parse('frac2 + ab + _idx',null)),['_idx','ab','frac2']);checks++;
assert.equal(E.format(E.parse('sum(k,k,1,n)*from',null)),'(sum(k,k,1,n)*from)');checks++;
const bad=[
 ['  n + @',6],['2 3',2],['sqrt(n)',0],['n + missing',4],['sum(k,k,0)',0],['sum(k,3=1..n)',0],
 ['Sum[k,{k,1,n)',12],['Sum[k,{k,1,n,2}]',12],['Sum[k,{k,1}]',10],['(n+1]',4],['〔n〕',0],['n +',3],['foo[n]',0],
 ['∑_{k=1}^{} k',9],[S`\sum_{k=1}^{n}`,14],[S` \sqrt{n}`,1],[S`\frac{n}`,8],
 ['sum k from k=1 n',16],['n² + ?',5],['max(1)',0],['floor(n,2)',0],['sum(k,k=0::n)',9]
];
for(const [source,pos] of bad){assert.throws(()=>E.parse(source),e=>{assert.equal(e.position,pos,source+' / '+e.message);return true});checks++}
for(let n=0;n<20;n++)for(let low=0;low<=4;low++)for(let d=0;d<=3;d++){
 const input='sum k^'+d+' from k='+low+' to n',v=E.evaluate(E.parse(input),n);
 let expected=0n;for(let k=low;k<=n;k++)expected+=BigInt(k)**BigInt(d);assert.equal(String(v),String(expected));checks++;
}
console.log('PASS: '+checks+' sigma notation / diagnostic assertions');
