'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js')),Diag=require(path.join(d,'sigma-diagnostics.js'));
const plain='\\sum_{k\\in[l,r]}{\\left|2k-a\\right|\\cdot max(0,min(k-b,100))}';
const variants=[
 '\\sum_{k\\in[l,r]}{\\left|2k-a\\right|\\cdot \\max(0,\\min(k-b,100))}',
 '\\sum_{k\\in[l,r]}{\\left|2k-a\\right|\\cdot \\max\\{0,\\min[k-b,100]\\}}',
 '\\sum_{k\\in[l,r]}{\\left|2k-a\\right|\\cdot \\max\\left\\{0,\\min\\left(k-b,100\\right)\\right\\}}',
 '\\[\\sum_{k\\in[l,r]}{\\left|2k-a\\right|\\cdot \\max\\{0,\\min\\{k-b,100\\}\\}}\\]',
];
let checked=0;
for(const text of variants){
 const actual=E.parse(text,null);assert.deepEqual(actual,E.parse(plain,null));checked++;
 for(let i=0;i<310;i++){
  const [a,b,l,r]=[(i*9)%61-30,(i*23)%87-43,(i*17)%119-59,(i*79)%135-67];
  const env={a:E.q(a),b:E.q(b),l:E.q(l),r:E.q(r)};
  let expected=0;for(let k=l;k<=r;k++)expected+=Math.abs(2*k-a)*Math.max(0,Math.min(k-b,100));
  assert.equal(String(E.evaluate(actual,0,{steps:0},env)),String(expected));checked++;
 }
}
for(const [a,b] of [
 ['\\max\\{1/2,-n/3\\}','max(1/2,-n/3)'],
 ['\\min\\left(\\lfloor n/2\\rfloor,3\\right)','min(floor(n/2),3)'],
 ['\\min\\{\\max\\{0,n\\},\\max[2,n+1]\\}','min(max(0,n),max(2,n+1))'],
 ['sum(\\min\\{k,2\\} for k in range(-4,n+1))','sum(min(k,2) for k in range(-4,n+1))'],
 ['\\sum\\limits_{k=0}^{n}{k\\min\\{k,3\\}}','sum(k*min(k,3),k,0,n)'],
]){
 assert.deepEqual(E.parse(a),E.parse(b));checked++;
 for(let n=0;n<19;n++){assert.equal(String(E.evaluate(E.parse(a),n)),String(E.evaluate(E.parse(b),n)));checked++;}
}
for(const [raw,at,pattern] of [
 ['\\max(n)','\\max',/引数は 2 個/],
 ['\\max(n,2,3)','\\max',/引数は 2 個/],
 ['\\min\\left\\{\\right\\}','\\min',/引数は 2 個/],
 ['\\max','',/囲んで/],
 ['\\min_{k=1}^{n} k','_',/囲んで/],
 ['\\max n,3','n,3',/囲んで/],
 ['\\max{n,3}','{',/囲んで/],
 ['\\max\\left\\{n,3\\}','\\}',/必要/],
 ['\\max\\{n,3\\right\\}','\\right',/必要/],
 ['\\max\\right\\{n,3\\left\\}','\\right',/囲んで/],
 ['\\max(n, ｘ)','ｘ',/未定義の変数/],
 ['\\operatorname{max}\\{n,3\\}','\\{',/囲んで/],
 ['n+\\{2,3\\}','\\{',/必要/],
 ['\\max\\begin{cases}0\\end{cases}','\\begin',/未対応/],
 ['\\minimum(n,3)','\\minimum',/未対応/],
 ['\\floor(n/2)','\\floor',/未対応/],
]){
 const pos=at?raw.indexOf(at):raw.length;
 assert.throws(()=>E.parse(raw),e=>e instanceof SyntaxError&&e.position===pos&&pattern.test(e.message),raw);checked++;
}
for(const [source,span] of [['\\max\\left\\{n,3\\}','\\}'],['\\max\\{n,2,3,4,5,6,7\\}','7'],['\\max\\{n, ｘ\\}','ｘ']])
 assert.throws(()=>E.parse(source),e=>Diag.locate(source,e).token===span),checked++;
const big=10n**12n,small=[[3,4,0,15],[6,0,1,5],[0,0,0,3],[26,11,4,27],[2,9,3,2],[93,2,0,117]];
const rows=[...small,[6,0,1,big]],opts={mode:'queries',variables:'a b l r',queries:rows.map(r=>r.join(' ')).join('\n')};
const baseline=Q.run(plain,opts),x=Q.run(variants[2],opts);
assert.equal(x.choices[0].id,'piecewise-affine-polynomial');assert.ok(x.choices[0].proven);
assert.deepEqual(x.ast,baseline.ast);checked+=3;
const sourceClean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const codes=f=>D.queries(Q.run(f,opts),'auto','queries',true,'tex_extremum_sum').code;
for(const f of variants){assert.equal(sourceClean(codes(f)),sourceClean(codes(plain)));checked++;}
const sum1=n=>n*(n+1n)/2n,mod=998244353n;
const expected=small.map(([a,b,l,r])=>{
 let ans=0n;for(let k=l;k<=r;k++)ans+=BigInt(Math.abs(2*k-a)*Math.max(0,Math.min(k-b,100)));return ans;
});
let early=0n;for(let k=1;k<100;k++)early+=BigInt(Math.abs(2*k-6)*k);
expected.push(early+100n*(2n*(sum1(big)-sum1(99n))-6n*(big-99n)));
assert.deepEqual(x.values.map(v=>String(v.value)),expected.map(String));checked+=rows.length;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-tex-extrema-'));
try{
 function compile(code,name){
  const file=path.join(tmp,name+'.cpp'),exe=path.join(tmp,name);fs.writeFileSync(file,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const query=compile(codes(variants[2]),'mod');
 assert.deepEqual(query(rows.length+'\n'+opts.queries+'\n'),expected.map(a=>String(a%mod)));checked+=rows.length;
 const p=Q.run('\\sum_{k=0}^{n}{\\min\\{(k-3)/2,7/4\\}}',{mode:'sequence',count:24});
 const run=compile(D.sequence(p,'direct',true,'tex_min_rational').code,'exact');
 for(const n of [0,1,6,9,20,23]){
  let quarters=0;for(let k=0;k<=n;k++)quarters+=Math.min(2*(k-3),7);
  const expected=String(new E.Q(quarters,4));assert.equal(String(p.seq[n]),expected);assert.deepEqual(run(n+'\n'),[expected]);checked+=2;
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' explicit TeX min/max operand forms, strict raw offsets, tested exact/compiled C++ and piecewise bound 10^12.');
