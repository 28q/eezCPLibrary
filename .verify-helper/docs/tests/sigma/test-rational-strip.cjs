'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),S=load('sigma-floor-moments.js').rationalStrip;
const plain='sum(sum(1,j,ceil((b*i+c)/a),floor((e*i+f)/d)),i,-l,r)';
const mixed='sum(sum(1,j,ceil(((b-7)*i+c-6)/a),floor(((e-7)*i+f-6)/d)),i,-l,r)';
const both='sum(sum(1,j,max(-3,ceil(((b-7)*i+c-6)/a)),min(floor(((e-7)*i+f-6)/d),3)),i,-l,r)';
const justLow='sum(sum(1,j,max(ceil(((b-7)*i+c-6)/a),-3),floor(((e-7)*i+f-6)/d)),i,-l,r)';
const justHigh='sum(sum(1,j,ceil(((b-7)*i+c-6)/a),min(3,floor(((e-7)*i+f-6)/d))),i,-l,r)';
const extreme='sum(sum(1,j,ceil((-b*i-c)/a),floor((e*i+f)/d)),i,-l,r)';
const empty=plain.replace('i,-l,r)','i,l,-r)');
const overflow=plain.replace('b*i+c','b*i+2*c');
const badDivisor=plain.replace('/d)', '/(d-1))');
const keys=['a','b','c','d','e','f','l','r'];
const env=x=>Object.fromEntries(keys.map((k,i)=>[k,x[i]])),plan=s=>S.match(E.parse(s,null));
for(const s of [plain,mixed,both,justLow,justHigh,extreme,empty,overflow,badDivisor])A.equal(plan(s)?.proven,true,s);
for(const s of [
 plain.replace('ceil','floor'),
 plain.replace('floor','ceil'),
 plain.replace('b*i+c','b*i*i+c'),
 plain.replace('b*i+c','b*i+j'),
 plain.replace('/a)', '/(a+i))'),
 plain.replace('/a)', '/0)'),
 plain.replace('/d)', '/(-1))'),
 plain.replace('sum(1,j','sum(j,j'),
 both.replace('max(-3,','min(-3,'),
 both.replace(',3))',',3+i))'),
 both.replace('max(-3,','max(floor((e*i+f)/d),'),
 both.replace(',-l,r)',',j,r)')
])A.equal(plan(s),null,s);
// Independent direct lattice enumeration, not rounded boundaries or floor_sum.
// In the finite random range the true heights fit inside [-130,130].
function brute(row,mode){
 const [a,b,c,d,e,f,l,r]=row;
 const mixed=mode!=='plain',start=mode==='both'||mode==='low'?-3:-130,end=mode==='both'||mode==='high'?3:130;
 let count=0;
 for(let i=-l;i<=r;i++){
  const lo=(b-(mixed?7:0))*i+c-(mixed?6:0),hi=(e-(mixed?7:0))*i+f-(mixed?6:0);
  for(let j=start;j<=end;j++)if(a*j>=lo&&d*j<=hi)count++;
 }
 return BigInt(count);
}
let seed=192823;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%n;
const randRows=Array.from({length:330},()=>[1+rand(8),rand(15),rand(13),1+rand(8),rand(15),rand(13),rand(9),rand(9)]);
const boundaries=[
 [2,8,6,2,8,6,7,7], // fractional equality, every second column
 [2,6,6,2,6,6,7,7], // same, negative slope
 [2,7,7,2,7,7,7,7], // equal bounds everywhere but all at a half-integer
 [1,7,3,1,7,9,7,7], // repeated ties of both horizontal bounds
 [1,8,6,1,6,6,0,7], // y=x and y=-x: only x=0 and y=0
 [2,9,7,2,5,7,0,7], // only x=0 ties, at y=1/2
 [1,7,9,1,7,3,7,7], // reversed real line order
 [1,8,3,1,8,9,7,7], // endpoint ties with the two horizontal limits
 [6,9,7,3,8,6,8,8], // real crossings between integer x
 [6,7,3,4,7,5,0,0]
];
const rows=boundaries.concat(randRows);
const T=1000000000000n;
const largePlain=[
 [[2n,1n,0n,2n,1n,0n,T,T],T+1n],
 [[2n,1n,1n,2n,1n,1n,T,T],T],
 [[3n,1n,0n,6n,2n,1n,T,T],2n*(T/3n)+1n],
 [[2n,1n,1n,2n,1n,0n,T,T],0n],
 [[T,T-1n,0n,T,T-1n,0n,T,T],3n], // coprime T,T-1, so only -T,0,T
 [[T,T-1n,0n,T,T-1n,1n,T,T],5n], // additionally i congruent to 1 mod T
 [[T,T,0n,1n,1n,0n,T,T],2n*T+1n]
];
const largeBoth=[
 [[2n,6n,6n,2n,8n,6n,0n,T],18n+(T-5n)*7n],
 [[1n,7n,3n,1n,7n,9n,T,T],7n*(2n*T+1n)],
 [[2n,8n,7n,2n,8n,7n,T,T],7n]
];
const extremeCases=[
 [[1n,T,T,1n,T,T,0n,T],T*(T+1n)*(T+2n)+T+1n],
 [[1n,T,0n,1n,T,0n,T,T],T*T*(T+1n)+T+1n],
 [[T,1n,0n,T,1n,0n,T,T],T+3n]
];
const cases=[
 ['str_plain',plain,rows.map(x=>[x,brute(x,'plain')]).concat(largePlain)],
 ['str_mix',mixed,rows.map(x=>[x,brute(x,'mixed')])],
 ['str_both',both,rows.map(x=>[x,brute(x,'both')]).concat(largeBoth)],
 ['str_low',justLow,rows.map(x=>[x,brute(x,'low')])],
 ['str_high',justHigh,rows.map(x=>[x,brute(x,'high')])],
 ['str_extreme',extreme,extremeCases],
 ['str_empty',empty,[[[0,0,0,0,0,0,1,1],0n]]],
 ['str_overflow',overflow,[]],
 ['str_bad_den',badDivisor,[]]
];
for(const [_,s,data] of cases)for(const [x,y] of data)A.equal(String(S.evalAt(plan(s),env(x))),String(y),s+': '+x.join(','));
A.throws(()=>S.evalAt(plan(plain),env([0,0,0,1,0,0,0,0])),/正の整数/);
A.throws(()=>S.evalAt(plan(plain),env([1,0,0,0,0,0,0,0])),/正の整数/);
A.throws(()=>S.evalAt(plan(badDivisor),env([2,0,0,0,0,0,0,0])),/正の整数/);
A.throws(()=>S.evalAt(plan(overflow),env([1,0,T,1,0,0,0,0])),/10¹²/);
const shown=[boundaries[0],boundaries[3],largeBoth[0][0],largeBoth[2][0]];
const preview=Q.run(both,{mode:'queries',queries:shown.map(x=>x.join(' ')).join('\n')});
A.equal(preview.choices[0]?.id,S.ID);
A.deepEqual(preview.values.map(x=>String(x.value)),[brute(boundaries[0],'both'),brute(boundaries[3],'both'),largeBoth[0][1],largeBoth[2][1]].map(String));
const p=998244353n,norm=x=>String((x%p+p)%p);
const joined=cases.map(([name,s])=>C.queries(Q.run(s,{mode:'queries'}),S.ID,'queries',false,name));
A.match(joined[0].code,/hp_floor_sum/);
A.match(joined[0].code,/https:\/\/28q.github.io\/eezCPLibrary\//);
const inputs=cases.filter(x=>x[2].length).map(x=>x[2].length+'\n'+x[2].map(y=>y[0].join(' ')).join('\n')).join('\n');
const wanted=cases.flatMap(x=>x[2].map(y=>norm(y[1])));
const main=`template <class Row,class F> void read_run(F f){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,8> x{};for(auto& v:x)std::cin>>v;
  rows.push_back({x[0],x[1],x[2],x[3],x[4],x[5],x[6],x[7]});}
 for(int v:f(rows))std::cout<<v<<"\\n";
}
int main(){${cases.map(([name,_,rows],i)=>rows.length?'read_run<'+joined[i].symbols.query+'>('+name+');':'').join('')}
 int guard=0;
 try{str_plain({{0,0,0,1,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("positive denominators")!=std::string::npos)guard++;}
 try{str_plain({{1,0,0,0,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("positive denominators")!=std::string::npos)guard++;}
 try{str_bad_den({{2,0,0,0,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("positive denominators")!=std::string::npos)guard++;}
 try{str_overflow({{1,0,1000000000000LL,1,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("outside supported range")!=std::string::npos)guard++;}
 if(guard!=4)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-rational-strip-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,joined.map(x=>x.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input:inputs,encoding:'utf8'}).trim().split(/\s+/),wanted);
 console.log('PASS rational strip: '+wanted.length+' exact and C++ direct lattice / independent large formula comparisons plus denominator and bound guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}
