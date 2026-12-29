'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'samples.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const S=require(path.join(base,'samples.js')),C=require(path.join(base,'code-output.js')),X=require(path.join(base,'sigma-explain.js'));
const i64=(1n<<63n)-1n;
let source='',calls='',want=[],checks=0;
function matrixNth(seed,c,p,n){
 const r=c.length;
 const mul=(A,B)=>A.map(row=>B[0].map((_,k)=>row.reduce((t,x,j)=>(t+x*B[j][k])%p,0n)));
 let mat=c.map((_,i)=>c.map((v,j)=>i===r-1?v:BigInt(j===i+1)));
 let eye=c.map((_,i)=>c.map((_,j)=>BigInt(i===j)));
 for(;n;n>>=1n){if(n&1n)eye=mul(eye,mat);mat=mul(mat,mat);}
 return mul(eye,seed.map(v=>[v]))[0][0];
}
for(const [ix,[p0,c0,init0,start]] of [
 [2,[1,1],[0,1],5],
 [101,[-3],[2],0],
 [998244353,[4,-3,0,9,0,2],[1,4,9,3,0,7],12],
 [2147483647,[2147483643,1,2147483645],[2147483645,1,9],0],
].entries()){
 const p=BigInt(p0),c=c0.map(x=>(BigInt(x)+p)%p),seed=init0.map(BigInt),terms=seed.slice(),r=c.length;
 while(terms.length<100)terms.push(c.reduce((v,w,j)=>(v+w*terms[terms.length-r+j])%p,0n));
 const data=terms.slice(0,60).map((v,i)=>(start+i)+','+(i%2?v-p:v)).join('\n');
 const a=S.analyze(data,{sampleMod:p0,exactSearch:true,maxOrder:r,maxDegree:0});
 A.equal(a.fast.kind,'p-recursive');A.equal(a.fast.order,r);
 // The emitter must respect a longer embedded head, even if this independently
 // supplied model does not describe the first entry. Start at its *last* window.
 let head=seed;
 if(ix===3){head=[123n,765n,...seed];a.fast.seeds=head.map(v=>new (a.seq[0].constructor)(v));}
 const code=C.sequence(a,'fast-nth',false,'jump'+ix).code,pref=C.sequence(a,'fast-prefix',false,'prefix'+ix).code;
 for(const s of [code,pref]){A.match(s,/Source: https:\/\/28q.github.io\/eezCPLibrary/);A.match(s,/NOT MATHEMATICALLY PROVEN/);A.doesNotMatch(s,/recurrence_bsgs|batch_inverse|void ntt/);}
 A.match(code,/linear_nth/);A.match(pref,/linear_prefix/);
 const info=X.explain(a,{target:'fast-nth',n:String(i64)});
 A.equal(info.status,'guessed');A.equal(info.selection,'');A.match(info.conditions,new RegExp('法 '+p));A.match(info.strategy,/特性多項式/);
 const at=n=>n<BigInt(head.length)?head[Number(n)]:matrixNth(seed,c,p,n-BigInt(head.length-r));
 source+=code+'\n'+pref+'\n';
 const checksAt=[0n,1n,3n,6n,BigInt(r*4),BigInt(r*4+1),96n,BigInt(p0),169231n,3n*p+41n,1000000000000000000n,i64-BigInt(start)];
 for(const n of checksAt){calls+='std::cout << jump'+ix+'('+String(n+BigInt(start))+'LL) << "\\n";\n';want.push(String(at(n)));checks++;}
 calls+='for(auto v:prefix'+ix+'('+String(start+99)+')) std::cout << v << "\\n";\n';
 for(let i=0n;i<100n;++i){want.push(String(at(i)));checks++;}
 for(const expr of ['prefix'+ix+'(1<<21)','jump'+ix+'('+String(start-1)+')']){calls+='try{(void)'+expr+';return 5;}catch(const std::runtime_error&){}\n';}
}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'eez-field-linear-'));
try{
 const src=path.join(tmp,'check.cpp'),exe=path.join(tmp,'check');
 fs.writeFileSync(src,source+'\nint main(){\n'+calls+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-pedantic-errors',src,'-o',exe]);
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8',timeout:4000}).trim().split('\n'),want);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS '+checks+' emitted C++ values vs independent BigInt companion matrices; four fields, inline API, signed 64-bit boundary and prefix guards');
