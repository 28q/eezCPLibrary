'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),D=load('sigma-diagnostics.js'),S=load('sigma-function-search.js'),Q=load('queries.js'),C=load('code-output.js');
const op=(name,args='(n,10,0)')=>String.raw`\operatorname{${name}}${args}`;
const badName=String.raw`digit\_cont`,goodName=String.raw`digit\_count`,longName='a'.repeat(117)+String.raw`\_b`,wrongWidth='ＤＩＧＩＴ＼＿ＣＯＮＴ';
let checked=0;
const tests=[
 [op(badName),badName,/未対応の関数: digit_cont/,'digit_cont',true],
 [op('  '+String.raw`BounDed\_Wak`+'  ','(1,2,3,4)'),String.raw`BounDed\_Wak`,/未対応の関数: bounded_wak/,'bounded_wak',true],
 ['\\[\n  ｎ² + '+op('\n   '+badName+'\n  ')+'\n\\]',badName,/未対応の関数: digit_cont/,'digit_cont',true],
 ['＼ｏｐｅｒａｔｏｒｎａｍｅ ｛ '+wrongWidth+'  ｝（ｎ，１０，０）',wrongWidth,/未対応の関数: digit_cont/,'digit_cont',true],
 [op(goodName,'(n,10)'),goodName,/引数は 3 個/,null,true],
 [op('ＤＩＧＩＴ＼＿ＣＯＵＮＴ','（ｎ，１０）'),'ＤＩＧＩＴ＼＿ＣＯＵＮＴ',/引数は 3 個/,null,true],
 [op(longName),longName,/未対応の関数/, 'a'.repeat(117)+'_b',true],
 [String.raw`\sum_{k=0}^{n}{${op(badName,'(k,10,0)')}}`,badName,/未対応の関数/,'digit_cont',true],
 [String.raw`\operatorname{digit\_count extra}(n,10,0)`,'\\operatorname',/関数名/,null,false],
 [String.raw`\operatorname{digit\\_count}(n,10,0)`,'\\operatorname',/関数名/,null,false],
 [String.raw`\operatorname{digit\_count}^2(n,10,0)`,'^',/囲んでください/,null,false],
 [String.raw`digit\_cont(n,10,0)`,'\\',/読み取れない文字|未対応/,null,false],
 ['ｄｉｇｉｔ＿ｃｏｎｔ(ｎ,10,0)','ｄｉｇｉｔ＿ｃｏｎｔ',/未対応/,'ｄｉｇｉｔ＿ｃｏｎｔ',false],
];
for(const [source,token,message,lookup,span] of tests){
 A.throws(()=>E.parse(source,null),error=>{
  const at=source.indexOf(token),before=source.slice(0,at),lines=before.split('\n'),d=D.locate(source,error);
  A.ok(error instanceof SyntaxError);A.match(error.message,message);A.equal(error.position,at);
  A.equal(error.positionEnd,span?at+token.length:undefined);
  A.equal(d.start,at);A.equal(d.end,at+token.length);A.equal(d.token,token);
  A.equal(d.line,lines.length);A.equal(d.column,[...lines.at(-1)].length+1);
  A.equal(D.unknownFunction(d),lookup);A.equal(D.repair(source,d,s=>E.parse(s,null)),null);
  return true;
 },source);checked+=11;
}
for(const invalid of [undefined,0,-1,2.5,100,NaN]){
 A.equal(D.locate('n+1',{position:0,positionEnd:invalid,message:'test'}).token,'n');checked++;
}
A.equal(S.suggest(E.CATALOG,'digit_cont')[0]?.id,'digit_count');
A.equal(S.suggest(E.CATALOG,'bounded_wak')[0]?.id,'bounded_walk');
A.equal(S.suggest(E.CATALOG,badName).length,0);checked+=3;
const formula=String.raw`\[\sum_{k=0}^{n}{${op(goodName,'(k,10,0)')}}\]`;
const ordinary='sum(digit_count(k,10,0),k,0,n)',option={mode:'queries',queries:'0\n12\n1000000000000'};
const qa=Q.run(formula,option),qb=Q.run(ordinary,option);
A.deepEqual(qa.ast,qb.ast);A.deepEqual(qa.values.map(x=>String(x.value)),qb.values.map(x=>String(x.value)));
A.equal(qa.choices[0]?.id,'affine-radix-digit-sum');A.equal(String(qa.values[1].value),'2');
const code=result=>C.queries(result,'auto','queries',false,'read_digits').code.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
A.equal(code(qa),code(qb));checked+=5;
console.log('PASS',checked,'TeX named-function raw spans, fullwidth spelling, dictionary typo term and unchanged generated digit code');
