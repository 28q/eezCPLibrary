'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const limit='\\limits',M=998244353n;
const mod=(x,m)=>(x%m+m)%m;
let checked=0;
for(const agg of ['sum','prod'])for(const gap of ['', ' ', '\n　\t']){
 for(const bounds of [
  '_{k=-3}^{n}', '_{-3\\le k\\le n}', '_{k\\in[-3,n]}',
  '_{\\substack{k\\in[-3,n]\\\\ k\\equiv 1\\pmod{4}}}',
 ]){
  const body='{2*k+9}',before='\\'+agg+gap,tail=gap+bounds+body;
  const formula=before+limit+tail;
  const a=E.parse(formula),b=E.parse(before+tail);
  assert.deepEqual(a,b);checked++;
  const residue=bounds.includes('substack');
  for(let n=0;n<=15;n++){
   let want=agg==='sum'?0n:1n;
   for(let k=-3;k<=n;k++)if(!residue||mod(BigInt(k),4n)===1n){
    const z=BigInt(2*k+9);want=agg==='sum'?want+z:want*z;
   }
   assert.equal(String(E.evaluate(a,n)),String(want));checked++;
  }
 }
}
const nested='\\[\\sum\\limits_{k=0}^{n}{\\prod\\limits_{j=1}^{k}{j}}\\]';
assert.deepEqual(E.parse(nested),E.parse(nested.replaceAll(limit,'')));checked++;
for(const [before,after,mark,err] of [
 ['Σ','_{0≤k≤n}{k}',limit,/の間/],
 ['∏','_{0≤k≤n}{k}',limit,/の間/],
 ['Sum','_{0≤k≤n}{k}',limit,/の間/],
 ['\\operatorname{binomial}','(n,2)',limit,/の間/],
 ['','_{k=0}^{n}{k}',limit,/の間/],
 ['\\sum\\,','_{k=0}^{n}{k}',limit,/の間/],
 ['\\prod\\left','_{k=0}^{n}{k}',limit,/の間/],
 ['\\sum'+limit,'_{k=0}^{n}{k}',limit,/の間/],
 ['\\sum_{k=0}^{n}{k}','',limit,/の間/],
 ['\\sum_','{k=0}^{n}{k}',limit,/の間/],
 ['\\sum','\\left_{k=0}^{n}{k}','\\left',/の間/],
 ['\\sum','^{n}{k}','^',/の間/],
 ['\\sum','(k,k,0,n)','(',/の間/],
 ['\\sum','\\limits_{k=0}^{n}{k}',limit,/の間/],
 ['\\sum','',null,/の間/],
 ['\\[\\sum','\\]', '\\]',/の間/],
]){
 const formula=before+limit+after;
 const expected=mark===null?formula.length:formula.lastIndexOf(mark);
 assert.throws(()=>E.parse(formula),e=>{
  const d=Diag.locate(formula,e);
  return e instanceof SyntaxError&&e.position===expected&&d.token===(mark??'')&&err.test(e.message);
 },formula);checked++;
}
for(const unsupported of ['\\nolimits','\\displaylimits']){
 const text='\\sum'+unsupported+'_{k=0}^{n}{k}';
 assert.throws(()=>E.parse(text),e=>e.position===4&&/未対応/.test(e.message));checked++;
}
const bad='\\[\n\\sum\\limits_{\\substack{k\\in[0,n]\\\\ k\\equiv 1\\pmod{６５}}}{k}\n\\]';
assert.throws(()=>E.parse(bad),e=>{const d=Diag.locate(bad,e);return e.position===bad.indexOf('６５')&&d.token==='６５';});checked++;
const raw='\\[\n\\sum\\limits_{k=0}^{n}{\\binom{n}{k}^3}\n\\]',plain=raw.replace(limit,''),opts={mode:'sequence',count:32};
const a=Q.run(raw,opts),b=Q.run(plain,opts);
assert.deepEqual(a.ast,b.ast);assert.equal(a.source,b.source);assert.ok(a.fast.proven);checked+=3;
function franel(n){
 let c=1n,total=0n;
 for(let k=0;k<=n;k++){total+=c**3n;c=c*BigInt(n-k)/BigInt(k+1);}return total;
}
for(let n=0;n<32;n++){assert.equal(String(a.seq[n]),String(franel(n)));checked++;}
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-limits-'));
try{
 function compile(name,code){
  const file=path.join(temp,name+'.cpp'),exe=path.join(temp,name);fs.writeFileSync(file,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
  return input=>cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const nth=D.sequence(a,'fast-nth',false,'limits_franel').code;
 const strip=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
 assert.equal(strip(nth),strip(D.sequence(b,'fast-nth',false,'limits_franel').code));
 assert.match(nth,/recurrence_bsgs/);checked+=2;
 const ns=[0,1,6,12,96,4200];const run=compile('nth',nth+'\nint main(){for(int n : {'+ns.join(',')+'})std::cout<<limits_franel(n)<<"\\n";}');
 assert.deepEqual(run(''),ns.map(n=>String(franel(n)%M)));checked+=ns.length;
 const p=Q.run('\\prod\\limits_{k=1}^{n}{\\frac{k+1}{k}}',opts);
 const direct=compile('prod',D.sequence(p,'direct',true,'limits_product').code);
 for(const n of [0,1,5,16,31]){
  assert.equal(String(p.seq[n]),String(n+1));assert.deepEqual(direct(n+'\n'),[String(n+1)]);checked+=2;
 }
}finally{fs.rmSync(temp,{recursive:true,force:true});}
console.log('PASS '+checked+' native TeX limits annotations, strict raw offsets, exact outputs, and emitted Boost/C++ Franel BSGS checks.');
