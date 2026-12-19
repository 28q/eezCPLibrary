'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-function-search.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const E=require(path.join(base,'engine.js')),P=require(path.join(base,'sigma-function-search.js'));
const lookup=(query,category)=>P.search(E.CATALOG,query,category).map(x=>x.id);
for(const [query,key] of [
 ['ｂｉｎｏｍ','binomial'],['にこう','binomial'],['Ｓ２','stirling2'],['切り捨て','floor'],
 ['ふぃぼなっち','fibonacci'],['euler phi','totient'],['メビウス','mobius'],['range-min','range_min'],
 ['ＲＭＱ','range_min'],['n!!','doublefactorial'],['gcd','gcd']
]){
 assert.equal(lookup(query)[0],key,query);
}
assert.deepEqual(lookup('floor','配列'),[]);
assert.deepEqual(lookup('gcd','配列'),['range_gcd']);
assert.equal(lookup(' ').length,E.CATALOG.length);
assert.deepEqual(new Set([...P.groups(P.search(E.CATALOG,''))].flatMap(x=>x[1])),new Set(E.CATALOG));
const parse=source=>E.parse(source,null);
for(const {example} of E.CATALOG){
 assert.doesNotThrow(()=>parse(example),example);
 assert.doesNotThrow(()=>parse(P.snippet(example,'m + 1',parse)),example);
}
assert.equal(P.snippet('floor(n/2)','n+1',parse),'floor((n+1)/2)');
assert.equal(P.snippet('binomial(n,k)','  ',parse),'binomial(n,k)');
assert.equal(P.snippet('gcd(n,12)','n-3',parse),'gcd((n-3),12)');
assert.throws(()=>P.snippet('abs(n)','n+',parse),/挿入しません/);
assert.throws(()=>P.snippet('abs(n)','n,m',parse),/挿入しません/);
console.log('sigma dictionary alias/normalization/category ranking and AST-checked snippets across every current function');
