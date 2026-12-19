'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-binomial-range.js').subsetChain;
const main='sum(C(n,k)*C(k,m),k,l,r)';
const alt='sum((-1)^k*C(n,k)*C(k,m),k,l,r)';
const compl='sum(C(k,k-m)*C(n,n-k),k,l,r)';
const signed='sum((-1)^k*C(n,k)*C(k,m),k,-l,r)';
const match=s=>S.match(E.parse(s,null)), plain=match(main), alternating=match(alt), complement=match(compl);
function choose(n,k){
 if(k<0n||k>n)return 0n;
 k=k<n-k?k:n-k;let a=1n;
 for(let j=1n;j<=k;j++)a=a*(n-k+j)/j;
 return a;
}
function brute(n,m,l,r,sign){
 let s=0n;
 for(let k=l<0n?0n:l;k<=r&&k<=n;k++)s+=(sign&&k&1n?-1n:1n)*choose(n,k)*choose(k,m);
 return s;
}
let checked=0;
for(let n=0n;n<=8n;n++)for(let m=0n;m<=9n;m++)for(let l=-2n;l<=10n;l++)for(let r=-2n;r<=10n;r++){
 const env={n,m,l,r};
 for(const [p,a] of [[plain,false],[alternating,true],[complement,false]]){
  A.equal(String(S.evalAt(p,env)),String(brute(n,m,l,r,a)));checked++;
 }
}
const wildcard=Q.run(main,{mode:'queries',queries:'8 2 3 5\n4 6 0 4\n1000000000000 2 4 7'});
A.equal(wildcard.choices[0]?.id,S.ID);A.equal(wildcard.choices[0]?.proven,true);
A.deepEqual(wildcard.values.map(x=>String(x.value)),['1148','0',String(brute(1000000000000n,2n,4n,7n,false))]);
A.equal(Q.run('sum(C(n,k)*C(k,2),k,l,r)',{mode:'queries'}).choices[0]?.id,'binomial-weighted-range');
A.equal(Q.run('sum(C(n,k)*C(k,9),k,l,r)',{mode:'queries'}).choices[0]?.id,S.ID);
A.equal(Q.run('sum(C(n,k)*C(k,m),k,-2,r)',{mode:'queries',queries:'5 0 0'}).values[0].value.toString(),'1');
A.match(Q.run('sum(C(n,k)*C(k,m),k,0,n)',{mode:'queries',queries:'40000 0'}).values[0].error,/4万bit/);
A.match(Q.run(main,{mode:'queries',queries:'100000 0 15000 15001'}).values[0].error,/2048/);
for(const s of [
 'sum(C(n,k)*C(m,k),k,l,r)',
 'sum(C(n,k)*C(k,m+1),k,l,r)',
 'sum(C(n,k)*C(k/2,m),k,l,r)',
 'sum(C(n,k)*C(k,m),k,k,r)',
 'sum(C(n,k)*C(k,m)*(-1)^(k+1),k,l,r)',
 'sum(C(n,k)*C(k,m)*2^k,k,l,r)',
 'sum(C(n,k)*C(k,m)^2,k,l,r)',
 'sum(C(n,k)*C(k,1/2),k,l,r)',
 'sum(C(k,k)*C(k,m),k,l,r)'
])A.equal(match(s),null,s);
const P=998244353n,BIG=1000000000000n;
const fp=(x,n)=>{let r=1n;for(;n;n>>=1n,x=x*x%P)if(n&1n)r=r*x%P;return r;};
const norm=a=>(a%P+P)%P;
function digit(n,k){
 if(k>n)return 0n;
 const s=k<n-k?k:n-k;
 let top=1n,bot=1n;
 for(let j=1n;j<=s;j++){top=top*(n-s+j)%P;bot=bot*j%P;}
 return top*fp(bot,P-2n)%P;
}
function lucas(n,k){
 if(k<0||k>n)return 0n;
 let a=1n;for(;n||k;n/=P,k/=P)a=a*digit(n%P,k%P)%P;
 return a;
}
function sparseOracle([n,m,l,r],a){
 let s=0n;for(let k=l<0n?0n:l;k<=r&&k<=n;k++)s+=lucas(n,k)*lucas(k,m)*(a&&k&1n?-1n:1n);
 return String(norm(s));
}
const rows=[
 [0n,0n,0n,9n],[0n,1n,0n,9n],[9n,9n,9n,9n],[12n,3n,4n,7n],[12n,3n,0n,2n],[9n,7n,8n,7n],
 [P-1n,P-3n,P-4n,P+3n],[P+5n,3n,P-2n,P+4n],[P+5n,P+1n,P-2n,P+9n],
 [2n*P,1n,0n,10n],[3n*P+8n,2n*P+6n,2n*P,2n*P+15n],[BIG,2n,7n,11n],
 [BIG,0n,BIG-10n,BIG],[BIG,BIG-2n,BIG-7n,BIG],
];
for(let a=0n;a<84n;a++){
 const n=(a*a+31n)%73n,m=a*19n%80n,l=a*31n%70n,r=l+(a%17n);
 rows.push([n,m,l,r]);
}
const recipe=(s,name)=>C.queries(Q.run(s,{mode:'queries'}),S.ID,'queries',false,name).code;
const args=a=>'{'+a.map(x=>'{'+x.map(y=>y+'LL').join(',')+'}').join(',')+'}';
const negRows=rows.filter(x=>x[3]<=128n);
const allSource='sum(C(n,k)*C(k,m),k,0,n)',allAlt='sum((-1)^k*C(n,k)*C(k,m),k,0,n)';
const all=[[0n,0n],[9n,9n],[15n,2n],[P+4n,3n],[BIG,4n],[BIG,BIG]];
const want=rows.map(x=>sparseOracle(x,false)).concat(rows.map(x=>sparseOracle(x,true)),rows.map(x=>sparseOracle(x,false)),
 negRows.map(([n,m,l,r])=>sparseOracle([n,m,-l,r],true)),
 all.map(([n,m])=>String(lucas(n,m)*fp(2n,n-m)%P)),
 all.map(([n,m])=>String(n===m?norm(n&1n?-1n:1n):0n)));
const sources=[recipe(main,'mark'),recipe(alt,'mark_signed'),recipe(compl,'mark_complement'),recipe(signed,'mark_negative_left'),recipe(allSource,'mark_full'),recipe(allAlt,'mark_full_alt')];
sources.push('int main(){'+['mark','mark_signed','mark_complement','mark_negative_left','mark_full','mark_full_alt'].map((name,i)=>'for(int v:'+name+'('+args(i<3?rows:i===3?negRows:all)+'))std::cout<<v<<"\\n";').join('')+
 'int guarded=0;try{mark({{100000000,50000000,50000000,50000000}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("work limit")!=std::string::npos)guarded++;}'+
 'try{mark({{1000000000001LL,1,0,2}});}catch(const std::runtime_error&){guarded++;}if(guarded!=2)return 2;}');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-marked-subsets-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,sources.join('\n'));
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS marked subset chains:',checked,'independent exact checks;',want.length,'compiled modular, full, signed, negative-bound and Lucas tests.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
