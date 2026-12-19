'use strict';
const assert=require('node:assert/strict'), D=require('./sigma-diagnostics.js'), E=require('./engine.js');
const parse=s=>E.parse(s,null);
let count=0;
const cases=[
 ['(n+1','',1,5,'(n+1)'], ['(n+1] ',']',1,5,'(n+1) '],['n+\n  (n+1','',2,7,'n+\n  (n+1)'],
 ['n +\n  🔥','🔥',2,3,null],['n²+\n  ＋＠','＠',2,4,null],
 ['z + wrong(n)','wrong',1,5,null],['ｆｏｏ(ｎ)','ｆｏｏ',1,1,null],
 ['sum(k,k,0,n','',1,12,'sum(k,k,0,n)'],['sum(k,k,0)','sum',1,1,null],
 ['floor(n))',')',1,9,'floor(n)'],['floor(n)）','）',1,9,'floor(n)'],
 ['⌊n/2','',1,5,'⌊n/2⌋'],['⌈n/2⌋','⌋',1,5,'⌈n/2⌉'],
 [String.raw`\frac{1}{n`,'',1,11,String.raw`\frac{1}{n}`],
 [String.raw`n + \qq{z}`,String.raw`\qq`,1,5,null],
 ['(n+(n+1','',1,8,null],['n) + @','@',1,6,null],['n++','',1,4,null]
];
for(const [s,word,line,col,fixed] of cases){
 let error;try{parse(s);}catch(e){error=e;}
 assert.ok(error,s);const d=D.locate(s,error);assert.equal(d.token,word,s);assert.equal(d.line,line,s);assert.equal(d.column,col,s);
 assert.equal(s.slice(d.start,d.end),word);
 const r=D.repair(s,d,parse);const proposed=r?s.slice(0,r.start)+r.text+s.slice(r.end):null;
 assert.equal(proposed,fixed,s);if(proposed!==null) assert.doesNotThrow(()=>parse(proposed));count++;
}
const slash=String.fromCharCode(92), br=slash+slash;
for(const [condition,word] of [
 ['k'+slash+'equiv ５.５'+slash+'pmod{9}','５.５'],
 ['k'+slash+'equiv 2'+slash+'pmod{６５}','６５'],
 ['k'+slash+'equiv 2'+slash+'pmod{5}'+br+' k<5',br]
]){
 const line='  '+condition, source='ｎ² +'+String.fromCharCode(10)+slash+'sum_{'+slash+'substack{０'+slash+'le k<n+1'+br+String.fromCharCode(10)+line+'}}{k²}';
 const start=source.lastIndexOf(word);
 assert.throws(()=>parse(source),error=>{
  const d=D.locate(source,error);
  assert.equal(d.start,start);assert.equal(d.end,start+word.length);
  assert.equal(d.token,word);assert.equal(d.line,3);assert.equal(d.column,[...line.slice(0,line.lastIndexOf(word))].length+1);
  return true;
 });
 count++;
}
for(const d of [null,{position:-1},{position:4},{position:0.5},new Error('no source offset')]){
 assert.equal(D.locate('a+b',d),null);count++;
}
assert.equal(D.locate('   ',{position:0,message:'invalid'}),null);
console.log('PASS '+(count+1)+' editor diagnostics: original Unicode spans, multiline EOF, validated click-only repairs and rejected ambiguous inputs');
