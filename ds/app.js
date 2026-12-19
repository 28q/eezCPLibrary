"use strict";
(() => {
  const $ = id=>document.getElementById(id);
  const boxes = new Map(), presets = [], tabs = document.querySelectorAll("[data-tab]");
  let tab = "code", result, expanded = false, timer;
  const make = (tag,text,parent) => {
    const el = document.createElement(tag);
    el.textContent = text; parent.append(el); return el;
  };
  for (const [title,items] of DS.groups) {
    const group = make("fieldset","",$("groups"));
    make("legend",title,group);
    const grid = make("div","",group); grid.className = "grid";
    for (const [k,label,sig,help] of items) {
      const cell = make("label","",grid);
      cell.title = sig+" — "+help;
      const box = make("input","",cell); box.type = "checkbox"; box.value = k;
      boxes.set(k,box); cell.append(label); make("span",k,cell).ariaHidden = "true";
      box.onchange = refresh;
    }
  }
  function choose(list) {
    for (const [k,box] of boxes) box.checked = list.includes(k);
    $("small").checked = false;
    refresh();
  }
  for (const [title,keys] of DS.presets) {
    const btn = make("button",title,$("presets"));
    const list = keys.split(" ");
    btn.onclick = ()=>choose(list);
    presets.push([btn,list]);
  }
  for (const [k,[name]] of Object.entries(DS.domains)) make("option",name,$("domain")).value = k;
  const escape = s=>s.replaceAll("&","&amp;").replaceAll("<","&lt;").replaceAll(">","&gt;");
  function highlight(s) {
    const re = /\/\/[^\n]*|#[a-z]+|\b(?:int|long|void|unsigned|bool|const|if|else|return|for|while|auto|static|class|struct|explicit|template|using|public|private|true|false|constexpr|std|T|U|size_t)\b|\b\d+\b/g;
    let html = "", i = 0;
    for (const m of s.matchAll(re)) {
      const word = m[0], type = word.startsWith("//")?"comment":/^\d/.test(word)?"num":"kw";
      html += escape(s.slice(i,m.index))+`<span class="${type}">${escape(word)}</span>`;
      i = m.index+word.length;
    }
    return html+escape(s.slice(i));
  }
  function example() {
    let out = `std::vector<long long> a = {4, 1, 7, 2, 5};\n${result.name} ds(a);\n`;
    const examples = {insert:"2, 3",erase:"1",set:"0, 9",add:"0, 2",reverse:"0, 3",rotate:"0, 1, 3",get:"1",
      apply:"0, 3, 2",assign:"0, 3, 5",kth:"0, 3, 1",freq:"0, 3, 2, 6"};
    for (const a of result.api) {
      const args = examples[a.k] || (a.signature.includes("x")?"0, 3, 5":"0, 3");
      const prefix = DS.groups.slice(0,2).some(g=>g[1].some(x=>x[0]===a.k))?"":"auto ans_"+a.k+" = ";
      out += `${prefix}ds.${a.k}(${args});  // ${a.help}\n`;
    }
    return out;
  }
  function display() {
    if (!result) return;
    for (const el of tabs) el.setAttribute("aria-pressed",el.dataset.tab===tab);
    $("api").hidden = tab!=="api"; $("preview").hidden = tab==="api";
    const fold = result.id==="dynamic" && tab==="code";
    $("expand").hidden = !fold;
    $("expand").textContent = (expanded?"− 畳む":"+ 展開")+"　DynamicWaveletMatrix.hpp（コピー時は常に含む）";
    let src = tab==="usage"?example():result.code;
    if (fold && !expanded) src = src.slice(0,src.indexOf("#ifndef EEZ_DS_WM_INCLUDED"))+src.slice(src.indexOf("class "+result.name+" {",src.indexOf("#endif\n\nclass "+result.name)));
    $("code").innerHTML = highlight(src);
    $("code").parentElement.scrollTop = $("code").parentElement.scrollLeft = 0;
    $("copy").title = tab==="usage"?"使用例をコピー":"クラス全体をコピー";
  }
  function refresh() {
    const keys = [...boxes].filter(([,b])=>b.checked).map(([k])=>k);
    const name = $("name").value.trim(), domain = $("domain").value, small = $("small").checked;
    $("amount").textContent = keys.length;
    for (const [btn,list] of presets) btn.setAttribute("aria-pressed",!small && keys.length===list.length && list.every(k=>keys.includes(k)));
    expanded = false; result = null;
    let error = "左または上のチェックボックスから操作を選んでください。";
    try { result = DS.generate(keys,{name,domain,small,header:globalThis.EEZ_WM_SOURCE}); }
    catch (e) { error = e.message; }
    $("message").textContent = error; $("message").hidden = !!result;
    $("result").hidden = $("jump").hidden = !result;
    const wm = ["wavelet","dynamic"].includes(result?.id);
    $("domain").disabled = !wm;
    if (!result) return;
    const {title,reason,build,memory,code,api,id,bits} = result;
    $("title").textContent = title;
    $("why").textContent = reason+(id==="dynamic" && keys.includes("sum") ?
      (keys.includes("insert") || keys.includes("erase")?" 和は Treap で管理します。":" 和は BIT で管理します。"):"");
    $("lines").textContent = (code.split("\n").length-1).toLocaleString()+" 行";
    $("cost").replaceChildren();
    const costs = [["構築",build],["メモリ",memory]];
    if (api.every(a=>a.cost===api[0].cost)) costs.push(["各操作",api[0].cost]);
    if (wm) costs.push(["ビット幅","W = "+bits]);
    for (const [label,cost] of costs) make("b",cost,make("span",label,$("cost")));
    $("limits").textContent = wm?" WM の格納値は更新後も "+DS.domains[domain][0]+" の範囲内に限ります。":
      id==="blocks"?" B = 512、W は探索値域のビット幅（最大 64）です。":"";
    $("api").replaceChildren();
    for (const a of [{signature:"size()",cost:"O(1)",help:"現在の要素数"},...api]) {
      const row = make("div","",$("api"));
      make("b",a.signature,row); make("code",a.cost,row); make("span",a.help,row);
    }
    display();
  }
  function notify(text) {
    $("toast").textContent = text; $("toast").hidden = false;
    clearTimeout(timer); timer = setTimeout(()=>$("toast").hidden=true,2300);
  }
  async function copy(text,message) {
    try { await navigator.clipboard.writeText(text); notify(message); }
    catch {
      const a = make("textarea","",document.body);
      a.value = text; a.select();
      if (document.execCommand("copy")) { a.remove(); notify(message); }
      else { a.scrollIntoView(); notify("選択されたテキストをコピーしてください"); }
    }
  }
  $("copy").onclick = ()=>copy(tab==="usage"?example():result.code,tab==="usage"?"使用例をコピーしました":"クラス全体をコピーしました");
  $("save").onclick = ()=>{
    const a = make("a","",document.body);
    a.href = URL.createObjectURL(new Blob(["#pragma once\n",result.code],{type:"text/plain"}));
    a.download = result.name+".hpp"; a.click(); a.remove();
    setTimeout(()=>URL.revokeObjectURL(a.href),10000);
  };
  $("link").onclick = ()=>{
    if (!result) return notify("先に操作を選んでください");
    const url = new URL(location.href);
    url.hash = new URLSearchParams({ops:result.api.map(a=>a.k).join(","),domain:$("domain").value,name:result.name,small:Number($("small").checked)});
    copy(url.href,"設定の URL をコピーしました");
  };
  $("reset").onclick = ()=>choose([]);
  $("name").oninput = $("domain").onchange = $("small").onchange = refresh;
  $("expand").onclick = ()=>{expanded = !expanded; display();};
  for (const el of tabs) el.onclick = ()=>{tab = el.dataset.tab; display();};
  new IntersectionObserver(([entry])=>$("jump").classList.toggle("show",!entry.isIntersecting && entry.boundingClientRect.top>0)).observe($("result"));
  function restore() {
    const params = new URLSearchParams(location.hash.slice(1));
    $("name").value = params.get("name") || "";
    $("domain").value = Object.hasOwn(DS.domains,params.get("domain"))?params.get("domain"):"i32";
    const keys = params.has("ops")?params.get("ops").split(","):DS.presets[2][1].split(" ");
    for (const [k,box] of boxes) box.checked = keys.includes(k);
    $("small").checked = params.get("small")==="1";
    refresh();
  }
  window.addEventListener("hashchange",restore);
  restore();
})();
