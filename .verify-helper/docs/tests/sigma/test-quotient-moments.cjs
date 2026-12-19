const assert = require('node:assert/strict'), fs = require('node:fs'), os = require('node:os');
const path = require('node:path'), cp = require('node:child_process');
const Q = require('./queries.js'), C = require('./code-output.js'), O = require('./optimize.js');
const tmp = fs.mkdtempSync(path.join(os.tmpdir(),'sigma-qp-'));
let snippets = [], checks = [];
function add(expr,variables,opts={}) {
 const r=Q.analyze(expr,{...opts,variables,queries:variables.split(' ').fill(0).join(' ')});
 assert.equal(r.choices[0]?.id,'quotient-moments',expr);
 const name='lane_'+snippets.length;
 const out=C.queries(r,'quotient-moments','queries',false,name);
 snippets.push(out.code);
 assert.ok(out.code.includes('quotient_moment_prefix'));
 return {r,name,type:out.symbols.query};
}
function vector({type},rows) {return 'std::vector<'+type+'>{'+rows.map(row=>'{'+row.join(',')+'}').join(',')+'}';}
function compare(suite,rows) {
 const expected=rows.map(row=>String(O.residue(Q.evaluateAt(suite.r.ast,Object.fromEntries(suite.r.variables.map((v,i)=>[v,row[i]]))))));
 checks.push('check('+suite.name+'('+vector(suite,rows)+'), std::vector<int>{'+expected.join(',')+'});');
}
const A=add('sum(floor(n/k),k,1,n)','n');
const B=add('sum((k^4-3*k+2/3)*floor(a/k)^4,k,l,r)','r a l');
const R=add('sum((k^4-2*k^3+1)*(n-floor(n/k)*k),k,l,r)','n r l');
const Cnt=add('sum(divisors(k),k,l,r)','l r');
const Sm=add('sum(divisorsum(k),k,l,r)','r l');
const H=add('sum((k^3-2*k+3)*floor(n/k),k,1,u)','u n');
const E=add('sum((k+1)*floor((a+b)/k)*floor((a+b)/k)^2,k,l,r)','a b l r');
const Empty=add('sum(0*floor(n/k),k,1,n)','n');
const Fixed=add('sum((k+b)*floor(n/k),k,1,n)','n',{parameters:'b=2'});
for(const bad of ['sum(k^5*floor(n/k),k,1,n)','sum(floor(n/k)^5,k,1,n)',
  'sum((n-k*floor(m/k)),k,1,n)','sum(floor(k/n),k,1,n)','sum(floor(n/k^2),k,1,n)',
  'sum((k/998244353)*floor(n/k),k,1,n)'])
 assert.ok(!Q.analyze(bad).choices.some(p=>p.id==='quotient-moments'),bad);
let seed=32,rand=n=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed%n;};
const ints=Array.from({length:157},(_,i)=>[i]);
compare(A,ints);
compare(Empty,ints);
compare(Fixed,ints);
const triples=Array.from({length:160},()=>[rand(160),1+rand(110),rand(111)]);
compare(B,triples.map(([n,l,r])=>[r,n,l]));
compare(R,triples.map(([n,l,r])=>[n,r,l]));
compare(E,triples.map(([n,l,r])=>[n,rand(100),l,r]));
compare(Cnt,triples.map(([,l,r])=>[l,r]));
compare(Sm,triples.map(([,l,r])=>[r,l]));
compare(H,triples.map(([n,l,r])=>[r+l,n]));
checks.push(`
  const long long U=1000000000000LL,L=U-9;
  check(${A.name}(${vector(A,[[1e12],[998244353],[999998000001]])}),{summatory(U,false),summatory(998244353,false),summatory(999998000001LL,false)});
  check(${Cnt.name}(${vector(Cnt,[[1e12-9,1e12],[1,1e12]])}),{norm(summatory(U,false)-summatory(L-1,false)),summatory(U,false)});
  check(${Sm.name}(${vector(Sm,[[1e12,1e12-9],[1e12,1]])}),{norm(summatory(U,true)-summatory(L-1,true)),summatory(U,true)});
  check(${B.name}(${vector(B,[[1e12,1e12,1e12-9]])}),{narrow(U,L,U,false)});
  check(${R.name}(${vector(R,[[1e12,1e12,1e12-9]])}),{narrow(U,L,U,true)});
  check(${R.name}(${vector(R,[[998244354,1e12,1e12-9]])}),{narrow(998244354,L,U,true)});
`);
checks.push(`try{${R.name}(${vector(R,[[1,1,0]])}); throw 1;}catch(const std::runtime_error&){}
  try{${E.name}(${vector(E,[[1e12,1,1,3]])}); throw 2;}catch(const std::runtime_error&){}
  try{${R.name}(${vector(R,[[1e12+1,1,1]])}); throw 4;}catch(const std::runtime_error&){}
  check(${Cnt.name}(${vector(Cnt,[[1,0]])}),{0});`);
const grid=C.queries(A.r,'quotient-moments','grid',false,'grid_case');
snippets.push(grid.code);
checks.push('auto g=grid_case(std::array<long long,1>{12}); if(g.size()!=13||g[0].value!=0||g[12].value!=35)throw 3;');
const oracle=`
using wide=__int128;
constexpr long long P=998244353;
int norm(wide x){return (x%P+P)%P;}
int summatory(long long n,bool weighted){
 wide ans=0;for(long long i=1,j;i<=n;i=j+1){
  long long q=n/i;j=n/q;
  ans+=(weighted?wide(i+j)*(j-i+1)/2:wide(j-i+1))*q;
 }return norm(ans);
}
int narrow(long long n,long long l,long long r,bool rem){
 int ans=0;
 for(long long k=l;k<=r;k++){
  long long a=k%P, a2=a*a%P, a3=a2*a%P, a4=a2*a2%P;
  long long c=n/k%P;
  if(rem)ans=norm(ans+wide(a4-2*a3+1)*(n%k));
  else ans=norm(ans+wide(a4-3*a+2*(P+1)/3)*(wide(c)*c%P)*(wide(c)*c%P));
 }
 return ans;
}
void check(const std::vector<int>& a,const std::vector<int>& b){
 if(a!=b){for(size_t i=0;i<a.size()&&i<b.size();++i)if(a[i]!=b[i]){
  std::cerr<<"mismatch "<<i<<" "<<a[i]<<" != "<<b[i]<<"\\n";break;
 }throw std::runtime_error("failed test");}
}
`;
try{
 const cpp=path.join(tmp,'verify.cpp'), bin=path.join(tmp,'verify');
 fs.writeFileSync(cpp,snippets.join('\n')+oracle+'\nint main(){\n'+checks.join('\n')+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-O2','-std=c++17',cpp,'-o',bin],{stdio:'inherit'});
 cp.execFileSync(bin,[],{stdio:'inherit'});
 console.log('PASS quotient moments: exact evaluator, 10^12 checks, aliases, grid, domain guards');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
