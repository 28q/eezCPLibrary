'use strict';
const fs=require('node:fs'),C=require('node:child_process'),P=require('node:path'),os=require('node:os'),A=require('node:assert/strict');
const SP=process.env.SIGMA_FAST_D||__dirname;
const Q=require(P.join(SP,'queries')),S=require(P.join(SP,'code-output')),E=require(P.join(SP,'engine')),O=require(P.join(SP,'optimize'));
const src='sum(catalan(k)*catalan(n-k),k,0,m)',project='sum(catalan(x-i)*catalan(i),i,0,y)';
const dir=fs.mkdtempSync(P.join(os.tmpdir(),'sigma-catalan-'));
const r=Q.analyze(src),projected=Q.analyze(project,{variables:'y x'});
A.deepEqual(r.choices.map(p=>p.id),['catalan-convolution-prefix']);
A.deepEqual(projected.choices.map(p=>p.id),['project-catalan-convolution-prefix']);
for(const s of ['sum(catalan(k)*catalan(n+k),k,0,m)','sum(catalan(k)*catalan(n-k),k,1,m)','sum(catalan(k)*catalan(m-k),k,0,m)','sum(catalan(k)*catalan(n-k),k,0,n+m)']){
 A.ok(!Q.analyze(s).choices.some(p=>p.id.endsWith('catalan-convolution-prefix')));
}
A.throws(()=>S.queries(r,'auto','grid'),/矩形全表/);
A.throws(()=>S.queries(projected,'auto','grid'),/矩形全表/);
const sol=S.queries(r,'auto','queries',true,'cat_partial'),proj=S.queries(projected,'auto','queries',true,'cat_swapped');
for(const [tag,code] of [['seq',sol.code],['swap',proj.code]]){
 const file=P.join(dir,tag+'.cpp');fs.writeFileSync(file,code);
 C.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',P.join(dir,tag)],{stdio:'inherit'});
}
function call(tag,pts){
 const input=pts.length+'\n'+pts.map(q=>q.join(' ')).join('\n')+'\n';
 const text=C.execFileSync(P.join(dir,tag),[],{encoding:'utf8',input}).trim();
 return text?text.split('\n'):[];
}
A.deepEqual(call('seq',[]),[]);
const small=[];
for(let n=0;n<=47;n++)for(let m=0;m<=n;m++)small.push([n,m]);
const expected=small.map(([n,m])=>String(O.residue(Q.evaluateAt(r.ast,{n,m}))));
A.deepEqual(call('seq',small),expected);
A.deepEqual(call('swap',small.map(([n,m])=>[m,n])),expected);
for(const [input,err] of [['1\n4 5\n','requires 0 <= m <= n'],['1\n2097152 0\n','index < 2^21'],['1\n-1 0\n','coordinates must be']]){
 const z=C.spawnSync(P.join(dir,'seq'),[],{encoding:'utf8',input});
 A.equal(z.status,1);A.equal(z.stdout,'');A.ok(z.stderr.includes(err),z.stderr);
}
const MOD=998244353n,N=2499;
function mod(x){x%=MOD;return x<0n?x+MOD:x;}
function pow(x,n){for(var a=1n;n;x=x*x%MOD,n>>=1n)if(n&1n)a=a*x%MOD;return a;}
const f=[1n];for(let i=1;i<=2*(N+1);i++)f[i]=f[i-1]*BigInt(i)%MOD;
const catalan=Array.from({length:N+2},(_,n)=>f[2*n]*pow(f[n]*f[n+1]%MOD,MOD-2n)%MOD);
let rng=465359,rand=k=>(rng=(Math.imul(1664525,rng)+1013904223)>>>0)%k;
const medium=Array.from({length:1600},()=>{let n=rand(N+1);return [n,rand(n+1)];});
A.deepEqual(call('seq',medium),medium.map(([n,m])=>String(mod(Array.from({length:m+1},(_,i)=>catalan[i]*catalan[n-i]).reduce((a,b)=>a+b,0n)))));
const M=(1<<21)-1;
const tail=call('seq',[[M,0],[M,M],[M,M-1],[M,(M-1)/2]]).map(BigInt);
A.equal(tail[1],mod(tail[0]*BigInt(4*M+2)*pow(BigInt(M+2),MOD-2n)));
A.equal(tail[2],mod(tail[1]-tail[0]));A.equal(tail[3],mod(tail[1]*((MOD+1n)/2n)));
console.log('PASS:',2*small.length+medium.length+tail.length,'C++ values plus grid rejection, empty/invalid/limit inputs, generated custom names and coordinate projection');
