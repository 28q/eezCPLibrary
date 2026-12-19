'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),D=require(path.join(sigma,'code-output.js'));
let checked=0;
const rows=Array.from({length:24},(_,n)=>n).join('\n'),u=n=>BigInt(n);
const tests=[
 ['a^2*(n+1)','a=-3',n=>String(9n*(u(n)+1n))],
 ['(n+1)/a','a=1/2',n=>String(2n*(u(n)+1n))],
 ['(-n)^2','',n=>String(u(n)**2n)],
 ['-n^2','',n=>String(-(u(n)**2n))],
 ['(-n)^3','',n=>String(-(u(n)**3n))],
 ['(n+1)^a','a=-2',n=>String(new E.Q(1n,(u(n)+1n)**2n))],
 ['b^2/(a*(n+1))','a=-2/3, b=-4/7',n=>String(new E.Q(-24n,49n*(u(n)+1n)))],
 ['floor(a/(n+1))','a=-3/2',n=>n===0?'-2':'-1'],
 ['min(n,a)+max(0,b)','a=3/2, b=-1/2',n=>n<2?String(n):'3/2'],
 ['binomial(a,n)','a=-3',n=>String((n%2?-1n:1n)*(u(n)+1n)*(u(n)+2n)/2n)],
 ['sum(a^2*(k+1) for k in range(1,n+1,2))','a=-3',n=>{const j=u(n+1)/2n;return String(9n*j*(j+1n));}],
 ['sum((k+1)/a for k in range(1,n+1,2))','a=1/2',n=>{const j=u(n+1)/2n;return String(2n*j*(j+1n));}],
];
if(E.strideClip)tests.push(
 ['sum(a^2*(k+1) for k in range(1,n+1,2) if 0<=k<20)','a=-3',n=>{const j=u(Math.min(n,19)+1)/2n;return String(9n*j*(j+1n));}],
 ['sum((k+1)/a for k in range(1,n+1,2) if 0<=k<20)','a=1/2',n=>{const j=u(Math.min(n,19)+1)/2n;return String(2n*j*(j+1n));}],
);
const exact=[];
for(const [i,[source,parameters,want]] of tests.entries()){
 const queries=Q.run(source,{mode:'queries',queries:rows,parameters}),seq=Q.run(source,{mode:'sequence',count:24,parameters,maxAttempts:8}),
  reparsed=E.parse(E.format(queries.ast)),targets=Array.from({length:24},(_,n)=>want(n));
 assert.deepEqual(queries.values.map(v=>String(v.value)),targets,source+' queries');
 assert.deepEqual(seq.seq.map(String),targets,source+' sequence');
 assert.deepEqual(targets.map((_,n)=>String(E.evaluate(reparsed,n))),targets,source+' roundtrip');
 checked+=3*targets.length;
 if([0,1,2,7,9,10,11,12,13].includes(i))exact.push({i,seq,want});
}
const positive={type:'num',value:E.q(2)};
assert.equal(E.format(positive),'2');++checked;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-roundtrip-'));
try{
 const file=path.join(tmp,'test.cpp'),exe=path.join(tmp,'test');
 const sources=exact.map(({i,seq})=>D.sequence(seq,'direct',false,'roundtrip_'+i).code);
 sources.push(D.sequence(exact[0].seq,'fast-nth',false,'modular_nth').code);
 const lines=exact.map(({i})=>'std::cout << roundtrip_'+i+'(n).str() << "\\n";').join('\n');
 fs.writeFileSync(file,sources.join('\n')+'\nint main(){for(int n=0;n<24;++n){'+lines+'std::cout << modular_nth(n) << "\\n";}}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe]);
 const out=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 for(let n=0,k=0;n<24;n++){
  for(const {i,want} of exact)assert.equal(out[k++],want(n),'exact C++ '+i+' @'+n);
  assert.equal(out[k++],tests[0][2](n),'modular C++ @'+n);
  checked+=exact.length+1;
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' exact-query/sequence round-trip and generated C++17 comparisons.');
