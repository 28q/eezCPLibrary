'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine'),Q=require('./queries'),G=require('./sigma-geometric'),O=require('./optimize'),C=require('./code-output');
const mod=998244353n, norm=x=>(x%mod+mod)%mod, B=10n**12n;
let checks=0;
const expressions=[
 'sum((k+1)^3*a^k,k,l,r)',
 'sum((k^2+n*k+3)*(1-a)^k,k,min(n,m),max(n,m))',
 'sum(((2*k+n)/3)^4*((a-5)/2)^k,k,n,m)',
 'sum((k^12-2*k+1)*a^k,k,n,m)',
 'sum(a^k,k,0,n)',
];
const largeExpression=expressions[0];
const exactHuge=(l,r)=>{const p=z=>((z*(z+1n))/2n)**2n; return l>r?0n:p(r+1n)-p(l);};
const seed=(s,j)=>((s+2)*(3*j+7)+(s>>j))%37;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-geometric-'));
let sources='#include <bits/stdc++.h>\n#define SIGMA_NO_MAIN\n', print='int main(){\n', wants=[];
for(const [i,source] of expressions.entries()){
 const result=Q.run(source,{mode:'queries'}),p=result.choices[0];
 assert.equal(p.id,'geometric-moments',source);
 assert.equal(p.proven,true);
 const smallRows=Array.from({length:252},(_,i)=>Object.fromEntries(result.variables.map((key,j)=>[key,seed(i,j)])));
 for(const env of smallRows){
  const want=Q.evaluateAt(result.ast,env);
  assert.equal(String(G.evaluate(p,env)),String(want),source+' '+JSON.stringify(env));
  checks++;
 }
 let rows=smallRows.map(env=>[env,O.residue(Q.evaluateAt(result.ast,env))]);
 if(i===0)for(const a of [0n,1n,mod,mod+1n,12345n]){
  for(const [l,r] of [[0n,B],[1n,B],[B,B],[B,B-1n],[B-25n,B]]){
   if(a===12345n&&r-l>25n)continue;
   let want=0n;
   if(a%mod===1n)want=norm(exactHuge(l,r));
   else if(a%mod===0n)want=l===0n?1n:0n;
   else for(let k=l;k<=r;k++){
    let pow=1n,x=a,e=k;
    for(;e;e/=2n){if(e%2n)pow=norm(pow*x);x=norm(x*x);}
    want=norm(want+norm((k+1n)**3n)*pow);
   }
   rows.push([{a,l,r},want]);
  }
 }
 const code=C.queries(result,'auto','queries',false,'solve_geo_'+i).code;
 assert(code.includes('geometric_moments')&&code.includes('solve_geo_'+i));
 sources+=code.replace(/^#include .*$/gm,'')+'\n';
 // Library-style wrapper exposes the coordinate record as <name>_query.
 const t='solve_geo_'+i;
 print+='for(auto value : '+t+'({'+rows.map(([env])=>'{'+result.variables.map(key=>env[key]+'LL').join(',')+'}').join(',')+'}))std::cout<<value<<"\\n";\n';
 wants.push(...rows.map(([,v])=>String(v)));
}
const x=Q.run(largeExpression,{mode:'queries',queries:'1 0 1000000000000\n2 0 1000000000000\n1 1000000000000 0'});
assert.equal(String(x.values[0].value),String(exactHuge(0n,B)));
assert.match(x.values[1].error,/厳密値が大きすぎます/);
assert.equal(String(x.values[2].value),'0');checks+=3;
for(const source of [
 'sum(k*a^(k+1),k,l,r)', // not the literal induction index
 'sum(k*(k+1)^k,k,l,r)', // base depends on the index
 'sum((1/k)*a^k,k,l,r)', // possible singularity at k=0
 'sum((k^12*k)*a^k,k,l,r)', // degree cap
 'sum(k*(1/998244353)^k,k,l,r)', // modular denominator is not invertible
 'sum(k*a^k,k,0,r/2)', // integer endpoint not guaranteed
 'sum(k*a^k,k,-1,r)', // negative endpoint
 'sum(k*a^k,k,0,1000000000001)' // endpoint limit
]){
 assert.equal(G.match(E.parse(source,null)),null,source);
 checks++;
}
const mode=Q.run('sum(k*a^k,k,l-1,r)',{mode:'queries',queries:'2 1 30'}),p=mode.choices[0];
assert.equal(p.id,'geometric-moments');
assert.throws(()=>G.evaluate(p,{a:2,l:0,r:30}),/端点/);
const checkedCode=C.queries(mode,'auto','queries',true,'checked_geo').code;
fs.writeFileSync(path.join(dir,'checked.cpp'),checkedCode);
fs.writeFileSync(path.join(dir,'test.cpp'),sources+print+'}\n');
for(const name of ['test','checked'])
 cp.execFileSync('g++',['-std=c++17','-O2',path.join(dir,name+'.cpp'),'-o',path.join(dir,name)],{timeout:55000,stdio:'pipe'});
const actual=cp.execFileSync(path.join(dir,'test'),{encoding:'utf8',timeout:5000}).trim().split('\n');
assert.deepEqual(actual,wants);
const invalid=cp.spawnSync(path.join(dir,'checked'),{input:'1\n2 0 30\n',encoding:'utf8',timeout:5000});
assert.equal(invalid.status,1);
assert.match(invalid.stderr,/endpoints must be nonnegative/);
assert.equal(invalid.stdout,'');
console.log('PASS geometric moments:',checks,'exact/scope checks;',wants.length,'generated C++ values, exact and modular 10^12 endpoint cases');
