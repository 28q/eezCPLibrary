'use strict';
(() => {
  const el = id => document.getElementById(id);
  const mode = el('input-mode');
  let choice = 'auto', lastResult = null, queryPreview = null, resultN = null;
  const templateHint = '記号で入力欄を追加。Tabで次の欄、Escで終了。テキストやTeXもそのまま貼れます。';
  const pressed = (id, on) => el(id).setAttribute('aria-pressed', String(on));
  function table(holder, headers, rows) {
    holder.replaceChildren();
    if (!headers?.length || !rows?.length) return;
    const t = document.createElement('table');
    t.setAttribute('aria-label','入力データのプレビュー');
    const head = t.createTHead().insertRow();
    for (const label of headers) {
      const h = document.createElement('th'); h.scope = 'col'; h.textContent = label; head.append(h);
    }
    const body = t.createTBody();
    for (const values of rows.slice(0,6)) {
      const row = body.insertRow();
      for (const value of values) row.insertCell().textContent = value ?? '—';
    }
    holder.append(t);
  }
  function inspectSampleData() {
    const opts=sampleDataOptions(),text=el('sample-data').value;
    if(opts.sampleFormat!=='table')return SigmaData.inspect(text,{format:opts.sampleFormat,start:el('sample-start').value});
    try {
      const input=SigmaSampleND.parse(text,opts),count=input.points.length;
      return {ok:count>=4,headers:[...input.variables,'値'],rows:input.points.slice(0,6).map(p=>[...p.coords,p.value]),
        rowCount:count,errors:count<4?['推定には4件以上の点が必要です。']:[],warnings:[]};
    } catch(e) { return {ok:false,errors:[e.message],warnings:[]}; }
  }
  function dataPreview() {
    if (mode.value !== 'samples' || !globalThis.SigmaData) return;
    const current = el('sample-format').value,info=inspectSampleData();
    table(el('sigma-data-preview'),info.headers,(info.rows||[]).map(r=>Array.isArray(r)?r:r.values));
    const suggest = el('sigma-use-suggested-format');
    const format = info.recommendedFormat ?? info.recommended;
    suggest.hidden = !['pairs','values'].includes(format) || format === current;
    el('sample-info').textContent=[info.ok ? info.rowCount+'件（先頭'+Math.min(6,info.rowCount)+'件を表示）' : '',...info.errors,...info.warnings].filter(Boolean).join(' ／ ');
    if (!suggest.hidden) {
      suggest.dataset.format = format;
      suggest.textContent = format === 'pairs' ? '2列を n と値として扱う' : '1列を値のみとして扱う';
    }
  }
  function redraw({forceMode = false} = {}) {
    const samples = mode.value === 'samples';
    pressed('sigma-formula-source',!samples); pressed('sigma-data-source',samples);
    pressed('sigma-auto',choice==='auto'); pressed('sigma-list',choice==='list');
    el('sigma-formula-values').hidden = samples;
    el('sigma-run-values').hidden = samples || mode.value !== 'queries';
    if (samples) { dataPreview(); return; }
    const source = el('expression').value.trim();
    const summary = el('sigma-vars');
    if (!source) {
      summary.textContent = '式を入れると、値を指定する変数が表示されます。';
      queryPreview = null; table(el('sigma-query-preview'),null,null);
      return;
    }
    try {
      const info = SigmaInput.inspect(source,{parameters:el('parameters').value,mode:choice==='list'?'queries':undefined});
      const desired = choice==='list'?'queries':info.mode;
      if (mode.value!==desired && (forceMode || !lastResult)) { mode.value=desired; modeChanged(); }
      el('sigma-run-values').hidden = mode.value!=='queries';
      const names = info.freeVariables;
      summary.textContent = names.length ? '値を指定する変数： '+names.join(' / ') : '自由変数なし：定数として計算します。';
      if (mode.value==='queries') {
        const ordered = SigmaInput.inspect(source,{parameters:el('parameters').value,variables:el('query-variables').value,mode:'queries'});
        const headers = ordered.headers;
        el('query-points').placeholder = headers.length ? '列順: '+headers.join(' · ')+'（1行から）' : '入力値を空白で区切る';
        queryPreview = ordered.columnError ? {rows:[],errors:[ordered.columnError],valid:false} : SigmaInput.previewPoints(el('query-points').value,headers,{limit:6});
        table(el('sigma-query-preview'),headers,queryPreview.rows.filter(r=>!r.error).map(r=>r.values));
        // Replace the legacy parser status, which does not understand header rows.
        el('query-order').textContent='列順: '+headers.join(' → ')+(ordered.requiresArray?'（配列データが必要）':'')+(ordered.columnError?' ／ '+ordered.columnError:'');
      } else queryPreview=null;
    } catch(e) {
      queryPreview=null; table(el('sigma-query-preview'),null,null);
      summary.textContent='変数を確定できません。式と固定パラメータを確認してください。';
    }
  }
  function changed() { lastResult=null; redraw({forceMode:true}); }
  function sourceMode(samples) {
    if (samples === (mode.value==='samples')) return;
    lastResult=null;
    mode.value=samples?'samples':'sequence';
    modeChanged(); redraw({forceMode:true});
    (samples?el('sample-data'):el('expression')).focus();
  }
  el('sigma-formula-source').onclick=()=>sourceMode(false);
  el('sigma-data-source').onclick=()=>sourceMode(true);
  for (const key of ['auto','list']) el('sigma-'+key).onclick=()=>{
    choice=key; lastResult=null; invalidate(); redraw({forceMode:true});
    if(key==='list'&&!el('query-inputs').hidden)el('query-points').focus();
  };
  el('sigma-use-suggested-format').onclick=()=>{
    el('sample-format').value=el('sigma-use-suggested-format').dataset.format;
    el('sample-format').dispatchEvent(new Event('input',{bubbles:true}));
  };
  for (const id of ['expression','parameters','query-variables','query-points','query-array']) el(id).addEventListener('input',changed);
  el('sigma-run-values').onclick=()=>run();
  function error(message) {
    invalidate();
    el('error').textContent=message; el('error').hidden=false;
  }
  function beforeRun() {
    lastResult=null;
    const source=el('expression').value.trim();
    if (mode.value!=='samples'&&!source) { error('先に数式を入力してください。'); el('expression').focus(); return false; }
    // Preset buttons set query mode explicitly before invoking run().
    if(mode.value==='queries' && el('query-points').value.trim() && !queryPreview) choice='list';
    redraw({forceMode:true});
    if(mode.value==='samples'){
      const data=inspectSampleData();
      if(!data.ok){error(data.errors[0]||'先に値のデータを入力してください。');el('sample-data').focus();return false;}
    }
    if(mode.value==='queries'&&queryPreview&&!queryPreview.valid){
      const first = queryPreview.errors?.[0];
      error(typeof first==='string'?first:first?.message?first.line+'行目: '+first.message:first?.error||'列順に沿って、入力する値を1行以上指定してください。');
      el('query-points').focus(); return false;
    }
    return true;
  }
  function normalizedQueries() { return queryPreview?.valid ? queryPreview.normalized : undefined; }
  function resultCard(result) {
    const box=el('sigma-result');
    box.replaceChildren();
    box.hidden=result.mode==='queries'||result.mode==='samples'||result.mode==='samples-nd';
    if (box.hidden||!globalThis.SigmaResult) return;
    let output;
    try { if(!el('copy-code').disabled) output=sequenceOutput(); } catch {}
    const settings = {n:resultN,mode:el('code-mode').value,functionName:el('function-name').value,output,codeAvailable:!!output};
    let v=SigmaResult.view(result,settings);
    if (v.start == null) { box.hidden=true; return; }
    const title=document.createElement('h3'); title.textContent='結果を1点で確認';
    const label=document.createElement('label'); label.textContent='n = ';
    const field=document.createElement('input'); field.id='sigma-result-n';field.type='number'; field.min=v.start;field.max=v.end;field.step=1;field.value=resultN??v.n;
    label.append(field);
    const exact=document.createElement('output'); exact.textContent=v.available?String(v.exact):'計算済みの範囲で n を指定してください。';
    exact.className='sigma-exact-result'; exact.setAttribute('aria-label','厳密値');
    const note=document.createElement('p'); note.textContent=v.available?[v.mod!=null?'mod 998244353: '+v.mod:null,v.proofLabel,v.call?v.call+(v.callValue!=null?' → '+v.callValue:''):null].filter(x=>x&&x!=='null').join(' ／ '):'計算済み: '+v.start+'〜'+v.end;
    field.addEventListener('change',()=>{resultN=field.valueAsNumber;resultCard(result);explain(result);el('sigma-result-n')?.focus();});
    box.append(title,label,exact,note);
  }
  function explain(result) {
    if(!globalThis.SigmaExplain||result.mode==='samples-nd')return;
    const q=result.mode==='queries';
    const target=q?el('query-output').value:el('code-mode').value;
    const info=SigmaExplain.explain(result,{target,n:q?undefined:el('sigma-result-n')?.valueAsNumber,planId:q?el('query-algorithm').value:undefined});
    el(q?'sigma-query-explain':'sigma-explain').textContent=[info.label,info.selection].filter(Boolean).join(' ／ ');
  }
  function renderResult(result){lastResult=result;resultN=null;resultCard(result);explain(result);}
  for(const id of ['query-algorithm','query-output','code-mode','function-name']) el(id).addEventListener(id==='function-name'?'input':'change',()=>{if(lastResult){resultCard(lastResult);explain(lastResult);}});
  if(globalThis.SigmaFormulaEdit) SigmaFormulaEdit.mount(el('expression'),el('sigma-template-toolbar'));
  el('expression').addEventListener('sigma-template-change',e=>{
    el('sigma-template-hint').textContent=e.detail ? e.detail.templateLabel+'：'+e.detail.label+'（'+(e.detail.index+1)+' / '+e.detail.total+'）'+' · Tabで次の欄、Escで終了' : templateHint;
  });
  globalThis.SigmaFlow={beforeRun,normalizedQueries,renderResult,dataPreview,setChoice(mode){choice=mode==='queries'?'list':'auto';queryPreview=null;lastResult=null;}};
  choice=mode.value==='queries'?'list':'auto'; redraw({forceMode:true});
})();
