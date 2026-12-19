'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,I7=855638017n,mod=x=>(x%P+P)%P;
const r=Q.run('sum(((k-l+A[k])^6+a*k^3*A[k]+9)/7,k,l-1,r-1)',{mode:'queries',variables:'r a l',array:'1 2 3 4',queries:'4 7 1'});
A.equal(r.choices[0]?.id,'array-polynomial-moments');
const code=Out.queries(r,'auto','queries',false,'endpoint_moments').code;
const sparse=/if\s*\(\s*!\s*small\s*\)\s*\{\s*moment_sparse_scan/;
const direct=/if\s*\(\s*work\s*>=\s*4096\s*\)\s*\{/;
A.match(code,sparse);A.match(code,direct);
const diagnostic=code.replace(sparse,x=>x.replace('moment_sparse_scan','std::cerr<<"fused";moment_sparse_scan'))
 .replace(direct,x=>x+'std::cerr<<"direct";');
const harness=String.raw`
int main(){try{
 int n,q;if(!(std::cin>>n>>q))return 2;
 std::vector<long long> data(n);for(auto& x:data)std::cin>>x;
 std::vector<eez_sigma_endpoint_moments_query> qs(q);
 for(auto& x:qs)std::cin>>x.r>>x.a>>x.l;
 for(auto x:endpoint_moments(data,qs))std::cout<<x<<'\n';
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
// Independent modular answer by literal array reads and unexpanded
// evaluation of the whole polynomial, not by prefix moments.
function naive(data,[r,a,l]){
 let sum=0n;for(let i=Number(l)-1;i<r;++i){
  const k=BigInt(i),x=data[i];sum+=(k-BigInt(l)+x)**6n+BigInt(a)*k**3n*x+9n;
 }
 return String(mod(sum*I7));
}
const data=Array.from({length:1024},(_,i)=>i%9===0?P*BigInt(i%71-35):BigInt(i)*17374667n-U);
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-array-endpoints-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,diagnostic+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(data,rows){return cp.spawnSync(exe,{input:data.length+' '+rows.length+'\n'+data.join(' ')+'\n'+rows.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0;
 function check(data,rows,route){
  const x=run(data,rows);A.equal(x.status,0,x.stderr||x.error);
  A.equal(x.stderr,route===true?'fused':route||'');
  A.equal(x.stdout.trim(),rows.map(q=>naive(data,q)).join('\n'));checks+=rows.length;
 }
 check(data,[[1024,13,1]],false); // W==U: original short/direct route.
 check(data,[[1024,13,1],[1024,U,1]],true);
 const medium=Array.from({length:32},(_,i)=>[1024-i%11,19*i,(i*31)%99+1]).reverse();
 check(data,medium,true); // 32==U/32 accepted, 33 falls back.
 check(data,[...medium,[1024,19,1]],false);
 const narrow=Array.from({length:44},(_,i)=>[901+i,11*i,900+i]);
 check(data,narrow,false);
 const larger=Array.from({length:8192},(_,i)=>data[i%data.length]);
 const shortRows=Array.from({length:64},(_,i)=>[8192-i*65,91*i,8192-i*65-63]);
 check(larger,shortRows,'direct'); // 4096 scanned cells; sparse, short.
 const last=shortRows.at(-1);last[0]--;
 check(larger,shortRows,false); // 4095 keeps the original small loop.

 check(data,[[1024,203,42],[1022,17,63],[1014,U,33],[25,44,1028],
             [1024,17,1],[984,47,42],[1024,203,42],[1,11,7],[1022,17,63]],true);
 check([],[[1,3,2],[0,0,U]],false);
 check(data,[],false);
 for(const [rows,arr,message] of [
  [[[1025,1,2]],data,/array range outside data/],[[[4,1,0]],data,/array range outside data/],
  [[[1024,U+1n,1]],data,/coordinates/],[[[4,1,1]],[U+1n,2n,3n,4n],/array value out of range/]
 ]){
  const x=run(arr,rows);A.equal(x.status,1,x.stderr);A.equal(x.stdout,'');A.match(x.stderr,message);A.doesNotMatch(x.stderr,/fused/);
 }
 console.log('PASS sparse moment endpoints:',checks,'compiled literal-array comparisons, route thresholds, empty handling and guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
