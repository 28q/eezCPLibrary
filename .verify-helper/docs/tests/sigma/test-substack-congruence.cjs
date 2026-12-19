'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js'));
const slash='\\',line=slash+slash,rel=(closed,rev)=>rev?(closed?'\\ge ':'>'):(closed?'\\le ':'<');
const tex=(op,bounds,condition)=>slash+op+'_{\\substack{'+bounds+line+' '+condition+'}}{2*i+1}';
const mod=(v,m)=>(v%m+m)%m;
let checked=0;
for(const op of ['sum','prod'])for(const closedL of [false,true])for(const closedH of [false,true])for(const rev of [false,true]){
 const bounds=rev?'h'+rel(closedH,true)+'i'+rel(closedL,true)+'l':'l'+rel(closedL,false)+'i'+rel(closedH,false)+'h';
 for(const [m,r] of [[1,0],[2,1],[5,4],[64,32]]){
  const cond='i\\equiv '+r+'\\pmod{'+m+'}',source=tex(op,bounds,cond);
  const ast=E.parse(source,null),row=E.parse(slash+op+'_{'+bounds+',\\ '+cond+'}{2*i+1}',null);
  assert.deepEqual(ast,row);checked++;
  for(let z=0;z<236;z++){
   const ln=(z*31%65)-32,ld=(z*3%5)+1,hn=(z*19%63)-31,hd=(z*7%6)+1;
   const l=new E.Q(ln,ld),h=new E.Q(hn,hd);let want=op==='sum'?0n:1n;
   for(let i=-32;i<=32;i++)if((closedL?i*ld>=ln:i*ld>ln)&&(closedH?i*hd<=hn:i*hd<hn)&&mod(i,m)===r){
    const x=BigInt(2*i+1);want=op==='sum'?want+x:want*x;
   }
   assert.equal(String(E.evaluate(ast,0,{steps:0},{l,h})),String(want));checked++;
  }
 }
}
const cond='k\\equiv 3\\pmod{5}',bounds='a\\le k\\le n',sub='\\substack{'+bounds+line+cond+'}';
for(const [s,hint] of [
 ['\\sum_{\\substack{'+bounds+','+cond+'}}{k}',/区切/],
 ['\\sum_{\\substack{'+bounds+'}}{k}',/区切/],
 ['\\sum_{\\substack{'+bounds+line+cond+line+cond+'}}{k}',/2行/],
 ['\\sum_{\\substack{k=0'+line+cond+'}}^{n}{k}',/不等号/],
 ['\\sum_{\\substack{'+bounds+line+'j\\equiv 3\\pmod{5}}}{k}',/同じ添字/],
 ['\\sum_{\\substack{'+bounds+line+'k\\equiv 3\\pmod{m}}}{k}',/整数リテラル/],
 ['\\sum_{\\substack{'+bounds+line+'k\\equiv 3\\pmod{65}}}{k}',/1〜64/],
 ['\\sum_{\\substack{'+bounds+line+'k\\equiv 5\\pmod{5}}}{k}',/0 ≤ R/],
 ['\\sum_{\\substack{'+bounds+line+'k<3}}{k}',/≡/],
 ['\\sum_{\\substack{'+bounds+line+'[2pt]'+cond+'}}{k}',/添字変数/],
 ['\\sum_{'+sub+'}^{n}{k}',/.+/],['\\substack{1'+line+'2}',/.+/],
 ['1'+line+'2',/.+/],['sum(i,\\substack{0<i<n'+line+'i\\equiv 1\\pmod{3}})',/.+/],
]){
 assert.throws(()=>E.parse(s,null),e=>e instanceof SyntaxError&&Number.isInteger(e.position)&&hint.test(e.message),s);checked++;
}
const source='\\sum_{'+sub+'}{3*k+2}',rows=[0n,2n,3n,8n,53n,10n**12n];
const run=Q.run(source,{mode:'queries',parameters:'a=-7/2',queries:rows.join('\n')});
assert.ok(run.choices[0].proven&&run.choices[0].residueFilter);checked++;
const answers=rows.map(n=>{const t=(n+2n)/5n+1n;return -4n*t+15n*t*(t-1n)/2n;});
assert.deepEqual(run.values.map(v=>String(v.value)),answers.map(String));checked+=rows.length;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-substack-'));
try{
 const file=path.join(tmp,'q.cpp'),exe=path.join(tmp,'q');fs.writeFileSync(file,D.queries(run,'auto','queries',true,'solve_substack').code);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
 const values=cp.execFileSync(exe,[],{input:rows.length+'\n'+rows.join('\n')+'\n',encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(values,answers.map(v=>String(mod(v,998244353n))));checked+=rows.length;
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' equivalent two-row TeX substack ASTs, independent signed rational interval checks, strict grammar rejections and generated C++17.');
