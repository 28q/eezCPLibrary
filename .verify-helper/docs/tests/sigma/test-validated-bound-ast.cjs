'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),D=require(path.join(sigma,'code-output.js'));
let checked=0;
const M=998244353,mod=x=>String((x%M+M)%M),rows=Array.from({length:24},(_,n)=>n).join('\n');
const left='(n+1)*(n+2)-n*n-3*n-2',body=Array(12).fill('(k^5+k^4+k^3+k^2+k+1)').join('+');
const compact='sum('+body+' for k in range('+left+',5,2) if 0<=k<5)';
const formatted=E.format(Q.bind(compact,{},false));
assert.ok(compact.length<400&&formatted.length>3000);
const oracle=12*[0,2,4].reduce((s,k)=>s+k**5+k**4+k**3+k*k+k+1,0);
const assertions=[
 {source:compact,id:'normalized_long',parameters:'',want:()=>oracle},
 {source:'sum(K^2 for K in range(-8,n+1,3) if -4<=k<12)+sum((a*j-3)//b for j in range(0,n+1))',
  id:'signed_compose',parameters:'a=-3, b=-2',want:n=>{
   let s=0;for(let k=-8;k<=n;k+=3)if(-4<=k&&k<12)s+=k*k;
   for(let j=0;j<=n;j++)s+=Math.floor((-3*j-3)/-2);
   return s;
  }},
 {source:'sum((k+1)/a for k in range(1,n+1,2) if 0<=k<20)',
  id:'reciprocal',parameters:'a=1/2',want:n=>{let s=0;for(let k=1;k<=n&&k<20;k+=2)s+=2*(k+1);return s;}},
];
const code=[],main=[],want=[];
for(const {source,id,parameters,want:oracle} of assertions){
 const seq=Q.run(source,{mode:'sequence',count:24,parameters,maxAttempts:6}),
  query=Q.run(source,{mode:'queries',queries:rows,parameters}),
  expected=Array.from({length:24},(_,n)=>String(oracle(n)));
 assert.deepEqual(seq.seq.map(String),expected,id+' sequence');
 assert.deepEqual(query.values.map(x=>String(x.value)),expected,id+' query');
 assert.equal(seq.originalSource,source);assert.equal(seq.source,E.format(query.ast));
 assert.equal(E.format(seq.ast),seq.source);
 assert.equal(seq.start,0);assert.equal(seq.count,24);
 for(const [k,v] of Object.entries(seq.parameters))assert.equal(String(v),String(query.params[k]));
 checked+=2*expected.length+5+Object.keys(seq.parameters).length;
 if(id==='signed_compose')assert.ok(query.choices.some(x=>x.id==='compose'));
 const exact=D.sequence(seq,'direct',false,id+'_exact'),modular=D.queries(query,'auto','queries',false,id+'_mod');
 code.push(exact.code,modular.code);
 main.push('for (int n=0; n<24; ++n) std::cout << ::'+exact.symbols.name+'(n).str() << "\\n";');
 main.push('{ std::vector<'+modular.symbols.query+'> q; for(int n=0;n<24;++n)q.push_back({n}); for(int x : ::'+modular.symbols.name+'(q))std::cout << x << "\\n"; }');
 want.push(...expected,...expected.map(mod));
}
for(const mode of ['sequence','queries']){
 assert.throws(()=>Q.run(' '.repeat(3001)+'n',{mode}),e=>e.position===3000&&/3,000/.test(e.message));
 assert.throws(()=>Q.run('('.repeat(90)+'n'+')'.repeat(90),{mode}),/入れ子/);
 assert.throws(()=>Q.run('_sigma_stride_clip_first(0,n,2,0)',{mode}),/引数は 5/);
 if(E.residueFns)assert.throws(()=>Q.run('sum(k for k in range(0,n,2) if k%3==1)',{mode}),/刻み.*1/);
 else assert.throws(()=>Q.run('sum(k for k in range(n) if k%3==1)',{mode}),e=>e instanceof SyntaxError&&Number.isInteger(e.position));
 checked+=4;
}
const fractional='sum(k for k in range(0,a,2) if 0<=k<n)';
assert.throws(()=>Q.run(fractional,{mode:'sequence',count:24,parameters:'a=1/2'}),/端点.*整数/);
assert.ok(Q.run(fractional,{mode:'queries',queries:'1',parameters:'a=1/2'}).values[0].error.includes('整数'));
const unusable={type:'num',value:E.q(123)};
assert.equal(String(E.analyze('n+1',{count:24,boundAst:unusable,ast:unusable}).seq[0]),'1');
assert.equal(String(Q.run('n+1',{mode:'sequence',count:24,boundAst:unusable,ast:unusable}).seq[0]),'1');
checked+=4;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-bound-ast-'));
try{
 const src=path.join(tmp,'test.cpp'),exe=path.join(tmp,'test');
 fs.writeFileSync(src,code.join('\n')+'\nint main(){\n'+main.join('\n')+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe]);
 const got=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(got,want);checked+=want.length;
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' validated-source cap, metadata, exact/query, signed composition and generated C++17 comparisons.');
