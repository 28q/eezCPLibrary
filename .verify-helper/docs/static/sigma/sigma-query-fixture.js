(function(root){
'use strict';
const O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize.js'):null);
const Q=root.SigmaQueries||(typeof require!=='undefined'?require('./queries.js'):null);
const MOD=998244353n,LIMIT=1000000000000;
const invalid=message=>({status:'unavailable',message});
const qualified=plan=>!!plan&&plan.proven!==false&&plan.guessed!==true&&
    (!Array.isArray(plan.parts)||plan.parts.every(x=>qualified(x.choice)));

function build(result,{plan,target='queries',withMain=false,arrayText}={}){
 if(result?.mode!=='queries'||!plan)return invalid('');
 if(target!=='queries')return invalid('全表出力では、検算点の行をそのまま標準入力にできません。');
 if(!withMain)return invalid('main を付けると、検算用の標準入力・期待出力をコピーできます。');
 if(result.proven===false||result.guessed===true||!qualified(plan))return invalid('推測に基づくコードには検算ファイルを作りません。');
 const {queries,values,variables}=result;
 if(!Array.isArray(variables)||!variables.length||!Array.isArray(queries)||!queries.length||queries.length>128||
    !Array.isArray(values)||values.length!==queries.length)
  return invalid('検算済みのクエリがありません。');
 const lines=[],expected=[];
 for(const [i,coords] of queries.entries()){
  const row=values[i];
  if(!Array.isArray(coords)||coords.length!==variables.length||coords.some(x=>!Number.isSafeInteger(x)||x<0||x>LIMIT)||
     !Array.isArray(row?.coords)||row.coords.length!==coords.length||row.coords.some((x,j)=>x!==coords[j]))
   return invalid('検算結果の列順を確認できません。');
  if(row.error||row.value==null)return invalid('有効な厳密値が得られなかった検算点があるため、期待出力を作れません。');
  try {
   const value=O.residue(row.value);
   if(value<0n||value>=MOD)throw Error();
   expected.push(String(value));
  }catch{return invalid('法 998244353 の値を定義できない検算点があるため、期待出力を作れません。');}
  lines.push(coords.join(' '));
 }
 const input=[];
 if(plan.array){
  let data;
  try{data=typeof arrayText==='string'?Q.dataset(arrayText):null;}catch{}
  if(!data?.length||data.length!==result.dataLength)return invalid('検算に使った配列を確認できません。');
  input.push(String(data.length),data.map(x=>String(BigInt(x))).join(' '));
 }
 input.push(String(lines.length),...lines);
 return {status:'ready',input:input.join('\n')+'\n',output:expected.join('\n')+'\n'};
}

function mount(doc){
 const el=id=>doc.getElementById('sigma-query-fixture'+(id?'-'+id:''));
 const panel=el(''),notice=el('note'),status=el('status');
 let seen,condition,fixture;
 for(const key of ['input','output']){
  el('copy-'+key).addEventListener('click',async()=>{
   const snapshot=fixture,field=el(key);
   if(snapshot?.status!=='ready')return;
   try{
    await doc.defaultView.navigator.clipboard.writeText(snapshot[key]);
    if(snapshot===fixture)status.textContent=key==='input'?'標準入力をコピーしました。':'期待出力をコピーしました。';
   }catch{
    if(snapshot!==fixture)return;
    status.textContent='自動コピーできませんでした。選択したテキストをコピーしてください。';
    field.focus();field.select();
   }
  });
 }
 return function update(result, options={}){
  const key=[options.plan?.id,options.plan?.array,options.target,options.withMain,options.arrayText];
  if(result===seen&&condition?.every((x,i)=>x===key[i]))return;
  if(seen!==result)panel.open=false;
  seen=result;condition=key;
  fixture=build(result,options);
  const ready=fixture.status==='ready';
  panel.hidden=!ready;
  if(!ready)panel.open=false;
  notice.hidden=ready||!fixture.message;
  notice.textContent=fixture.message||'';
  status.textContent='';
  el('input').value=ready?fixture.input:'';
  el('output').value=ready?fixture.output:'';
 };
}

const api={build};
if(typeof module!=='undefined')module.exports=api;
root.SigmaQueryFixture=api;
if(typeof document!=='undefined')api.update=mount(document);
})(typeof globalThis!=='undefined'?globalThis:this);
