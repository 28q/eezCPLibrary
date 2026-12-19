'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js')),T=require(path.join(dir,'sigma-query-exact-tree.js'));
const M=998244353n,U=1000000000000n;
const A='prod(array(k),k,l,r)',P='prod((2-3*mod(k,2))^2/2,k,0,n)',W='prod((a-1)^(k^2+1),k,0,n)',S='sum(abs(k-l),k,l,r)';
const source=A+'+'+P+'+'+W+'+'+S;
const big=1000000000000n,array=Array(1816).fill(1n);
array[701]=-7n;array[702]=5n;array[710]=M;array[711]=-1n;array.fill(big,600,1702);
array[701]=-7n;array[702]=5n;array[710]=M;array[711]=-1n;
array[1702]=0n;array[1710]=-13n;array[1711]=19n;
const arrayText=array.join(' '),mod=x=>(x%M+M)%M;
const S2=n=>n*(n+1n)*(2n*n+1n)/6n;
function mpow(x,n){let y=1n;for(x=mod(x);n;n>>=1n,x=x*x%M)if(n&1n)y=y*x%M;return y;}
function oracle([a,n,l,r],modular){
 let block=1n;
 for(let k=l;k<=r;++k){block*=array[Number(k)];if(modular)block=mod(block);}
 const cycle=n%2n?1n:2n,e=S2(n)+n+1n;
 const power=modular?mpow(a-1n,e):a===2n?1n:a===1n?0n:a===0n?(e%2n?-1n:1n):(a-1n)**e;
 const w=r<l?0n:r-l,s=w*(w+1n)/2n;
 return modular?mod(block+cycle+power+s):block+cycle+power+s;
}
const summary=(r)=>r.values.map(x=>x.error??String(x.value));
const plain=(s,variables,rows)=>Q.run(s,{mode:'queries',variables,queries:rows.map(r=>r.join(' ')).join('\n'),array:arrayText});
const rows=[
 [2n,U,701n,702n], // negative exact factor, plus three optimized leaves
 [2n,U,703n,702n], // empty array interval and empty absolute sum
 [1n,U,701n,702n], // zero base, positive exponents
 [0n,U,701n,702n], // negative unit base preserves parity
 [2n,U-1n,710n,711n], // exactly nonzero factor, residue zero
 [2n,U,600n,1702n], // zero appears only after >40,000 bits if multiplied naïvely
 [2n,U,600n,1701n], // no zero; exact preview must stop at the bit cap
 [2n,0n,1710n,1711n],
 [2n,U,U,U-1n], // empty even though the endpoints exceed array length
 [2n,3n,0n,3n]
];
const expected=rows.map((r,i)=>i===6?null:String(oracle(r,false)));
const full=plain(source,'a n l r',rows);
assert.equal(full.choices[0].id,'compose');
for(const [i,x] of full.values.entries()){
 if(expected[i]===null)assert.match(x.error,/厳密な積が大きすぎます/);
 else assert.equal(x.error??String(x.value),expected[i]);
}
assert.equal(String(full.values[0].value),'-31');
assert.equal(String(full.values[1].value),'4');

const prefix=plain(A,'l r',[[701n,702n],[600n,1702n],[600n,1701n],[2000n,2001n],[2000n,1999n],[710n,710n]]);
assert.deepEqual(summary(prefix).map(s=>s.startsWith('厳密')?'large':s),['-35','0','large','配列の添字が範囲外です','1',String(M)]);
const legacy=plain('prod(array(k),k,n,m)','m n',[[702n,701n],[711n,710n],[702n,703n]]);
assert.deepEqual(summary(legacy),['-35',String(-M),'配列の区間は 0 ≤ n ≤ m < 配列長 が必要です']);
const projected=prefix.choices.find(p=>p.kind==='project'&&p.child.id==='product-prefix');
assert.ok(projected);
const evalProjected=T.compile([projected],{'product-prefix':T.arrayProduct(array.map(String))});
assert.equal(String(evalProjected({l:701,r:702})),'-35');
assert.equal(T.compile([{id:'product-prefix',op:'product',array:false}],{'product-prefix':T.arrayProduct(array)}),null);

const emptyNegative=plain('prod(array(k),k,l-1,r-1)','l r',[[601n,599n],[0n,701n]]);
assert.deepEqual(summary(emptyNegative),['1','配列の区間は 0 ≤ n ≤ m < 配列長 が必要です']);
const outOfBound=plain('prod(array(k),k,l,2*r)','l r',[[701n,U]]);
assert.match(outOfBound.values[0].error,/端点式/);
const staticLarge=plain('prod(array(k),k,600,1701)','n',[[0n]]);
assert.match(staticLarge.values[0].error,/厳密な積が大きすぎます/); // No ±512 fallback message for a fixed interval.
const staticZero=plain('prod(array(k),k,600,1702)','n',[[0n]]);
assert.equal(String(staticZero.values[0].value),'0');
const noExactDistinct=plain('distinct(l,r)','l r',[[701n,702n]]);
assert.match(noExactDistinct.values[0].error,/直接検算/);

const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-array-product-preview-'));
try{
 const binary=path.join(tmp,'array'),cpp=binary+'.cpp';
 fs.writeFileSync(cpp,C.generate(full,'auto'));
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',cpp,'-o',binary]);
 const input=array.length+'\n'+arrayText+'\n'+rows.length+'\n'+rows.map(r=>r.join(' ')).join('\n')+'\n';
 const actual=cp.execFileSync(binary,{input,encoding:'utf8',timeout:12000}).trim().split('\n');
 assert.deepEqual(actual,rows.map(r=>String(oracle(r,true))));
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('array exact preview: 10 mixed exact and 10 independent modular comparisons; projected, zero, bit budget and endpoint guards passed');
