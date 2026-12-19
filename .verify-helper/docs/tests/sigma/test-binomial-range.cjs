'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const src=process.argv[2]||__dirname, load=n=>require(path.resolve(src,n+'.js'));
const E=load('engine'),O=load('optimize'),Q=load('queries'),C=load('code-output');
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-bw-'));
const MOD=998244353n, mod=x=>(x%MOD+MOD)%MOD;
const pow=(x,k)=>{let r=1n;for(x=mod(x);k;x=x*x%MOD,k>>=1n)if(k&1n)r=r*x%MOD;return r};
const raw=[],cases=[];
const p0=k=>k*k+1n,p1=k=>k**6n-2n*k**3n+3n;
function emitted(expr,a,b,weight,opts={}) {
 const r=Q.analyze(expr,{queries:'5 1 3\n6 0 2\n4 2 6',variables:'n l r',...opts});
 const id='binomial-weighted-range',plan=r.choices.find(x=>x.id===id);
 assert.ok(plan,expr);
 const name='br_case_'+raw.length, out=C.queries(r,id,'queries',false,name);
 raw.push(out.code);
 return {r,name,type:out.symbols.query,a,b,weight};
}
const A=emitted('sum((k^2+1)*binomial(n,k)*2^k,k,l,r)',2n,1n,p0);
assert.deepEqual(A.r.values.map(x=>String(x.value)),['1020','325','712']);
const B=emitted('sum((k^6-2*k^3+3)*binomial(n,k)*(-3/2)^k,k,l,r)',-3n,2n,p1);
const C0=emitted('sum((k+4)*binomial(n,k)*0^k,k,l,r)',0n,1n,k=>k+4n);
const D=emitted('sum(binomial(n,k)*(-1)^k,k,l,r)',-1n,1n,k=>1n);
const F=emitted('sum(binomial(n,k),k,l,r)',1n,1n,k=>1n);
const F2=emitted('sum(binomial(n,k)*2^k,k,l,r)',2n,1n,k=>1n);
const G=emitted('sum((k^3/7 - 1)*binomial(n,k)*b^k,k,l,r)',4n,1n,k=>k**3n*pow(7n,MOD-2n)-1n,{parameters:'b=4'});
const vector=(s,rows)=>'std::vector<'+s.type+'>{'+rows.map(a=>'{'+a.join(',')+'}').join(',')+'}';
const check=(s,rows,expected)=>cases.push('check('+s.name+'('+vector(s,rows)+'),std::vector<int>{'+expected.join(',')+'});');
let seed=87, rand=n=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed%n;};
for(const s of [A,B,C0,D,F,G]){
 const rows=[[0,0,0],[0,1,2],[5,0,99],[5,5,5],[5,3,2],[15,1,99],[15,9,14],[16,0,16],[40,1,99]];
 for(let i=0;i<200;i++)rows.push([rand(70),rand(75),rand(75)]);
 const ex=rows.map(([n,l,r])=>O.residue(Q.evaluateAt(s.r.ast,{n,l,r})));
 check(s,rows,ex);
}
function smallChoose(a,k){
 if(k<0n||a<k)return 0n;
 let c=1n;for(let j=1n;j<=k;j++)c=c*(a-j+1n)/j;
 return c;
}
function chooseOracle(n,k) {
 // Independent exact arithmetic for small high and low digits. For the
 // near-p rows use the explicit expansion of (1+x)^(-1), ^(-2), ^(-3).
 const lo=n%MOD, j=k%MOD, u=n/MOD, h=k/MOD;
 if(j>lo)return 0n;
 let bin;
 if(j<1200n||lo-j<1200n)bin=smallChoose(lo,j<lo-j?j:lo-j);
 else if(lo===MOD-1n)bin=j&1n?-1n:1n;
 else if(lo===MOD-2n)bin=(j&1n?-1n:1n)*(j+1n);
 else if(lo===MOD-3n)bin=(j&1n?-1n:1n)*(j+2n)*(j+1n)/2n;
 else throw new Error('large oracle input not covered');
 return mod(smallChoose(u,h)*bin);
}
function independent(s,n,l,r){
 let sum=0n;const a=mod(s.a*pow(s.b,MOD-2n));
 for(let k=l;k<=r&&k<=n;k++)sum=mod(sum+s.weight(k)*chooseOracle(n,k)*pow(a,k));
 return sum;
}
const P=MOD, L=500000000n;
const large=[
 [P-1n,L,L+300n],[P-2n,L,L+500n],[P-3n,L,L+800n],
 [2n*P-2n,P-700n,P+700n],[3n*P+30n,2n*P-40n,2n*P+40n],
 [1000000000000n,999999999987n,1000000000000n],
 [1000n*P+8n,998n*P+7n,998n*P+40n],[1001n*P+124n,1000n*P-300n,1000n*P+200n],
 [P+1n,0n,12n],[P+1n,P-2n,P+3n],[P*2n+4n,P-1n,P+10n],
];
for(const s of [A,B,C0,D,F,G])check(s,large,large.map(x=>independent(s,...x)));

