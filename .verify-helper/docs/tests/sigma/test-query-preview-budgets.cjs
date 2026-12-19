'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const M=998244353n, normal=x=>(x%M+M)%M;
function mpow(a,n){let x=1n;for(a=normal(a);n;n>>=1n,a=a*a%M)if(n&1n)x=x*a%M;return x;}
function run(source,queries='0'){return Q.run(source,{mode:'queries',queries});}
const h=k=>'prod((1/2)^i,i,'+k+','+k+')';
const near=run(h(19999)+'*'+h(20000));
assert.equal(near.values[0].value.a,1n);
assert.equal(near.values[0].value.b,1n<<39999n);
const denom=run('sum(k^4,k,0,1000)/998244353');
assert.equal(denom.values[0].error,null);
assert.equal(denom.values[0].value.b%M,0n);
assert.equal(denom.values[0].value.a,200500333333300n);
const signs=run('sum(2^k,k,0,n-2)+sum(k^2,k,0,n)','0\n1');
assert.deepEqual(signs.values.map(x=>x.error??String(x.value)),['0','1']); // still allow small signed-domain direct fallback.
const tooLarge=s=>{const v=run(s).values[0];assert.equal(v.value,null);assert.match(v.error,/大きすぎます/);return v.error;};
assert.match(tooLarge(h(25000)+'*'+h(25000)),/分子・分母/);
assert.match(tooLarge(Array(12).fill(h(25000)).join('*')),/分子・分母/);
assert.match(tooLarge('prod(2^k,k,25000,25000)*prod(2^k,k,25000,25000)'),/40,000 bit/);
assert.match(tooLarge('prod(2^k,k,0,2000)+1'),/生成C\+\+/);
assert.match(tooLarge('prod(2,k,0,50000)+1'),/生成C\+\+/);
const cases=[
 ['sum(k^4,k,0,1000)',200500333333300n,'200500333333300'],
 ['sum(abs(k-1000),k,600,1600)',260500n,'260500'],
 ['prod((-1)^k,k,1000,1200)',1n,'1'],
 ['prod(1-2*mod(k,2),k,1000,1201)',M-1n,'-1'],
 ['prod(2^k,k,0,2000)+1',normal(mpow(2n,2001000n)+1n),null],
 ['prod(2,k,0,50000)+1',normal(mpow(2n,50001n)+1n),null],
 [h(25000)+'*'+h(25000),mpow((M+1n)/2n,50000n),null]
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-query-preview-budgets-'));
try{
 for(const [i,[source,expected,exact]] of cases.entries()){
  const preview=run(source),v=preview.values[0];
  if(exact!==null)assert.equal(v.error??String(v.value),exact,source);
  else {assert.equal(v.value,null);assert.match(v.error,/大きすぎます/);}
  const cpp=path.join(tmp,'budget'+i+'.cpp'),bin=path.join(tmp,'budget'+i);
  fs.writeFileSync(cpp,C.generate(preview,'auto'));
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',cpp,'-o',bin]);
  const residue=cp.execFileSync(bin,{input:'1\n0\n',encoding:'utf8',timeout:10000}).trim();
  assert.equal(residue,String(normal(expected)),source+' generated C++');
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('exact query preview budgets: valid fixed endpoints, 40,000-bit boundaries, domain fallback, denominator and compiled residue checks passed');
