'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js')),Code=require(path.join(dir,'code-output.js'));
const source='stirling2(n,m)',r=Q.run(source,{mode:'queries',variables:'n m',queries:'5 2\n1000000000000 9'});
assert.equal(C.resolvePlan(r,'auto').id,'auto-stirling2');
const P=998244353n,norm=x=>(x%P+P)%P;
function pow(x,n){let y=1n;for(;n;n>>=1n,x=x*x%P)if(n&1n)y=y*x%P;return y;}
const inverseFac=[1n],factorial=[1n];
function oracle(n,k){
 if(k>n)return 0n;
 if(k===1||BigInt(k)===n)return 1n;
 if(!k)return n===0n?1n:0n;
 for(let j=factorial.length;j<=k;++j){
  factorial[j]=factorial[j-1]*BigInt(j)%P;inverseFac[j]=pow(factorial[j],P-2n);
 }
 // Direct surjection count by inclusion–exclusion. No DP or convolution.
 let sum=0n;
 for(let i=1;i<=k;++i)sum+=(i%2===k%2?1n:-1n)*pow(BigInt(i),n)*inverseFac[i]%P*inverseFac[k-i]%P;
 return norm(sum);
}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-stirling-hybrid-'));
function compile(name,source){
 const cpp=path.join(tmp,name+'.cpp'),exe=path.join(tmp,name);
 fs.writeFileSync(cpp,source);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',cpp,'-o',exe],{stdio:'inherit'});
 return exe;
}
try{
 const raw=C.generate(r,'auto');
 const probe=raw.replace('Poly row(dp_width+1);','std::cerr<<"DP "<<dp_end<<" "<<dp_width<<"\\n"; Poly row(dp_width+1);')
    .replace('Poly fac,ifac;factorial_tables(int(tail_width),fac,ifac);',
     'std::cerr<<"conv "<<qs.size()-dp_end<<" "<<tail_width<<"\\n"; Poly fac,ifac;factorial_tables(int(tail_width),fac,ifac);');
 assert.notEqual(probe,raw);
 const exe=compile('auto_stirling',probe);
 const head=Array.from({length:260},(_,i)=>[160n+BigInt(i),120+i%33]);
 const tail=[[1000000000000n,2],[999999999999n,53],[1000000000000n,512],[1000000000000n,512],[920000000000n,7]];
 const trivial=[[0n,0],[0n,1],[1000000000000n,0],[1000000000000n,1],[1000000000000n,1000000000000],[1n,1000000000000]];
 const mixed=[...tail,...head.slice().reverse(),...trivial];
 const far_wide=[[999000000000n,13],[1000000000000n,1024]];
 function send(input){return cp.spawnSync(exe,{input:input.length+'\n'+input.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8'});}
 for(const [rows,plan] of [[trivial,''],[head,'DP 260 152'],[tail,'conv 5 512'],[mixed,'DP 260 152\nconv 5 512'],
    [[...head,...far_wide],'DP 260 152\nconv 2 1024']]){
  const v=send(rows);
  assert.equal(v.status,0,v.stderr);
  assert.equal(v.stderr.trim(),plan);
  assert.deepEqual(v.stdout.trim().split(/\s+/),rows.map(([n,k])=>String(oracle(n,k))));
 }
 for(const [data,error] of [[[[1000000000000n,1<<21]],/precomputation requires index < 2\^21/],
  [[[1000000000001n,2]],/coordinates must be in/],[[[-1n,2]],/coordinates must be in/]]){
  const t=send(data);assert.equal(t.status,1);assert.equal(t.stdout,'');assert.match(t.stderr,error);
 }
 assert.equal(send([]).stdout,'');
 const grid=compile('stirling_grid',Code.queries(r,'auto','grid',true,'my_stirling_grid').code);
 const table=cp.execFileSync(grid,{input:'19 12\n',encoding:'utf8'}).trim().split('\n');
 assert.deepEqual(table,Array.from({length:20*13},(_,i)=>{
  const n=Math.floor(i/13),k=i%13;return n+' '+k+' '+oracle(BigInt(n),k);
 }));
 console.log('PASS Stirling2 mixed dispatch: independent surjection counts, DP/conv/mixed, ordered output, grid and old domain guards.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
