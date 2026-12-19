'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),G=require(path.join(sigma,'query-cpp.js')),D=require(path.join(sigma,'code-output.js'));
let checked=0;
for(const [s,t] of [
 ['a%b*c//d+e','floor(mod(a,b)*c/d)+e'],['a//b%c','mod(floor(a/b),c)'],['a/b//c','floor((a/b)/c)'],
 ['-2**2//b%7','mod(floor(-(2^2)/b),7)'],['a%(b*c)','mod(a,b*c)'],['x％７','mod(x,7)'],['ｘ／／７','floor(x/7)'],
 [String.raw`(k+1)\bmod 7`,'mod(k+1,7)'],[String.raw`k\mod 5`,'mod(k,5)'],
 ['a mod b','a*mod*b'],['sum((a*k-b)//d for k in range(n+1))','sum(floor((a*k-b)/d),k,0,n)']
]){assert.equal(E.format(E.parse(s,null)),E.format(E.parse(t,null)),s);++checked;}
const floor=E.parse('x//y',null),mod=E.parse('x%y',null);
const fl=(x,y)=>Math.floor(x/y);
for(let x=-80;x<=80;x++)for(let y=-12;y<=12;y++){
 const env={x:E.q(x),y:E.q(y)};
 if(y!==0){assert.equal(String(E.evaluate(floor,0,{steps:0},env)),String(fl(x,y)));++checked;}
 if(y>0){assert.equal(String(E.evaluate(mod,0,{steps:0},env)),String((x%y+y)%y));++checked;}
}
for(const s of ['1%0','-7%-3','3.5%2','2%.5','3//0']){assert.throws(()=>E.evaluate(E.parse(s),0));++checked;}
for(const s of ['2///3','x%','//3','x / / 3','x%%3']){assert.throws(()=>E.parse(s,null),e=>e instanceof SyntaxError&&Number.isInteger(e.position));++checked;}
const r=Q.run('sum((a*k-b)//(2*d-3),0<=k<=n)',{mode:'queries',variables:'n a b d',queries:'5 2 6 1\n5 2 6 2'});
const p=Q.run('sum(k*(k%7) for k in range(l,r+1))',{mode:'queries',variables:'l r',queries:'0 2\n2 3'});
assert.equal(G.resolvePlan(r,'auto').id,'signed-affine-floor-sum');assert.equal(G.resolvePlan(p,'auto').id,'periodic-polynomial-sum');assert.deepEqual(p.values.map(v=>String(v.value)),['5','13']);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-infix-'));
try{
 const program=D.queries(r,'auto','queries',true,'floor_sum'),file=path.join(tmp,'test.cpp'),exe=path.join(tmp,'test');
 fs.writeFileSync(file,program.code);cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',file,'-o',exe]);const rows=[],want=[],M=998244353;
 for(let n=0;n<=12;n++)for(let d=0;d<=4;d++)for(let a=0;a<=4;a++){const b=n+7;rows.push([n,a,b,d]);let v=0;for(let k=0;k<=n;k++)v+=fl(a*k-b,2*d-3);want.push(String((v%M+M)%M));}
 const huge=10n**12n;rows.push([huge,1,0,2]);want.push(String(huge*(huge+1n)/2n%BigInt(M)));
 const got=cp.execFileSync(exe,[],{input:rows.length+'\n'+rows.map(x=>x.join(' ')).join('\n')+'\n',encoding:'utf8'}).trim().split(/\s+/);assert.deepEqual(got,want);checked+=rows.length;
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' checks for //, %, TeX mod, original positions, signed exact division and generated C++17.');
