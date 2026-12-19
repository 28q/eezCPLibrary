'use strict';
// node test-sigma-output.cjs  (GCC/Clang C++17; set BOOST_INCLUDE for the optional exact case)
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const D=require('./code-output'),E=require('./engine'),Q=require('./queries'),G=require('./query-cpp');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-public-')),cxx=process.env.CXX||'g++';
function checked(program,args,opts={}) {
 const r=cp.spawnSync(program,args,{encoding:'utf8',timeout:120000,...opts});
 if(r.error||r.status!==0)throw Error(r.error||r.stderr||('exit '+r.status));return r.stdout.trim().replace(/\r/g,'');
}
function binary(name,src,flags=[]) {
 const file=path.join(dir,name+'.cpp'),exe=path.join(dir,name);fs.writeFileSync(file,src);
 checked(cxx,['-std=c++17','-O1',...flags,file,'-o',exe]);return exe;
}
try{
 assert.equal(D.publicName(), 'solve');assert.equal(D.publicName('  '),'solve');assert.equal(D.publicName(' power_sum  '),'power_sum');
 for(const n of ['class','char8_t','consteval','std','main','_x','ab__cd','eez_sigma_foo','2n','x-y','a::b','a();','bad\nname'])assert.throws(()=>D.publicName(n),/関数名/);
 const a=E.analyze('n^2'),s=Q.analyze('stirling2(n,m)'),d=Q.analyze('distinct(n,m)'),flat=Q.analyze('auto+class*template');
 assert.equal(G.resolvePlan(s,'auto').id,'auto-stirling2');assert.equal(G.resolvePlan(d,'auto').id,'auto-distinct');assert.equal(G.resolvePlan(flat,'auto').id,flat.choices[0].id);
 const sn=[D.sequence(a,'fast-nth',false,'n'),D.sequence(a,'fast-prefix',false,'prefix'),
           D.queries(s,'auto','queries',false,'stirling'),D.queries(d,'auto','queries',false,'queries'),
           D.queries(flat,'auto','grid',false,'grid_eval')];
 for(const item of sn){assert.ok(item.code.startsWith('// Source: https://28q.github.io/eezCPLibrary/\n'));assert.match(item.signature,new RegExp(' '+item.symbols.name+'\\('));assert.match(item.example,new RegExp(item.symbols.name+'\\('));assert.ok(!item.code.includes('using namespace std;\nnamespace'));assert.ok(!item.code.includes('int main()'));}
 const boost=process.env.BOOST_INCLUDE,boostFlag=boost?['-I'+boost]:[];
 if(boost)sn.push(D.sequence(E.analyze('harmonic(n)'),'direct',false,'harm'),D.sequence(E.analyze('harmonic(n)'),'recurrence',false,'harm_rec'));
 const harness=sn.map(i=>i.code).join('\n')+'\n#include <cassert>\n'+String.raw`
int main(){
 assert(n(10)==100 && prefix(3)==std::vector<int>({0,1,4,9}));
 assert((queries({3,-1,-1,2,7,2},{{0,2},{1,1},{0,5}})==std::vector<int>{2,1,4}));
 std::vector<long long> a(100);for(int i=0;i<100;++i)a[i]=i%11;std::vector<eez_sigma_queries_query> q;std::vector<int> ref;
 for(int i=0;i<100;++i){int r=std::min(99,i+20);q.push_back({i,r});ref.push_back(std::min(11,r-i+1));}assert(queries(a,q)==ref);assert(queries(a,{}).empty());
 bool bad=false;try{queries(a,{{0,100}});}catch(const std::exception&){bad=true;}assert(bad);
 auto grid=grid_eval({1,1,1});assert(grid.size()==8&&grid.front().value==0&&grid.back().value==2);
 std::vector<eez_sigma_stirling_query> sq;std::vector<int> want;
 std::vector<int> row(402);row[0]=1;constexpr long long p=998244353;
 // A dense block selects row DP. A single n=400 selects convolution.
 for(int n=0;n<=400;++n){if(n<60)for(int k=0;k<=n+2;++k){sq.push_back({n,k});want.push_back(row[k]);}
 if(n==400){auto r=stirling({{400,100},{400,250},{400,20}});assert(r[0]==row[100]&&r[1]==row[250]&&r[2]==row[20]);break;}
 for(int k=n+1;k>=1;--k)row[k]=(row[k-1]+k*(long long)row[k])%p;row[0]=0;}
 assert(stirling(sq)==want);
 const long long H=1000000000000LL;long long power=1,base=2;
 for(long long e=H-1;e;e/=2){if(e%2)power=power*base%p;base=base*base%p;}
 std::vector<int> edges={1,0,1,0,1,int((power+p-1)%p)};
 assert(stirling({{0,0},{H,0},{H,1},{H-1,H},{H,H},{H,2}})==edges);
`+(boost?'assert(harm(5).str()=="137/60"&&harm_rec(5).str()=="137/60");':'')+'\n}\n';
 checked(binary('combined',harness,boostFlag),[]);
 const named=D.sequence(a,'fast-nth',true,'n');assert.equal(checked(binary('main-shadow',named.code),[],{input:'11\n'}),'121');
 const namedGrid=D.queries(flat,'auto','grid',true,'upper_bounds');assert.equal(checked(binary('grid-main',namedGrid.code),[],{input:'0 0 0\n'}),'0 0 0 0');
 console.log('PASS: identifier validation, reusable named C++ APIs, two adaptive query families vs independent oracles, grid, optional main, provenance. Exact Boost:',!!boost);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
