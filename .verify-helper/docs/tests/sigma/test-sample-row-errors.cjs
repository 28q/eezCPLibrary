'use strict';
const assert=require('node:assert/strict'),D=require('./sigma-data.js');
const S=require('./samples.js'),N=require('./sigma-samples-nd.js');
function check(text,format,line,selected,pattern,related=null,original=null,start=0){
 const result=D.inspectPaste(text,{format,start}),diag=result.diagnostic;
 assert(!result.ok);assert.equal(diag.line,line);assert.match(diag.message,pattern);
 assert.equal(diag.relatedLine,related);assert.equal(diag.message,result.errors[0]);
 const range=D.lineRange(text,diag.line);assert.equal(text.slice(range.start,range.end),selected);
 if(related){const first=D.lineRange(text,diag.relatedLine);assert.equal(text.slice(first.start,first.end),original);}
 return result;
}
check('n,value\r\n2,4\r\n\r\n0,0\r\n1,1\r\n01,8\r\n3,9','pairs',6,'01,8',/添字 1 が重複/,5,'1,1');
check('n value\n0 0\n\n1 <invalid>\n2 4\n3 9','pairs',4,'1 <invalid>',/値は整数・小数・分数/);
assert(!JSON.stringify(D.inspectPaste('0 0\n1 <invalid>\n2 4\n3 9',{format:'pairs'})).includes('<invalid>'));
const holes=check('0,0\n1,,1\n2,4\n3,9','pairs',2,'1,,1',/空のCSV列/);
assert.equal(holes.recommendedFormat,null);assert.equal(holes.rows[1][1],'—');
check('0,0\n1,1\n2,4\n1000001,9','pairs',4,'1000001,9',/1000000/);
const gap=check('10,,30\n40,50','values',1,'10,,30',/空欄.*n と値の2列/,null,null,10);
assert.equal(gap.recommendedFormat,null);
assert.deepEqual(gap.rows,[['10','10'],['11','—'],['12','30'],['13','40'],['14','50']]);
const tabGap=check('10\t\t30\r\n40\t50','values',1,'10\t\t30',/空欄/,null,null,10);
assert.deepEqual(tabGap.rows,gap.rows);
const tabRow=check('10\t20\n\t\t\n60\t70','values',2,'\t\t',/空欄/,null,null,10);
assert.deepEqual(tabRow.rows,[['10','10'],['11','20'],['12','—'],['13','—'],['14','—'],['15','60'],['16','70']]);
for(const row of ['\t10\t20\t30\t40','10\t20\t30\t40\t'])
 assert.throws(()=>S.parse(row,'values'),e=>e.line===1&&/空欄/.test(e.message));
for(const [line,csv] of [[1,',10,20,30,40'],[2,'10,20\r\n30,40, '],[2,'10,20\n,\n30,40']]){
 assert.throws(()=>S.parse(csv,'values'),e=>e.line===line&&/空欄/.test(e.message));
}
assert.deepEqual(S.parse(' 10 20, 30\n\n40\t50 ','values',10).map(p=>[p.n,String(p.value)]),
 [['10','10'],['11','20'],['12','30'],['13','40'],['14','50']].map(([n,v])=>[Number(n),v]));
