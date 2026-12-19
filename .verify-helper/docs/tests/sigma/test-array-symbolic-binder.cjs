'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const sigma=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(sigma,'engine.js')),Q=require(path.join(sigma,'queries.js')),D=require(path.join(sigma,'code-output.js'));
const arr=[1,2,3,4,0,-4,3,-1,2,0,9,-7,11,1],M=998244353;
const mod=x=>String((x%M+M)%M);
let checked=0;
const plain='sum(array(CONSTRUCTOR)^2 for CONSTRUCTOR in range(l,r+1))';
const mixed='sum(array(CONSTRUCTOR)^2 + (CONSTRUCTOR+3)*array(CONSTRUCTOR) + 2*n*array(CONSTRUCTOR)+5 for CONSTRUCTOR in range(l,r+1))';
const composed=mixed+'+sum((k-3)//2 for k in range(n+1))';
const known=Q.run(plain,{mode:'queries',queries:'0 3',array:arr.join(' ')});
assert.equal(known.choices[0].id,'array-polynomial-moments');
assert.equal(String(known.values[0].value),'30');
assert.deepEqual(known.choices[0].moments.map(g=>[g.indexPower,g.valuePower]),[[0,2]]);
const exactRepro=Q.run(plain+'+sum((k-3)//2 for k in range(n+1))',{mode:'queries',variables:'N L R',queries:'3 0 3',array:arr.join(' ')});
assert.equal(exactRepro.choices[0].id,'compose');
assert.equal(String(exactRepro.values[0].value),'26');checked+=5;
const cases=[
 {id:'standalone_symbolic',source:plain,variables:'L R',rows:[[0,3],[2,1],[3,3],[8,13],[13,13],[14,13]],
  oracle:([l,r])=>arr.slice(l,r+1).reduce((sum,a)=>sum+a*a,0)},
 {id:'single_array',source:composed,variables:'R L N',rows:[[3,0,2]],oracle:mixedOracle},
 {id:'compose_array',source:composed,variables:'R L N',rows:Array.from({length:110},(_,i)=>[i%14,Math.floor(i/7)%15,i%25]),oracle:mixedOracle},
];
function mixedOracle([r,l,n]){
 let x=0;for(let k=l;k<=r;k++){const a=arr[k];x+=a*a+(k+3)*a+2*n*a+5;}
 for(let k=0;k<=n;k++)x+=Math.floor((k-3)/2);
 return x;
}
const code=[],main=[],want=[];
for(const {id,source,variables,rows,oracle} of cases){
 const r=Q.run(source,{mode:'queries',variables,queries:rows.map(x=>x.join(' ')).join('\n'),array:arr.join(' ')});
 assert.deepEqual(r.values.map(v=>v.error??String(v.value)),rows.map(x=>String(oracle(x))),id+' exact query');
 if(id!=='standalone_symbolic')assert.ok(r.choices.some(p=>p.id==='compose'));
 const output=D.queries(r,'auto','queries',false,id);
 assert.doesNotMatch(output.code,/function Object/);
 code.push(output.code);want.push(...rows.map(x=>mod(oracle(x))));
 main.push('for(int x : ::'+id+'(data, std::vector<'+output.symbols.query+'>{'+rows.map(x=>'{'+x.join(',')+'}').join(',')+'})) std::cout << x << "\\n";');
 checked+=rows.length+2;
}
assert.throws(()=>E.parse('('.repeat(100)+'n'+')'.repeat(100)),e=>e instanceof SyntaxError&&/入れ子/.test(e.message));
assert.throws(()=>E.evaluate(E.parse('sum(sum((i+j)^3,i,0,512),j,0,512)'),0),/計算量の上限/);
assert.equal(String(E.evaluate(E.parse('sum(sum((i+j)^3,i,0,512),j,5,1)'),0)),'0');checked+=3;
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-array-binder-'));
try{
 const file=path.join(tmp,'test.cpp'),exe=path.join(tmp,'test');
 fs.writeFileSync(file,code.join('\n')+'\nint main(){std::vector<long long> data={'+arr.join(',')+'};\n'+main.join('\n')+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe]);
 const actual=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 assert.deepEqual(actual,want);checked+=want.length;
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checked+' array and composed oracle/codegen checks, with symbolic binder and depth/step guards.');
