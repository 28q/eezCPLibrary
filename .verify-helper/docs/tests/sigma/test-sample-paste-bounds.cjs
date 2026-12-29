'use strict';
const assert=require('node:assert/strict');
const S=require('./samples.js'), D=require('./sigma-data.js');
// Independent old grammar: commas (when present) or tabs are positional;
// ordinary whitespace merely separates tokens. Cover Unicode and empty cells.
const alphabet=['1',',','\t',' ','\u00a0','±'];
function checkRow(s,n) {
 const expected=s.split(s.includes(',')?',':'\t').flatMap(cell=>cell.trim().split(/\s+/));
 const actual=[];S.visitValueRow(s,x=>actual.push(x));
 assert.deepEqual(actual,expected);
 if(n)for(const c of alphabet)checkRow(s+c,n-1);
}
checkRow('',5);
assert.deepEqual([...S.sampleLines('x\r\n\na\r\r\nb\r')],['x','','a\r','b\r']);
function bad(text,format,count,line,pattern,first) {
 const result=D.inspectPaste(text,{format,start:0});
 assert.equal(result.ok,false);assert.equal(result.rowCount,count);
 assert.equal(result.truncated,count>8);assert.equal(result.rows.length,Math.min(8,count));
 assert.equal(result.recommendedFormat,null);assert.equal(result.diagnostic.line,line);
 assert.match(result.diagnostic.message,pattern);assert.deepEqual(result.rows[0],first);
}
bad('1,'.repeat(240000)+'1','values',240001,1,/768件/,['0','1']);
bad('1\r\n'.repeat(160000),'values',160000,769,/768件/,['0','1']);
bad('0 1\n'.repeat(120000),'pairs',120000,2,/重複/,['0','1']);
bad('1,,2,'+'3,'.repeat(150000)+'4','values',150004,1,/空欄/,['0','1']);
bad('bad\n'+'1\n'.repeat(210000),'values',210001,1,/整数・小数・分数/,['0','—']);
for (const [n,ok] of [[767,true],[768,true],[769,false]]){
 const r=D.inspectPaste(Array.from({length:n},(_,i)=>i*i).join(','),{format:'values'});
 assert.equal(r.ok,ok);assert.equal(r.rowCount,n);assert.deepEqual(r.rows[7],['7','49']);
}
// When one interpretation is capped, a viable alternative still survives:
// 700 two-column rows are 1,400 tokens, but valid indexed data.
const pairs=Array.from({length:700},(_,i)=>i+','+i).join('\r\n');
assert.equal(D.inspectPaste(pairs,{format:'values'}).recommendedFormat,'pairs');
assert.equal(D.inspectPaste('n,value\n'.repeat(800)+pairs,{format:'pairs'}).ok,true);
console.log('PASS bounded sample paste: huge rows/files, exact counts, original errors, alternatives, and delimiter grammar');
