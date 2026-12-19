'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),O=require(path.join(sigma,'optimize.js')),Q=require(path.join(sigma,'queries.js')),D=require(path.join(sigma,'code-output.js'));
const mod=998244353n,residue=n=>String((n%mod+mod)%mod);
let checked=0;

const simple=O.multivariate(E.parse('CONSTRUCTOR^2',null),['constructor']);
assert.equal(simple.length,1);assert.equal(Object.getPrototypeOf(simple[0].powers),Object.prototype);
assert.deepEqual(simple[0].powers,{constructor:2});assert.equal(JSON.stringify(simple[0].powers),'{"constructor":2}');
checked+=4;
const cases=[
 {id:'coordinate_square',source:'CONSTRUCTOR^2',columns:'CoNsTrUcToR',vars:['constructor'],
  qs:Array.from({length:36},(_,i)=>[i]),value:([x])=>x*x},
 {id:'binder_square',source:'SUM(CONSTRUCTOR^2 FoR Constructor In RANGE(N+1))',columns:'N',vars:['n'],
  qs:Array.from({length:30},(_,i)=>[i]),value:([n])=>n*(n+1n)*(2n*n+1n)/6n},
 {id:'coordinate_mixed',source:'CONSTRUCTOR^2 + RANGE*FOR + N',columns:'RANGE, n, FoR, Constructor',vars:['range','n','for','constructor'],
  qs:Array.from({length:36},(_,i)=>[i,2*i+1,3*i+2,4*i+3]),value:([a,n,b,x])=>x*x+a*b+n},
 {id:'binder_independent',source:'SUM(Y For Constructor In Range(N+1))',columns:'Y N',vars:['y','n'],
  qs:Array.from({length:30},(_,i)=>[i+1,i]),value:([y,n])=>y*(n+1n)},
];
if(E.strideClip)cases.push(
 {id:'stride_coordinate',source:'SUM(Constructor^2*k For K In RANGE(1,N+1,2) IF 0<=k<500)',columns:'Constructor N',vars:['constructor','n'],
  qs:Array.from({length:36},(_,i)=>[i,3*i]),value:([a,n])=>a*a*((n+1n)/2n)**2n}
);
const snippets=[],allExpected=[],main=[];
for(const {id,source,columns,vars,qs,value} of cases){
 const options={mode:'queries',variables:columns,queries:qs.map(row=>row.join(' ')).join('\n')},
  result=Q.run(source,options),want=qs.map(row=>value(row.map(BigInt)));
 assert.deepEqual(result.variables,vars);
 assert.deepEqual(result.values.map(row=>String(row.value)),want.map(String),source+' exact query');
 const output=D.queries(result,'auto','queries',false,id);
 snippets.push(output.code);allExpected.push(...want.map(residue));
 const arg=qs.map(row=>'{'+row.join(',')+'}').join(',');
 main.push('for (auto x : ::'+id+'(std::vector<'+output.symbols.query+'>{'+arg+'})) std::cout << x << "\\n";');
 checked+=qs.length+1;
}
const seq=Q.run(cases[1].source,{mode:'sequence',count:24,maxAttempts:8});
const exact=D.sequence(seq,'direct',false,'bound_coordinate_exact');
snippets.push(exact.code);
main.push('for(int n=0;n<24;++n) std::cout << ::bound_coordinate_exact(n).str() << "\\n";');
allExpected.push(...Array.from({length:24},(_,n)=>String(cases[1].value([BigInt(n)]))));

const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-symbolic-coordinates-'));
try{
 const file=path.join(tmp,'test.cpp'),exe=path.join(tmp,'test');
 fs.writeFileSync(file,snippets.join('\n')+'\nint main(){\n'+main.join('\n')+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe]);
 const got=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(got,allExpected);checked+=allExpected.length;
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' case-insensitive symbolic coordinate, binder, exact and generated C++17 comparisons.');
