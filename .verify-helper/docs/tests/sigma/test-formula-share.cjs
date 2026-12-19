'use strict';
const assert=require('node:assert/strict');
const fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-share.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const {makeLink,readLink}=require(path.join(base,'sigma-share.js'));
const page='https://example.com/eezCPLibrary/sigma/';
for(const source of ['sum(k², k, 1, n)',' sum(k,k,1,n)\n+n ','n+m','a&b?#', '\\sum_{k=1}^{n} k^2']){
 const link=makeLink(page+'?sample=private#unrelated',source);
 const parsed=new URL(link);
 assert.equal(parsed.origin+parsed.pathname,page);
 assert.equal(parsed.search,'');
 assert.deepEqual(readLink(parsed.hash),{kind:'formula',source});
 assert.equal(link,makeLink(page,source));
}
assert.equal(makeLink('https://name:secret@example.com/sigma/','n'),'https://example.com/sigma/#sigma=n');
assert.deepEqual(readLink('#what-ever'),{kind:'none'});
for(const frag of ['#sigma=','#sigma=%ZZ','#sigma=%C0%80','#sigma=%20','#sigma='+'z'.repeat(2401)]){
 assert.deepEqual(readLink(frag),{kind:'invalid'});
}
assert.equal(makeLink(page,'n'.repeat(2400)).length,page.length+7+2400);
assert.throws(()=>makeLink(page,'λ'.repeat(401)),/長/);
assert.throws(()=>makeLink(page,'\n '),/入力/);
assert.throws(()=>makeLink(page,'\ud800'),/文字/);
assert.throws(()=>makeLink('file:///tmp/index.html','n'),/HTTPS/);
console.log('sigma formula share roundtrip, URL isolation, Unicode/size/empty errors and existing hash behavior');
