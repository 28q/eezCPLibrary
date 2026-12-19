'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js')),Diag=require(path.join(d,'sigma-diagnostics.js'));
const source=['\\sum_{\\substack{k\\in[-4,n]\\\\',' k\\equiv 2\\pmod{5}}}{\\bigl(k-1\\bigr)^2}'].join('\n');
const wrapped=[['\\[','\\]'],['\\(','\\)'],['$$','$$'],['$','$']];
const opts={mode:'queries',queries:'8\n13\n64\n1000000000000'};
const baseline=Q.run(source,opts);
const stripped=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const baselineCode=stripped(D.queries(baseline,'auto','queries',true,'solve_wrapped').code);
let checked=0,cpp;
for(const [open,close] of wrapped)for(const [left,right] of [['',''],[' \t',' \t'],['\n　','　\n'],['\r\n','\r\n']]){
 const formula=left+open+'\n'+source+'\n'+close+right;
 assert.deepEqual(E.parse(formula),E.parse(source));
 const out=Q.run(formula,opts);
 assert.equal(out.source,formula);
 assert.deepEqual(out.ast,baseline.ast);
 assert.deepEqual(out.values,baseline.values);
 assert.equal(out.choices[0].id,'periodic-polynomial-sum');
 cpp=D.queries(out,'auto','queries',true,'solve_wrapped').code;
 assert.equal(stripped(cpp),baselineCode);
 assert.match(cpp, /Expression: /);
 checked+=7;
 const bad=formula.replace('{5}','{６５}');
 assert.throws(()=>E.parse(bad),e=>{
  const issue=Diag.locate(bad,e),p=bad.indexOf('６５');
  return e instanceof SyntaxError&&e.position===p&&issue.start===p&&issue.end===p+2&&issue.token==='６５'
   &&issue.line===bad.slice(0,p).split('\n').length&&/1〜64/.test(issue.message);
 });checked++;
 const incomplete=open+'\n(1 + 2\n'+close,offset=incomplete.lastIndexOf(close);
 assert.throws(()=>E.parse(incomplete),e=>{
  const issue=Diag.locate(incomplete,e);
  return e instanceof SyntaxError&&e.position===offset&&issue.token===close&&/必要/.test(e.message);
 });checked++;
}
for(const [text,target,hint] of [
 ['\\[\n1\n\\)','\\)',/囲んで/],
 ['\\(\n2\n\\]','\\]',/囲んで/],
 ['$$1$','$',/囲んで/],
 ['$1$$','$$',/囲んで/],
 ['$1   ',null,/囲んで/],
 ['\\[1','',/囲んで/],
 ['\\[\t\n\\]','\\]',/数式を入力/],
 ['$ $','$',/数式を入力/],
 ['$$ $$','$$',/数式を入力/],
 ['\\[\\(2\\)\\]','\\(',/未対応/],
 ['\\[1\\] \n\\[2\\]','\\]',/未対応/],
 ['$$1$$ $$2$$','$$',/読み取れない/],
 ['1+\\[2\\]','\\[',/未対応/],
 ['1+$2$','$',/読み取れない/],
 ['\\$1\\$','\\',/未対応/],
 ['\\[1\\] text',null,/囲んで/],
 ['＄1＄','＄',/読み取れない/],
]){
 let p=target?text.indexOf(target):text.length;
 if(text.startsWith('$$')&&target==='$')p=text.lastIndexOf(target);
 if(text.startsWith('$')&&target==='$$')p=text.indexOf(target,2);
 if(text==='$ $')p=2;
 assert.throws(()=>E.parse(text),e=>e instanceof SyntaxError&&e.position===p&&hint.test(e.message),text);checked++;
}
for(const text of ['n+(1/2)',source,'\\sum_{k\\in[0,n)}{k}','floor[n/2]']){
 assert.deepEqual(E.parse('\\['+text+'\\]'),E.parse(text));checked++;
}
const edge='\\['+' '.repeat(2995)+'1\\]';
assert.equal(edge.length,3000);assert.equal(String(E.evaluate(E.parse(edge),0)),'1');
assert.throws(()=>E.parse(edge+'\n'),e=>e.position===3000&&/3,000/.test(e.message));checked+=2;
const td=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-wrapped-'));
try{
 function compile(code,name){
  const file=path.join(td,name+'.cpp'),exe=path.join(td,name);
  fs.writeFileSync(file,code);cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const M=998244353n,rows=opts.queries.split('\n').map(BigInt);
 const expected=rows.map(n=>{const t=(n+3n)/5n+1n;return 16n*t-20n*t*(t-1n)+25n*t*(t-1n)*(2n*t-1n)/6n;});
 assert.deepEqual(baseline.values.map(x=>String(x.value)),expected.map(String));
 assert.deepEqual(compile(cpp,'mod')(rows.length+'\n'+opts.queries+'\n'),expected.map(x=>String(x%M)));checked+=rows.length*2;
 const prod=Q.run('\\[\nΠ_{k∈(-4,n]}{(k+8)/2}\n\\]',{mode:'sequence',count:24});
 const direct=compile(D.sequence(prod,'direct',true,'solve_wrapped_exact').code,'exact');
 for(const n of [0,1,4,7,23]){
  let ex=new E.Q(1);for(let k=-3;k<=n;k++)ex=ex.mul(new E.Q(k+8,2));
  assert.equal(String(prod.seq[n]),String(ex));assert.deepEqual(direct(n+'\n'),[String(ex)]);checked+=2;
 }
}finally{fs.rmSync(td,{recursive:true,force:true});}
console.log('PASS '+checked+' whole-formula TeX wrappers, strict negatives, raw source/position, exact and optimized modular C++17 checks.');
