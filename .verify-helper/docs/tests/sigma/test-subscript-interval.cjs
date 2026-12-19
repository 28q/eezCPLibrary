'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js'));
const mod=(v,m)=>(v%m+m)%m,M=998244353n;
let checked=0;
for(const agg of ['sum','prod'])for(const closedL of [false,true])for(const closedH of [false,true]){
 const op=agg==='sum'?'Σ':'Π',l=closedL?'[':'(',h=closedH?']':')';
 const interval='k∈'+l+'a,b'+h,chain='a'+(closedL?'≤':'<')+'k'+(closedH?'≤':'<')+'b';
 for(const residue of [null,[1,0],[4,2],[7,1],[64,61]]){
  const [m,r]=residue||[],filter=residue?', k≡'+r+' (mod '+m+')':'';
  const a=E.parse(op+'_{'+interval+filter+'}{k^2+3*k+1}',null);
  const b=E.parse(op+'_{'+chain+filter+'}{k^2+3*k+1}',null);
  assert.deepEqual(a,b);checked++;
  const tex='\\'+agg+'_{k\\in'+l+'a,b'+h+filter+'}{k^2+3*k+1}';
  assert.deepEqual(E.parse(tex,null),b);checked++;
  if(residue){
   const sub='\\'+agg+'_{\\substack{k\\in'+l+'a,b'+h+'\\\\ k\\equiv '+r+'\\pmod{'+m+'}}}{k^2+3*k+1}';
   assert.deepEqual(E.parse(sub,null),b);checked++;
  }
  for(let z=0;z<233;z++){
   const an=BigInt(z*97%173-86),ad=BigInt(z*73%11+1),bn=BigInt(z*63%181-90),bd=BigInt(z*43%13+1);
   const x=new E.Q(an,ad),y=new E.Q(bn,bd);
   let want=agg==='sum'?0n:1n;
   for(let k=-90n;k<=90n;k++)
    if((closedL?k*ad>=an:k*ad>an)&&(closedH?k*bd<=bn:k*bd<bn)&&(!residue||mod(k,BigInt(m))===BigInt(r))){
     const z=k*k+3n*k+1n;want=agg==='sum'?want+z:want*z;
    }
   assert.equal(String(E.evaluate(a,0,{steps:0},{a:x,b:y})),String(want));checked++;
  }
 }
}
for(const [variant,ordinary] of [
 ['Σ_{k∈［max(1,2),min(6,n)）}{k}', 'Σ_{max(1,2)≤k<min(6,n)}{k}'],
 ['Σ_{k∈[-2,n]}{Σ_{k∈(k-3,k+2), k≡1 (mod 4)}{k}}','Σ_{-2≤k≤n}{Σ_{k-3<k<k+2, k≡1 (mod 4)}{k}}'],
 ['\\sum_{k\\in\\bigl( n/2,n+1\\bigr]}{k}', 'Σ_{n/2<k≤n+1}{k}'],
]){
 assert.deepEqual(E.parse(variant),E.parse(ordinary));checked++;
 for(let n=0;n<16;n++){assert.equal(String(E.evaluate(E.parse(variant),n)),String(E.evaluate(E.parse(ordinary),n)));checked++;}
}
for(const [text,at,hint] of [
 ['k∈[0,n)','∈',/余分/],
 ['Σ_{k∈{0,n}}{k}','n',/連続する整数範囲/],
 ['Σ_{k∈ℤ}{k}','ℤ',/読み取れない/],
 ['Σ_{k∈[0]}{k}',']',/区切/],
 ['Σ_{k∈[0,n,8]}{k}',',8',/閉じ/],
 ['Σ_{k∈[0,n}{k}','}{k}',/閉じ/],
 ['Σ_{2∈[0,n]}{k}','2',/添字変数/],
 ['Σ_{k∈[0,n], j≡1 (mod 2)}{k}','j',/同じ添字/],
 ['Σ_{k∈[0,n], k∈[1,2]}{k}','∈[1',/≡/],
 ['Σ_{k∈[0,n]}^{n}{k}','^',/必要/],
 ['Σ_{k∈[0,zz]}{k}','zz',/未定義の変数/],
 ['sum(k,k∈[0,n])','∈',/必要/],
 ['\\sum_{\\substack{k\\in[0,n]}}{k}','}}{k}',/区切/],
]){
 const pos=text.indexOf(at);assert.throws(()=>E.parse(text),e=>e instanceof SyntaxError&&e.position===pos&&hint.test(e.message),text);checked++;
}
const tdir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-subscript-interval-'));
try{
 let serial=0;
 function runCpp(code,input){
  const exe=path.join(tdir,'out'+serial++),file=exe+'.cpp';fs.writeFileSync(file,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
  return cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const a='\\sum_{\\substack{k\\in(a,n]\\\\ k\\equiv 2\\pmod{5}}}{(k-1)^2}',
       b='\\sum_{\\substack{a<k\\le n\\\\ k\\equiv 2\\pmod{5}}}{(k-1)^2}';
 const rows=[0n,1n,2n,5n,8n,53n,10n**12n],opts={mode:'queries',parameters:'a=-7/2',queries:rows.join('\n')};
 const x=Q.run(a,opts),y=Q.run(b,opts),code=D.queries(x,'auto','queries',true,'solve_interval').code;
 const cleanup=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
 assert.deepEqual(x.ast,y.ast);assert.equal(x.choices[0].id,'periodic-polynomial-sum');assert.ok(x.choices[0].proven&&x.choices[0].residueFilter);
 assert.equal(cleanup(code),cleanup(D.queries(y,'auto','queries',true,'solve_interval').code));checked+=4;
 const answers=rows.map(n=>{const t=(n+3n)/5n+1n;return 16n*t-20n*t*(t-1n)+25n*t*(t-1n)*(2n*t-1n)/6n;});
 assert.deepEqual(x.values.map(v=>String(v.value)),answers.map(String));
 assert.deepEqual(runCpp(code,rows.length+'\n'+rows.join('\n')+'\n'),answers.map(v=>String(mod(v,M))));checked+=rows.length*2;
 const p=Q.run('Π_{k∈(-4,n]}{k+8}',{mode:'sequence',count:24}),prod=D.sequence(p,'direct',true,'interval_product').code;
 for(const n of [0,2,3,22]){
  let want=1n;for(let k=-3;k<=n;k++)want*=BigInt(k+8);
  assert.deepEqual(runCppOnce(n),[String(want)]);checked++;
 }
 function runCppOnce(n){return runCppOnce.trans?runCppOnce.trans(n):init(n);}
 function init(n){
  const file=path.join(tdir,'prod.cpp'),exe=path.join(tdir,'prod');fs.writeFileSync(file,prod);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
  runCppOnce.trans=k=>cp.execFileSync(exe,[],{input:k+'\n',encoding:'utf8'}).trim().split(/\s+/);
  return runCppOnce.trans(n);
 }
}finally{fs.rmSync(tdir,{recursive:true,force:true});}
console.log('PASS '+checked+' Unicode/TeX interval AST identities, rational endpoints, grammar offsets and generated exact/modular C++17.');
