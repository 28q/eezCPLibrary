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
    return SigmaData.inspectPaste(el('sample-data').value,{format:el('sample-format').value,start:el('sample-start').value,sampleMod:el('sample-mod').value});
  }
  const sampleFormats={pairs:'n と値の2列',values:'値だけの列','table-2':'2変数の表','table-3':'3変数の表'};
  function focusSampleLine(line){
    const field=el('sample-data'),range=SigmaData.lineRange(field.value,line);
    if(!range)return;
    field.focus({preventScroll:true});field.setSelectionRange(range.start,range.end);
    const style=getComputedStyle(field),lineHeight=parseFloat(style.lineHeight)||parseFloat(style.fontSize)*1.5;
    field.scrollTop=Math.max(0,(line-.5)*lineHeight+parseFloat(style.paddingTop)-field.clientHeight/2);
    field.scrollLeft=0;field.scrollIntoView({block:'nearest'});
  }
  function sampleRowError(diagnostic){
    const holder=el('sigma-sample-error'),field=el('sample-data');
    holder.replaceChildren();holder.hidden=!diagnostic;
    if(!diagnostic){field.removeAttribute('aria-invalid');return;}
    field.setAttribute('aria-invalid','true');
    const message=document.createElement('p');message.textContent=diagnostic.message;holder.append(message);
    function jumpButton(line,label){
      const button=document.createElement('button');button.type='button';button.className='secondary';button.textContent=label;
      button.onclick=()=>focusSampleLine(line);
      holder.append(button);
    }
    jumpButton(diagnostic.line,diagnostic.line+'行目を選択');
    if(diagnostic.relatedLine)jumpButton(diagnostic.relatedLine,'最初の入力（'+diagnostic.relatedLine+'行目）を選択');
  }
  function dataPreview() {
    if (mode.value !== 'samples' || !globalThis.SigmaData) return;
    const current = el('sample-format').value,info=inspectSampleData(),start=el('sample-start');
    const field=el('sample-mod'),controls=el('sample-mod-controls'),status=el('sample-mod-status');
    controls.hidden=current.startsWith('table-');
    if(info.modError)field.setAttribute('aria-invalid','true');else field.removeAttribute('aria-invalid');
    status.textContent=controls.hidden?'':info.modError || (info.modulus?'現在の計算：mod '+info.modulus+' の剰余から漸化式を推定します。':'現在の計算：厳密値。入力を剰余に変換しません。');
    for(const button of controls.querySelectorAll('[data-sample-mod-preset]')){
      const preset=button.dataset.sampleModPreset;
      button.setAttribute('aria-pressed',String(!controls.hidden&&!info.modError&&preset===String(info.modulus??'')));
    }
    // Examples and restores can change the format without a selector event.
    if(imported&&(imported.reviewFormat!==current||imported.reviewStart!==start.value))reviewImport();
    if(info.startInvalid)start.setAttribute('aria-invalid','true');else start.removeAttribute('aria-invalid');
    sampleRowError(info.diagnostic);
    table(el('sigma-data-preview'),info.headers,(info.rows||[]).map(r=>Array.isArray(r)?r:r.values));
    const suggest = el('sigma-use-suggested-format');
    const format = info.recommendedFormat ?? info.recommended;
    suggest.hidden = !Object.hasOwn(sampleFormats,format) || format === current;
    el('sample-info').textContent=[info.ok ? info.rowCount+'件（先頭'+Math.min(6,info.rowCount)+'件を表示）' : '',...info.errors.map(e=>e===info.diagnostic?.message?'行エラーがあります。':e),...info.warnings,suggest.hidden?'':info.recommendationReason].filter(Boolean).join(' ／ ');
    if (!suggest.hidden) {
      suggest.dataset.format = format;
      suggest.textContent = sampleFormats[format]+'に切り替える';
    }
    return info;
  }
  let imported=null,importJob=0;
  function reviewImport(){
    const review=el('sigma-import-review'),status=el('sigma-import-status');
    review.hidden=!imported; table(el('sigma-import-preview'),null,null);
    if(!imported){status.textContent='';return null;}
    const {filename,text}=imported;
    const options={format:el('sample-format').value,start:el('sample-start').value};
    imported.reviewFormat=options.format;imported.reviewStart=options.start;
    let plan;
    try{plan=SigmaData.planImport(text,filename,options);}
    catch(err){
      status.textContent=filename+'：'+err.message+' 現在の入力欄は変更していません。';
      el('sigma-import-apply').hidden=el('sigma-import-alternative').hidden=true;
      return null;
    }
    // Preview the primary action; use the alternative only if it is the sole valid format.
    const {current,alternative}=plan,preview=current.ok?current:(alternative||current);
    el('sigma-import-apply').hidden=!current.ok;
    const other=el('sigma-import-alternative');
    other.hidden=!alternative;
    if(alternative)other.textContent=sampleFormats[alternative.format]+'として入力欄に反映';
    const tail=preview.ok?sampleFormats[preview.format]+' · '+preview.rowCount+'件。':(current.errors[0]||'読み取れるデータがありません。');
    status.textContent=filename+'：'+tail+' 現在の入力欄は変更していません。';
    table(el('sigma-import-preview'),preview.headers,preview.rows);
    return plan;
  }
  function applyImport(changeFormat){
    const plan=reviewImport(),format=changeFormat?plan?.alternative?.format:plan?.current.ok?plan.current.format:null;
    if(!format)return;
    const target=el('sample-data'),filename=imported.filename;
    imported=null;reviewImport();
    el('sample-format').value=format;
    target.value=plan.text;
    target.dispatchEvent(new Event('input',{bubbles:true}));
    el('sigma-import-status').textContent=filename+'を入力欄に反映しました。';
    target.focus();
  }
  el('sigma-import-choose').onclick=()=>el('sigma-import-file').click();
  el('sigma-import-file').addEventListener('change',async event=>{
    const file=event.target.files?.[0];
    event.target.value='';
    if(!file)return;
    const id=++importJob;
    imported=null;reviewImport();
    const status=el('sigma-import-status'),filename=file.name;
    try{
      if(!/\.(?:csv|tsv|txt)$/i.test(filename))throw Error('CSV・TSV・TXTファイルを選んでください。');
      if(file.size>SigmaData.importLimit)throw Error('ファイルは1 MiBまでです。');
      status.textContent='ファイルを読み込んでいます。';
      const text=SigmaData.decodeImport(new Uint8Array(await file.arrayBuffer()));
      if(id!==importJob)return;
      imported={text,filename};reviewImport();
    }catch(err){if(id===importJob)status.textContent=filename+'：'+err.message+' 現在の入力欄は変更していません。';}
  });
  el('sigma-import-apply').onclick=()=>applyImport(false);
  el('sigma-import-alternative').onclick=()=>applyImport(true);
  el('sigma-import-cancel').onclick=()=>{
    importJob++;imported=null;reviewImport();el('sigma-import-choose').focus();
  };
  let queryIssue=null;
  function queryFeedback(issue, showEmpty=false) {
    if(!issue&&!queryIssue)return;
    queryIssue=issue;
    const target=el('query-points'),order=el('query-variables');
    const visible=!!issue&&(issue.kind!=='empty'||showEmpty||!!target.value.trim());
    const holder=el('sigma-query-diagnostic'),message=el('sigma-query-diagnostic-message'),jump=el('sigma-query-diagnostic-jump');
    holder.hidden=!visible;
    if(visible){
      const text=issue.line?issue.line+'行目：'+issue.message:issue.message;
      if(message.textContent!==text)message.textContent=text;
      jump.textContent=issue.kind==='order'?'列順欄を選択':issue.kind==='count'?'上限を超えた分を選択':issue.column?issue.column+' の位置へ移動':issue.start===issue.end?'入力位置へ移動':'該当する位置を選択';
    }else message.textContent='';
    if(visible&&issue.kind==='order')order.setAttribute('aria-invalid','true');else order.removeAttribute('aria-invalid');
    if(visible&&issue.kind!=='order')target.setAttribute('aria-invalid','true');else target.removeAttribute('aria-invalid');
  }
  function focusQueryIssue(){
    if(!queryIssue)return false;
    const field=el(queryIssue.kind==='order'?'query-variables':'query-points');
    field.focus();
    if(queryIssue.kind==='order')field.select();
    else {
      field.setSelectionRange(queryIssue.start,queryIssue.end);
      // Selection alone does not scroll a textarea to off-screen rows in
      // Chromium. Query text uses one visual line per physical row.
      const css=getComputedStyle(field),height=parseFloat(css.lineHeight);
      if(Number.isFinite(height))field.scrollTop=Math.max(0,(queryIssue.line-1)*height-field.clientHeight/2);
      if(field.scrollWidth>field.clientWidth){
        const start=field.value.lastIndexOf('\n',queryIssue.start-1)+1;
        const prefix=field.value.slice(start,queryIssue.start);
        const context=document.createElement('canvas').getContext('2d');
        if(context){
          context.font=css.fontSize+' '+css.fontFamily;
          const spacing=context.measureText(' ').width*(parseFloat(css.tabSize)||4);
          let width=0;
          for(const [i,part] of prefix.split('\t').entries()){
            if(i&&spacing>0)width=(Math.floor(width/spacing)+1)*spacing;
            width+=context.measureText(part).width;
          }
          field.scrollLeft=Math.max(0,width-field.clientWidth/2);
        }
      }
    }
    return true;
  }
  el('sigma-query-diagnostic-jump').addEventListener('click',focusQueryIssue);
  function redraw({forceMode = false} = {}) {
    const samples = mode.value === 'samples';
    pressed('sigma-formula-source',!samples); pressed('sigma-data-source',samples);
    pressed('sigma-auto',choice==='auto'); pressed('sigma-list',choice==='list');
    el('sigma-formula-values').hidden = samples;
    el('sigma-run-values').hidden = samples || mode.value !== 'queries';
    if (samples) return dataPreview();
    const source = el('expression').value;
    const summary = el('sigma-vars');
    if (!source.trim()) {
      summary.textContent = '式を入れると、値を指定する変数が表示されます。';
      queryPreview = null; queryFeedback(null); table(el('sigma-query-preview'),null,null);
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
        queryPreview = ordered.columnError ? {rows:[],errors:[ordered.columnError],diagnostic:{kind:'order',message:ordered.columnError},valid:false} : SigmaInput.previewPoints(el('query-points').value,headers,{limit:6});
        queryFeedback(queryPreview.diagnostic);
        table(el('sigma-query-preview'),headers,queryPreview.rows.filter(r=>!r.error).map(r=>r.values));
        // Replace the legacy parser status, which does not understand header rows.
        el('query-order').textContent='列順: '+headers.join(' → ')+(ordered.requiresArray?'（配列データが必要）':'')+(ordered.columnError?' ／ '+ordered.columnError:'');
      } else { queryPreview=null; queryFeedback(null); }
    } catch(e) {
      queryPreview=null; queryFeedback(null); table(el('sigma-query-preview'),null,null);
      summary.textContent='変数を確定できません。式と固定パラメータを確認してください。';
    }
  }
  function clearParameterError() {
    const field=el('parameters');
    if(field.getAttribute('aria-errormessage')!=='error')return;
    field.removeAttribute('aria-invalid');
    field.removeAttribute('aria-errormessage');
    el('error').hidden=true;
  }
  function changed() { clearParameterError(); lastResult=null; redraw({forceMode:true}); }
  function sourceMode(samples) {
    if (samples === (mode.value==='samples')) return;
    clearParameterError();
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
  el('sample-mod-controls').addEventListener('click',event=>{
    const button=event.target.closest('[data-sample-mod-preset]');if(!button)return;
    const field=el('sample-mod');
    field.value=button.dataset.sampleModPreset;
    field.dispatchEvent(new Event('input',{bubbles:true}));
  });
  el('sigma-use-suggested-format').onclick=()=>{
    const suggestion=el('sigma-use-suggested-format'),wasFocused=document.activeElement===suggestion;
    el('sample-format').value=suggestion.dataset.format;
    el('sample-format').dispatchEvent(new Event('input',{bubbles:true}));
    // The now-obsolete suggestion disappears; keep keyboard navigation in the data editor.
    if(wasFocused&&suggestion.hidden)el('sample-data').focus();
  };
  for (const id of ['expression','parameters','query-variables','query-points','query-array']) el(id).addEventListener('input',changed);
  el('sigma-run-values').onclick=run;
  function error(message) {
    invalidate();
    el('error').textContent=message; el('error').hidden=false;
  }
  function beforeRun() {
    // Keep the previous verified result available during an unchanged rerun;
    // the next successful run replaces it and input edits invalidate it.
    const source=el('expression').value.trim();
    if (mode.value!=='samples'&&!source) { error('先に数式を入力してください。'); el('expression').focus(); return false; }
    if (mode.value!=='samples') {
      clearParameterError();
      const field=el('parameters');
      try { SigmaQueries.parameters(field.value); }
      catch(e) {
        error(e.message);
        field.setAttribute('aria-invalid','true');
        field.setAttribute('aria-errormessage','error');
        field.focus();
        return false;
      }
    }
    // Preset buttons set query mode explicitly before invoking run().
    if(mode.value==='queries' && el('query-points').value.trim() && !queryPreview) choice='list';
    const data=redraw({forceMode:true});
    if(mode.value==='samples'&&!data.ok){
      if(data.modError){
        invalidate();el('error').hidden=true;el('sample-mod').focus();
      }else if(data.startInvalid){
        invalidate();el('error').hidden=true;
        el('sample-start').focus();
      }else if(data.diagnostic){
        invalidate();
        el('error').hidden=true;
        focusSampleLine(data.diagnostic.line);
      }else{
        error(data.errors[0]||'先に値のデータを入力してください。');
        el('sample-data').focus();
      }
      return false;
    }
    if(mode.value==='queries'&&queryPreview&&!queryPreview.valid){
      if(queryPreview.diagnostic){
        invalidate();
        el('error').hidden=true;
        queryFeedback(queryPreview.diagnostic,true);
        focusQueryIssue();
      }else{
        error('列順に沿って、入力する値を1行以上指定してください。');
        el('query-points').focus();
      }
      return false;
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
    if(result.modulus){
      el('sigma-explain').textContent=result.fast?'次の項の係数が法の上で 0 になると、生成コードは例外を返します。':'';
      return;
    }
    if(!globalThis.SigmaExplain||result.mode==='samples-nd')return;
    const q=result.mode==='queries';
    const target=q?el('query-output').value:el('code-mode').value;
    const info=SigmaExplain.explain(result,{target,n:q?undefined:el('sigma-result-n')?.valueAsNumber,planId:q?el('query-algorithm').value:undefined});
    el(q?'sigma-query-explain':'sigma-explain').textContent=[info.label,info.selection].filter(Boolean).join(' ／ ');
  }
  let sampleExport=null;
  function renderSampleExport(result){
    sampleExport=globalThis.SigmaData?.reproduce(result)??null;
    const panel=el('sigma-repro');panel.hidden=!sampleExport;panel.open=false;
    el('sigma-repro-text').value='';el('sigma-repro-text').hidden=el('sigma-repro-manual').hidden=true;
    el('sigma-repro-status').textContent='';
    if(!sampleExport)return;
    const axes=sampleExport.columns.slice(0,-1).join(' → ');
    const output=sampleExport.columns.at(-1);
    el('sigma-repro-columns').textContent='列: '+axes+' → '+output+(result.modulus?'（剰余。再入力時は mod に '+result.modulus+' を指定）':'（元の出力）')+'。全'+sampleExport.count+'件。'+
      (sampleExport.kind==='pairs'?'添字順にコピーします。':'元の座標行の順序でコピーします。')+' 検算用の入力値も含みますが、候補から予測した値は含みません。';
  }
  el('sigma-repro-copy').onclick=async()=>{
    const current=sampleExport;
    if(!current||el('results').hidden)return;
    const status=el('sigma-repro-status'),manual=el('sigma-repro-text');
    try{
      await navigator.clipboard.writeText(current.text);
      if(sampleExport!==current||el('results').hidden)return;
      status.textContent='全'+current.count+'件の入力をコピーしました。';
    }catch{
      if(sampleExport!==current||el('results').hidden)return;
      status.textContent='自動でコピーできませんでした。下のCSVを選択しました。';
      manual.value=current.text;manual.hidden=el('sigma-repro-manual').hidden=false;
      manual.focus();manual.select();
    }
  };
  const holdoutOnly=el('sigma-values-holdout'),holdoutStatus=el('sigma-values-holdout-status');
  function showSampleValues(only){
    const tbody=el('value-rows'),rows=tbody.rows;
    let held=0;
    for(const row of rows){
      const reserved=row.classList.contains('holdout');
      if(reserved)held++;
      row.hidden=only&&!reserved;
    }
    holdoutOnly.checked=only;holdoutStatus.hidden=!only;
    holdoutStatus.textContent=only?'検算用の行'+held+'件を表示。CSVには全'+rows.length+'件が含まれます。':'';
    tbody.closest('.table-scroll').scrollTop=0;
  }
  holdoutOnly.addEventListener('change',()=>showSampleValues(holdoutOnly.checked));
  function renderSampleGuide(result){
    const guide=result.modulus?null:globalThis.SigmaData?.guideSamples(result,{format:el('sample-format').value});
    for(const id of ['sigma-sample-guide','sigma-sample-nd-guide']){
      const host=el(id);host.replaceChildren();
      host.hidden=!guide||(id==='sigma-sample-nd-guide')!==(result.mode==='samples-nd');
      if(host.hidden)continue;
      function item(tag,text){const node=document.createElement(tag);node.textContent=text;return node;}
      const heading=item('h4',guide.title),bounds=item('ul','');
      for(const axis of guide.coverage)bounds.append(item('li',axis));
      host.append(heading,bounds,item('p',guide.details));
      if(guide.notes.length){
        const notes=item('ul','');for(const text of guide.notes)notes.append(item('li',text));host.append(notes);
      }
      if(guide.showChecks){
        const button=item('button','検算用の点を数値テーブルで確認');
        button.type='button';button.className='secondary';
        button.onclick=()=>{showSampleValues(true);tab('values');holdoutOnly.focus();};
        host.append(button);
      }
    }
  }
  function renderSampleScalar(result){
    let panel=el('sigma-sample-scalar');
    if(!panel&&result.mode==='samples'){
      panel=document.createElement('div');panel.id='sigma-sample-scalar';panel.className='sigma-sample-scalar';
      el('sample-summary').append(panel);
    }
    if(panel)globalThis.SigmaSampleEval?.mountScalar(panel,result);
  }
  function renderResult(result){
    lastResult=result;resultN=null;
    el('sigma-values-filter').hidden=!['samples','samples-nd'].includes(result.mode)||!result.search?.holdout;
    if(holdoutOnly.checked)showSampleValues(false);
    resultCard(result);explain(result);renderSampleExport(result);renderSampleGuide(result);renderSampleScalar(result);
  }
  for(const id of ['query-algorithm','query-output','code-mode','function-name']) el(id).addEventListener(id==='function-name'?'input':'change',()=>{if(lastResult){resultCard(lastResult);explain(lastResult);}});
  const templateEditor=globalThis.SigmaFormulaEdit?.mount(el('expression'),el('sigma-template-toolbar'));
  const nextSlot=el('sigma-template-next');
  nextSlot?.addEventListener('click',()=>templateEditor?.move(1));
  el('expression').addEventListener('sigma-template-change',e=>{
    const slot=e.detail;
    el('sigma-template-hint').textContent=slot ? slot.templateLabel+'：'+slot.label+'（'+(slot.index+1)+' / '+slot.total+'）'+' · Tabで次の欄、Escで終了' : templateHint;
    if(nextSlot){
      nextSlot.hidden=!slot;
      if(slot)nextSlot.textContent=slot.index+1===slot.total?'入力欄を終了':'次の欄';
    }
  });
  globalThis.SigmaFlow={beforeRun,normalizedQueries,renderResult,dataPreview,setChoice(mode){choice=mode==='queries'?'list':'auto';queryPreview=null;lastResult=null;}};
  choice=mode.value==='queries'?'list':'auto'; redraw({forceMode:true});
})();
