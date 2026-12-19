'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),P=load('sigma-ordered-compositions.js');
const ast=(s,size='n')=>E.parse('compositions('+size+','+s.join(',')+')',null);
const cutOracle=(n,s)=>{
 if(n===0)return 1;let count=0;
 for(let mask=0;mask<1<<(n-1);mask++){
  let start=0,ok=true;
  for(let i=1;i<=n;i++)if(i===n||mask>>(i-1)&1){
   if(!s.includes(i-start)){ok=false;break;}start=i;
  }
  if(ok)count++;
 }
 return count;
};
for(let mask=1;mask<32;mask++){
 const s=[1,2,3,4,5].filter((_,i)=>mask>>i&1);
 for(let n=12;n>=0;n--)A.equal(String(E.evaluate(ast(s),n)),String(cutOracle(n,s)));
}
function fib(n){if(!n)return [0n,1n];const [a,b]=fib(n>>1),c=a*(2n*b-a),d=a*a+b*b;return n&1?[d,c+d]:[c,d];}
A.equal(String(E.evaluate(ast([2,1]),1024)),String(fib(1025)[0]));
A.equal(String(E.evaluate(ast([24]),1023)),'0');A.equal(String(E.evaluate(ast([24]),1008)),'1');
A.throws(()=>E.evaluate(ast([1,3]),1025),/1024/);
A.throws(()=>E.evaluate(ast([1,3]),-1),/1024/);
A.throws(()=>E.evaluate(ast([1,3]),new E.Q(1,2)),/整数/);
for(const p of [[1,1],[25,1],[-1],[0],['1/2']]){
 const invalid=ast(p);A.equal(P.partSet(invalid),null);A.throws(()=>E.evaluate(invalid,4),/相異なる整数/);
}
A.throws(()=>E.parse('compositions(n)'),/1〜24種類/);
A.throws(()=>E.parse('compositions(n,'+Array.from({length:25},(_,i)=>i+1).join(',')+')'),/1〜24種類/);
const s='compositions(n,1,3,4)',r=Q.run(s,{count:40}),wide=Q.run(s,{start:128,count:768});
A.equal(r.fast.kind,'rational');A.equal(r.fast.proven,true);A.equal(r.gf.proven,true);
A.deepEqual(r.fast.Q.map(String),['1','-1','0','-1','-1']);
A.equal(wide.fast.start,0);A.equal(wide.seq.length,768);A.ok(wide.fast.proven); // fixed GF anchors n=0, not preview start
const params=Q.run('compositions(n,x,1,3)',{parameters:'x=4'});
A.deepEqual(params.fast.Q.map(String),r.fast.Q.map(String));
const variable=Q.run('compositions(n,1,m)',{mode:'queries',queries:'0 2\n12 4'});
A.deepEqual(variable.choices,[]);A.deepEqual(variable.values.map(x=>String(x.value)),['1',String(cutOracle(12,[1,4]))]);
A.equal(P.partSet(E.parse('compositions(n,1,min(24,n+2))')),null);
const q=Q.run('compositions(t,1,3,4)',{mode:'queries',queries:'0\n12\n1000000000000'});
A.equal(q.choices[0]?.id,'adaptive-rational-query');A.equal(q.choices[0]?.proven,true);
A.equal(String(q.values[1].value),String(cutOracle(12,[1,3,4])));A.match(q.values[2].error,/直接検算/);
const edge=Q.run('compositions(n,2,4,24)',{mode:'queries'});
A.equal(edge.choices[0]?.id,'adaptive-rational-query');A.equal(edge.choices[0]?.degree,24);
const set=[1,3,4],mod=998244353n;
let factorial=[1n];for(let n=1;n<=400;n++)factorial.push(factorial.at(-1)*BigInt(n));
function multinomial(n){
 let ans=0n;
 for(let b=0;b*3<=n;b++)for(let c=0;b*3+c*4<=n;c++){
  const a=n-b*3-c*4;
  ans+=factorial[a+b+c]/(factorial[a]*factorial[b]*factorial[c]);
 }
 return ans;
}
function mul(a,b){
 const n=a.length,m=b[0].length,r=Array.from({length:n},()=>Array(m).fill(0n));
 for(let i=0;i<n;i++)for(let j=0;j<a[i].length;j++)if(a[i][j])
  for(let k=0;k<m;k++)if(b[j][k])r[i][k]=(r[i][k]+a[i][j]*b[j][k])%mod;
 return r;
}
function matrixOracle(s,n){
 const d=s.at(-1),M=Array.from({length:d},()=>Array(d).fill(0n));
 for(const a of s)M[0][a-1]=1n;for(let i=1;i<d;i++)M[i][i-1]=1n;
 let A=M,V=Array.from({length:d},(_,i)=>[i===0?1n:0n]);
 for(;n;n>>=1n,A=mul(A,A))if(n&1n)V=mul(A,V);
 return String(V[0][0]);
}
const mixed=[1000000000000n,190n,0n,3n,999999999999n,12n,1000000000000n,300n,1n];
const pieces=[C.sequence(r,'direct',false,'comp_exact').code,C.sequence(r,'fast-nth',false,'comp_nth').code,
 C.sequence(r,'fast-prefix',false,'comp_prefix').code,C.queries(q,'adaptive-rational-query','queries',false,'comp_batch').code,
 C.queries(edge,'adaptive-rational-query','queries',false,'comp_edge').code];
A.match(pieces[0],/ordered_compositions/);A.match(pieces[1],/PROVEN/);A.match(pieces[3],/sigma_rq_nth/);
const nth=[0n,1n,10n,1000n,1000000n,1000000000n,9223372036854775807n],exact=[0,1,10,31,100,256];
const want=exact.map(n=>String(multinomial(n))).concat(nth.map(n=>matrixOracle(set,n)),
 Array.from({length:301},(_,i)=>String(multinomial(i)%mod)),
 mixed.map(n=>matrixOracle(set,n)),mixed.map(n=>matrixOracle([2,4,24],n)));
const args=xs=>'{'+xs.map(x=>'{'+x+'LL}').join(',')+'}';
pieces.push('int main(){for(int n:{'+exact.join(',')+'})std::cout<<comp_exact(n).str()<<"\\n";'+
 'for(long long n:{'+nth.map(n=>n+'LL').join(',')+'})std::cout<<comp_nth(n)<<"\\n";for(int v:comp_prefix(300))std::cout<<v<<"\\n";'+
 'for(int v:comp_batch('+args(mixed)+'))std::cout<<v<<"\\n";for(int v:comp_edge('+args(mixed)+'))std::cout<<v<<"\\n";'+
 'int guard=0;try{comp_exact(257);}catch(const std::runtime_error&){guard++;}try{comp_nth(-1);}catch(const std::runtime_error&){guard++;}'+
 'try{comp_prefix(1<<21);}catch(const std::runtime_error&){guard++;}try{comp_batch({{1000000000001LL}});}catch(const std::runtime_error&){guard++;}if(guard!=4)return 2;}');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-compositions-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,pieces.join('\n'));
 const flags=['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS ordered compositions: 403 cut-enumeration comparisons; '+want.length+' compiled exact, prefix, far nth and sparse query values (plus domain guards).');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
