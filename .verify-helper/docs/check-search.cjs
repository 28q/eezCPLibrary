"use strict";

const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const {catalogCategory, catalogLabel, makeSearchRecord, parseQuery, searchScore, topicMatches, topics} =
  require(path.resolve(process.argv[2]));
const fixtures = JSON.parse(fs.readFileSync(process.argv[3], "utf8"));

const records = fixtures.map(([attrs, problem], index) => {
  const dataset = Object.fromEntries(Object.entries(attrs)
    .filter(([name]) => name.startsWith("data-"))
    .map(([name, value]) => [name.slice(5).replace(/-([a-z])/g, (_, c) => c.toUpperCase()), value]));
  return makeSearchRecord({
    dataset,
    hasAttribute: name => Object.hasOwn(attrs, name),
    querySelector: () => problem ? {textContent: problem} : null
  }, index);
});

function top(query, mode = "guide") {
  const parsed = parseQuery(query);
  return records.filter(r => r.card.dataset.kind === "library")
    .map(record => [record, searchScore(record, parsed, mode)])
    .filter(([, score]) => score >= 0)
    .sort(([a, x], [b, y]) => y - x || Number(a.helper) - Number(b.helper) || a.index - b.index)
    .map(([record]) => record.path);
}

// New headers may not yet have a generated page in the preview checkout.
// Check every available FPS card, including the tags used in guide mode.
const readGuides = name => JSON.parse(fs.readFileSync(path.join(__dirname, "static/_data", name + ".json"), "utf8"));
const fpsGuides = readGuides("fps_search");
const problemGuides = readGuides("problems");
for (const file of Object.keys(fpsGuides)) {
  const guide = problemGuides[file] ?? fpsGuides[file];
  const record = records.find(r => r.path === file);
  if (!record) continue;
  const data = record.card.dataset;
  assert.equal(data.guideProblem, guide.problem, file);
  assert.equal(data.guideCost, guide.cost, file);
  assert.equal(data.guideHow, guide.search_how || guide.how, file);
  // The card appends exactly the declared verifier problem IDs as search tags.
  const expectedTags = [guide.tags, ...Object.keys(guide.examples ?? {})].join(" ").trim();
  assert.equal(data.tags.trim(), expectedTags, file);
}
for (const [q, name] of [
  ["合成逆関数", "SeriesComposition"],
  ["重極", "PartialFractions"],
  ["半オンライン", "OnlineSeries"],
  ["転倒数分布", "QPolynomial"],
  ["初到達", "TridiagonalWalk"],
  ["前進差分", "PolynomialSamples"]
]) {
  const file = "daily/fps/" + name + ".hpp";
  if (records.some(r => r.path === file)) assert.ok(top(q).includes(file), q);
}

const rankings = [
  ["せぐき", "daily/data-structure/SegmentTree.hpp"],
  ["セグ木", "daily/data-structure/SegmentTree.hpp"],
  ["seg tree", "daily/data-structure/SegmentTree.hpp"],
  ["ＳＥＧＴＲＥＥ", "daily/data-structure/SegmentTree.hpp"],
  ["segment tree", "daily/data-structure/SegmentTree.hpp"],
  ["dsu", "daily/data-structure/UnionFind.hpp"],
  ["SCC", "daily/graph/StronglyConnectedComponents.hpp"],
  ["区間加算 + 区間最小", "daily/data-structure/LazySegmentTree.hpp"],
  ["区間 更新 最小値", "daily/data-structure/LazySegmentTree.hpp"],
  ["点代入 区間最小", "daily/data-structure/SegmentTree.hpp"],
  ["木のパス上のk番目の頂点", "daily/tree/HeavyLightDecomposition.hpp"],
  ["線形漸化式", "daily/dp/LinearRecurrence.hpp"],
  ["回文", "daily/string/Manacher.hpp"]
];
for (const [query, expected] of rankings) {
  assert.equal(top(query)[0], expected, query);
}
for (const query of ["辺削除 連結", "k番目", "格子点", "区間スケジューリング", "offline dynamic connectivity"]) {
  assert.ok(top(query).length, query);
}
assert.equal(top("せぐき", "title")[0], "daily/data-structure/SegmentTree.hpp");
assert.deepEqual(top("木のパス上のk番目の頂点", "title"), []);
assert.deepEqual(top("文字列 ZZZZX9"), [], "unmatched terms must not be dropped");
const lattice = records.find(record => record.path === "fast/geometry/lattice.hpp");
assert.ok(lattice);
assert.equal(searchScore(lattice, parseQuery("namespace lattice"), "title", "namespace lattice"), -1);
assert.ok(searchScore(lattice, parseQuery("namespace lattice"), "full", "namespace lattice") >= 0);

