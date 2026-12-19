'use strict';
const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'app.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const {catalog,filter}=require(path.join(base,'sigma-math-examples.js'));
const E=require(path.join(base,'engine.js'));
const vm=require('node:vm');
const app=fs.readFileSync(path.join(base,'app.js'),'utf8');
const start=app.indexOf('const mathExamples='), end=app.indexOf('\n];',start);
assert(start>=0&&end>=0,'formula catalog exists');
const rows=vm.runInNewContext(app.slice(start,end+3)+'\nmathExamples');
const items=catalog(rows);
assert(items.length>=15);
assert.equal(new Set(items.map(x=>x.title)).size,items.length);
for(const item of items){
 assert.doesNotThrow(()=>E.parse(item.source,null),item.title);
 assert(filter(items,item.title).includes(item),item.title);
}
const titles=(search,kind)=>Array.from(filter(items,search,kind),x=>x.title);
assert.deepEqual(titles('ＦＬＯＯＲ＿ＳＵＭ','number'),['符号付き floor_sum','商の区間分割・べき重み','床・天井関数の混合モーメント','長方形と斜めの境界の格子点','等差数列の桁和']);
assert.deepEqual(titles('ふぃぼなっち'),['間引き Fibonacci の重み付き和','有理母関数の離散クエリ']);
assert.deepEqual(titles('VANDERMONDE 畳み込み'),['シフト付きVandermonde']);
assert.deepEqual(titles('配列','number'),[]);
assert.deepEqual(titles('階乗   telescoping'),['階乗の望遠鏡和']);
assert.deepEqual(titles('ＤＩＧＩＴ＿ＣＯＵＮＴ 進法','number'),['等差数列の桁和']);
assert.deepEqual(titles('変数指数 べき和','sequence'),['入力指数のべき和']);
assert.deepEqual(titles('affine power sum'),['入力指数のべき和']);
const Q=require(path.join(base,'queries.js'));
for(const [title,plan,exact] of [
 ['等差数列の桁和','affine-radix-digit-sum',['2','4','15']],
 ['入力指数のべき和','affine-input-power-sum',['152','4','165']]
]){
 const item=items.find(x=>x.title===title);
 assert.equal(item.mode,'queries');
 const [variables,...data]=item.input.split('\n');
 const result=Q.run(item.source,{mode:item.mode,variables,queries:data.join('\n')});
 assert.equal(result.choices[0].id,plan,title);
 assert.deepEqual(result.values.map(row=>String(row.value)),exact,title);
}
assert.deepEqual(titles('未登録の検索'),[]);
assert.equal(filter(items,' ').length,items.length);
const future=catalog([['追加例','sum(k,k,1,n)','sequence']]);
assert.equal(filter(future,'sum','other').length,1);
assert.equal(filter(future,'数列').length,1);
assert.equal(filter(future,' ','array').length,0);
console.log('sigma math example catalog '+items.length+' parseable presets · NFKC, Japanese aliases, category × text, unclassified append');
