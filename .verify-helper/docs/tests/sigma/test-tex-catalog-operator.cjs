'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js'));
const op=(name,args)=>'\\operatorname{'+name+'}'+args;
let checked=0;
for(const {id,example} of E.CATALOG){
 const args=example.slice(id.length),plain=E.parse(example,null);
 for(const name of [id,id.replaceAll('_','\\_'),id.toUpperCase()]){
  for(const body of [args,'\\bigl'+args.slice(0,-1)+'\\bigr)', '['+args.slice(1,-1)+']']){
   assert.deepEqual(E.parse(op(name,body),null),plain);checked++;
  }
 }
}
for(const [source,target] of [
 [op('  ＢＩＮＯＭ  ','(n,2)'),'binomial(n,2)'],
 [op('chOOse','(n,2)'),'binomial(n,2)'],
 ['(2+n)'+op('fib','(n+1)'),' (2+n)*fibonacci(n+1)'],
 ['sum('+op('floor','(k/3)')+' for k in range(n+1) if '+op('mod','(k,2)')+'==1)',
  'sum(floor(k/3) for k in range(n+1) if k%2==1)'],
 ['\\sum_{\\substack{-5\\le k\\le n\\\\ k\\equiv 2\\pmod{5}}}{'+op('abs','(k)')+'}',
  '\\sum_{\\substack{-5\\le k\\le n\\\\ k\\equiv 2\\pmod{5}}}{abs(k)}'],
]){
 assert.deepEqual(E.parse(source),E.parse(target));checked++;
 for(let n=0;n<22;n++){assert.equal(String(E.evaluate(E.parse(source),n)),String(E.evaluate(E.parse(target),n)));checked++;}
}
for(const [source,pos,hint] of [
 [op('ｎｏｎｅ','(n)'),'ｎｏｎｅ',/未対応の関数/],
 [op('constructor','(n)'),'constructor',/未対応の関数/],
 [op('sum','(n,k,0,3)'),'sum',/未対応の関数/],
 [op('product','(n,k,0,3)'),'product',/未対応の関数/],
 [op('_sigma_residue_first','(0,5,2)'),'\\operatorname',/関数名/],
 ['2'+op('foo bar','(n)'),'\\operatorname',/関数名/],
 [op('','(n)'),'\\operatorname',/関数名/],
 [op('\\text{binomial}','(n)'),'\\operatorname',/関数名/],
 [op('binomial','(n,zz)'),'zz',/未定義の変数/],
 ['(n+3)*'+op('binomial','(n)'),'binomial',/引数は 2 個/],
 [op('bounded\\_walk','(n,3,0)'),'bounded\\_walk',/引数は 4 個/],
 [op('fib','^2(n)'),'^',/囲んでください/],
 [op('fib',' n'),' n',/囲んでください/],
 ['sum(k for '+op('fib','')+' in range(n))','in range',/必要|演算子|括弧|囲んでください/],
 ['bounded\\_walk(n,3,0,0)','\\_',/読み取れない文字|未対応の TeX コマンド/],
]){
 const target=source.lastIndexOf(pos)+(pos===' n'?1:0);
 assert.throws(()=>E.parse(source),e=>e instanceof SyntaxError&&e.position===target&&hint.test(e.message),source);checked++;
}
const MOD=998244353n;
function franel(n){let c=1n,total=0n;for(let k=0;k<=n;k++){
 total+=c**3n;c=c*BigInt(n-k)/BigInt(k+1);
}return total;}
function stirling(n,m){let v=Array(m+1).fill(0n);v[0]=1n;for(let i=1;i<=n;i++){for(let j=m;j>0;j--)v[j]=BigInt(j)*v[j]+v[j-1];v[0]=0n;}return v[m];}
const programDir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-operatorname-'));
try{
 let serial=0;
 function build(code,input){
  const exe=path.join(programDir,'out'+serial++),file=exe+'.cpp';fs.writeFileSync(file,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);
  return cp.execFileSync(exe,[],{input,encoding:'utf8'}).trim().split(/\s+/);
 }
 const stripped=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
 const start='\\sum_{0\\le k\\le n}{',a=Q.run(start+op('binomial','(n,k)')+'^3}',{mode:'sequence',count:40});
 const b=Q.run(start+'C(n,k)^3}',{mode:'sequence',count:40});
 assert.deepEqual(a.ast,b.ast);assert.ok(a.fast.proven);checked+=2;
 const ar=Array.from({length:40},(_,n)=>String(franel(n)));
 assert.deepEqual(a.seq.map(String),ar);checked+=ar.length;
 const nth=D.sequence(a,'fast-nth',false,'operator_franel').code;
 assert.equal(stripped(nth),stripped(D.sequence(b,'fast-nth',false,'operator_franel').code));checked++;
 const ns=[0,1,6,19,100,4200];const main='int main(){for(int n : {'+ns.join(',')+'})std::cout<<operator_franel(n)<<"\\n";}';
 assert.deepEqual(build(nth+'\n'+main,''),ns.map(n=>String(franel(n)%MOD)));checked+=ns.length;
 const rows=[[0,0],[0,2],[1,0],[6,3],[8,2],[16,4],[20,20],[22,30],[28,6]];
 const opts={mode:'queries',queries:rows.map(row=>row.join(' ')).join('\n')};
 const x=Q.run(op('stirling2','(n,m)'),opts),y=Q.run('stirling2(n,m)',opts);
 assert.deepEqual(x.ast,y.ast);assert.ok(x.choices.some(c=>c.id==='stirling-fps'));checked+=2;
 assert.deepEqual(x.values.map(r=>String(r.value)),rows.map(([n,m])=>String(stirling(n,m))));checked+=rows.length;
 const st=D.queries(x,'stirling-fps','queries',true,'operator_stirling').code;
 assert.equal(stripped(st),stripped(D.queries(y,'stirling-fps','queries',true,'operator_stirling').code));checked++;
 rows.push([2300,18]);assert.deepEqual(build(st,rows.length+'\n'+rows.map(row=>row.join(' ')).join('\n')+'\n'),rows.map(([n,m])=>String(stirling(n,m)%MOD)));checked+=rows.length;
}finally{fs.rmSync(programDir,{recursive:true,force:true});}
console.log('PASS '+checked+' catalogue TeX aliases, original offsets, signed exact values, and generated Franel/stirling C++17 checks.');
