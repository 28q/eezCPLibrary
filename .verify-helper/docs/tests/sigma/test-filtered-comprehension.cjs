'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
const ev=(ast,env)=>String(E.evaluate(ast,0,{steps:0},Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)]))));
let checked=0;
function walk(l,r,desc,f){for(let k=l;desc?k>r:k<r;k+=desc?-1:1)f(k);}
for(const reversed of [false,true])for(const lowerStrict of [false,true])for(const upperStrict of [false,true])for(const descending of [false,true]){
 const cmpL=lowerStrict?'<':'<=',cmpR=upperStrict?'<':'<=';
 const condition=reversed?'d '+(upperStrict?'>':'>=')+' k '+(lowerStrict?'>':'>=')+' c':'c '+cmpL+' k '+cmpR+' d';
 const range='range(a,b,'+(descending?'-1':'1')+')';
 const ast=E.parse('sum((k^2-2*k+1) for k in '+range+' if '+condition+')',null);
 const prod=E.parse('prod([k+2 for k in '+range+' if '+condition+'])',null);
 const canonical=E.parse(E.format(ast),null);
 for(let a=-3;a<=2;a++)for(let b=-3;b<=2;b++)for(let c=-3;c<=2;c++)for(let d=-3;d<=2;d++){
  let sum=0,product=1;
  walk(a,b,descending,k=>{
   if((lowerStrict?c<k:c<=k)&&(upperStrict?k<d:k<=d)){sum+=(k-1)*(k-1);product*=k+2;}
  });
  assert.equal(ev(ast,{a,b,c,d}),String(sum));
  assert.equal(ev(canonical,{a,b,c,d}),String(sum));
  assert.equal(ev(prod,{a,b,c,d}),String(product));checked+=3;
 }
}
for(const src of [
 'sum(k for k in range(n) if k<n)','sum(k for k in range(n) if 0<=j<n)',
 'sum(k for k in range(n) if 0<=k>n)','sum(k for k in range(n) if 0<=k<2*k)',
 'sum(k for k in range(n) if 0<=k<=k)','sum(k for k in range(n) if min(k,n)<=k<=n)',
 'sum(k for k in range(n) if 0<=k<n/0)','sum(k for k in range(n) if .5<=k<n)',
 'sum(k for k in range(0,n,2) if 0<=k<n/2)','prod(k for k in range(n) if 0<=k<n if 1<=k<2)',
]){
 assert.throws(()=>E.parse(src),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&e.position<src.length,src);++checked;
}
for(const src of [
 'sum(1 for k in range(.5,9) if 0<=k<9)','sum(1 for k in range(6,.5,-1) if 2<k<8)',
 'sum(1 for k in range(0,.5) if 2<k<=8)','sum(1 for k in range(-.5,-.5) if 2<k<=8)',
]){
 assert.throws(()=>ev(E.parse(src),{}),/端点.*整数/);++checked;
}
const rational=Q.run('sum(k^2 for k in range(l,n+1) if 0<=k<p)',{mode:'queries',parameters:'l=1/2, p=4',queries:'0\n9'});
const rationalFilter=Q.run('sum(k^2 for k in range(0,n+1) if p<=k<r)',{mode:'queries',parameters:'p=-1/2, r=4',queries:'0\n9'});
for(const r of [rational,rationalFilter]){assert.ok(r.values.every(x=>/端点.*整数/.test(x.error)));assert.ok(!r.choices.some(x=>x.clipped));checked+=2;}
const bound=Q.run('sum(k^2 for k in range(l,n+1) if 0<=k<p)',{mode:'queries',parameters:'l=-1, p=4',queries:'1\n9'});
assert.deepEqual(bound.values.map(x=>String(x.value)),['1','14']);assert.ok(G.resolvePlan(bound,'auto').clipped);checked+=3;
for(let n=0;n<30;n++){
 const ast=E.parse('sum(i+j for i in range(-6,n,2) for j in range(i-3,i+4) if i<=j<i+3)');
 let want=0;for(let i=-6;i<n;i+=2)for(let j=i-3;j<i+4;j++)if(i<=j&&j<i+3)want+=i+j;
 assert.equal(ev(ast,{n}),String(want));++checked;
 const late=E.parse('sum(i+j+if for i in range(-6,n) if -3<=i<4 for j in range(i-3,i+2) if i<=j<i+1)',null);
 let v=0;for(let i=-6;i<n;i++)if(-3<=i&&i<4)for(let j=i-3;j<i+2;j++)if(i<=j&&j<i+1)v+=i+j+2;
 assert.deepEqual(E.freeVariables(late),['n','if']);assert.equal(ev(late,{n,if:2}),String(v));checked+=2;
}
assert.equal(ev(E.parse('prod(1/0 for k in range(5) if 10<=k<11)'),{}),'1');++checked;
assert.equal(ev(E.parse('sum(1/0 for k in range(5) if 10<=k<11)'),{}),'0');++checked;

const modulus=998244353n,m=x=>String((x%modulus+modulus)%modulus);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-filter-'));
try{
 let serial=0;
 function compile(program){
  const exe=path.join(tmp,'out'+serial++),src=exe+'.cpp';fs.writeFileSync(src,program);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe]);
  return x=>cp.execFileSync(exe,[],{input:x,encoding:'utf8'}).trim().split(/\s+/);
 }
 const formula='sum((k^2-1) for k in range(a-60,b-60) if max(c-20,-31)<=k<d)';
 const qr=Q.run(formula,{mode:'queries',variables:'a b c d',queries:'0 60 20 60\n60 200 20 70'});
 const chosen=G.resolvePlan(qr,'auto');
 assert.ok(chosen.clipped&&chosen.proven&&chosen.period===1);
 assert.deepEqual(qr.values.map(r=>String(r.value)),['0','111825']);checked+=3;
 const rows=[],expect=[];
 for(let a=0;a<=124;a+=4)for(let b=0;b<=201;b+=7)for(let c=0;c<=39;c+=6)for(let d=0;d<=39;d+=6){
  let x=0n;walk(a-60,b-60,false,k=>{if(Math.max(c-20,-31)<=k&&k<d)x+=BigInt(k*k-1);});
  rows.push([a,b,c,d]);expect.push(m(x));
 }
 const cap=1000000000000n,N=cap-60n,want=N*(N-1n)*(2n*N-1n)/6n-N;
 rows.push([60n,cap,20n,cap]);expect.push(m(want));
 const huge=Q.run(formula,{mode:'queries',variables:'a b c d',queries:'60 '+cap+' 20 '+cap});
 assert.equal(String(huge.values[0].value),String(want));++checked;
 const modular=compile(D.queries(qr,'auto','queries',true,'filtered_query').code);
 assert.deepEqual(modular(rows.length+'\n'+rows.map(r=>r.join(' ')).join('\n')+'\n'),expect);checked+=rows.length;
 const seq=Q.run('prod([k+3 for k in range(n,0,-1) if -1<k<=3])',{mode:'sequence',count:24});
 const exact=compile(D.sequence(seq,'direct',true,'filtered_exact').code);
 for(let n=0;n<24;n++){
  let want=1;walk(n,0,true,k=>{if(-1<k&&k<=3)want*=k+3;});
  assert.equal(String(seq.seq[n]),String(want));
  assert.deepEqual(exact(String(n)+'\n'),[String(want)]);checked+=2;
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' comparisons for integer condition clipping, scope, empties, protected bounds, and both exact/modular C++17.');
