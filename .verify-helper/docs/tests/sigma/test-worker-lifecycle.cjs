'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-worker-job.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const {start,CANCELLED}=require(path.join(base,'sigma-worker-job.js'));
function fixture({postError,decode}={}){
 const deadlines=new Map(),worker={
  stops:0,postMessage(request){this.request=request;if(postError)throw Error(postError);},
  terminate(){this.stops++;}
 };
 let next=0,clears=0;
 const session=start(worker,{request:{source:'n'},build:'test',decode,
  schedule(callback,delay){assert.equal(delay,120000);deadlines.set(++next,callback);return next;},
  unschedule(key){clears++;deadlines.delete(key);}
 });
 function clean(){
  assert.equal(worker.stops,1);
  assert.equal(worker.onmessage,null);assert.equal(worker.onerror,null);assert.equal(worker.onmessageerror,null);
  assert.equal(deadlines.size,0);assert.equal(clears,1);assert.equal(session.cancel(),false);
 }
 return {worker,session,deadlines,clean};
}
(async()=>{
 {
  let decoded=0;
  const f=fixture({decode:x=>{decoded++;return x+1;}});
  assert.deepEqual(f.worker.request,{source:'n'});
  f.worker.onmessage({data:{build:'test',result:4}});
  assert.equal(await f.session.promise,5);assert.equal(decoded,1);f.clean();
 }
 {
  let decoded=0;
  const f=fixture({decode:()=>{decoded++;}});
  const late=f.worker.onmessage, lateError=f.worker.onerror, deadline=[...f.deadlines.values()][0];
  assert.equal(f.session.cancel(),true);
  await assert.rejects(f.session.promise,error=>error===CANCELLED);
  late({data:{build:'test',result:999}});lateError();deadline();
  assert.equal(decoded,0);f.clean();
 }
 for(const [fire,expected] of [
  [f=>f.worker.onmessage({data:{build:'test',error:'arithmetic domain'}}),/arithmetic domain/],
  [f=>f.worker.onmessage({data:{build:'stale',result:1}}),/版が一致しません/],
  [f=>f.worker.onmessage({data:null}),/版が一致しません/],
  [f=>f.worker.onerror(),/読み込めません/],
  [f=>f.worker.onmessageerror(),/読み込めません/],
  [f=>[...f.deadlines.values()][0](),/120秒/]
 ]){
  const f=fixture();fire(f);await assert.rejects(f.session.promise,expected);f.clean();
 }
 {
  const f=fixture({postError:'post failed'});await assert.rejects(f.session.promise,/post failed/);f.clean();
 }
 {
  const f=fixture({decode(){throw Error('invalid payload');}});
  f.worker.onmessage({data:{build:'test',result:1}});await assert.rejects(f.session.promise,/invalid payload/);f.clean();
 }
 console.log('sigma worker lifecycle: settle once and release timers/listeners on cancel, success, timeout and each failure');
})().catch(e=>{console.error(e);process.exitCode=1;});
