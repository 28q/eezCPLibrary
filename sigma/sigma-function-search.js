(function(root){
'use strict';

const ALIASES = new Map(Object.entries({
 array:'配列参照 index at lookup',distinct:'種類数 異なる要素 重複除去 区間 distinct range count',
 range_min:'区間最小 rmq range minimum',range_max:'区間最大 range maximum',range_gcd:'区間最大公約数 range gcd',
 binomial:'choose binom ncr nck c(n,k) 組み合わせ 組合せ にこう にこうけいすう nからk',
 factorial:'fac fact n! permutation 順列 nの階乗',
 doublefactorial:'double factorial n!! 二重階乗',rising:'pochhammer rising factorial 上昇階乗',falling:'falling factorial 下降階乗',
 stirling1:'s1 c(n,k) stirling first kind 第一種 第一種符号なし',stirling1s:'stirlings1 signed stirling s(n,k) 第一種 符号付き 符号あり',
 stirling2:'s2 stirlings2 stirling second kind 第二種 第2種 集合分割',bell:'bellb set partition 集合分割 ベル',
 catalan:'catalannumber 括弧列 二分木 カタラン',fibonacci:'fib フィボナチ フィボナッチ',
 lucas:'ルーカス リュカ',derangement:'撹乱順列 攪乱順列 完全順列 モンモール',
 partition:'partitionsp 整数分割 分割数 p(n)',motzkin:'モツキン モチキン',schroeder:'schröder schroder シュレーダー',
 eulerian:'降下 eulerian number',lah:'lah number ラー',
 bernoulli:'bernoullib bernoulli number ベルヌーイ',euler:'eulere euler number オイラー sech',harmonic:'harmonicnumber 調和級数',
 harmonic2:'generalized harmonic 調和級数 zeta',totient:'eulerphi euler phi phi φ トーシェント オイラー関数',
 mobius:'moebiusmu moebius möbius mu μ メビウス',divisors:'tau τ d(n) 約数の個数',divisorsum:'sigma σ 約数の総和',
 gcd:'greatest common divisor 最大公約数 ユークリッド互除法',lcm:'least common multiple 最小公倍数',
 abs:'absolute value 絶対値',mod:'modulo remainder 余り 剰余',floor:'round down 切り捨て 床関数 ⌊ ⌋',
 ceil:'ceiling round up 切り上げ 天井関数 ⌈ ⌉',min:'minimum 小さい方',max:'maximum 大きい方'
}));

const norm = value=>String(value).normalize('NFKC').toLowerCase()
 .replace(/[ァ-ヶ]/g,c=>String.fromCharCode(c.charCodeAt(0)-0x60))
 .replace(/[_\-]+/g,' ').replace(/\s+/g,' ').trim();
function search(catalog, input, category='すべて'){
 const query=norm(input), tokens=query.split(' ').filter(Boolean), ranked=[];
 for(const item of catalog){
  if(category!=='すべて'&&item.category!==category)continue;
  const primary=[item.id,item.name].map(norm), aliases=norm(ALIASES.get(item.id)||''), example=norm(item.example);
  const text=norm([...primary,aliases,example,item.description,item.formula].join(' '));
  if(!tokens.every(token=>text.includes(token)))continue;
  const score=!query?0:primary.includes(query)||example===query?4
    :aliases.split(' ').includes(query)||primary.some(x=>x.startsWith(query))?3
    :[aliases,example].some(x=>x.includes(query))?2:1;
  ranked.push({item,score});
 }
 return ranked.sort((a,b)=>b.score-a.score).map(x=>x.item);
}
// Do not silently translate misspellings into functions. These are read-only
// hints beside the original failed identifier, never parser aliases.
function oneEdit(a,b){
 if(a===b||Math.abs(a.length-b.length)>1)return false;
 let i=0;
 while(i<a.length&&a[i]===b[i])i++;
 if(a.length===b.length){
  return a.slice(i+1)===b.slice(i+1)||
   (a[i]===b[i+1]&&a[i+1]===b[i]&&a.slice(i+2)===b.slice(i+2));
 }
 return a.length<b.length?a.slice(i)===b.slice(i+1):a.slice(i+1)===b.slice(i);
}
function suggest(catalog,input,category='すべて'){
 const term=norm(input).replace(/ /g,'');
 if(!/^[a-z][a-z0-9]{2,39}$/.test(term))return [];
 return catalog.filter(x=>(category==='すべて'||x.category===category)&&
    oneEdit(term,norm(x.id).replace(/ /g,''))).slice(0,5);
}
function groups(items){
 const out=new Map();
 for(const item of items){
  if(!out.has(item.category))out.set(item.category,[]);
  out.get(item.category).push(item);
 }
 return out;
}
function snippet(example, selection, parse) {
 if(!selection.trim())return example;
 try{
  parse(selection);
  const expanded=example.replace(/\(n\b/u,()=>'(('+selection+')');
  if(expanded===example)throw Error();
  parse(expanded);
  return expanded;
 }catch{
  throw Error('選択範囲が単独の数式ではないため、挿入しませんでした。選択を解除するか、数式全体を選んでください。');
 }
}

function show(doc,catalog,{insert,readOnly=false}){
 const find=id=>doc.getElementById(id),field=find('function-search'),category=find('category'),holder=find('function-list');
 const info=find('dictionary-info'),error=find('dictionary-insert-error');
 const matches=search(catalog,field.value,category.value);
 const close=readOnly&&!matches.length;
 const results=close?suggest(catalog,field.value,category.value):matches;
 const el=(tag,text,cls)=>{
  const node=doc.createElement(tag);
  if(text)node.textContent=text;
  if(cls)node.className=cls;
  return node;
 };
 error.hidden=true;
 info.textContent=results.length+' / '+catalog.length+' 関数'+(readOnly
  ? (close&&results.length?' · 綴りの近い候補です。数式は自動で置き換わりません。':' · 数式の入力欄は変更しません。')
  : ' · 選択していた式は、例の n の位置に入ります。');
 holder.replaceChildren();
 if(!results.length){holder.append(el('p','該当する関数がありません。別名を試すか、カテゴリを「すべて」にしてください。'));return;}
 for(const [key,items] of groups(results)){
  const section=el('section',null,'function-dictionary-group'),title=el('h2',key+'（'+items.length+'）');
  const cards=el('div',null,'function-dictionary-cards');
  for(const item of items){
   const card=el('article',null,'card function-card');
   card.append(el('h3',item.name),el('code',item.example),el('p',item.description),el('div',item.formula,'definition'));
   if(readOnly){
    card.dataset.dictionaryReading=item.id;
    card.tabIndex=-1;
    card.setAttribute('aria-label',item.name+' · '+item.example);
   }else{
    const button=el('button','数式に挿入','secondary');
    button.type='button';
    button.dataset.dictionaryFunction=item.id;
    button.setAttribute('aria-label',item.name+'の例を数式に挿入');
    button.addEventListener('click',()=>{
     error.hidden=true;
     try{insert(item.example);}
     catch(e){error.textContent=e.message;error.hidden=false;}
    });
    card.append(button);
   }
   cards.append(card);
  }
  section.append(title,cards);
  holder.append(section);
 }
}
const api={search,suggest,groups,snippet,show};
root.SigmaFunctionSearch=api;
if(typeof module!=='undefined')module.exports=api;
if(typeof document!=='undefined'){
 const searchField=document.getElementById('function-search');
 searchField.addEventListener('keydown',e=>{
  if(e.isComposing||e.keyCode===229||e.key!=='ArrowDown')return;
  const first=document.querySelector('#function-list [data-dictionary-function], #function-list [data-dictionary-reading]');
  if(first){e.preventDefault();first.focus();}
 });
}
})(typeof globalThis!=='undefined'?globalThis:this);