const branches = [
  ["sequence", "rank", "daily/data-structure/WaveletMatrix.hpp"],
  ["graph", "connectivity", "daily/algorithm/OfflineLifetimes.hpp"],
  ["tree", "path", "daily/tree/HeavyLightDecomposition.hpp"],
  ["string", "palindrome", "daily/string/Manacher.hpp"],
  ["math", "recurrence", "daily/dp/LinearRecurrence.hpp"],
  ["geometry", "lattice", "fast/geometry/lattice.hpp"],
  ["optimization", "scheduling", "daily/data-structure/DynamicIntervalScheduling.hpp"]
];
for (const [id, childId, expected] of branches) {
  const topic = topics.find(topic => topic.id === id);
  const child = topic.children.find(child => child[0] === childId);
  const wide = records.filter(record => topicMatches(topic, record));
  const narrow = records.filter(record => topicMatches(topic, record, child));
  assert.ok(narrow.length > 0 && narrow.length < wide.length, id);
  assert.ok(narrow.some(record => record.path === expected), expected);
  assert.ok(narrow.every(record => record.card.dataset.kind === "library"), id);
}
console.log(`${rankings.length} top-result checks and ${branches.length} topic drill-down checks over ${records.length} cards`);

const categories = [
  ["daily/string/Manacher.hpp", "daily/string/palindrome"],
  ["daily/string/KMP.hpp", "daily/string/string-match"],
  ["fast/string/PalindromeDeque.hpp", "fast/string/palindrome"],
  ["daily/graph/StronglyConnectedComponents.hpp", "daily/graph/connectivity"],
  ["daily/graph/ShortestPath.hpp", "daily/graph/shortest-path"],
  ["fast/graph/NegativeEdgeSSSP.hpp", "fast/graph/shortest-path"],
  ["daily/graph/MaxFlow.hpp", "daily/flow-matching/flow"],
  ["daily/graph/BipartiteMatching.hpp", "daily/flow-matching/matching"],
  ["daily/tree/HeavyLightDecomposition.hpp", "daily/tree/tree-path"],
  ["daily/data-structure/SegmentTree.hpp", "daily/data-structure/segment-tree"],
  ["daily/data-structure/FenwickTree2D.hpp", "daily/two-dimensional"],
  ["daily/geometry/ConvexSurdLatticeIndex.hpp", "daily/geometry/lattice"],
  ["daily/dp/LinearRecurrence.hpp", "daily/polynomial/recurrence"],
  ["fast/convolution/Convolution64.hpp", "fast/polynomial/convolution"],
  ["daily/fps998.hpp", "daily/internal"],
  ["daily/graph/detail/WideGraphSum.hpp", "daily/internal"],
  ["geometry/lattice.hpp", "reference-files/compatibility"],
  ["tests/manacher.cpp", "reference-files/verification"]
];
for (const [file, category] of categories) {
  assert.equal(catalogCategory(file), category, file);
}
assert.equal(catalogLabel("daily/string/palindrome"), "daily / 文字列 / 回文");
for (const {card, path: file} of records) {
  if (card.dataset.kind !== "library") continue;
  const [tier, dir] = file.split("/");
  const category = catalogCategory(file);
  if (/^(?:daily|fast)\/string\/(?!detail\/).+\.hpp$/u.test(file)) {
    assert.equal(category.split("/").slice(0, 2).join("/"), tier + "/string", file);
  }
  if ((tier === "daily" || tier === "fast") && file.endsWith(".hpp")) {
    assert.ok(category.startsWith(tier + "/"), file);
    assert.ok(category.split("/").length <= 3, category);
  }
}
console.log(`${categories.length} catalog checks and whole-catalog tier/strings invariants`);
