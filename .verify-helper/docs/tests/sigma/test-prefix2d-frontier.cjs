'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js')),Out=require(path.join(dir,'code-output.js'));
const expr='sum(sum(gcd(i+1,j+2),j,0,m),i,0,n)';
const P=998244353n,cases=source=>Q.run(source,{mode:'queries',variables:'n m',queries:'2 3\n3 2'});
const r=cases(expr);
assert.equal(r.choices[0]?.id,'prefix2d');
function gcd(a,b){for(;b;){const c=a%b;a=b;b=c;}return a;}
function brute(n,m){
 let value=0;
 for(let i=0;i<=n;++i)for(let j=0;j<=m;++j)value+=gcd(i+1,j+2);
 return String(value%Number(P));
}
function totientOracle(n,m){
 const K=Math.min(n+1,m+2),phi=Array.from({length:K+1},(_,i)=>i);
 for(let d=2;d<=K;++d)if(phi[d]===d)for(let j=d;j<=K;j+=d)phi[j]-=phi[j]/d;
 let s=0n;
 for(let d=1;d<=K;++d)s+=BigInt(phi[d])*BigInt(Math.floor((n+1)/d))*BigInt(Math.floor((m+2)/d)-(d===1?1:0));
 return String(s%P);
}
function binomialOracle(n,m){
 let total=0n;
 for(let i=0;i<=n;++i){
  let c=1n;
  for(let j=0;j<=m;++j){total+=c;c=c*BigInt(i+j+1)/BigInt(j+1);}
 }
 return String(total%P);
}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-prefix-frontier-'));
try{
 function compile(name,code){
  const source=path.join(tmp,name+'.cpp'),exe=path.join(tmp,name);
  fs.writeFileSync(source,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
  return exe;
 }
 const raw=C.generate(r,'auto');
 const probe=raw.replace('if(full_box){','if(full_box){std::cerr<<"box\\n";')
  .replace('vector<int> head(U+1,-1),next(qs.size()),frontier_need(U+1);',
   'std::cerr<<"frontier\\n";vector<int> head(U+1,-1),next(qs.size()),frontier_need(U+1);');
 assert.notEqual(raw,probe);
 const exe=compile('prefix2d',probe);
 function run(rows,bin=exe){return cp.spawnSync(bin,{input:rows.length+'\n'+rows.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:30000});}
 function check(rows,expected,pathCheck,bin=exe){
  const got=run(rows,bin);
  assert.equal(got.status,0,got.stderr);
  assert.deepEqual(got.stdout.trim().split(/\s+/),expected);
  if(pathCheck)assert.equal(got.stderr.trim(),pathCheck);
 }
 let random=17;
 function rng(max){random=(random*48271)%2147483647;return random%max;}
 const short=Array.from({length:480},()=>[rng(29),rng(29)]);
 check(short,short.map(x=>brute(...x)),'box');
 const mixed=[[1500,2],[2,1700],[0,0],[45,64],[4,30],[0,1700],[1500,2],[1499,1],[3,11],[1,1400]];
 check(mixed,mixed.map(x=>brute(...x)),'frontier');
 const enlarged=[[45001,1],[1,45000],[70,21],[0,45000],[5,2],[1,45000]];
 check(enlarged,enlarged.map(x=>brute(...x)),'frontier');
 check([[1998,1998]],[totientOracle(1998,1998)],'box');
 // Total padded frontier is exactly 4M cells; adding (1,1) costs one more.
 const U=999999,atLimit=[[0,U],[U,0]];
 check(atLimit,[String(U+1),String(U+1+Math.floor((U+1)/2))],'frontier');
 for(const rows of [[...atLimit,[1,1]],[[0,U],[U+1,0]],[[1999,1998]],[[1000000000000,0]]]){
  const bad=run(rows);assert.equal(bad.status,1,bad.stderr);
  assert.equal(bad.stdout,'');assert.match(bad.stderr,/2D table exceeds 4000000 cells/);
 }
 const coord=run([[-1,0]]);
 assert.equal(coord.status,1,coord.stderr);assert.match(coord.stderr,/coordinates must be in/);
 assert.equal(run([]).stdout,'');
 const choose=cases('sum(sum(binomial(i+j,i),j,0,m),i,0,n)');
 assert.equal(choose.choices[0]?.id,'prefix2d');
 const named=compile('binomial',Out.queries(choose,'auto','queries',true,'rect_sum').code);
 const diagonal=[[104,1],[1,106],[23,65],[101,0],[6,8],[1,106],[0,0]];
 check(diagonal,diagonal.map(x=>binomialOracle(...x)),null,named);
 const grid=compile('grid',Out.queries(r,'auto','grid',true,'shifted_gcd_grid').code);
 const got=cp.execFileSync(grid,{input:'9 8\n',encoding:'utf8'}).trim().split('\n');
 assert.deepEqual(got,Array.from({length:90},(_,i)=>{
  const n=Math.floor(i/9),m=i%9;return n+' '+m+' '+brute(n,m);
 }));
 console.log('PASS prefix2d staircase: direct shifted GCD and binomial oracles, ordered duplicates, exact padded boundary and named grid.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
