(function(root){
'use strict';

const aggregate=a=>a?.type==='call'&&(a.name==='sum'||a.name==='prod')&&a.args.length===4&&a.args[1].type==='var';
const generated=name=>/^_sigma_range_[0-9]+$/.test(name);
const privateNames=new Map([
 ['_sigma_clip_min','min'],['_sigma_clip_max','max'],
 ['_sigma_stride_last','rangeLast'],
 ['_sigma_stride_clip_first','rangeFirstFiltered'],['_sigma_stride_clip_last','rangeLastFiltered'],
 ['_sigma_residue_first','residueFirst'],['_sigma_residue_last','residueLast'],
 ['_sigma_factorial_weight_prefix','factorialWeightPrefix']
]);

function label(a){
 if(a.type==='num'){const value=String(a.value);return a.value.a<0n||a.value.b!==1n?'('+value+')':value;}
 if(a.type==='var')return a.name;
 if(a.type==='neg')return '(-'+label(a.x)+')';
 if(a.type==='bin')return '('+label(a.left)+a.op+label(a.right)+')';
 if(a.displayResidue){
  const {lower,upper,modulus,residue}=a.displayResidue,[body,k]=a.args,name=label(k);
  // The endpoints here are inclusive. A unit range with the explicit
  // congruence filter preserves phase even when lower is not a member.
  return a.name+'('+label(body)+' for '+name+' in range('+label(lower)+',('+label(upper)+'+1)) if '+name+'%'
   +label(modulus)+'=='+label(residue)+')';
 }
 if(a.displayRange){
  const {start,stop,step,filter}=a.displayRange,[body,k]=a.args;
  return a.name+'('+label(body)+' for '+label(k)+' in range('+[label(start),label(stop),step.type==='num'?String(step.value):label(step)].join(',')+')'
   +(filter?' if '+label(filter[0])+'<='+label(k)+'<='+label(filter[1]):'')+')';
 }
 return a.name+'('+a.args.map(label).join(',')+')';
}

function project(ast){
 const names=new Set(),memo=new WeakMap();
 function reserve(a){
  if(a.type==='var')names.add(a.name);
  else if(a.type==='neg')reserve(a.x);
  else if(a.type==='bin'){reserve(a.left);reserve(a.right);}
  else if(a.type==='call')a.args.forEach(reserve);
 }
 reserve(ast);
 let serial=0;
 const symbols=['i','j','k','t','u','v','w'];
 function fresh(){
  let key;
  do{key=symbols[serial]||'t'+(serial+1);serial++;}while(names.has(key));
  names.add(key);return {type:'var',name:key};
 }
 function canonical(a){
  if(!memo.has(a))memo.set(a,label(a));
  return memo.get(a);
 }
 const same=(a,b)=>a===b||canonical(a)===canonical(b);
 const number=(a,value)=>a.type==='num'&&a.value.b===1n&&a.value.a===value;
 function range(lo,hi){
  if(hi.type!=='call')return null;
  if(hi.name==='_sigma_stride_last'&&hi.args.length===3&&number(lo,0n))return hi.args;
  if(lo.type==='call'&&lo.name==='_sigma_stride_clip_first'&&hi.name==='_sigma_stride_clip_last'&&hi.args.length===5&&
     lo.args.length===5&&lo.args.every((a,i)=>same(a,hi.args[i])))return hi.args;
  return null;
 }
 function residueRange(lo,hi){
  if(lo.type!=='call'||hi.type!=='call'||lo.name!=='_sigma_residue_first'||hi.name!=='_sigma_residue_last'||
     lo.args.length!==3||hi.args.length!==3)return null;
  const [lower,modulus,residue]=lo.args,[upper,upperMod,upperResidue]=hi.args;
  if(!same(modulus,upperMod)||!same(residue,upperResidue)||modulus.type!=='num'||residue.type!=='num'||
     modulus.value.b!==1n||residue.value.b!==1n||modulus.value.a<1n||modulus.value.a>64n||
     residue.value.a<0n||residue.value.a>=modulus.value.a)return null;
  return {lower,upper,modulus,residue};
 }
 function visit(a,scope){
  if(a.type==='var'){
   const hit=scope.get(a.name);
   // A raw ordinal that is not a whole start+step*ordinal term means
   // resugaring is no longer safe (e.g. after algebraic simplification).
   if(hit?.unmatched)throw hit.unmatched;
   return hit?.index||a;
  }
  if(a.type==='num')return a;
  const child=x=>visit(x,scope);
  if(a.type==='neg')return {...a,x:child(a.x)};
  if(a.type==='bin'){
   const off=a.right;
   if(a.op==='+'&&off.type==='bin'&&off.op==='*'&&off.right.type==='var'){
    const hit=scope.get(off.right.name);
    if(hit?.unmatched&&number(off.left,hit.step.value.a)&&same(a.left,hit.offset))return hit.index;
   }
   return {...a,left:child(a.left),right:child(a.right)};
  }
  if(!aggregate(a))return {...a,name:privateNames.get(a.name)||a.name,args:a.args.map(child)};
  const [body,k,lo,hi]=a.args,index=generated(k.name)?fresh():k;
  const parts=generated(k.name)?range(lo,hi):null;
  const remainder=generated(k.name)?residueRange(lo,hi):null;
  // Bounds live in the parent scope, including nested reuse of an index name.
  const local=new Map(scope);
  const stride=parts?.[2], step=remainder?.modulus??stride;
  if(step?.type==='num'&&step.value.b===1n&&step.value.a!==0n){
   const offset=remainder?.residue??parts[0],unmatched={};
   local.set(k.name,{index,offset,step,unmatched});
   try{
    const display=visit(body,local);
    if(remainder){
     const {lower,upper,modulus,residue}=remainder;
     return {...a,args:[display,index],
      displayResidue:{lower:child(lower),upper:child(upper),modulus:child(modulus),residue:child(residue)}};
    }
    const [start,stop,,...rest]=parts;
    return {...a,args:[display,index],
     displayRange:{start:child(start),stop:child(stop),step:child(step),filter:rest.length?rest.map(child):null}};
   }catch(e){if(e!==unmatched)throw e;}
  }
  local.set(k.name,{index});
  return {...a,args:[visit(body,local),index,child(lo),child(hi)]};
 }
 return visit(ast,new Map());
}

const api={project,label};
if(typeof module!=='undefined')module.exports=api;
root.SigmaMathDisplay=api;
})(typeof globalThis!=='undefined'?globalThis:this);
