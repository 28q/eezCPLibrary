(() => {
  "use strict";
  const host = document.querySelector("#operation-chooser");
  if (!host) return;
  const input = host.querySelector("#op-query"), buttons = [...host.querySelectorAll("[data-op-filter]")];
  const facets = host.querySelector("#op-subfilters"), count = host.querySelector("#op-count");
  const {searchText, searchWords} = window.eezOperationText;
  const groups = [...host.querySelectorAll("[data-op-family]")].map(node => ({
    node, sections: [...node.querySelectorAll("[data-op-sub]")].map(sub => ({
      node: sub, rows: [...sub.querySelectorAll("[data-op-id]")].map(row => [row,
        searchText([row.dataset.opSearch, row.dataset.opId, row.dataset.opAliases].join(" "))])
    }))
  }));
  let family = "", selected = "", before;
  function drawButtons() {
    facets.replaceChildren();
    const group = groups.find(g => g.node.dataset.opFamily === family);
    facets.hidden = !group;
    if (!group) return;
    for (const [key,label] of [["", "この分野のすべて"], ...group.sections.map(s => [s.node.dataset.opSub,s.node.dataset.opLabel])]) {
      const b = document.createElement("button"); b.type = "button"; b.dataset.opSubfilter = key;
      b.setAttribute("aria-pressed", String(selected === key)); b.textContent = label;
      b.addEventListener("click", () => { selected = key; paint(); }); facets.append(b);
    }
  }
  function paint() {
    const tokens = searchWords(input.value), active = Boolean(tokens.length || family);
    if (active && !before) before = new Map(groups.flatMap(g => [g.node,...g.sections.map(s => s.node)]).map(n => [n,n.open]));
    let total = 0;
    for (const g of groups) {
      let familyCount = 0;
      for (const s of g.sections) {
        let hits = 0;
        const eligible = (!family || family === g.node.dataset.opFamily) && (!selected || selected === s.node.dataset.opSub);
        for (const [row, hay] of s.rows) {
          row.hidden = !eligible || !tokens.every(t => hay.includes(t));
          if (!row.hidden) ++hits;
        }
        s.node.hidden = hits === 0;
        if (active) s.node.open = Boolean(hits && (selected || tokens.length));
        else if (before) s.node.open = before.get(s.node);
        s.node.querySelector("summary small").textContent = hits + " 件";
        familyCount += hits;
      }
      g.node.hidden = familyCount === 0;
      if (active) g.node.open = familyCount > 0;
      else if (before) g.node.open = before.get(g.node);
      g.node.querySelector("summary small").textContent = familyCount + " 件"; total += familyCount;
    }
    if (!active) before = null;
    for (const b of buttons) b.setAttribute("aria-pressed", String(family === b.dataset.opFilter));
    for (const b of facets.querySelectorAll("button")) b.setAttribute("aria-pressed", String(selected === b.dataset.opSubfilter));
    count.textContent = total ? total + " 件" : "一致する操作はありません";
    host.querySelector("#op-empty").hidden = total !== 0;
    host.querySelector("#op-reset").hidden = !active;
  }
  for (const b of buttons) b.addEventListener("click", () => {
    family = b.dataset.opFilter; selected = ""; drawButtons(); paint();
  });
  input.addEventListener("input", event => { if (!event.isComposing) paint(); });
  input.addEventListener("compositionend", paint);
  for (const b of host.querySelectorAll("[data-op-example]")) b.addEventListener("click", () => {
    input.value = b.dataset.opExample; family = ""; selected = "";
    drawButtons(); paint(); input.focus();
  });
  host.querySelector("#op-reset").addEventListener("click", () => {
    input.value = ""; family = ""; selected = "";
    drawButtons(); paint(); input.focus();
  });
  drawButtons(); paint(); host.querySelector("#op-controls").hidden = false;
})();
