(() => {
  "use strict";
  const host = document.querySelector("#operation-chooser");
  if (!host) return;
  const input = host.querySelector("#op-query"), buttons = [...host.querySelectorAll("[data-op-filter]")];
  const norm = x => x.normalize("NFKC").toLowerCase();
  const groups = [...host.querySelectorAll("[data-op-family]")].map(node => ({
    node, original: node.open, rows: [...node.querySelectorAll("[data-op-id]")].map(row =>
      [row, norm([row.textContent, row.dataset.opId, row.dataset.opAliases].join(" "))])
  }));
  let family = "", filtering = false;
  function paint() {
    const words = norm(input.value).trim().split(/\s+/u).filter(Boolean), active = Boolean(words.length || family);
    let shown = 0;
    for (const group of groups) {
      if (active && !filtering) group.original = group.node.open;
      let hits = 0;
      for (const [row, text] of group.rows) {
        row.hidden = (family && group.node.dataset.opFamily !== family) || !words.every(w => text.includes(w));
        if (!row.hidden) ++hits;
      }
      group.node.hidden = !hits;
      if (active) group.node.open = !!hits;
      else if (filtering) group.node.open = group.original;
      shown += hits;
    }
    for (const button of buttons) button.setAttribute("aria-pressed", String(family === button.dataset.opFilter));
    host.querySelector("#op-count").textContent = shown ? shown + " 件" : "一致する操作はありません";
    filtering = active;
  }
  for (const button of buttons) button.addEventListener("click", () => { family = button.dataset.opFilter; paint(); });
  input.addEventListener("input", paint); paint();
  host.querySelector("#op-controls").hidden = false;
})();
