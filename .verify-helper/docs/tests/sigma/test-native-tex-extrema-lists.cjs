'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),D=load('sigma-diagnostics.js'),C=load('code-output.js');
const P=998244353n,T=10n**12n;let checked=0;
const names='a b c d e f'.split(' '),indices='i j k x y z'.split(' ');
const plainSet=(name,v)=>v.slice(1).reduce((left,right)=>`${name}(${left},${right})`,v[0]);
const texSet=(name,v,fenced=false)=>'\\'+name+(fenced?'\\left\\{':'\\{')+v.join(',')+(fenced?'\\right\\}':'\\}');
const bounds=(D,body,tex)=>indices.slice(0,D).reduceRight((x,v,i)=>tex?'\\sum_{'+v+'=0}^{'+names[i]+'}{'+x+'}':'sum('+x+','+v+',0,'+names[i]+')',body);
const normalize=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const mod=x=>String((x%P+P)%P);
function brute(rows,op){const selected=[];let sum=0n;const walk=i=>{if(i===rows.length){sum+=BigInt(op(...selected));return;}for(let a=0;a<=rows[i];a++){selected.push(a);walk(i+1);selected.pop();}};walk(0);return sum;}
const make=(n,span)=>Array.from({length:10},(_,i)=>Array.from({length:n},(_,j)=>(i*(j+1)+j)%span));
const code=[],guard=[],expected=[];
for(const n of [3,4,5,6]){
 for(const f of ['max','min']){
  const v=indices.slice(0,n),plain=bounds(n,plainSet(f,v),false);
  const queries=make(n,5);
  const ans=queries.map(r=>brute(r,Math[f]));
  if(n===3&&f==='max'){queries.push([T,T,T]);ans.push(T*(T+1n)**3n-(T*(T+1n)/2n)**2n);}
  const opts={mode:'queries',queries:queries.map(r=>r.join(' ')).join('\n'),variables:names.slice(0,n).join(' ')};
  const ordinary=Q.run(plain,opts);
  for(const fenced of [false,true]){
   const s='\\[\n'+bounds(n,texSet(f,v,fenced),true)+'\n\\]';
   const r=Q.run(s,opts),name=`set_${f}${n}`;
   A.equal(r.choices[0]?.id,'independent-interval-selector-sum');A.ok(r.choices[0]?.proven);A.deepEqual(r.ast,ordinary.ast);
   A.deepEqual(r.values.map(x=>String(x.value)),ans.map(String));
   const generated=C.queries(r,'auto','queries',false,name);
   A.equal(normalize(generated.code),normalize(C.queries(ordinary,'auto','queries',false,name).code));checked+=ans.length+4;
   if(fenced&&(n===3&&f==='max'||n===6&&f==='min')){
    code.push(generated.code);
    guard.push(`for(int value: ::${name}(std::vector<${generated.symbols.query}>{${queries.map(r=>'{'+r.join(',')+'}').join(',')}})) std::cout<<value<<"\\n";`);
    expected.push(...ans.map(mod));
   }
  }
 }
}
for(const [actual,target] of [
 [String.raw`\max\{ n/3, 3/2, -n\}`,'max(max(n/3,3/2),-n)'],
 ['＼ｍｉｎ＼ｌｅｆｔ＼｛ｎ，２，３，４，５，６＼ｒｉｇｈｔ＼｝','min(min(min(min(min(n,2),3),4),5),6)'],
 [String.raw`sum(\min\{k,n,\max\{1,2,3\}\} for k in range(n+1))`,'sum(min(min(k,n),max(max(1,2),3)) for k in range(n+1))'],
 [String.raw`\max\{1+2, 3*4, \frac{1}{2}\}^{2}`,'max(max(1+2,3*4),1/2)^2'],
 [String.raw`\min\{a[n],a[m],a[q]\}`,'min(min(array(n),array(m)),array(q))'],
]){ A.deepEqual(E.parse(actual,null),E.parse(target,null));checked++; }
for(const [source,token,at,hint] of [
 [String.raw`\min\{1,2,3,4,5,6,７\}`,'７','７',/2〜6個/],
 [String.raw`\max\left\{1,2,3,4,5,6,n+6\right\}`,'n','n+6',/2〜6個/],
 [String.raw`\max(n,2,3)`,'\\max','\\max',/引数は 2 個/],
 [String.raw`\max[n,2,3]`,'\\max','\\max',/引数は 2 個/],
 [String.raw`max(n,2,3)`,'max','max',/引数は 2 個/],
 [String.raw`Min[n,2,3]`,'Min','Min',/引数は 2 個/],
 [String.raw`\max{n,2,3}`,'{','{',/囲んでください/],
 [String.raw`\operatorname{max}(n,2,3)`,'max','max',/引数は 2 個/],
 [String.raw`\max\{1,2,3\right\}`,'\\right','\\right',/必要/],
 [String.raw`\max\left\{1,2,3\}`,'\\}','\\}',/必要/],
 [String.raw`\min\{1,2,\}`, '\\}', '\\}',/数・変数/],
 [String.raw`\min\{\}`, '\\min', '\\min',/引数は 2 個/],
 [String.raw`\max\{n\}`,'\\max','\\max',/引数は 2 個/],
 [String.raw`\max\{n, 2, ｘ\}`,'ｘ','ｘ',/未定義/],
 [String.raw`1+\{1,2,3\}`,'\\{','\\{',/必要/],
]){
 A.throws(()=>E.parse(source),error=>error instanceof SyntaxError&&error.position===source.indexOf(at)&&hint.test(error.message)&&D.locate(source,error)?.token===token,source);checked++;
}
for(const s of [String.raw`\min\{0,1/0,3\}`,String.raw`\max\{3,2,1/0\}`]){
 A.throws(()=>E.evaluate(E.parse(s),0),/ゼロ除算/);checked++;
}
const dependent=Q.run(String.raw`\sum_{i=0}^{n}{\sum_{j=0}^{i}{\sum_{k=0}^{m}{\max\{i,j,k\}}}}`,{mode:'queries',variables:'n m',queries:'3 2'});
A.ok(!dependent.choices.some(x=>x.id.includes('independent-interval-selector-sum')));A.equal(String(dependent.values[0].value),'65');checked+=2;
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-tex-extrema-lists-'));
 try{
  const cpp=path.join(tmp,'run.cpp'),bin=path.join(tmp,'run');
  fs.writeFileSync(cpp,code.join('\n')+'\nint main(){\n'+guard.join('\n')+'\n}\n');
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',cpp,'-o',bin],{stdio:'inherit'});
  A.deepEqual(cp.execFileSync(bin,[],{encoding:'utf8'}).trim().split('\n'),expected);checked+=expected.length;
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS',checked,'explicit TeX set extrema, safe binary desugaring, raw source guards and generated selector parity');
