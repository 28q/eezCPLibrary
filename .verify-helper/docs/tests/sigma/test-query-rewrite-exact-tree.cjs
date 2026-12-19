'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),Tree=load('sigma-query-exact-tree.js');
const T=1000000000000n,P=998244353n;
const norm=x=>String((x%P+P)%P);
const power='sum(3*(i+2)^e,i,0,n)';
const digits='sum(3*digit_sum(i,10),i,0,n)';
const residue='sum(2*min(mod(i,1000000000000),t),i,0,n)';
const compose='(5+'+power+')/2';
const levels=[0n,1n,7n,256n,257n,P-1n,P,P+1n,T];
const powPrefix=(n,e)=>{
 const N=n+2n;
 if(!e)return n+1n;
 if(e===1n)return N*(N+1n)/2n-1n;
 if(e===2n)return N*(N+1n)*(2n*N+1n)/6n-1n;
 return (N*(N+1n)/2n)**2n-1n;
};
function digitPrefix(n){
 if(n>=T-1n)return 12n*45n*(T/10n)+(n===T?1n:0n);
 let out=0n;
 for(let x=0n;x<=n;x++)out+=BigInt([...String(x)].reduce((sum,d)=>sum+Number(d),0));
 return out;
}
function capPrefix(n,t){
 const w=n<T?n+1n:T,h=w<t?w:t;
 return h*(h-1n)/2n+(w-h)*t;
}
const powerRows=levels.flatMap(n=>[0n,1n,2n,3n].map(e=>[[n,e],3n*powPrefix(n,e),1n]));
const composedRows=powerRows.map(([[n,e],v])=>[[e,n],v+5n,2n]);
const all=[
 [power,'rw_power','n e','rewrite',powerRows],
 [digits,'rw_digits','n','rewrite',[0n,12n,257n,T-1n,T].map(n=>[[n],3n*digitPrefix(n),1n])],
 [residue,'rw_residue','n t','rewrite',[0n,7n,257n,T-1n,T].flatMap(n=>[0n,1n,7n,T/2n,T-1n,T].map(t=>[[n,t],2n*capPrefix(n,t),1n]))],
 [compose,'rw_compose','e n','compose',composedRows],
];
const seen=[],generated=[];
for(const [source,name,variables,kind,rows] of all){
 const report=Q.run(source,{mode:'queries',variables,queries:rows.map(x=>x[0].join(' ')).join('\n')});
 A.ok(kind==='rewrite'?report.choices[0]?.kind==='rewrite':report.choices[0]?.id===kind,source);
 const expected=rows.map(([,n,d])=>d===1n||n%d===0n?String(n/d):n+'/'+d);
 A.deepEqual(report.values.map(x=>x.error??String(x.value)),expected,source);
 const out=C.queries(report,'auto','queries',false,name);
 A.match(out.code,/28q.github.io\/eezCPLibrary/);generated.push({out,name,d:variables.split(' ').length,rows});
 seen.push(...rows.map(([,n,d])=>norm(n*(d===2n?(P+1n)/2n:1n))));
}
const known={id:'test-known'};
const rewrite={kind:'rewrite',id:'rewrite-test',coordinates:['n'],child:known,rewriteSteps:[{proven:true}]};
const direct=Tree.compile([rewrite],{'test-known':(_,env)=>E.q(env.n).add(3)});
A.equal(String(direct({n:9n,irrelevant:20n})),'12');
A.equal(String(direct({})),'3'); // C++ fills the synthetic coordinate with zero.
A.equal(Tree.compile([rewrite],{}),null);
A.equal(Tree.compile([{...rewrite,rewriteSteps:[{proven:false}]}],{'test-known':()=>E.q(5)}),null);
const input=generated.map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template<class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${generated.map(({out,d,name})=>'read_impl<'+out.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-query-rewrite-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.out.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),seen);
 console.log('PASS exact query rewrite:',seen.length,'independent exact/C++ matches at rewritten top-level and nested dispatch, reordered coordinates and unsupported-child guard.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
