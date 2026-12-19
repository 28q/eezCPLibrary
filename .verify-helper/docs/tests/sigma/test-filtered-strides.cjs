'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
let checked=0;
const ev=(ast,env)=>String(E.evaluate(ast,0,{steps:0},Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)]))));
function walk(l,r,s,f){for(let k=l;s>0n?k<r:k>r;k+=s)f(k);}
const f=k=>k*k-2n*k+3n,mod=(k,m)=>(k%m+m)%m;
for(const stride of [-1000000000000n,-7n,-3n,-2n,2n,3n,7n,1000000000000n]){
 const s=String(stride);
 for(const strict of [false,true]){
  const clause=strict?'d >= k > c':'c <= k < d';
  const src=' for k in range(a,b,'+s+') if '+clause;
  const x=E.parse('sum(k^2-2*k+3'+src+')',null),y=E.parse('prod([k+2'+src+'])',null);
  const round=E.parse(E.format(x),null);
  for(let a=-3n;a<=2n;a++)for(let b=-3n;b<=2n;b++)for(let c=-3n;c<=2n;c++)for(let d=-3n;d<=2n;d++){
   let total=0n,product=1n;
   walk(a,b,stride,k=>{if(strict?c<k&&k<=d:c<=k&&k<d){total+=f(k);product*=k+2n;}});
   assert.equal(ev(x,{a,b,c,d}),String(total));assert.equal(ev(round,{a,b,c,d}),String(total));
   assert.equal(ev(y,{a,b,c,d}),String(product));checked+=3;
  }
 }
}
const nested=E.parse('sum(i+j for i in range(1,n,2) if l<=i<=r for j in range(i+5,i-4,-3) if i-1<j<i+4)',null);
assert.deepEqual(E.freeVariables(nested),['n','l','r']);++checked;
for(let n=0n;n<=20n;n++)for(let l=-5n;l<=0n;l++)for(let r=0n;r<=20n;r+=2n){
 let want=0n;
 walk(1n,n,2n,i=>{if(l<=i&&i<=r)walk(i+5n,i-4n,-3n,j=>{if(i-1n<j&&j<i+4n)want+=i+j;});});
 assert.equal(ev(nested,{n,l,r}),String(want));++checked;
}
for(const source of [
 'sum(k for k in range(0,n,2) if k<=k<n)','sum(k for k in range(n,0,-7) if 0<=x<n)',
 'sum(k for k in range(0,n,0) if 0<=k<n)','sum(k for k in range(0,n,2) if 1/0<=k<n)',
 'sum(k for k in range(0,n,-1000000000001) if 0<=k<n)',
]){assert.throws(()=>E.parse(source),e=>e instanceof SyntaxError&&Number.isInteger(e.position));++checked;}
for(const source of [
 'sum(1 for k in range(l,100,3) if 5<=k<10)',
 'sum(1 for k in range(l,0,-3) if 90<=k<100)',
 'sum(1 for k in range(0,100,3) if l<=k<100)',
 'sum(1 for k in range(0,2,3) if 9<=k<l)',
]){
 const p=Q.run(source,{mode:'queries',parameters:'l=1/2',queries:'0'});
 assert.match(p.values[0].error,/端点.*整数/);assert.ok(!p.choices.some(x=>x.stride?.filter));checked+=2;
}
const cap=1000000000000n;
for(const source of [
 'sum(1/0 for k in range(0,1000000000000,2) if 999999999999<=k<=999999999999)',
 'prod(1/0 for k in range(0,1000000000000,2) if 999999999999<=k<=999999999999)',
 'sum(1/0 for k in range(1000000000000,0,-2) if 1<=k<=1)',
]){
 assert.equal(ev(E.parse(source),{}),source.startsWith('prod')?'1':'0');++checked;
}
for(const s of [2n,3n,-2n,-3n,cap,-cap]){
 const l=s>0n?-cap:cap,h=-l;
 for(let a=-7n;a<=7n;a++)for(let b=-7n;b<=7n;b++){
  const got=E.strideClip(l,h,s,a,b);
  const listed=[];for(let k=a;k<=b;k++)if((k-l)%s===0n)listed.push((k-l)/s);
  if(s<0n)listed.reverse();
  assert.deepEqual(got,listed.length?[listed[0],listed.at(-1)]:[0n,-1n]);++checked;
 }
}
const inconsistent=Q.run('sum(k,k,_sigma_stride_clip_first(0,n,2,1,5),_sigma_stride_clip_last(0,n,3,1,5))',{mode:'queries',queries:'8'});
assert.ok(!inconsistent.choices.some(x=>x.stride?.filter));++checked;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-filter-stride-'));
try{
 let serial=0;
 function compile(program){
  const exe=path.join(tmp,'out'+serial++),src=exe+'.cpp';fs.writeFileSync(src,program);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe]);
  return x=>cp.execFileSync(exe,[],{input:x,encoding:'utf8'}).trim().split(/\s+/);
 }
 const M=998244353n;
 for(const s of [-3n,3n]){
  const source='sum((k-3)^2*(k%5)-3 for k in range(a-10,b-10,'+s+') if c-15<=k<d-2)';
  const qr=Q.run(source,{mode:'queries',variables:'a b c d',queries:'0 32 0 18\n39 1 0 40\n0 0 1 1'});
  const p=G.resolvePlan(qr,'auto');
  assert.ok(p.proven&&p.clipped&&p.stride.filter);assert.equal(p.stride.step,s);checked+=2;
  const f=k=>(k-3n)**2n*mod(k,5n)-3n;
  const rows=[],want=[];
  for(let a=0n;a<=61n;a+=5n)for(let b=0n;b<=67n;b+=6n)for(let c=0n;c<=38n;c+=3n)for(let d=0n;d<=52n;d+=7n){
    let answer=0n;walk(a-10n,b-10n,s,k=>{if(c-15n<=k&&k<d-2n)answer+=f(k);});
    rows.push([a,b,c,d]);want.push(String(mod(answer,M)));
  }
  {
   const a=s>0n?0n:cap,b=s>0n?cap:0n,c=s>0n?cap-10n:3n,d=s>0n?cap:20n;
   let answer=0n,from=a-10n,to=b-10n;
   for(let k=c-15n;k<d-2n;k++)if((s>0n?from<=k&&k<to:to<k&&k<=from)&&(k-from)%s===0n)answer+=f(k);
   rows.push([a,b,c,d]);want.push(String(mod(answer,M)));
   const big=Q.run(source,{mode:'queries',variables:'a b c d',queries:rows.at(-1).join(' ')});
   assert.equal(String(big.values[0].value),String(answer));++checked;
  }
  const run=compile(D.queries(qr,'auto','queries',true,'filtered_stride_query').code);
  assert.deepEqual(run(rows.length+'\n'+rows.map(x=>x.join(' ')).join('\n')+'\n'),want);checked+=rows.length;
 }
 const edge=Q.run('sum(k^2+k+1 for k in range(-1000000000000,n,1000000000000) if d-1000000000000<=k<=r)',{
  mode:'queries',variables:'n d r',queries:cap+' 0 0\n'+cap+' 1 '+cap+'\n0 1 0',
 });
 const capResults=[cap*cap-cap+2n,1n,0n];
 assert.deepEqual(edge.values.map(x=>String(x.value)),capResults.map(String));
 const edgeRun=compile(D.queries(edge,'auto','queries',true,'maximum_stride').code);
 assert.deepEqual(edgeRun('3\n'+edge.queries.map(x=>x.join(' ')).join('\n')+'\n'),capResults.map(n=>String(mod(n,M))));checked+=6;
 const source='prod([k+2 for k in range(n+2,-3,-3) if 0<=k<12])';
 const result=Q.run(source,{mode:'sequence',count:28});
 const exact=compile(D.sequence(result,'direct',true,'filtered_stride_exact').code);
 for(let n=0;n<28;n++){
  let want=1n;walk(BigInt(n)+2n,-3n,-3n,k=>{if(0n<=k&&k<12n)want*=k+2n;});
  assert.equal(String(result.seq[n]),String(want));assert.deepEqual(exact(String(n)+'\n'),[String(want)]);checked+=2;
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' comparisons for signed stride + integer filter, captured scopes, exact and modular C++17.');
