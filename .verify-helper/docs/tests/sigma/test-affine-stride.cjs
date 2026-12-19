const E=require('./engine.js'),O=require('./optimize.js'),S=require('./code-output.js');
const assert=require('node:assert/strict'),{mkdtempSync,writeFileSync,rmSync}=require('node:fs');
const {tmpdir}=require('node:os'),{join}=require('node:path'),{execFileSync}=require('node:child_process');

function expand({P,Q},count){
 const terms=[];
 for(let i=0;i<count;i++){
  let c=P[i]||E.q(0);
  for(let j=1;j<=i&&j<Q.length;j++)c=c.sub(Q[j].mul(terms[i-j]));
  terms.push(c.div(Q[0]));
 }
 return terms;
}
const cases=[
 'fibonacci(3*n+2)',
 'lucas(4*n+2)',
 'sum(k^2*fibonacci(3*k+2),k,0,n)',
 'sum(k^2*fibonacci(3*k+2),k,5,n)',
 'sum(sum(j*lucas(2*j+1),j,3,k),k,1,n)',
 'sum(k^2*floor((2*k-3)/5),k,2,n)',
 'sum(k^3*3^k,k,4,n)'
];
const analyzed=cases.map(source=>E.analyze(source));
let checks=0;
for(const r of analyzed){
 assert.equal(r.fast.kind,'rational',r.source);
 assert.equal(r.fast.proven,true,r.source);
 expand(r.fast,40).forEach((c,n)=>{assert.equal(String(c),String(r.seq[n]),r.source+' at '+n);checks++});
}
for(const name of ['fibonacci','lucas'])for(let d=1;d<=6;d++)for(let b=0;b<=5;b++){
 const ast=E.parse(name+'('+d+'*n+'+b+')');
 const r=O.rationalGF(O.simplify(ast));
 assert.ok(r,name+' stride '+d+' offset '+b);
 expand({P:r.a,Q:r.b},40).forEach((c,n)=>{assert.equal(String(c),String(E.evaluate(ast,n)));checks++});
}
for(const src of ['fibonacci((n+1)/2)','fibonacci(50-n)','fibonacci(n-3)','sum(fibonacci(2*k+n),k,5,n)','sum(lucas(2*k),k,129,n)'])
 assert.equal(O.rationalGF(E.parse(src)),null,src);
const offset=E.analyze(cases[3],{start:9});
assert.equal(offset.fast.start,0);
assert.equal(String(expand(offset.fast,9)[1]),'0');

// Independent matrix-power oracle: advance (F_m,F_{m+1}); for the weighted
// test track k^j F_m and k^j F_{m+1}, j=0,1,2, and the accumulated answer.
const mod=998244353n, z=(x)=>(x%mod+mod)%mod;
function mul(A,B){
 return A.map(row=>B[0].map((_,j)=>z(row.reduce((v,x,i)=>v+x*B[i][j],0n))));
}
function pow(A,n){
 let R=A.map((row,i)=>row.map((_,j)=>BigInt(i===j)));
 while(n){if(n&1n)R=mul(R,A);A=mul(A,A);n>>=1n;}
 return R;
}
const fib=i=>pow([[0n,1n],[1n,1n]],i)[0][1];
const luc=i=>{const matrix=pow([[0n,1n],[1n,1n]],i);return z(matrix[0][0]+matrix[1][1]);};
const coeffs=[[1n],[1n,1n],[1n,2n,1n]], mat=Array.from({length:7},()=>Array(7).fill(0n));
for(let j=0;j<=2;j++)for(let i=0;i<=j;i++){
 const c=coeffs[j][i];
 mat[2*j][2*i]=c;mat[2*j][2*i+1]=2n*c;
 mat[2*j+1][2*i]=2n*c;mat[2*j+1][2*i+1]=3n*c;
}
mat[6]=mat[4].slice();mat[6][6]=1n;
const prefix=n=>mul(pow(mat,n),[1n,2n,0n,0n,0n,0n,0n].map(x=>[x]))[6][0];
for(let n=0;n<24;n++)assert.equal(String(prefix(BigInt(n))),String(O.residue(analyzed[2].seq[n])));

const examples=[
 {i:0,oracle:n=>fib(3n*n+2n)},
 {i:1,oracle:n=>luc(4n*n+2n)},
 {i:2,oracle:prefix},
 {i:3,oracle:n=>n<5n?0n:z(prefix(n)-prefix(4n))}
];
const ns=[0n,4n,5n,100n,1000000000000n,9223372036854775807n],want=[];
let code='#include <bits/stdc++.h>\n',main='int main(){\n';
for(const {i,oracle} of examples){
 const output=S.sequence(analyzed[i],'fast-nth',false,'compute').code;
 code+='namespace test'+i+' {\n'+output.replace(/^#include[^\n]*\n/gm,'')+'\n}\n';
 for(const n of ns){main+='std::cout << test'+i+'::compute('+n+'LL) << "\\n";\n';want.push(String(oracle(n)));}
}
const dir=mkdtempSync(join(tmpdir(),'sigma-affine-'));
try{
 const src=join(dir,'test.cpp'),exe=join(dir,'test');
 writeFileSync(src,code+main+'}\n');
 execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',exe],{timeout:120000,stdio:'pipe'});
 assert.deepEqual(execFileSync(exe,[],{encoding:'utf8',timeout:120000}).trim().split(/\r?\n/),want);
}finally{rmSync(dir,{recursive:true,force:true});}
console.log('PASS '+checks+' exact coefficients and '+want.length+' generated C++ answers through LLONG_MAX');
