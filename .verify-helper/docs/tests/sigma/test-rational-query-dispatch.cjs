'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const RQ=require(path.join(dir,'sigma-rational-query.js'));
const id='adaptive-rational-query',P=998244353n,U=1000000000000n;
const mod=x=>(x%P+P)%P;
const conv='sum(fibonacci(2*k+1)*lucas(3*(n-k)+2),k,0,n)';
const renamed='sum(fibonacci(2*k+b)*lucas(3*(x-k)+2),k,0,x)';
const bases=[3n,17n,84n,387n],prefix=bases.slice();
// The independently calculated denominator is 1-7x+12x^2-x^3-x^4.
// Use recurrence and companion-matrix oracles rather than the emitted Bostan–Mori.
function prefixOracle(n){
 for(let i=prefix.length;i<=n;++i)prefix[i]=mod(7n*prefix[i-1]-12n*prefix[i-2]+prefix[i-3]+prefix[i-4]);
 return prefix[n];
}
function mul(a,b){return a.map(row=>b[0].map((_,j)=>row.reduce((s,x,i)=>mod(s+x*b[i][j]),0n)));}
const memo=new Map();
function oracle(n){
 if(n<=2500n)return prefixOracle(Number(n));
 if(memo.has(n))return memo.get(n);
 let a=[[7n,-12n,1n,1n],[1n,0n,0n,0n],[0n,1n,0n,0n],[0n,0n,1n,0n]],v=[[387n],[84n],[17n],[3n]];
 for(let e=n-3n;e;e>>=1n,a=mul(a,a))if(e&1n)v=mul(a,v);
 memo.set(n,v[0][0]);return v[0][0];
}
const analysis=Q.run(renamed,{mode:'queries',variables:'x',parameters:'b=1',queries:'5\n0\n1000000000000'});
assert.equal(analysis.choices[0].id,id);
assert.equal(analysis.choices[0].proven,true);
assert.equal(analysis.choices[0].degree,4);
assert.deepEqual(analysis.choices.map(x=>x.id),[id,'sequence-expression']);
assert.equal(String(analysis.values[0].value),'7504');
assert.equal(String(analysis.values[1].value),'3');
assert.match(analysis.values[2].error,/直接検算/);
assert.equal(RQ.match({kind:'lookup',variable:'n',sequence:{kind:'rational',P:[E.q(1)],Q:[E.q(1),E.q(1)]}}),null);
assert.equal(RQ.match({kind:'lookup',variable:'n',sequence:{kind:'rational',proven:true,start:1,P:[E.q(1)],Q:[E.q(1),E.q(1)]}}),null);
const degenerate=RQ.match({kind:'lookup',variable:'n',sequence:{kind:'rational',proven:true,P:[E.q(3)],Q:[E.q(1),E.q(P)]}});
assert.equal(degenerate.degree,0);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-rational-queries-'));
let count=0;
function compile(name,code){
 const source=path.join(tmp,name+'.cpp'),exe=path.join(tmp,name);fs.writeFileSync(source,code);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe]);
 return exe;
}
function send(exe,indices){
 return cp.spawnSync(exe,{input:indices.length+'\n'+indices.join('\n')+'\n',encoding:'utf8',timeout:20000});
}
try{
 const code=C.generate(analysis,'auto');
 assert.match(code,/sigma_rq_nth/);
 assert.match(code,/sigma_rq_dense/);
 assert.doesNotMatch(code,/undefined field operations/);
 // Add markers only to the test binary: the exported code is silent.
 const instrumented=code.replace('if(qs.size()==1){','if(qs.size()==1){std::cerr<<"single\\n";')
    .replace('return sigma_rq_dense::coefficients(static_cast<int>(end));','std::cerr<<"dense "<<end<<"\\n";return sigma_rq_dense::coefficients(static_cast<int>(end));')
    .replace('mint coefficient(u64 n){','mint coefficient(u64 n){std::cerr<<"nth "<<n<<"\\n";')
    .replace('mint sigma_rq_advance(const mint* history,int cursor){','mint sigma_rq_advance(const mint* history,int cursor){std::cerr<<"roll\\n";');
 const exe=compile('adaptive',instrumented);
 const dense=Array.from({length:1550},(_,i)=>BigInt(1499-i%1500));
 const sparse=[U,0n,100n,5n,U-1n,5n,31n,0n,27n,U,1000000000n,12n,2277n,9999n];
 const belowPrefix=[1400000n,10n,1400000n,1500000n,1400000n];
 const ordered=[0n,30n,30n,40n,63n,64n];
 const mixed=[U,...Array.from({length:4000},(_,i)=>BigInt(i)),U-1n,U,100n];
 for(const [rows,expect] of [[dense,['dense 1499']], [sparse,null],[belowPrefix,null],[ordered,['dense 64']],[mixed,['dense 3999','nth '+(U-1n),'nth '+U]]]){
  const run=send(exe,rows);
  assert.equal(run.status,0,run.stderr);
  const paths=run.stderr.trim().split('\n');
  if(expect)assert.deepEqual(paths,expect);else {
   assert(paths.some(t=>t.startsWith('nth ')));
   assert.equal(new Set(paths).size,paths.length);
  }
  assert.deepEqual(run.stdout.trim().split('\n'),rows.map(oracle).map(String));
  count+=rows.length;
 }
 assert.equal(send(exe,[]).stdout,'');
 for(const n of [0n,37n,U]){
  const one=send(exe,[n]);
  assert.equal(one.status,0,one.stderr);
  assert.equal(one.stderr.trim(),'single\nnth '+n);
  assert.equal(one.stdout.trim(),String(oracle(n)));
 }
 for(const n of [-1n,U+1n]){
  const one=send(exe,[n]);
  assert.equal(one.status,1);
  assert.match(one.stderr,/coordinates must be in/);
 }
 // Windows at the threshold and at the inclusive 10^12 boundary. A gap
 // must discard the old window, and repeated/unsorted input must not add seeds.
 const threshold=1n<<21n;
 const first=Array.from({length:9},(_,i)=>threshold+BigInt(i));
 const last=Array.from({length:11},(_,i)=>U-10n+BigInt(i));
 const around=[...last.slice().reverse(),threshold-1n,...first.slice().reverse(),last[3],first[2],U];
 const crossed=send(exe,around);
 assert.equal(crossed.status,0,crossed.stderr);
 const runPaths=crossed.stderr.trim().split('\n');
 assert.deepEqual(runPaths.filter(x=>x.startsWith('nth ')),
  [threshold-1n,...first.slice(0,4),...last.slice(0,4)].map(n=>'nth '+n));
 assert.equal(runPaths.filter(x=>x==='roll').length,12);
 assert.deepEqual(crossed.stdout.trim().split('\n'),around.map(oracle).map(String));
 count+=around.length;
 const large=60000, start=U-BigInt(large-1), rolling=Array.from({length:4},(_,i)=>oracle(start+BigInt(i)));
 for(let i=4;i<large;++i)rolling.push(mod(7n*rolling[i-1]-12n*rolling[i-2]+rolling[i-3]+rolling[i-4]));
 const consecutive=send(exe,Array.from({length:large},(_,i)=>U-BigInt(i)));
 assert.equal(consecutive.status,0,consecutive.stderr.slice(0,300));
 assert.deepEqual(consecutive.stdout.trim().split('\n'),rolling.reverse().map(String));
 assert.equal(consecutive.stderr.match(/nth /g).length,4);
 count+=large;
 const over=send(exe,Array.from({length:60000},(_,i)=>U-2n*BigInt(i)));
 assert.equal(over.status,1);
 assert.equal(over.stdout,'');
 assert.match(over.stderr,/120000000 outside the selected prefix; split the query batch/);
 // Nonmonic and improper GF: (2+11 x^31)/(2-6 x^3). Its index classes
 // are known geometric sequences; this independently tests sparse lag 3.
 const oddPlan=RQ.match({kind:'lookup',variable:'x',sequence:{kind:'rational',proven:true,
  P:Array.from({length:32},(_,i)=>E.q(i===0?2:i===31?11:0)),Q:[2,0,0,-6].map(E.q)}});
 assert.equal(oddPlan.degree,3);
 assert.equal(oddPlan.taps,1);
 const odd=compile('sparse_lag',C.generate({source:'nonmonic improper rational',variables:['x'],choices:[oddPlan]},'auto'));
 function power3(e){let r=1n,b=3n;for(;e;e>>=1n,b=b*b%P)if(e&1n)r=r*b%P;return r;}
 function oddOracle(n){return mod((n%3n===0n?power3(n/3n):0n)+(n>=31n&&(n-31n)%3n===0n?11n*((P+1n)/2n)*power3((n-31n)/3n):0n));}
 const oddRows=[0n,30n,31n,32n,34n,...last,last[4],...first];
 const oddGot=send(odd,oddRows);
 assert.equal(oddGot.status,0,oddGot.stderr);
 assert.deepEqual(oddGot.stdout.trim().split('\n'),oddRows.map(oddOracle).map(String));
 count+=oddRows.length;
 const denseOnly=compile('dense_explicit',C.generate(analysis,'sequence-expression'));
 const old=send(denseOnly,[U]);assert.equal(old.status,1);assert.match(old.stderr,/precomputation.*2\^21|prefix/);
 const small=send(denseOnly,[1n,3n,1n]);assert.deepEqual(small.stdout.trim().split('\n'),[1n,3n,1n].map(oracle).map(String));
 const grid=compile('grid',C.generate(analysis,'auto','grid'));
 const table=cp.execFileSync(grid,{input:'7\n',encoding:'utf8'}).trim().split('\n');
 assert.deepEqual(table,Array.from({length:8},(_,i)=>i+' '+prefixOracle(i)));
 const rank0=compile('finite',C.generate({source:'rational reduction',variables:['n'],choices:[degenerate]},'auto'));
 const r0=send(rank0,[U,0n,1n,0n]);
 assert.deepEqual(r0.stdout.trim().split('\n'),['0','3','0','3']);
 const p1=Q.run('sum(0^k*3^(n-k),k,0,n)',{mode:'queries',queries:'1\n2\n1000000000000'});
 assert.equal(p1.choices[0].degree,1);
 const rank1=compile('geometric',C.generate(p1,'auto'));
 let a=3n,e=U,pow3=1n;for(;e;e>>=1n,a=a*a%P)if(e&1n)pow3=pow3*a%P;
 assert.deepEqual(send(rank1,[U,0n,2n]).stdout.trim().split('\n'),[String(pow3),'1','9']);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('adaptive rational query: '+count+' ordered oracle comparisons; dense, sparse, far clusters, budget, finite/geometric and grid dispatch checked');
