const assert=require('node:assert/strict');
const D=require('./sigma-data.js');
const bytes=s=>new TextEncoder().encode(s);
function utf16(s,be=false){
 const little=Buffer.from(s,'utf16le');
 const bom=Buffer.from(be?[0xfe,0xff]:[0xff,0xfe]);
 return Buffer.concat([bom,be?little.swap16():little]);
}
assert.equal(D.decodeImport(bytes('\ufeff0,0\r\n1,1\r2,4\n3,9\n')),'0,0\n1,1\n2,4\n3,9\n');
const tsv='x\ty\t値\n0\t0\t0\n0\t1\t1\n1\t0\t1\n1\t1\t2\n';
for(const be of [false,true])assert.equal(D.decodeImport(utf16(tsv,be)),tsv);
assert.throws(()=>D.decodeImport(Uint8Array.of(0xff,0xff,0x7f)),/UTF-8/);
assert.throws(()=>D.decodeImport(Uint8Array.of(0xff,0xfe,0x00)),/UTF-8/);
assert.throws(()=>D.decodeImport(bytes('n,value\n0,\u0000')),/テキスト以外/);
assert.throws(()=>D.decodeImport(bytes(' \t\r\n ')),/データがありません/);
assert.throws(()=>D.decodeImport(new Uint8Array(D.importLimit+1)),/1 MiB/);
assert.throws(()=>D.decodeImport(bytes('0'.repeat(500001))),/500,000文字/);
const pairs='n,value\n0,0\n1,1\n2,4\n3,9';
let plan=D.planImport(pairs,'points.csv',{format:'pairs',start:0});
assert.equal(plan.text,pairs);assert(plan.current.ok);assert.equal(plan.alternative,null);
plan=D.planImport('"n","value"\n"0","0"\n"1","1.5"\n"2","7/3"\n"3","-9"','quoted.csv',{format:'pairs',start:0});
assert(plan.current.ok);assert.deepEqual(plan.current.rows,[['0','0'],['1','3/2'],['2','7/3'],['3','-9']]);
plan=D.planImport(tsv,'excel.tsv',{format:'pairs',start:0});
assert(!plan.current.ok);assert.equal(plan.alternative.format,'table-2');
assert.equal(plan.text,'x,y,値\n0,0,0\n0,1,1\n1,0,1\n1,1,2\n');
const grid='"x","y","z","f(x,y,z)"\n0,0,0,0\n0,0,1,1\n0,1,0,2\n1,0,0,3';
plan=D.planImport(grid,'points.csv',{format:'table-2',start:0});
assert(!plan.current.ok);assert.equal(plan.alternative.format,'table-3');assert(plan.alternative.ok);
assert(plan.text.startsWith('x,y,z,"f(x,y,z)"\n'));
// In a tab-separated file the output heading may contain unquoted commas.
for(const [head,sep] of [['x\ty\tz\tf(x, y, z)','\t'],
 ['x\ty\tz\t"f(x, y, z)"','\t'],['\tx\t ,y,z,"f(x, y, z)"',',']]){
 const data=['0,0,0,0','0,0,1,1','0,1,0,2','1,0,0,3'].map(r=>r.replaceAll(',',sep));
 plan=D.planImport([head,...data].join('\n'),'points.txt',{format:'pairs',start:0});
 assert.equal(plan.current.ok,false);assert.equal(plan.alternative.format,'table-3');
 assert.deepEqual(plan.alternative.headers,['x','y','z','値']);
 assert.deepEqual(plan.alternative.rows.at(-1),['1','0','0','3']);
 assert(plan.text.startsWith('x,y,z,"f(x, y, z)"\n'));
}
plan=D.planImport('value\n0\n1\n4\n9\n','column.csv',{format:'pairs',start:17});
assert(!plan.current.ok);assert.equal(plan.alternative.format,'values');
assert.deepEqual(plan.alternative.rows,[['17','0'],['18','1'],['19','4'],['20','9']]);
plan=D.planImport('0 0\n1 1\n2 4\n3 9','points.txt',{format:'pairs'});
assert(plan.current.ok);assert.equal(plan.text,'0 0\n1 1\n2 4\n3 9');
assert.throws(()=>D.planImport('n,value\n0,0\n1,,1\n2,4','invalid.csv',{format:'pairs'}),/3行目.+空の列/);
assert.throws(()=>D.planImport('n,value\n0,0\n1,1,\n2,4','invalid.csv',{format:'pairs'}),/3行目.+空の列/);
assert.throws(()=>D.planImport('n\tvalue\n0\t0\n\t1\n2\t4','invalid.tsv',{format:'pairs'}),/3行目.+空の列/);
assert.throws(()=>D.planImport('n,value\n0,0\n1\n2,4','invalid.csv',{format:'pairs'}),/3行目.+列数/);
assert.throws(()=>D.planImport('n,value\n0,0\n1,"1\n2,4','invalid.csv',{format:'pairs'}),/3行目.+引用符/);
assert.throws(()=>D.planImport('n,value\n0,0\n1,"1"e7\n2,4','invalid.csv',{format:'pairs'}),/3行目.+列区切り/);
assert.throws(()=>D.planImport('n,value\n0,0\n1,1"\n2,4','invalid.csv',{format:'pairs'}),/3行目.+引用符/);
const blocked=D.planImport('n,value\n0,0\n1,<img>\n2,4\n3,9','invalid.csv',{format:'pairs'});
assert(!blocked.current.ok);assert.equal(blocked.alternative,null);assert(!blocked.current.errors.join('').includes('<img>'));
console.log('PASS local data import, UTF-8/BOM/UTF-16, CSV/TSV/TXT normalization, numeric validation, columns, quoted headers and bounds');