check('1 4\n\n 😀 \n16 25','values',3,' 😀 ',/整数・小数・分数/);
check('1 4\n\n 16 25','values',3,' 16 25',/1000000/,null,null,999998);
check('uv,y,value\r\n0,0,1\r\n\r\n0,1,2\r\n+0,-0,3\r\n1,0,4','table-2',5,'+0,-0,3',/座標の組 \(0,0\) が重複/,2,'0,0,1');
check('x,y,z,value\n0,0,1,1\n0,1,0,2\n\n0,0,1,3\n1,0,0,4','table-3',5,'0,0,1,3',/重複/,2,'0,0,1,1');
check('x,y,z,value\n0,,1,1\n0,1,0,2\n1,0,0,4','table-3',2,'0,,1,1',/3個の座標/);
for(const row of ['0\t\t1\t0\t2','\t0\t1\t0\t2','0\t1\t0\t2\t','\t"0"\t"1"\t"0"\t"2"']){
 check('x\ty\tz\tvalue\n0\t0\t0\t2\n'+row+'\n0\t0\t1\t2\n1\t0\t0\t2','table-3',3,row,/空欄.*3個の座標/);
}
assert.deepEqual(N.parse('x y z value\n0    1\t0  2',{sampleDimensions:3}).points[0].coords,[0,1,0]);
check('x,y,z,value\n0,0,1,1\n0,1,0,1/0\n1,0,0,4','table-3',3,'0,1,0,1/0',/ゼロ除算/);
const full=Array.from({length:769},(_,i)=>i+','+i).join('\n');
check(full,'pairs',769,'768,768',/768件/);
const values='0 '.repeat(768)+'\n 1';
check(values,'values',2,' 1',/768件/);
assert.equal(D.lineRange('α🌱\r\n  ﬁ  \nend',2).start,'α🌱\r\n'.length);
assert.deepEqual(D.lineRange('a\n',2),{start:2,end:2});
assert.equal(D.lineRange('a',2),null);assert.equal(D.lineRange('a',0),null);
for(const start of ['', '  ', NaN, -1, '2.5', '1000001']){
 const unset=D.inspect('0 1 2 3',{format:'values',start});
 assert.equal(unset.ok,false);assert.equal(unset.startInvalid,true);
 assert.match(unset.errors[0],/開始添字/);
 assert.deepEqual(unset.rows.map(r=>r[0]),Array(4).fill('—'));
}
assert.equal(D.inspect('',{format:'values',start:''}).startInvalid,true);
assert.equal(D.inspect('0 1 2 3',{format:'values',start:'0'}).ok,true);
assert.equal(D.inspect('0 1\n1 2\n2 3\n3 4',{format:'pairs',start:''}).ok,true);
assert.equal(D.inspect('0 1 2 3',{format:'values'}).diagnostic,null);
assert.equal(D.inspect('0 1 2',{format:'values'}).diagnostic,null); // global count error
assert.equal(D.inspectPaste('0 0 1\n1 1 2',{format:'table-2'}).diagnostic,null);
assert.deepEqual(S.parse('n, value\n2 4\n0,0\n3 9\n1 1').map(p=>Object.keys(p)),Array(4).fill(['n','value']));
assert.equal(N.parse('x,y,value\n0,0,1\n1,1,2',{sampleDimensions:2}).points.length,2);
for(const [text,format,names] of [
 ['height\twidth\tf(height, width)\n0\t0\t-1/7\n0\t1\t-1/7\n1\t0\t-1/7\n1\t1\t-1/7','table-2',['height','width']],
 ['"u"\t"v"\t"w"\t"f(u, v, w)"\r\n"0"\t"0"\t"0"\t"-1/7"\r\n0\t0\t1\t-1/7\r\n0\t1\t0\t-1/7\r\n1\t0\t0\t-1/7','table-3',['u','v','w']],
 ['x\t,\ty,\t"f(x, y)"\n0,\t0,\t-1/7\n0,\t1,\t-1/7\n1,\t0,\t-1/7\n1,\t1,\t-1/7','table-2',['x','y']]
]){
 const preview=D.inspectPaste(text,{format});
 assert.equal(preview.ok,true);assert.deepEqual(preview.headers,[...names,'値']);
 assert.equal(preview.rows[0].at(-1),'-1/7');
}
check('x\ty\tf(x,y)\n0\t0\t2\n0\t1\t"2\n1\t0\t2','table-2',3,'0\t1\t"2',/TSV の引用符/);

console.log('PASS data row diagnostics: physical UTF-16/CRLF ranges, duplicates with original rows, blank CSV fields, bounds, private-token redaction, unchanged valid contracts');
