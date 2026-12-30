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
    [/\badjacent\s+swaps?\b|隣接(?:する|した)(?:2つの|二つの)?(?:要素|文字)(?:を|の)?交換|隣接(?:要素|文字)(?:を|の)?交換/gu, "隣接交換"],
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
    [/⊕|排他的論理和/gu, "xor"],
    [/取り除く|取り除き|削除する/gu, "削除"],
    [/(?<![一二三四五六七八九十百千万億\d])一要素/gu, "1要素"],
  ];
  function searchText(value) {
    let text = canonical(value).replace(/[$`]/gu, "");
    for (const [pattern, replacement] of synonyms) text = text.replace(pattern, replacement);
    return text;
  }
  // A short Latin abbreviation should match a word, never an incidental
  // substring such as "MST" in maximumStrict... . Preserve identifiers
  // split by CamelCase as well as those written with spaces or underscores.
  function wordTokens(value) {
    const text = String(value ?? "").normalize("NFKC");
    const split = text.replace(/([a-z0-9])([A-Z])/gu, "$1 $2")
      .replace(/([A-Z])([A-Z][a-z])/gu, "$1 $2");
    return new Set((canonical(text) + " " + canonical(split) + " " + searchText(split)).match(/[a-z0-9]+/gu) || []);
  }
  function searchIndex(value) {
    return {text: searchText(value), words: wordTokens(value)};
  }
  function matches(index, tokens) {
    return tokens.every(token => /^[a-z]{1,3}$/u.test(token) ? index.words.has(token) : index.text.includes(token));
  }
  const api = {canonical, words: v => canonical(v).trim().split(/\s+/u).filter(Boolean),
    searchText, searchWords: v => searchText(v).trim().split(/[\s、,]+/u).filter(Boolean),
    wordTokens, searchIndex, matches};
  if (typeof module !== "undefined" && module.exports) module.exports = api;
  else root.eezOperationText = api;
})(globalThis);
