"use strict";
const {canonical,words,searchText,searchWords,searchIndex,matches: matchIndex} = require(require("node:path").resolve(process.argv[2]));
const a = require("node:assert/strict");
for (const [query,want] of [
  ["ＡＢＣ３５１　Ｄ", "abc351d"], ["ABC351_D","abc351d"], ["abc-351-d","abc351d"],
  ["CF 1365 F","cf1365f"], ["cf1365f","cf1365f"], ["ARC 155 C","arc155c"],
  ["agc_001-f","agc001f"], ["BOJ 3006","boj3006"], ["LC-2499","lc2499"], ["LeetCode 2499","lc2499"],
  ["CSES 2217","cses2217"], ["UVa 514","uva514"], ["ＡＯＪ　０２６２","aoj0262"],
]) a.equal(canonical(query),want,query);
a.deepEqual(words("木  距離 abc 351-D"), ["木","距離","abc351d"]);
a.deepEqual(words("ABC351 deadline test"), ["abc351","deadline","test"]);
a.deepEqual(words("prefix min-plus"), ["prefix","min-plus"]);
console.log("contest IDs canonicalized; ordinary words and compound expressions remain independent");

const fs = require("node:fs"), path = require("node:path");
const dir = path.resolve(__dirname, "../../static/_data/sequence_operations");
const rows = fs.readdirSync(dir).filter(p => p.endsWith(".json"))
  .flatMap(p => JSON.parse(fs.readFileSync(path.join(dir, p), "utf8")));
const cached = new WeakMap();
const matches = (row, query) => {
  if (!cached.has(row)) cached.set(row, searchIndex([row.title, row.problem, row.result, row.path, row.id, ...row.aliases].join(" ")));
  return matchIndex(cached.get(row), searchWords(query));
};
for (const [query, id] of [
  ["adjacent swap", "inversion-only-adjacent-swaps"],
  ["個数制限", "stocked-range-chmin-plan"],
  ["使用回数 上限", "stocked-priced-interval-steps"],
  ["文字 個数", "text-expand-from-finite-letter-reserve"],
  ["平準化", "line-machine-balance"],
  ["隣接 輸送", "neighbor-unit-transfer"],
  ["ＡＢＣ　２３３　Ｆ", "leaf-routed-edge-swaps"],
]) {
  const row = rows.find(row => row.id === id);
  a.ok(row, id);
  a.ok(matches(row, query), query + " should find " + id);
}
a.notEqual(searchText("subarray"), searchText("subsequence"));
a.equal(searchText("隣接する要素を交換"), searchText("隣接交換"));
a.equal(searchText("⊕"), searchText("排他的論理和"));
a.equal(searchText("一要素を取り除く"), searchText("1要素を削除"));
a.notEqual(searchText("十一要素"), searchText("十1要素"));
a.ok(!matchIndex(searchIndex("MaximumStrictRange LISLength"), searchWords("mst")));
a.ok(matchIndex(searchIndex("MaximumStrictRange LISLength"), searchWords("lis")));
a.ok(!matchIndex(searchIndex("TropicalCycleGraph"), searchWords("lca")));
a.ok(matchIndex(searchIndex("OfflineLCA"), searchWords("lca")));
a.ok(!matches({title: "経過日数の記録を訂正", problem: "日程", result: "回数", id: "example", path: "a.hpp", aliases: []}, "在庫"));
a.ok(!matches({title: "最小回数", problem: "上限超過は未判定", result: "回数", id: "example", path: "a.hpp", aliases: []}, "使用回数 上限"));
for (const row of rows) for (const alias of [row.id, row.title, ...row.aliases])
  a.ok(matches(row, alias), row.id + ": " + alias);
console.log(rows.length + " operations retain every title/ID/alias; synonyms and concrete constraint queries match");
