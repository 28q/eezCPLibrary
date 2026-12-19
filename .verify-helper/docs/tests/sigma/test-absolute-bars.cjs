'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js')),Diag=require(path.join(d,'sigma-diagnostics.js'));
const shape=(left,right)=>'\\sum_{k\\in[l,r]}{'+left+'2k-a'+right+'*max(0,k-b)}';
const plain=shape('abs(',')'),forms=[shape('|','|'),shape('\\left|','\\right|'),shape('\\lvert ','\\rvert'),shape('｜','｜')];
let checked=0;
for(const source of forms){
 const tree=E.parse(source,null);assert.deepEqual(tree,E.parse(plain,null));checked++;
 for(let i=0;i<330;i++){
  const a=(i*7)%23-11,b=(i*13)%29-14,l=(i*19)%33-16,r=(i*17)%33-16;
  let want=0;for(let k=l;k<=r;k++)want+=Math.abs(2*k-a)*Math.max(0,k-b);
  const env={a:E.q(a),b:E.q(b),l:E.q(l),r:E.q(r)};
  assert.equal(String(E.evaluate(tree,0,{steps:0},env)),String(want));checked++;
 }
}
for(const [source,normalized] of [
 ['sum(|k| for k in range(-4,n+1))','sum(abs(k) for k in range(-4,n+1))'],
 ['sum(\\lvert k\\rvert for k in range(-4,n+1))','sum(abs(k) for k in range(-4,n+1))'],
 ['|1/2-n|^2','abs(1/2-n)^2'],['|abs(n)-1|','abs(abs(n)-1)'],
 ['|\\lvert n\\rvert-1|','abs(abs(n)-1)'],
 ['2\\lvert n-1\\rvert','2*abs(n-1)'],
 ['2*|n|*|n-3|','2*abs(n)*abs(n-3)'],
 ['Σ_{k∈[-4,n]}{|k|}','Σ_{k∈[-4,n]}{abs(k)}'],
 ['\\[\\sum\\limits_{k=-4}^{n}{\\left|k\\right|}\\]','sum(abs(k),k,-4,n)'],
]){
 assert.deepEqual(E.parse(source),E.parse(normalized));checked++;
 for(let n=0;n<25;n++){assert.equal(String(E.evaluate(E.parse(source),n)),String(E.evaluate(E.parse(normalized),n)));checked++;}
}
for(const [text,pos,hint,span] of [
 ['n|8',1,/余分/,'|'],
 ['n|8|n',1,/余分/,'|'],
 ['2|n|',1,/余分/,'|'],
 ['|n|2',3,/\*/,'2'],
 ['||n||',0,/読み取れない/,'|'],
 ['| |n| |',2,/入れ子/,'|'],
 ['|n| |1|',4,/余分/,'|'],
 ['|n',2,/閉じ記号/,''],
 ['|n\\rvert',2,/閉じ記号/,'\\rvert'],
 ['\\lvert n\\right|',8,/閉じ記号/,'\\right'],
 ['\\left|n\\rvert',7,/閉じ記号/,'\\rvert'],
 ['\\rvert n',0,/必要/,'\\rvert'],
 ['\\bigl|n\\bigr|',0,/区切り/,'\\bigl'],
 ['n \\mid 3',2,/未対応/,'\\mid'],
 ['\\[\\left| ｘ \\right|\\]',9,/未定義の変数/,'ｘ'],
]){
 assert.throws(()=>E.parse(text),e=>e instanceof SyntaxError&&e.position===pos&&hint.test(e.message)&&Diag.locate(text,e)?.token===span,text);checked++;
}
const small=[[3,4,0,15],[6,0,1,5],[0,0,0,3],[26,11,4,27],[2,9,3,2],[13,2,0,9]];
const big=10n**12n,rows=[...small,[6,0,1,big]];
const opts={mode:'queries',variables:'a b l r',queries:rows.map(x=>x.join(' ')).join('\n')};
const codeOptions=(f)=>D.queries(Q.run(f,opts),'auto','queries',true,'absolute_piecewise').code;
const clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const x=Q.run(forms[2],opts);
assert.ok(x.choices[0].proven);assert.equal(x.choices[0].id,'piecewise-affine-polynomial');checked+=2;
const sum2=big*(big+1n)*(2n*big+1n)/6n,sum1=big*(big+1n)/2n;
const expected=small.map(([a,b,l,r])=>{
 let result=0n;for(let k=l;k<=r;k++)result+=BigInt(Math.abs(2*k-a)*Math.max(0,k-b));return result;
}).concat(2n*sum2-6n*sum1+16n);
assert.deepEqual(x.values.map(v=>String(v.value)),expected.map(String));checked+=rows.length;
for(const s of forms){assert.equal(clean(codeOptions(s)),clean(codeOptions(plain)));checked++;}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-absolute-'));
try {
 function compile(code,name){
  const fn=path.join(tmp,name+'.cpp'),exe=path.join(tmp,name);fs.writeFileSync(fn,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',fn,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const p=998244353n,run=compile(codeOptions(forms[1]),'mod');
 assert.deepEqual(run(rows.length+'\n'+rows.map(x=>x.join(' ')).join('\n')+'\n'),expected.map(v=>String(v%p)));checked+=rows.length;
 const results=Q.run('sum(|(k-3)/2|,k,0,n)',{mode:'sequence',count:24});
 const runExact=compile(D.sequence(results,'direct',true,'absolute_exact').code,'exact');
 for(const n of [0,1,3,4,11,23]){
  let ans=0;for(let k=0;k<=n;k++)ans+=Math.abs(k-3);
  const expect=String(new E.Q(ans,2));assert.equal(String(results.seq[n]),expect);assert.deepEqual(runExact(n+'\n'),[expect]);checked+=2;
 }
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' vertical absolute AST forms, original diagnostics, direct rational and certified piecewise C++17.');
