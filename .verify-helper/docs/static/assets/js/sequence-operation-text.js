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
  // Match equivalent operation terminology without conflating a subsequence
  // (not necessarily contiguous) with a subarray (always contiguous).
  const synonyms = [
    [/\badjacent\s+swaps?\b/gu, "隣接交換"],
    [/\bcyclic\s+shifts?\b|\bcircular\s+shifts?\b/gu, "巡回シフト"],
    [/\bprefix\b|プレフィックス/gu, "接頭辞"],
    [/\bsuffix\b|サフィックス/gu, "接尾辞"],
    [/\bsubarrays?\b|連続部分列|部分配列/gu, "区間"],
    [/\bsubsequences?\b/gu, "部分列"],
    [/\bswaps?\b|スワップ/gu, "交換"],
    [/\brevers(?:e|al|als)\b|逆順化/gu, "反転"],
    [/\brotat(?:e|ion|ions)\b|循環シフト/gu, "巡回シフト"],
    [/\bmultisets?\b/gu, "多重集合"],
    [/\blexicographic(?:al)?\b|辞書式順序/gu, "辞書順"],
    [/平準化/gu, "均等化"],
    [/輸送/gu, "移送"],
    [/有限在庫|個数制限|数量制限/gu, "個数上限"],
    [/在庫/gu, "個数"],
    [/使用回数/gu, "回数"],
    [/制限/gu, "上限"],
  ];
  function searchText(value) {
    let text = canonical(value).replace(/[$`]/gu, "");
    for (const [pattern, replacement] of synonyms) text = text.replace(pattern, replacement);
    return text;
  }
  const api = {canonical, words: v => canonical(v).trim().split(/\s+/u).filter(Boolean),
    searchText, searchWords: v => searchText(v).trim().split(/[\s、,]+/u).filter(Boolean)};
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.eezOperationText = api;
})(globalThis);
