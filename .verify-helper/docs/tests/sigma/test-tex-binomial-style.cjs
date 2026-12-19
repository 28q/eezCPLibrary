'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js')),Diag=require(path.join(d,'sigma-diagnostics.js'));
const use=(style,n,k)=>'\\'+style+'{'+n+'}{'+k+'}';
const forms=[
 style=>'\\[\\sum\\limits_{k=0}^{n}{'+use(style,'n','k')+'^3}\\]',
 style=>'\\(\\sum_{k\\in[0,n]}{'+use(style,'n','k')+'^2}\\)',
 style=>'\\sum_{\\substack{k\\in[0,n]\\\\ k\\equiv 0\\pmod{3}}}{'+use(style,'n','k')+'}',
 style=>use(style,'n+2','2')+'+'+use(style,'n','0'),
 style=>use(style,'-n','2'),
];
const opts={mode:'sequence',count:32};
let checked=0;
for(const style of ['dbinom','tbinom']){
 for(const make of forms){
  const baseline=make('binom'),alt=make(style),b=E.parse(baseline),a=E.parse(alt);
  assert.deepEqual(a,b);checked++;
  for(let n=0;n<29;n++){assert.equal(String(E.evaluate(a,n)),String(E.evaluate(b,n)));checked++;}
 }
 const r=Q.run(forms[0](style),opts),original=Q.run(forms[0]('binom'),opts);
 const q=D.sequence(r,'fast-nth',false,'styled_binomial').code,
       p=D.sequence(original,'fast-nth',false,'styled_binomial').code;
 assert.deepEqual(r.ast,original.ast);assert.equal(q,p);
 assert.ok(r.fast.proven);assert.match(q,/recurrence_bsgs/);checked+=4;
 for(let n=0;n<32;n++){
  let c=1n,want=0n;
  for(let k=0;k<=n;k++){want+=c*c*c;c=c*BigInt(n-k)/BigInt(k+1);}
  assert.equal(String(r.seq[n]),String(want));checked++;
 }
 for(const [text,token,hint] of [
  ['\\'+style+'(n,2)','(',/第1引数/],
  ['\\'+style+'{n}k','k',/第2引数/],
  ['\\'+style+'{n}(k)','(',/第2引数/],
  ['\\'+style+'{n,m}{2}',',',/必要/],
  ['\\'+style+'{n}{ｘ}','ｘ',/未定義/],
  ['\\'+style+'{n}{2\\}', '\\}',/必要/],
  ['\\'+style+'x{n}{2}','\\'+style+'x',/未対応/],
 ]){
  assert.throws(()=>E.parse(text),e=>e instanceof SyntaxError&&e.position===text.indexOf(token)&&hint.test(e.message)&&Diag.locate(text,e)?.token===token,text);checked++;
 }
}
for(const unsupported of ['{n\\choose k}','\\begin{pmatrix}1\\end{pmatrix}']){
 assert.throws(()=>E.parse(unsupported),/未対応/);checked++;
}
console.log('PASS '+checked+' TeX binomial style alias AST/exact values, source offsets and identical proven BSGS C++; no recompile.');
