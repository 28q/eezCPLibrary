'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-rectangle-differences.js').latticeSelector;
const wrapped=body=>'sum(sum(sum('+body+',k,-e,f),j,-c,d),i,-a,b)';
const max3=wrapped('max(max(i,j),k)');
const med3=wrapped('max(max(min(i,j),min(j,k)),min(i,k))');
const asym=wrapped('max(i,min(j,k))');
const capped=wrapped('min(max(max(i,j),k),u-v)');
const threeCaps=wrapped('min(u,max(min(i,17),max(j,min(k,-u))))');
const signed=med3.replace('i,-a,b','i,a-b,b-a').replace('j,-c,d','j,c-d,d-c');
const guard=max3.replace('i,-a,b','i,a,b').replace('k,-e,f','k,-e,f+1000000000000');
const index=['i','j','k','x','y','z','w'],letters=['a','b','c','d','e','f','g'];
function maxCube(d){
 let body=index.slice(0,d).reduce((u,v)=>'max('+u+','+v+')');
 for(let i=d-1;i>=0;i--)body='sum('+body+','+index[i]+',0,'+letters[i]+')';
 return body;
}
const four=maxCube(4),five=maxCube(5),six=maxCube(6);
const plan=s=>S.match(E.parse(s,null));
for(const s of [max3,med3,asym,capped,threeCaps,signed,guard,four,five,six])A.equal(plan(s)?.proven,true,s);
for(const s of [
 maxCube(2),maxCube(7),wrapped('i+j+k'),wrapped('max(i+j,k)'),wrapped('max(2*i,j)'),
 wrapped('max(i,min(i,3))'),wrapped('max(max(i,j),abs(k))'),
 max3.replace('j,-c,d','j,-c,i+d'),max3.replace('k,-e,f','k,i,f'),
 max3.replace('k,-e,f','j,-e,f'),max3.replace('i,-a,b','i,-a,b+k'),
 wrapped('max(min(i,1),max(min(j,2),max(min(k,3),4)))')
])A.equal(plan(s),null,s);
const P=998244353n,T=1000000000000n,norm=x=>String((x%P+P)%P);
const hi=(x,y)=>x>y?x:y,lo=(x,y)=>x<y?x:y;
const maximum=x=>x.reduce(hi);
const median=x=>[...x].sort((a,b)=>a<b?-1:a>b?1:0)[1];
function cartesian(box,score){
 let v=0n;const selected=[];
 function walk(j){
  if(j===box.length){v+=score(selected);return;}
  for(let x=box[j][0];x<=box[j][1];x++){selected[j]=x;walk(j+1);}
 }
 walk(0);return v;
}
function positiveMoments(N,d){
 // Independent binomial telescoping: (N+1)^(e+1)-1 =
 // Σ_{j=0}^e C(e+1,j) Σ_{i=1}^N i^j.
 const moments=[];let row=[1n];
 for(let e=0;e<=d;e++){
  row=Array.from({length:e+2},(_,j)=>(row[j-1]||0n)+(row[j]||0n));
  let x=(N+1n)**BigInt(e+1)-1n;
  for(let j=0;j<e;j++)x-=row[j]*moments[j];
  A.equal(x%BigInt(e+1),0n);moments.push(x/BigInt(e+1));
 }
 return moments;
}
const M=positiveMoments(T,6),W=T+1n;
let seed=8197;const rand=n=>BigInt((seed=(Math.imul(seed,1664525)+1013904223)>>>0)%n);
const maxRows=[],medRows=[],asymRows=[],caps=[],triple=[],sgn=[];
const keys='a b c d e f';
for(let i=0;i<280;i++){
 const x=Array.from({length:6},()=>rand(6)),[a,b,c,d,e,f]=x,box=[[-a,b],[-c,d],[-e,f]];
 const boxSigned=[[a-b,b-a],[c-d,d-c],[-e,f]],u=rand(12),v=rand(12);
 maxRows.push([x,cartesian(box,maximum)]);medRows.push([x,cartesian(box,median)]);
 asymRows.push([x,cartesian(box,([i,j,k])=>hi(i,lo(j,k)))]);
 caps.push([[...x,u,v],cartesian(box,x=>lo(maximum(x),u-v))]);
 triple.push([[...x,u],cartesian(box,([i,j,k])=>lo(u,hi(lo(i,17n),hi(j,lo(k,-u)))))]);
 sgn.push([x,cartesian(boxSigned,median)]);
}
maxRows.push(
 [[0n,T,0n,T,0n,T],T*W**3n-M[3]],
 [[T,0n,T,0n,T,0n],-M[3]],
 [[0n,P,0n,P,0n,P],P*(P+1n)**3n-(P*(P+1n)/2n)**2n]
);
medRows.push(
 [[T,T,T,T,T,T],0n],
 [[0n,T,0n,T,0n,T],W**3n*T/2n],
 [[T,T,0n,0n,0n,0n],0n], // two repeated singleton values determine the median.
);
asymRows.push([[0n,T,0n,T,0n,T],T*W**3n-2n*W*M[2]+M[3]]);
const cap=T/3n,pc=positiveMoments(cap,3);
caps.push(
 [[0n,T,0n,T,0n,T,cap,0n],cap*W**3n-pc[3]],
 [[0n,T,0n,T,0n,T,0n,T],-T*W**3n],
 [[T,T,T,T,T,T,0n,0n],-positiveMoments(T,3)[3]]
);
const cubes=[];
for(const D of [4,5,6]){
 const values=Array.from({length:75},()=>{
  const x=Array.from({length:D},()=>rand(4));return [x,cartesian(x.map(v=>[0n,v]),maximum)];
 });
 values.push([Array(D).fill(T),T*W**BigInt(D)-M[D]]);
 cubes.push([maxCube(D),'ls_cube_'+D,letters.slice(0,D).join(' '),values]);
}
const sets=[
 [max3,'ls_max',keys,maxRows],[med3,'ls_median',keys,medRows],[asym,'ls_asym',keys,asymRows],
 [capped,'ls_cap',keys+' u v',caps],[threeCaps,'ls_three_caps',keys+' u',triple],
 [signed,'ls_signed',keys,sgn],[guard,'ls_guard',keys,[[[1n,0n,0n,0n,0n,T],0n]]],...cubes
];
const seen=[],out=[];
for(const [source,name,cols,rows] of sets){
 const p=plan(source),vars=cols.split(' ');
 for(const [x,y] of rows){
  const env=Object.fromEntries(vars.map((k,i)=>[k,x[i]]));
  A.equal(String(S.evalAt(p,env)),String(y),source+': '+x);seen.push(norm(y));
 }
 const sample=rows.slice(-4);
 const r=Q.run(source,{mode:'queries',variables:cols,queries:sample.map(x=>x[0].join(' ')).join('\n')});
 A.equal(r.choices[0]?.id,S.ID,source);
 A.deepEqual(r.values.map(x=>String(x.value)),sample.map(x=>String(x[1])));
 const g=C.queries(r,'auto','queries',false,name);
 A.match(g.code,/estimated mask states/);A.match(g.code,/28q.github.io\/eezCPLibrary/);
 out.push({g,name,d:vars.length,rows});
}
A.throws(()=>S.evalAt(plan(guard),{a:0,b:0,c:0,d:0,e:0,f:1}),/10\^12/);
const input=out.map(x=>x.rows.length+'\n'+x.rows.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template <class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${out.map(({g,d,name})=>'read_impl<'+g.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 bool guard=false;
 try{ls_guard({{0,0,0,0,0,1}});}catch(const std::runtime_error& e){guard=std::string(e.what()).find("outside supported range")!=std::string::npos;}
 if(!guard)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-lattice-selector-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,out.map(x=>x.g.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),seen);
 console.log('PASS independent interval selector sums:',seen.length,'independent Cartesian and large order-statistic formulas, exact and generated C++, signed/repeated/capped endpoints, empty scope.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
