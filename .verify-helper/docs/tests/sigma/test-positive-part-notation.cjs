'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const G=require(path.join(dir,'sigma-floor-moments.js')).clippedResidue,cap=10n**12n;
const rem='((a i+b)\\bmod m)',inside=rem+'-t';
const std='sum(max(0,mod(a*i+b,m)-t),i,-l,r)';
const rows=[[2n,1n,2n,7n,6n,3n],[0n,5n,3n,8n,6n,2n],[1n,0n,0n,cap,cap-1n,100000000n]];
const opts={mode:'queries',variables:'a b l m r t',queries:rows.map(x=>x.join(' ')).join('\n')};
const normal=Q.run(std,opts),clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const code=o=>clean(D.queries(o,'auto','queries',true,'positive_residue').code);
const mod=(x,m)=>(x%m+m)%m;
const vals=(xs,kind)=>xs.map(([a,b,l,m,r,t])=>{
 if(r>=cap-1n){
  if(kind==='circle')return String(m*m/4n);
  const k=m-t-1n;return String(k*(k+1n)/2n);
 }
 let sum=0n;
 for(let i=-l;i<=r;i++){
  const residue=mod(a*i+b,m);
  sum+=kind==='circle'?(residue<m-residue?residue:m-residue):residue<t?0n:residue-t;
 }
 return String(sum);
});
const exact=vals(rows,'excess');
let checked=0;
for(const raw of [
 '\\sum_{i=-l}^{r}\\left['+inside+'\\right]_+',
 '\\sum_{i=-l}^{r}\\left['+inside+'\\right]_{+}',
 '\\[\\displaystyle \\sum\\limits_{i=-l}^{r}{\\bigl['+inside+'\\bigr]_{+}}\\]',
 'Σ_{i∈{-l,…,r}}{[mod(a*i+b,m)-t]_+}',
 'sum([mod(a*i+b,m)-t]_{+},i,-l,r)',
]){
 const out=Q.run(raw,opts);
 assert.deepEqual(out.ast,normal.ast);assert.equal(out.choices[0].id,G.ID);
 assert.equal(out.choices[0].kind,'excess');assert.ok(out.choices[0].proven);
 assert.deepEqual(out.values.map(v=>String(v.value)),exact);assert.equal(code(out),code(normal));
 checked+=5+exact.length;
}
const circRaw='\\sum_{i=-l}^{r}\\min\\{'+rem+',m-'+rem+'\\}';
const circular=Q.run(circRaw,{...opts,variables:'a b l m r',queries:rows.map(x=>x.slice(0,5).join(' ')).join('\n')});
assert.equal(circular.choices[0].kind,'circle');
assert.deepEqual(circular.values.map(v=>String(v.value)),vals(rows,'circle'));checked+=1+rows.length;
assert.equal(G.match(E.parse(circRaw.replace('m-'+rem,'m-'+rem.replace('a i+b','a i+b+1')),null)),null);checked++;
for(const [raw,normal] of [
 ['[n-3]_+^2','max(0,n-3)^2'],['2*[n-3]_{+}','2*max(0,n-3)'],
 ['[-n/2+1/3]_+','max(0,-n/2+1/3)'],
 ['sum([k-2]_+ for k in range(n+1))','sum(max(0,k-2) for k in range(n+1))'],
 ['sum([max(0,k-2) for k in range(n+1)])','sum(max(0,k-2) for k in range(n+1))'],
 ['sum([Σ_{j∈[0,k)}{j}-2]_+,k,0,n)','sum(max(0,Σ_{j∈[0,k)}{j}-2),k,0,n)'],
 ['a[[n-3]_+]','array(max(0,n-3))'],
 ['array[2]+[n-3]_{+}','array(2)+max(0,n-3)'],
]){
 assert.deepEqual(E.parse(raw),E.parse(normal),raw);checked++;
}
for(const [raw,part,hint,token=part] of [
 ['[n-3]','',/正部分/],
 ['[n-3]_','',/正部分/],
 ['[n-3]_{-}','-',/正部分/],
 ['[n-3]_{+1}','1',/正部分/],
 ['[n-3]_i','_i',/正部分/],
 ['2[n-3]_+','[',/余分/],
 ['[1,2]_+',',',/必要/],
 ['[n-3)_+',')',/必要/],
 ['(n-3)_+','_',/添字変数|余分/],
 ['[ｘ-3]_+','ｘ',/未定義/],
 ['sum([k,k+1],k,0,n)',',',/リスト内包/],
]){
 const at=part===','?raw.indexOf(part):part?raw.lastIndexOf(part):raw.length;
 assert.throws(()=>E.parse(raw),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(raw,e).token===token,raw);checked++;
}
console.log('PASS '+checked+' positive-part syntax, clipped/circular residue exact AST/C++ parity, bracket/array/list and raw diagnostic guards; no recompile.');
