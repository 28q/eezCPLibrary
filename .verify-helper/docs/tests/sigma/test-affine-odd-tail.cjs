'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-power-product.js').affinePowerSum;
const s='sum(((a-d)*i+b-c)^e,i,-l,r)',p=S.match(E.parse(s,null));
const keys='a b c d e l r',names=keys.split(' ');
const P=998244353n,T=1000000000000n,H=100000000n;
const mod=x=>(x%P+P)%P,norm=x=>String(mod(x)),half=(P+1n)/2n;
function power(x,n){let out=1n;for(x=mod(x);n;n/=2n,x=x*x%P)if(n%2n)out=out*x%P;return out;}
function brute([a,b,c,d,e,l,r]){
 let out=0n;for(let i=-l;i<=r;i++)out+=((a-d)*i+b-c)**e;return out;
}
const sumTail=(a,b,e,L,R)=>{let x=0n;for(let i=L;i<=R;i++)x+=power(a*i+b,e);return mod(x);};
const exact=[],onlyMod=[];
let seed=92187;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
for(let i=0;i<335;i++){
 const a=rand(14),b=rand(28),c=rand(28),d=rand(14),e=rand(10),l=rand(28),r=rand(28);
 const x=[a,b,c,d,e,l,r].map(BigInt);exact.push([x,brute(x)]);
}
exact.push(
 [[1n,0n,0n,0n,524289n,H,H],0n],
 [[1n,0n,0n,0n,P-1n+524289n,T,T],0n],
 [[0n,6n,0n,3n,T-1n,T-4n,T],0n], // A=-3, center k=2.
 [[2n,1n,0n,0n,T-1n,T,T-1n],0n], // Half-integer center.
 [[1n,0n,0n,0n,127n,T-8n,T-5n],(T-7n)**127n+(T-6n)**127n+(T-5n)**127n],
 [[1n,0n,0n,0n,127n,T-5n,T-8n],-((T-7n)**127n+(T-6n)**127n+(T-5n)**127n)],
 [[0n,0n,0n,2n,129n,T-2n,T-1n],(-2n*(T-1n))**129n],
 [[0n,0n,0n,0n,T-1n,T,T],0n],
 [[0n,0n,1n,0n,T-1n,T,T],-(2n*T+1n)],
 [[1n,0n,0n,0n,0n,T,T],2n*T+1n],
);
const w=H+1n;
for(const [a,e,tail,side] of [
 [3n,524289n,0n,1n],[1n,524289n,7n,1n],[2n,524289n,8n,-1n],
 [-2n,P-1n+524289n,6n,1n],[-3n,P-1n+524289n,3n,-1n],
 [7n,81n,3000n,1n],[3n,81n,3000n,-1n]
]){
 const b=mod(-a*(w-1n-side*tail)*half),aPos=a>0n?a:0n,d=a<0n?-a:0n;
 const known=side===1n?sumTail(a,b,e,w-tail,w-1n):sumTail(a,b,e,0n,tail-1n);
 onlyMod.push([[aPos,b,0n,d,e,0n,w-1n],known]);
 // Independent omitted interval: the first p-w positions leave this
 // shifted arithmetic progression as the complement of a full period.
 const take=P-w,orig=mod(b-a*take);
 onlyMod.push([[aPos,orig,0n,d,e,0n,take-1n],-known]);
 onlyMod.push([[aPos,orig,0n,d,e,0n,take-1n+P],-known]);
}
onlyMod.push([[1n,0n,0n,0n,P-1n,T,T],2n*T-2n*(T/P)]); // Zero bases do not count when E>0.
onlyMod.push([[P,0n,0n,0n,524289n,T,T],0n]); // slope is zero in the field.
onlyMod.push([[P,5n,0n,0n,524289n,T,T],power(5n,524289n)*(2n*T+1n)]);
// Offset and complement preserved for even exponents. This oracle uses the
// elementary signed quadratic sum, not the interpolation dispatch.
const N=2n*P-91n,a=13n,b=7n;
onlyMod.push([[a,b,0n,0n,2n,0n,N],
 a*a*N*(N+1n)*(2n*N+1n)/6n+a*b*N*(N+1n)+b*b*(N+1n)]);
for(const [x,want] of exact){
 const val=S.evalAt(p,Object.fromEntries(names.map((k,i)=>[k,x[i]])));
 A.equal(String(val),String(want),x.join(','));
}
const centered=exact.slice(-10),preview=Q.run(s,{mode:'queries',variables:keys,queries:centered.map(x=>x[0].join(' ')).join('\n')});
A.equal(preview.choices[0]?.id,S.ID);
A.deepEqual(preview.values.map(x=>String(x.value)),centered.map(x=>String(x[1])));
A.throws(()=>S.evalAt(p,{a:1,b:0,c:0,d:0,e:524288,l:H,r:H}),/64/);
A.throws(()=>S.evalAt(p,{a:1,b:1,c:0,d:0,e:524289,l:0,r:H}),/64/);
const out=C.queries(preview,'auto','queries',false,'odd_tail');
A.match(out.code,/opposite bases/i);
A.match(out.code,/28q.github.io\/eezCPLibrary/);
const data=exact.concat(onlyMod),want=data.map(x=>norm(x[1]));
const input=data.length+'\n'+data.map(x=>x[0].join(' ')).join('\n');
const main=`
int main(){
 int n;std::cin>>n;std::vector<${out.symbols.query}> q;
 while(n--){long long a,b,c,d,e,l,r;std::cin>>a>>b>>c>>d>>e>>l>>r;q.push_back({a,b,c,d,e,l,r});}
 for(int v:odd_tail(q))std::cout<<v<<"\\n";
 int guards=0;
 try{odd_tail({{1,0,0,0,524288,100000000,100000000}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("80000000")!=std::string::npos)guards++;}
 try{odd_tail({{1,1,0,0,524289,0,100000000}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("80000000")!=std::string::npos)guards++;}
 if(guards!=2)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-odd-tail-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,out.code+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS odd affine power tail:',want.length,'independent comparisons, signed exact reflection, field-only pairing, complement, interpolation, parity and work guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
