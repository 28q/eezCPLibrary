(function(root){
'use strict';
// Position is the parser's UTF-16 offset into the original textarea, never a
// normalized AST offset. Use code points for the human-readable column.
function locate(source, error) {
  const start = error?.position;
  if (!Number.isInteger(start) || start < 0 || start > source.length || !source.trim()) return null;
  const nativeEnd = error.positionEnd;
  const knownSpan = Number.isInteger(nativeEnd) && nativeEnd > start && nativeEnd <= source.length;
  const stop = Math.min(source.length, start + 100);
  // Keep the full raw lexer token for click-to-correct, without normalizing.
  const rest = source.slice(start, stop);
  // Width folding for this combined token is length-preserving; the actual
  // selection still uses the original characters and whitespace.
  const sizedBar = /^[\\＼]/u.test(rest) && rest.replace(/[！-～]/g,c=>String.fromCharCode(c.charCodeAt(0)-0xfee0))
    .match(/^\\[bB]igg?[lr]?\s*\|(?!\|)/u)?.[0];
  const token = knownSpan ? source.slice(start,nativeEnd) : sizedBar ? rest.slice(0,sizedBar.length) : rest.match(/^(?:\\\\|\\[A-Za-z]+|\\[\[\](){}]|\$\$|[A-Za-z_Ａ-Ｚａ-ｚ＿][A-Za-z_0-9Ａ-Ｚａ-ｚ０-９＿]*|[0-9０-９]{1,3}(?:[\\＼][,，][0-9０-９]{3})+(?![0-9０-９]|[.．][0-9０-９]|[\\＼][,，][0-9０-９])|(?:[0-9０-９]+(?:[.．][0-9０-９]+)?|[.．][0-9０-９]+)|\*\*|\.\.|.)/u)?.[0] || '';
  const end = start + token.length;
  const prefix = source.slice(0,start), lineStart = prefix.lastIndexOf('\n') + 1;
  return {
    start, end, line: prefix.split('\n').length,
    column: [...source.slice(lineStart,start)].length + 1,
    message: String(error.message).replace(/^\d+ 文字目:\s*/, ''),
    token, eof: start === source.length
  };
}
// Offer edits only for an unambiguous missing end delimiter, a mismatched
// closer, or a redundant closer. Require the ENTIRE result to parse.
function repair(source, d, parse) {
  if (source.length>3000 || typeof parse!=='function') return null;
  const expected = d.message.match(/^「([)\]}])」が必要です$/)?.[1]
      || (/^床括弧を閉じてください/.test(d.message)?'⌋':null)
      || (/^天井括弧を閉じてください/.test(d.message)?'⌉':null);
  const closer = /^[)\]}⌋⌉）］｝]$/u.test(d.token);
  let label, text;
  if (expected && (d.eof || closer)) {
    text=expected; label=d.eof?'末尾に '+text+' を追加':d.token+' を '+text+' に変更';
  } else if (closer && d.message.startsWith('余分な「')) {
    text=''; label='余分な '+d.token+' を削除';
  } else return null;
  const proposed=source.slice(0,d.start)+text+source.slice(d.end);
  try { parse(proposed); } catch { return null; }
  return {start:d.start,end:d.end,text,label};
}
function unknownFunction(d) {
  const name=d?.message?.match(/^未対応の関数:\s*([A-Za-z_][A-Za-z_0-9]*)$/)?.[1];
  if(!name||typeof d.token!=='string')return null;
  const ordinary=d.token.normalize('NFKC').toLowerCase(), identifier=ordinary.replace(/\\_/g,'_');
  // Search and typo suggestions use the identifier; click-to-correct and
  // returning to the editor continue to use the original source spelling.
  return identifier===name.toLowerCase()?(ordinary===identifier?d.token:identifier):null;
}
// setSelectionRange changes the caret without reliably scrolling a textarea.
function revealSelection(input,start,end){
  if(input.scrollHeight<=input.clientHeight)return;
  const doc=input.ownerDocument,css=doc.defaultView.getComputedStyle(input);
  const mirror=doc.createElement('div');
  mirror.setAttribute('aria-hidden','true');
  const style=mirror.style;
  Object.assign(style,{position:'fixed',left:'0',top:'0',visibility:'hidden',
    pointerEvents:'none',boxSizing:'border-box',width:input.clientWidth+'px'});
  for(const property of ['fontFamily','fontSize','fontWeight','fontStyle','fontVariant',
    'letterSpacing','wordSpacing','lineHeight','tabSize','whiteSpace','overflowWrap',
    'wordBreak','textIndent','textTransform','direction','paddingBlockStart',
    'paddingBlockEnd','paddingInlineStart','paddingInlineEnd'])style[property]=css[property];
  // The parser reports at or before its 3,000-character limit. Only lay out a
  // bounded prefix even if the user pasted a much larger invalid formula.
  const text=doc.createTextNode(input.value.slice(0,Math.max(4096,end+1))+'\u200b');
  mirror.append(text);doc.body.append(mirror);
  try{
    const range=doc.createRange();
    range.setStart(text,start);range.setEnd(text,Math.max(start+1,end));
    const line=range.getClientRects()[0];
    if(!line)return;
    const top=line.top-mirror.getBoundingClientRect().top;
    const viewport=input.clientHeight,scroll=input.scrollTop;
    if(top<scroll||top+line.height>scroll+viewport){
      input.scrollTop=Math.max(0,top-(viewport-line.height)/2);
    }
  }finally{mirror.remove();}
}
function mount(doc, parse, {lookup}={}) {
  const get=id=>doc.getElementById(id),input=get('expression'), panel=get('sigma-diagnostic');
  const info=get('sigma-diagnostic-message'),jump=get('sigma-diagnostic-jump'),apply=get('sigma-diagnostic-fix');
  const find=get('sigma-diagnostic-lookup');
  let state=null;
  const clear=()=>{
    state=null; panel.hidden=true; apply.hidden=true; if(find)find.hidden=true;
    input.removeAttribute('aria-invalid'); input.removeAttribute('aria-errormessage');
  };
  function show(error) {
    clear();
    const source=input.value, d=locate(source,error); if (!d) return false;
    const fix=repair(source,d,parse), term=unknownFunction(d); state={source,d,fix,term};
    info.textContent=d.line+'行 '+d.column+'列'+(d.eof?'（式の末尾）':'')+'：'+d.message;
    jump.textContent=d.eof?'式の末尾へ':'エラー箇所を選択';
    apply.hidden=!fix; if(fix)apply.textContent=fix.label;
    if(find)find.hidden=!(term&&typeof lookup==='function');
    panel.hidden=false; input.setAttribute('aria-invalid','true'); input.setAttribute('aria-errormessage',info.id);
    return true;
  }
  function focus() {
    if(!state || state.source!==input.value) return false;
    const {start,end}=state.d;
    input.focus(); input.setSelectionRange(start,end); revealSelection(input,start,end); return true;
  }
  jump.addEventListener('click',focus);
  find?.addEventListener('click',()=>{
    if(state?.term&&state.source===input.value)lookup?.(state.term);
  });
  apply.addEventListener('click',()=>{
    if(!state || !state.fix || state.source!==input.value) return;
    const {start,end,text}=state.fix;
    input.setRangeText(text,start,end,'end');input.focus();
    input.dispatchEvent(new doc.defaultView.Event('input',{bubbles:true}));
  });
  return {clear,show,focus,hasCurrent:()=>!!state&&state.source===input.value};
}
const api={locate,repair,unknownFunction,mount};
if(typeof module!=='undefined') module.exports=api;
root.SigmaFormulaDiagnostics=api;
})(typeof globalThis!=='undefined'?globalThis:this);
