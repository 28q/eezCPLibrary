// Normalize problem IDs without turning ordinary multi-word queries into a substring match.
(function (root) {
  "use strict";
  function canonical(value) {
    return String(value ?? "").normalize("NFKC").toLowerCase()
      .replace(/(^|[^a-z0-9])(abc|arc|agc|ahc|cf)[\s_‐‑–—-]*(\d{1,6})(?:[\s_‐‑–—-]*([a-z]\d?)(?![a-z0-9]))?/gu,
        (_, boundary, judge, number, letter) => boundary + judge + number + (letter || ""))
      .replace(/(^|[^a-z0-9])(leet[\s_-]*code|lc|cses|uva|aoj|poj|boj)[\s_‐‑–—-]*(\d{1,7})(?![a-z0-9])/gu,
        (_, boundary, judge, number) => boundary + (judge.startsWith("leet") ? "lc" : judge) + number);
  }
  const api = {canonical, words: v => canonical(v).trim().split(/\s+/u).filter(Boolean)};
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.eezOperationText = api;
})(globalThis);
