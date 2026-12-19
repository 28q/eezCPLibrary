(function(root){
'use strict';

const CANCELLED=Symbol('sigma worker cancelled');
const DEADLINE=120000;
const MISSING='計算用ファイルを読み込めませんでした。worker.js・engine.js・optimize.jsが同じフォルダーにあるか確認し、公開用ファイルを一式更新してください';
const VERSION='計算用ファイルの版が一致しません。公開用14ファイルを同じ最新版に更新し、Ctrl＋F5で再読み込みしてください。';
const TIMEOUT='解析が120秒を超えました。階数・次数・候補数・評価項数を小さくしてください';

function start(worker,{request,build,decode=x=>x,schedule=setTimeout,unschedule=clearTimeout}){
 let open=true,timer,resolve,reject;
 const promise=new Promise((ok,fail)=>{resolve=ok;reject=fail;});
 function finish(callback,value){
  if(!open)return false;
  open=false;
  if(timer!==undefined)unschedule(timer);
  worker.onmessage=worker.onerror=worker.onmessageerror=null;
  worker.terminate();
  callback(value);
  return true;
 }
 const fail=error=>finish(reject,error);
 try{
  worker.onmessage=event=>{
   if(!open)return;
   try{
    const data=event.data;
    if(data?.error)fail(Error(data.error));
    else if(data?.build!==build)fail(Error(VERSION));
    else finish(resolve,decode(data.result));
   }catch(error){fail(error);}
  };
  worker.onerror=worker.onmessageerror=()=>fail(Error(MISSING));
  timer=schedule(()=>fail(Error(TIMEOUT)),DEADLINE);
  worker.postMessage(request);
 }catch(error){fail(error);}
 return {promise,cancel:()=>fail(CANCELLED)};
}

const api={start,CANCELLED};
if(typeof module!=='undefined')module.exports=api;
root.SigmaWorkerJob=api;
})(typeof globalThis!=='undefined'?globalThis:this);
