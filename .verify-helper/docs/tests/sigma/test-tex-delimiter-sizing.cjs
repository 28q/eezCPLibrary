'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js'));
const prefix='\\',ws=['',' ',' \t\n'];
const pars=[['(',')'],['[',']'],['⌊','⌋'],['⌈','⌉'],['\\lfloor','\\rfloor'],['\\lceil','\\rceil']];
let checked=0;
for(const sizer of ['big','Big','bigg','Bigg'])for(const directed of [false,true])for(const gap of ws)
 for(const [l,r] of pars){
  const call=l==='['?'floor':'';
  const plain='Σ_{-2≤k≤n}{'+call+l+'(2*k+1)/3'+r+'}';
  const sized='Σ_{-2≤k≤n}{'+call+prefix+sizer+(directed?'l':'')+gap+l+'(2*k+1)/3'+prefix+sizer+(directed?'r':'')+gap+r+'}';
  assert.deepEqual(E.parse(sized),E.parse(plain),sized);checked++;
  for(let n=0;n<=12;n++){
   let sum=new E.Q(0);
   const floor=['[','⌊','\\lfloor'].includes(l),ceil=['⌈','\\lceil'].includes(l);
   for(let k=-2;k<=n;k++)sum=sum.add(floor?Math.floor((2*k+1)/3):ceil?Math.ceil((2*k+1)/3):new E.Q(2*k+1,3));
   assert.equal(String(E.evaluate(E.parse(sized),n)),String(sum));checked++;
  }
 }
assert.deepEqual(E.parse('\\Bigl（n+2\\Bigr）'),E.parse('(n+2)'));checked++;
assert.deepEqual(E.parse('Σ_{-4≤k≤n,k≡2 \\bigl(mod 5\\bigr)}{k}'),E.parse('Σ_{-4≤k≤n,k≡2 (mod 5)}{k}'));checked++;
for(const [source,where,hint] of [
 ['Σ_{0≤k≤n}{\\Bigl k+1}','\\Bigl',/区切りの直前/],
 ['\\bigl\\rfloor k','\\bigl',/向き/],
 ['\\Bigr[3]','\\Bigr',/向き/],
 ['\\bigl|2|','\\bigl',/区切りの直前/],
 ['\\bigl\\{2\\}','\\bigl',/区切りの直前/],
 ['\\bigl\\lfloorname x','\\bigl',/区切りの直前/],
 ['\\bigm(1)','\\bigm',/未対応/],
 ['\\BiGl[1]','\\BiGl',/未対応/],
 ['\\bigl(2\\bigr] ',']',/必要/],
 ['\\bigl(2\\bigr)+\\bigr','\\bigr',/区切りの直前/],
 ['  ＋\\bigl(zz\\bigr)','zz',/変数/],
]){
 const pos=source.lastIndexOf(where);assert.throws(()=>E.parse(source),e=>e instanceof SyntaxError&&e.position===pos&&hint.test(e.message),source);checked++;
}
const plain='\\sum_{\\substack{-4\\le k\\le n\\\\ k\\equiv 2\\pmod{5}}}{(k-1)^2}';
const sized=plain.replace('(k-1)','\\Biggl(k-1\\Biggr)');
const rows=[0n,1n,2n,5n,8n,53n,10n**12n],opts={mode:'queries',queries:rows.join('\n')};
const baseline=Q.run(plain,opts),run=Q.run(sized,opts);
assert.deepEqual(run.ast,baseline.ast);assert.equal(run.choices[0].id,'periodic-polynomial-sum');
assert.ok(run.choices[0].proven&&run.choices[0].residueFilter);checked+=3;
const answers=rows.map(n=>{const t=(n+3n)/5n+1n;return 16n*t-20n*t*(t-1n)+25n*t*(t-1n)*(2n*t-1n)/6n;});
assert.deepEqual(run.values.map(v=>String(v.value)),answers.map(String));checked+=rows.length;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-tex-sizing-'));
try{
 const file=path.join(tmp,'main.cpp'),exe=path.join(tmp,'main');
 const code=D.queries(run,'auto','queries',true,'solve_sized').code;
 const executableLines=text=>text.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
 assert.equal(executableLines(code),executableLines(D.queries(baseline,'auto','queries',true,'solve_sized').code));checked++;
 fs.writeFileSync(file,code);cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
 const values=cp.execFileSync(exe,[],{input:rows.length+'\n'+rows.join('\n')+'\n',encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(values,answers.map(v=>String(v%998244353n)));checked+=rows.length;
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' TeX delimiter equivalences, raw-source diagnostic offsets, and generated C++17 periodic summation checks.');
