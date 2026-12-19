'use strict';
// Copy next to the built sigma/*.js or pass the directory as argument.
const A=require('node:assert/strict'),f=require('node:fs'),p=require('node:path'),cp=require('node:child_process'),os=require('node:os');
const src=process.argv[2]||__dirname,load=n=>require(p.resolve(src,n));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),V=load('sigma-vandermonde.js');
const prime=998244353n,mods=x=>((x%prime)+prime)%prime;
function choose(n,k){
 n=BigInt(n);k=BigInt(k);if(k<0n||k>n)return 0n; if(k>n-k)k=n-k;
 let v=1n;for(let h=1n;h<=k;h++)v=v*(n-h+1n)/h;return v;
}
// Absolutely direct summation on the nonzero support, *not* factorial moments.
function direct(n,m,r,weight){
 n=BigInt(n);m=BigInt(m);r=BigInt(r);let v=E.q(0);
 for(let k=(r>m?r-m:0n),end=n<r?n:r;k<=end;k++)v=v.add(weight(k).mul(choose(n,k)*choose(m,r-k)));return v;
}
function residue(x){
 let d=mods(x.b),inv=1n;for(let e=prime-2n;e;e/=2n){if(e&1n)inv=inv*d%prime;d=d*d%prime;}return String(mods(x.a)*inv%prime);
}
const dir=f.mkdtempSync(p.join(os.tmpdir(),'sigma-vdm-'));
let code='',main='int main(){\n',checks=0,exact=0,want=[];
function addRows(formula,names,points,oracle,id,extra){
 const name='vdm_'+id;
 for(let start=0;start<points.length;start+=128){
  const batch=points.slice(start,start+128);
  const r=Q.run(formula,{mode:'queries',variables:names.join(' '),queries:batch.map(row=>row.join(' ')).join('\n')});
  A.equal(r.choices[0]?.id,V.ID,formula);
  if(!start){
   const output=C.queries(r,'auto','queries',false,name);
   A.ok(output.code.includes('vdm_sparse_choose'));A.ok(output.code.includes('Source: https://28q.github.io/eezCPLibrary/'));
   code+=output.code+'\n';
  }
  for(let i=0;i<batch.length;i++){
   const value=oracle(batch[i]);
   if(r.values[i].error)A.match(r.values[i].error,/1024|大きすぎ/,formula);else{A.equal(String(r.values[i].value),String(value),formula+' '+batch[i]);exact++;}
   want.push(residue(value));
  }
  main+='for(auto x:'+name+'({'+batch.map(a=>'{'+a.map(v=>String(v)+'LL').join(',')+'}').join(',')+'}))std::cout<<x<<"\\n";\n';
  checks+=batch.length;
 }
 if(extra)extra(name);
}
try{
 const squares=k=>E.q(k*k);const poly=k=>E.q((k-2n)*(k+3n)**2n).div(3);
 const pts=[];for(let n=0;n<=11;n++)for(let m=0;m<=8;m++)for(let r=0;r<=n+m+2;r++)pts.push([n,m,r]);
 // Small side at both ends, including n+m near multiples of p; duplicated input rows preserve order.
 pts.push([1000000000000,2,3],[800000000000,199999999999,999999999997],[Number(prime+1n),3,Number(prime)],[Number(prime),3,2],[3000000,0,0],[0,4,9],[5,3,2]);
 addRows('sum(k^2*C(n,k)*C(m,r-k),k,0,n)',['n','m','r'],pts,([n,m,r])=>direct(n,m,r,squares),'standard',name=>{
  // C(p+x,k) is nonzero only at k=j or p+j (0<=j<=x), and equals C(x,j) there.
  // Thus two short enumerations check digit splitting around *interior* support well beyond exact display.
  for(let n0=1n;n0<=5n;n0++)for(let m0=1n;m0<=5n;m0++)for(let t=0n;t<=6n;t++){
   const r=prime+t;let z=0n;
   for(let b=0n;b<=1n;b++)for(let j=0n;j<=n0;j++){const k=prime*b+j,v=r-k;
    if(v>=0n&&v/prime<=1n)z+=k*k*choose(n0,j)*choose(m0,v%prime);}
   main+='std::cout<<'+name+'({{'+(prime+n0)+'LL,'+(prime+m0)+'LL,'+r+'LL}})[0]<<"\\n";\n';
   want.push(String(mods(z)));checks++;
  }
 });
 const rows=[[0,0,1],[1,5,3],[2,1,0],[8,8,5],[6,5,9],[11,4,15],[20000,19990,1],[12345,12344,24688]];
 addRows('sum((k-2)*((k+3)^2/3)*C(m,r-k)*C(n,k),k,max(r-m,0),min(r,n))',
  ['r','n','m'],rows.map(([n,m,r])=>[r,n,m]),([r,n,m])=>direct(n,m,r,poly),'rational');
 const same=[];for(let n=0;n<=9;n++)for(let m=0;m<=9;m++)same.push([n,m]);
 addRows('sum(k^3*C(m,k)*C(n,k),k,0,min(m,n))',['n','m'],same,([n,m])=>direct(n,m,m,k=>E.q(k**3n)),'symmetric');
 addRows('sum(k*(k-1)*C(n,k)^2,k,0,n)',['n'],Array.from({length:26},(_,n)=>[n]),([n])=>direct(n,n,n,k=>E.q(k*(k-1n))),'squared');
 for(const s of [
  'sum(k*C(n,k)*C(m,r-k),k,1,n)','sum(k*C(n,k)*C(m,r-k),k,0,n-1)',
  'sum(k*C(n,k)*C(m,r-k),k,0,m)','sum(k*C(n-k,k)*C(m,r-k),k,0,n)',
  'sum((1/(k+1))*C(n,k)*C(m,r-k),k,0,n)','sum(k^9*C(n,k)*C(m,r-k),k,0,n)',
  'sum((k/998244353)*C(n,k)*C(m,r-k),k,0,n)','sum(k*C(n,k)*C(m,r-2*k),k,0,n)',
  'sum(k*C(n,k)^3,k,0,n)','sum(k*C(-2,k)^2,k,0,n)',
 ])A.equal(V.match(E.parse(s,null)),null,s);
 const r=Q.run('sum(k^2*C(n,k)*C(m,r-k),k,0,n)',{mode:'queries',variables:'n m r',queries:'1000000 1000000 1000000'});
 A.match(r.values[0].error,/1024/);
 main+='bool threw=false;try{vdm_standard({{600000000LL,200000000LL,400000000LL}});}catch(const std::runtime_error&){threw=true;}if(!threw)return 2;\n}\n';
 const cpp=p.join(dir,'check.cpp'),exe=p.join(dir,'check');f.writeFileSync(cpp,code+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O1',cpp,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS weighted Vandermonde:',checks,'compiled C++ values,',exact,'exact browser values, edge support, digit boundaries and domain guards');
}finally{f.rmSync(dir,{recursive:true,force:true});}
