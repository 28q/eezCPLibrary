const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const C=require('./code-output'),Q=require('./queries'),E=require('./engine');
const p=998244353n,norm=x=>(x%p+p)%p,half=(p+1n)/2n;
function infer(names,rows){
 return Q.run('',{mode:'samples',sampleFormat:'table',sampleDimensions:names.length,maxDegree:3,
  samples:[names.concat('value'),...rows].map(row=>row.join(',')).join('\n')});
}
const rows2=[],rows3=[],zeroRows=[];
for(let a=-1;a<=2;a++)for(let b=-1;b<=2;b++){
 rows2.push([a,b,2*a*a+a*b-3*b]);zeroRows.push([a,b,0]);
}
for(let a=-1;a<=1;a++)for(let b=-1;b<=1;b++)for(let c=-1;c<=1;c++)
 rows3.push([a,b,c,(a*a+2*a*b+6*b-4*c)+'/2']);
const two=infer(['width','height'],rows2),three=infer(['auto','lane','z'],rows3),zero=infer(['x','y'],zeroRows);
for(const r of [two,three,zero])assert.equal(r.mode,'samples-nd');
assert.ok(Array.isArray(two.polynomialTerms));
assert.ok(Array.isArray(three.polynomialTerms));
assert.deepEqual(zero.polynomialTerms,[]);
assert.throws(()=>C.sampleND({...two,polynomialTerms:null}),/候補がありません/);
assert.throws(()=>C.sampleND({...two,polynomialTerms:[{powers:{width:1},coefficient:new E.Q(1,p)}]}),/割り切れる/);
assert.throws(()=>C.sampleND(two,false,'class'),/関数名/);

const snippets=[C.sampleND(two,false,'sum2'),C.sampleND(three,false,'predict3'),C.sampleND(zero,false,'zero2')];
assert.equal(snippets[0].signature,'int sum2(long long width, long long height)');
assert.ok(snippets[1].signature.includes('argument_0'));
for(const {code} of snippets){assert.match(code,/28q.github.io\/eezCPLibrary/);assert.match(code,/NOT MATHEMATICALLY PROVEN/);assert.doesNotMatch(code,/int main\s*\(/);}
const vals=[-9223372036854775808n,-1000000007n,-4n,0n,3n,998244353n,9223372036854775807n];
const literal=x=>x===vals[0]?'(-9223372036854775807LL-1LL)':x+'LL';
let declarations='',main='int main(){\n',expect=[];
for(let i=0;i<vals.length;i++)for(let j=0;j<vals.length;j++){
 const x=vals[i],y=vals[j],z=vals[(i+j)%vals.length],args=[x,y,z].map(literal);
 main+='std::cout << sum2('+args.slice(0,2).join(',')+') << " " << predict3('+args.join(',')+') << " " << zero2('+args.slice(0,2).join(',')+') << "\\n";\n';
 expect.push([norm(2n*x*x+x*y-3n*y),norm((x*x+2n*x*y+6n*y-4n*z)*half),0].join(' '));
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-nd-cpp-'));
function build(code,name){
 const source=path.join(dir,name+'.cpp'),exe=path.join(dir,name);
 fs.writeFileSync(source,code);cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',source,'-o',exe],{timeout:60000,stdio:'pipe'});return exe;
}
try{
 const exe=build(snippets.map(s=>s.code).join('\n')+main+'}\n','all');
 assert.equal(cp.execFileSync(exe,[],{encoding:'utf8'}).trim(),expect.join('\n'));
 const mainExe=build(C.sampleND(three,true,'solve_tuple').code,'main');
 assert.equal(cp.execFileSync(mainExe,[],{input:'5 6 -2\n',encoding:'utf8'}).trim(),String(norm(129n*half)));
 assert.notEqual(cp.spawnSync(mainExe,[],{input:'5 6\n'}).status,0);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS sample ND generated C++: '+(expect.length*3+1)+' signed/zero/2D/3D evaluation cases; standalone input and errors');
