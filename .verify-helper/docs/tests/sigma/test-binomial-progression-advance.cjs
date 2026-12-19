'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,mod=x=>(x%P+P)%P;
const weight=k=>k*k*k+2n*k+1n;
function pow(a,n){let r=1n;for(a=mod(a);n;n>>=1n,a=a*a%P)if(n&1n)r=r*a%P;return r;}
function row(n){
 const result=[1n];let exact=1n;
 for(let i=1n;i<=n;++i){exact=exact*(n-i+1n)/i;result.push(exact%P);}
 return result;
}
// Direct Lucas decomposition: enumerate only the support of the two
// binomial digits. None of the generated cyclic shifts enter this oracle.
function lucas([N,R,A],s){
 if(R>N)return '0';
 const high=row(N/P),low=row(N%P);
 let value=0n;
 for(let h=0;h<high.length;++h){
  const shift=P*BigInt(h),index=Number(((R-shift)%s+s)%s);
  for(let k=index;k<low.length;k+=Number(s)){
   const j=shift+BigInt(k);
   if(j<R)continue;
   const t=(j-R)/s;
   value=mod(value+high[h]*low[k]*weight(t)*pow(A,t));
  }
 }
 return String(value);
}
// Independently represent the weight in the binomial basis of k, not sk+r.
// A jet z records the number of folds by x^s=a*(1+z); each term yields
// its binomial weights [z^h](1+z)^k directly during multiplication.
function jet(N,R,A,s){
 if(BigInt(R)>N)return '0';
 const zero=()=>Array.from({length:4},()=>Array(s).fill(0n));
 function mul(x,y){
  const out=zero();
  for(let h=0;h<4;++h)for(let t=0;t+h<4;++t)
   for(let i=0;i<s;++i)if(x[h][i])for(let j=0;j<s;++j)if(y[t][j]){
    const dst=(i+j)%s,w=h+t;
    const folded=i+j>=s;
    const v=mod(x[h][i]*y[t][j]*(folded?A:1n));
    out[w][dst]=mod(out[w][dst]+v);
    if(folded&&w<3)out[w+1][dst]=mod(out[w+1][dst]+v);
   }
  return out;
 }
 let p=zero(),x=zero();p[0][0]=1n;x[0][0]=1n;x[0][1]=1n;
 for(let n=N;n;n>>=1n){if(n&1n)p=mul(p,x);if(n>1n)x=mul(x,x);}
 let diffs=Array.from({length:4},(_,i)=>weight(BigInt(i))),ans=0n;
 for(let i=0;i<4;++i){ans+=diffs[0]*p[i][R];diffs=diffs.slice(1).map((v,j)=>v-diffs[j]);}
 return String(mod(ans));
}
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-binomial-advance-'));
try{
 const src='sum((k^3+2*k+1)*a^k*C(n,31*k+r),k,0,n)';
 const r=Q.run(src,{mode:'queries',variables:'n r a',queries:'100 11 7\n150 19 7'});
 assert.equal(r.choices[0]?.id,'binomial-progression');
 const raw=C.generate(r,'auto').split('#ifndef SIGMA_NO_MAIN')[0];
 const a=raw.replace('BpPoly<S> bp_power(long long n,mint base){','BpPoly<S> bp_power(long long n,mint base){++test_fresh;')
  .replace('for(long long j=0;j<gap;++j)bp_times_linear<S>(power,v.a);',
    '++test_advances;for(long long j=0;j<gap;++j)bp_times_linear<S>(power,v.a);');
 assert.notEqual(a,raw);
 const probe='int test_fresh=0,test_advances=0;\n'+a+
  'int main(){try{int Q;if(!(std::cin>>Q))return 2;std::vector<Query> input;for(int i=0;i<Q;++i){long long n,r,a;std::cin>>n>>r>>a;input.push_back({n,r,a,i});}auto values=solve_queries(input);for(auto x:values)std::cout<<x.v<<"\\n";std::cerr<<test_advances<<" "<<test_fresh<<"\\n";}catch(const std::exception& e){std::cerr<<e.what()<<"\\n";return 1;}}';
 const smallCycle=Q.run('sum((k^3+2*k+1)*(-2/3)^k*C(n,5*k+r),k,0,n)',{mode:'queries',variables:'n r',queries:'40 2\n50 3'});
 assert.equal(smallCycle.choices[0]?.id,'binomial-progression');
 const matrix=Out.queries(smallCycle,'auto','queries',true,'fixed_cycle').code;
 function compile(name,s){
  const source=path.join(temp,name+'.cpp'),exe=path.join(temp,name);
  fs.writeFileSync(source,s);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
  return exe;
 }
 const main=compile('probe',probe),other=compile('fixed',matrix);
 function run(rows,bin=main){
  return cp.spawnSync(bin,{input:rows.length+'\n'+rows.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8'});
 }
 function compare(rows,want,trace,bin=main){
  const a=run(rows,bin);
  assert.equal(a.status,0,a.stderr);
  assert.deepEqual(a.stdout.trim().split(/\s+/),want);
  if(trace!==undefined)assert.equal(a.stderr.trim(),trace);
 }
 const N=1000n*P+130n;
 const mixed=[[N+16n,17n,P+5n],[N+9n,1n,3n],[N+8n,9n,5n],[N,0n,3n],[N+25n,3n,5n],[N+26n,17n,5n],
  [N,3n,5n],[N+16n,2n,5n],[N+1n,8n,5n],[N+16n,17n,P+5n],[N+10n,2n,3n],[N,7n,P],[4n,5n,1n]];
 compare(mixed,mixed.map(row=>lucas(row,31n)),'5 4');
 let seed=63n;
 const rng=max=>(seed=seed*48271n%2147483647n)%max;
 const small=Array.from({length:260},()=>[rng(190n),rng(31n),rng(7n)]);
 compare(small,small.map(row=>lucas(row,31n)));
 const fixed=[[P-2n,1n],[P-1n,4n],[P,0n],[P+1n,2n],[P+2n,3n],[U,1n],[U-4n,3n]];
 const quotient=mod(-2n*pow(3n,P-2n));
 compare(fixed,fixed.map(([n,r])=>jet(n,Number(r),quotient,5)),undefined,other);
 for(const row of [[0n,31n,0n],[U+1n,0n,1n],[4n,0n,-1n]]){
  const a=run([row]);assert.equal(a.status,1,a.stderr);assert.equal(a.stdout,'');
  assert.match(a.stderr,/requires 0 <= r < stride|coordinates must be in/);
 }
 assert.equal(run([]).stdout,'');
 console.log('PASS nearby binomial progression:',mixed.length+small.length+fixed.length,'compiled Lucas/jet oracles, quotient-base equivalence, exact route counts and original guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
