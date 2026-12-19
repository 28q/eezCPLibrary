'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),cp=require('node:child_process');
const dir=__dirname,E=require(dir+'/engine'),O=require(dir+'/optimize'),C=require(dir+'/cpp'),S=require(dir+'/code-output');
const wd=fs.mkdtempSync(require('node:path').join(require('node:os').tmpdir(),'sigma-exact-'));
const cases=[
 'n','n^2','n+(3/4)^n','0^n','factorial(n)','doublefactorial(n)','binomial(-n,33-n)',
 'sum(rising(1/2,n)+falling(k-2/3,4),k,0,3)','fibonacci(n)','lucas(n)','derangement(n)','schroeder(n)','motzkin(n)','partition(n)','bell(n)','catalan(n)',
 'lah(n,n-2)','eulerian(n,n-3)','stirling1(n,n-3)','stirling2(n,n-3)','stirling1s(n,n-3)',
 'bernoulli(n)','euler(n)','harmonic(n)','harmonic2(n,n-5)','gcd(n,0)','lcm(n-7,n+2)',
 'min(ceil(-n/3),-floor(n/3))+max(abs(-n/5),floor(-n/5))','totient(n+1)','mobius(n+1)','divisors(n+1)','divisorsum(n+1)',
 'sum(prod(i+n,i,2,3)+sum(i,i,-1,2),i,n-1,n+1)','sum(k,k,n,0)','prod(k,k,n,0)',
 '12345678901234567890123456789012345*n+1/31415926535897932384626433'
];
let code='#include <boost/multiprecision/cpp_int.hpp>\n#include <vector>\n#include <string>\n#include <iostream>\n#include <stdexcept>\n',main='int main(){\n',want=[];
function add(id,raw,fn,expected){
 const body=raw.slice(0,raw.lastIndexOf('int main()')).replace(/^#include[^\n]*\n/gm,'');
 code+='namespace case_'+id+' {\n'+S.format(body)+'}\n';
 main+='for(int n=0;n<'+expected.length+';n++)std::cout<<case_'+id+'::'+fn+'(n).str()<<"\\n";\n';
 want.push(...expected.map(String));
}
for(let id=0;id<cases.length;id++){
 const source=cases[id],ast=E.parse(source),result={source,simple:ast,start:0};
 const cpp=C.generateCompact(result);
 assert.ok(!cpp.includes('map<')&&!cpp.includes('F("'));if(id===0){assert.ok(!cpp.includes('choose(')&&!cpp.includes('vector<'));}
 const expected=Array.from({length:24},(_,n)=>E.evaluate(ast,n));
 add(id,cpp,'direct',expected);
}
const q=E.q;
// p1=(t-3) makes t=3 singular, so a_4 must come from samples; a_7
// deliberately disagrees. All subsequent observations agree and can be dropped.
const seq=[1,1,1,1,9,9,9,42,42,42].map(x=>q(x));
const g={proven:false,order:1,degree:1,p:[[q(3),q(-1)],[q(-3),q(1)]]};
const recurrence=C.generateCompact({seq,g,start:0},'recurrence');
assert.ok(recurrence.includes('Q(9),Q(9),Q(9),Q(42)}'));
add(84,recurrence,'coefficient',seq.concat(Array(10).fill(q(42))));
const poly=E.analyze('n^2+1'),base=C.generateCompact(poly,'recurrence');
assert.ok(!base.includes('Q(1522),'));add(85,base,'coefficient',Array.from({length:72},(_,n)=>1+n*n));
// Domain errors remain explicit after specialization.
const guarded=C.generateCompact({simple:E.parse('factorial(n)'),start:0});
code+='namespace guard {\n'+S.format(guarded.slice(0,guarded.lastIndexOf('int main()')).replace(/^#include[^\n]*\n/gm,''))+'}\n';
main+='try{guard::direct(257);return 20;}catch(const std::runtime_error&){}\n}';
fs.writeFileSync(wd+'/compact-check.cpp',code+main);
cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',...(process.env.BOOST_INCLUDE?['-I'+process.env.BOOST_INCLUDE]:[]),wd+'/compact-check.cpp','-o',wd+'/compact-check'],{stdio:'inherit'});
const got=cp.execFileSync(wd+'/compact-check',[],{encoding:'utf8'}).trim().split('\n');
assert.deepEqual(got,want);console.log('PASS: '+want.length+' exact formatted scalar outputs; '+cases.length+' standalone specializations + guessed singularity/disagreement + polynomial recurrence + domain error');