// Compare closed/complement paths on enormous ranges to sparse support
// (small low digit ⇒ at most (N_high+1)(N_low+1) nonzero terms).
function sparseOracle(s,n,l,r){
 let sum=0n;const a=mod(s.a*pow(s.b,MOD-2n));
 for(let h=0n;h<=n/MOD;h++)for(let k=0n;k<=n%MOD;k++){
  const pos=h*MOD+k;if(pos<l||pos>r)continue;
  sum=mod(sum+s.weight(pos)*mod(smallChoose(n/MOD,h)*smallChoose(n%MOD,k))*pow(a,pos));
 }
 return sum;
}
const wide=[[20n*P+17n,0n,20n*P+17n],[30n*P+11n,3n*P+2n,23n*P+13n],[10n*P+7n,1n,P*8n+1n]];
for(const s of [A,B,D,F])check(s,wide,wide.map(x=>sparseOracle(s,...x)));
const giantRow=[[P-1n,100n,700000000n]];
// Alternating binomial on row p-1 is constantly 1.
check(D,giantRow,[mod(giantRow[0][2]-giantRow[0][1]+1n)]);
check(F,giantRow,[(giantRow[0][2]-giantRow[0][1]+1n)%2n]);
check(F2,giantRow,[mod(pow(-2n,100n)*(1n-pow(-2n,700000000n-99n))*pow(3n,MOD-2n))]);
assert.ok(Q.analyze('sum(-binomial(n,k),k,l,r)').choices.some(x=>x.id==='binomial-weighted-range'));
cases.push('try{'+A.name+'('+vector(A,[[600000000,290000000,290000001]])+');throw 4;}catch(const std::runtime_error& e){if(std::string(e.what()).find("4000000")==std::string::npos)throw;}');
assert.ok(!Q.analyze('sum(binomial(n,k)*x^k,k,l,r)').choices.some(x=>x.id==='binomial-weighted-range'));
assert.ok(!Q.analyze('sum(k^7*binomial(n,k),k,l,r)').choices.some(x=>x.id==='binomial-weighted-range'));
const guard=Q.analyze('sum(binomial(n-3,k),k,l,r)',{queries:'0 0 2',variables:'n l r'});
const guardCpp=C.queries(guard,'binomial-weighted-range','queries',false,'guard');
raw.push(guardCpp.code);
cases.push('try{guard(std::vector<'+guardCpp.symbols.query+'>{{0,0,2}});throw 5;}catch(const std::runtime_error&){}');
const oracle=`
void check(const std::vector<int>& got,const std::vector<int>& want){
 if(got!=want){for(size_t i=0;i<got.size()&&i<want.size();i++)if(got[i]!=want[i]){
  std::cerr<<i<<": "<<got[i]<<" != "<<want[i]<<"\\n";break;}throw std::runtime_error("mismatch");}
}
`;
try{
 const cpp=path.join(tmp,'check.cpp'),bin=path.join(tmp,'check');
 fs.writeFileSync(cpp,raw.join('\n')+oracle+'int main(){\n'+cases.join('\n')+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-O2','-std=c++17',cpp,'-o',bin],{stdio:'inherit'});
 cp.execFileSync(bin,[],{stdio:'inherit'});
 console.log('PASS weighted binomial-range: exact Q, large digit-boundary oracles, dispatch and limit guards');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
