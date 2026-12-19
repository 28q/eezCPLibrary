'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const U=1000000000000n,P=998244353n,half=U/2n,lim64=1n<<64n;
const mod=x=>String((x%P+P)%P);
const floor=(x,m)=>x/m-(x%m<0n?1n:0n);
function heightOracle(n,a,b,m){
 const qa=floor(a,m),qb=floor(b,m);
 a-=qa*m;b-=qb*m;
 const offset=n*(n-1n)/2n*qa+n*qb;
 const h=(a*(n-1n)+b)/m;
 // Count y=1..h by the first index attaining y. This uses the attained
 // height at the final element, rather than the generated top=a*n+b update.
 return !h?offset:offset+h*n-heightOracle(h,m,m-b+a-1n,a);
}
function parameters([l,r,a,b,d],ceil){
 let L=2n*l-U,R=2n*r-U,A=2n*a-U,B=2n*b-U,D=d-half;
 if(D<0n){A=-A;B=-B;D=-D;}
 if(ceil){A=-A;B=-B;}
 return [L,R,A,B,D];
}
function exact(row,ceil,brute=false){
 const [l,r,a,b,d]=parameters(row,ceil);
 if(l>r)return 0n;
 let result=0n;
 if(brute){for(let k=l;k<=r;++k)result+=floor(a*k+b,d);}
 else result=heightOracle(r-l+1n,a,b+a*l,d);
 return ceil?-result:result;
}
let seed=57339n;
function rng(m){seed=(48271n*seed)%2147483647n;return seed%m;}
function wideRng(){return (rng(U)*2147483647n+rng(U))%(U+1n);}
const narrowRows=Array.from({length:480},(_,i)=>{
 const m=1n+rng(1000000000n),l=wideRng()%(U-100n),w=rng(101n);
 return [l,l+w,wideRng(),wideRng(),half+((i&1)?m:-m)];
});
const hugeRows=Array.from({length:225},(_,i)=>{
 const l=wideRng(),r=wideRng(),m=1n+wideRng()%half;
 return [l<r?l:r,l>r?l:r,wideRng(),wideRng(),half+((i&1)?m:-m)];
});
// Explicit cases with normalized top just below and exactly at 2^64.
const a=1n<<26n,n=(lim64/a)-1n,scaledD=half+(1n<<30n);
const boundary=[a-2n,a].map(b=>[half,(U+n-1n)/2n,(U+a)/2n,(U+b)/2n,scaledD]);
const special=[
 [0n,U,0n,U,half+1n],[0n,U,U,0n,half-1n],
 [0n,U,half,0n,half+16n],[U,U,U,U,U],[0n,0n,0n,0n,0n],
 [U,0n,U,U,half], // empty interval skips the zero divisor
 ...boundary,
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-floor-width-'));
try{
 for(const ceil of [false,true]){
  const expr='sum('+(ceil?'ceil':'floor')+'(((2*a-1000000000000)*k+2*b-1000000000000)/(d-500000000000)),k,2*l-1000000000000,2*r-1000000000000)';
  const r=Q.run(expr,{mode:'queries',variables:'l r a b d',queries:'1 1 1 1 1'});
  assert.equal(r.choices[0]?.id,'signed-affine-floor-sum');
  const source=path.join(tmp,ceil?'ceil.cpp':'floor.cpp'),exe=source+'.out';
  const raw=C.generate(r,'auto');
  const checked=raw
   .replace('if(top<=~u64(0)){','if(top<=~u64(0)){++native_steps;')
   .replace('else{N=(u64)(top/M);','else{++wide_steps;N=(u64)(top/M);');
  assert.notEqual(raw,checked);
  fs.writeFileSync(source,'long long native_steps=0,wide_steps=0;\n'+checked+
   '\nstruct Probe{~Probe(){std::cerr<<native_steps<<" "<<wide_steps<<"\\n";}} probe;\n');
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
  function run(rows){return cp.spawnSync(exe,{input:rows.length+'\n'+rows.map(r=>r.join(' ')).join('\n')+'\n',encoding:'utf8'});}
  for(const row of narrowRows)assert.equal(exact(row,ceil),exact(row,ceil,true));
  const rows=narrowRows.concat(hugeRows,special);
  const got=run(rows);
  assert.equal(got.status,0,got.stderr);
  assert.deepEqual(got.stdout.trim().split('\n'),rows.map(row=>mod(exact(row,ceil))));
  const [native,wide]=got.stderr.trim().split(' ').map(Number);
  assert(native>0&&wide>0);
  if(!ceil){
   assert.equal(run([boundary[0]]).stderr.trim().split(' ')[1],'0');
   assert(Number(run([boundary[1]]).stderr.trim().split(' ')[1])>=1);
  }
  const invalid=run([[0n,U,0n,U,half]]);
  assert.equal(invalid.status,1,invalid.stderr);assert.equal(invalid.stdout,'');assert.match(invalid.stderr,/denominator must be nonzero/);
  const bad=run([[U+1n,U,0n,U,1n]]);
  assert.equal(bad.status,1,bad.stderr);assert.match(bad.stderr,/coordinates must be in/);
  assert.equal(run([]).stdout,'');
 }
 console.log('PASS signed floor/ceil: 1426 compiled independent cases, 960 direct-brute checks and exact 2^64 boundary dispatch.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
