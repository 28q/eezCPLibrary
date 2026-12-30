"use strict";

const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const {operationMap, catalogCategory, catalogLabel, makeSearchRecord, parseQuery, searchScore, compareSearchResults, topicMatches, topics} =
  require(path.resolve(process.argv[2]));
const fixtures = JSON.parse(fs.readFileSync(process.argv[3], "utf8"));

const manifestDir = path.join(__dirname, "static/_data/sequence_operations");
const operations = operationMap(fs.readdirSync(manifestDir).filter(f => f.endsWith(".json"))
  .flatMap(f => JSON.parse(fs.readFileSync(path.join(manifestDir, f), "utf8"))));

const records = fixtures.map(([attrs, problem], index) => {
  const dataset = Object.fromEntries(Object.entries(attrs)
    .filter(([name]) => name.startsWith("data-"))
    .map(([name, value]) => [name.slice(5).replace(/-([a-z])/g, (_, c) => c.toUpperCase()), value]));
  return makeSearchRecord({
    dataset,
    hasAttribute: name => Object.hasOwn(attrs, name),
    querySelector: () => problem ? {textContent: problem} : null
  }, index, operations);
});

function top(query, mode = "guide") {
  const parsed = parseQuery(query);
  return records.filter(r => r.card.dataset.kind === "library")
    .map(record => ({...record, score: searchScore(record, parsed, mode)}))
    .filter(record => record.score >= 0)
    .sort((a, b) => compareSearchResults(a, b, parsed, mode))
    .map(record => record.path);
}

// Generated metadata can change card order after deployment. Recreate the
// equal-score case with the less specific card earlier than the exact alias,
// regardless of ordering or how much metadata the PR preview already has.
{
  const exact = records.find(r => r.path === "daily/algorithm/FixedStrideSwapPlan.hpp");
  const partial = records.find(r => r.path === "daily/algorithm/BlockRearrangementPlans.hpp");
  assert.ok(exact && partial);
  const query = parseQuery("Ｋ　ａｐａｒｔ");
  const winner = {...exact, score: 64, index: 1}, earlier = {...partial, score: 64, index: 0};
  assert.ok(winner.exactOperationAliases.has(query.key));
  assert.ok(!earlier.exactOperationAliases.has(query.key));
  for (const mode of ["guide", "full"]) {
    assert.ok(compareSearchResults(winner, earlier, query, mode) < 0);
    assert.ok(compareSearchResults({...winner, score: 63}, earlier, query, mode) > 0);
  }
  assert.ok(compareSearchResults(winner, earlier, query, "title") > 0);
  assert.ok(compareSearchResults(winner, earlier, parseQuery(""), "guide") > 0);
  assert.ok(compareSearchResults(winner, earlier, parseQuery("apart"), "guide") > 0);
  assert.equal(top("k apart")[0], exact.path);
}

// Standalone contest adapters have no PROBLEM marker and upstream can return
// them as library pages. Keep filename/title search working under Tests, not
// competing with the reusable header in problem-first library search.
for (const r of records.filter(r => r.path.startsWith("verification/"))) {
  assert.equal(r.card.dataset.kind, "verification", r.path);
  const name = r.path.split("/").pop();
  assert.ok(searchScore(r, parseQuery(name), "title") >= 0, name);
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
  ["daily/algorithm/RectangleCornerFlips.hpp", "daily/algorithm/grid-transform"],
  ["daily/string/DirectionalTokenSlide.hpp", "daily/string/transform"],
  ["daily/algorithm/UnitRangeAdditionTransform.hpp", "daily/sequence/transform"],
  ["daily/algorithm/SwapRearrangement.hpp", "daily/sequence/transform"],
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

// These named operations share words such as "swap", "sort" and "move".
// Use user-facing, distinguishing phrases rather than asserting one universal
// winner for generic searches. Older gh-pages previews may lack a new header.
const operationCases = [
  ["string/DirectionalTokenSlide", "string", "駒の移動 空白", "LR blank"],
  ["algorithm/OneIntervalRearrangement", "sequence", "区間を一回だけ反転", "one reversal"],
  ["algorithm/UnitRangeAdditionTransform", "sequence", "区間に1を足す", "range increment decrement"],
  ["algorithm/SwapRearrangement", "sequence", "交換 グラフ 連結成分", "swap edges connected components"],
  ["algorithm/MoveToEndTransform", "sequence", "先頭 末尾 移動", "move to either end"],
  ["string/BinaryPrefixReverseComplement", "string", "接頭辞 逆順 ビット反転", "prefix reverse complement"],
  ["algorithm/FixedMaskIntervalXor", "sequence", "固定マスク 区間XOR", "K consecutive bit flips"],
  ["algorithm/SingleSequenceSplice", "sequence", "一要素の抜き挿し", "erase insert splice"],
  ["algorithm/FixedStrideSwapPlan", "sequence", "距離kの交換", "k apart"],
  ["algorithm/StarSwapPlan", "sequence", "中心との交換", "hub pivot"],
  ["algorithm/NeighborUnitTransfer", "sequence", "隣接移送 円環", "unit transfer circular"],
  ["algorithm/SingleElementRelocation", "sequence", "任意位置へ移動", "Ulam distance"],
  ["algorithm/SingleStableSortIntervals", "sequence", "区間安定ソート", "one stable sort interval"],
  ["string/GlobalSymbolReplacementPlan", "string", "文字を一斉に置き換える", "global symbol replacement"],
  ["algorithm/IntervalExtremumOverwrite", "sequence", "区間を最大値で上書き", "range maximum overwrite"],
  ["algorithm/RectangleCornerFlips", "grid", "長方形の四隅を反転", "rectangle corner flips"],
  ["algorithm/StablePartitionRounds", "sequence", "安定二分割の最小回数", "inverse riffle shuffle"],
  ["algorithm/TwoRoundSwapPlan", "sequence", "決められたペアで二段階交換", "two matching layers"],
  ["algorithm/AdjacentTripleRotation", "sequence", "隣り合う3要素を巡回シフト", "adjacent triple rotation"],
  ["algorithm/SingleRailwayStack", "sequence", "スタックの最小容量", "railway stack permutation"],
  ["algorithm/PancakePrefixRearrangement", "sequence", "接頭辞を逆順にする", "pancake prefix reversal"],
  ["algorithm/ValueGapSwapIndex", "sequence", "値の差が小さいときだけ交換", "allowed value difference"],
  ["algorithm/ParallelSwapRounds", "sequence", "同時交換の最小ラウンド数", "parallel swaps"],
  ["algorithm/LeafRoutedEdgeSwaps", "sequence", "辺番号を出力", "bounded swaps spanning tree", "ABC233 F"],
];
const transformChips = ["sequence", "string"].map(id => {
  const topic = topics.find(t => t.id === id);
  const child = topic.children.find(c => c[0] === "transform");
  assert.ok(child, id + " transform chip");
  return [topic,child];
});
let operationRecords = 0, operationRanks = 0;
for (const [stem, family, ...queries] of operationCases) {
  const file = "daily/" + stem + ".hpp";
  const category = family === "grid" ? "daily/algorithm/grid-transform" : "daily/" + family + "/transform";
  assert.equal(catalogCategory(file), category, file);
  const record = records.find(r => r.path === file);
  if (!record) continue;
  ++operationRecords;
  assert.ok(problemGuides[file]?.tags, file + " guide is missing");
  assert.equal(record.card.dataset.guideProblem, problemGuides[file].problem, file);
  for (const [topic, child] of transformChips)
    assert.equal(topicMatches(topic, record, child), topic.id === family, file + " in " + topic.id);
  for (const query of queries) {
    assert.equal(top(query)[0], file, query);
    ++operationRanks;
  }
}
console.log(operationRanks + " bilingual/problem-ID rankings and both transform chips for "
  + operationRecords + "/" + operationCases.length + " available named operation cards");

for (const [file, ops] of operations) {
  const record = records.find(r => r.path === file);
  assert.ok(record, "missing named operation on the rendered homepage: " + file);
  const broad = ops[0].family === "text" ? "string" : ops[0].family === "grid" ? "grid" : "sequence";
  for (const [topic, child] of transformChips) {
    assert.equal(topicMatches(topic, record), topic.id === broad, file + " broad " + topic.id);
    assert.equal(topicMatches(topic, record, child), topic.id === broad, file + " transform " + topic.id);
  }
  for (const op of ops) {
    for (const title of [op.id, op.title]) {
      assert.ok(searchScore(record, parseQuery(title), "title") >= 0, file + ": " + title);
    }
    for (const alias of [op.id, op.title, ...op.aliases])
      assert.ok(searchScore(record, parseQuery(alias), "guide") >= 0, file + ": " + alias);
  }
}

// End-to-end judge-ID queries across the six lanes, using the actual home cards.
// The aliases may be authored with different spacing from a contestant's input.
for (const [query, name] of [
  ["ＢＯＪ 3006", "daily/algorithm/PermutationConstructionPuzzles.hpp"],
  ["CF 1481_C", "daily/algorithm/OrderedPointRepainting.hpp"],
  ["ABC259C", "daily/string/RunStretchPlan.hpp"],
  ["LeetCode-2616", "daily/algorithm/PairDifferenceBottleneck.hpp"],
  ["差ボトルネック", "daily/algorithm/PairDifferenceBottleneck.hpp"],
  ["abc-351-d", "daily/algorithm/StickyMagnetGrid.hpp"],
  ["ＡＢＣ３２０＿Ｅ", "daily/algorithm/ReturningWorkerDispatch.hpp"],
]) assert.equal(top(query)[0], name, query);

// Queries typed by contestants often use acronyms, Japanese transliterations,
// operation notation or a judge URL, rather than the guide's exact wording.
// Prefer the conventional general-purpose header over incidental substrings.
const relevanceChecks = [
  ["最短路", "daily/graph/ShortestPath.hpp"],
  ["ダイクストラ", "daily/graph/ShortestPath.hpp"],
  ["BFS", "daily/graph/ShortestPath.hpp"],
  ["DFS", "daily/graph/GraphAlgorithms.hpp"],
  ["ワーシャルフロイド", "daily/graph/FloydWarshall.hpp"],
  ["MST", "daily/graph/KruskalForest.hpp"],
  ["最小全域木", "daily/graph/KruskalForest.hpp"],
  ["二部マッチング", "daily/graph/BipartiteMatching.hpp"],
  ["トポロジカルソート", "daily/graph/TopologicalSort.hpp"],
  ["HLD", "daily/tree/HeavyLightDecomposition.hpp"],
  ["RMQ", "daily/data-structure/RangeExtremumIndex.hpp"],
  ["区間の最小値", "daily/data-structure/RangeExtremumIndex.hpp"],
  ["累積和", "daily/data-structure/PrefixSum.hpp"],
  ["range sum", "daily/data-structure/PrefixSum.hpp"],
  ["区間和 一点加算", "daily/data-structure/FenwickTree.hpp"],
  ["一点更新 区間和", "daily/data-structure/FenwickTree.hpp"],
  ["range add range sum", "daily/data-structure/FenwickTree.hpp"],
  ["2次元セグ木", "daily/data-structure/DenseSegmentTree2D.hpp"],
  ["転倒数", "daily/algorithm/InversionCount.hpp"],
  ["inversion count", "daily/algorithm/InversionCount.hpp"],
  ["dynamic WM", "fast/data-structure/DynamicWaveletMatrix.hpp"],
  ["区間第k小", "daily/data-structure/WaveletMatrix.hpp"],
  ["suffix array", "daily/string/SuffixIndex.hpp"],
  ["サフィックス配列", "daily/string/SuffixIndex.hpp"],
  ["ＫＭＰ", "daily/string/PrefixFunction.hpp"],
  ["Z algorithm", "daily/string/ZAlgorithm.hpp"],
  ["LCS", "daily/algorithm/LongestCommonSubsequence.hpp"],
  ["LIS", "daily/algorithm/LongestIncreasingSubsequence.hpp"],
  ["minimum edit distance", "daily/string/EditDistance.hpp"],
  ["NTT", "daily/convolution/ntt998.hpp"],
  ["FFT", "daily/convolution/FourierTransform.hpp"],
  ["多項式 合成", "daily/fps/SeriesComposition.hpp"],
  ["polynomial composition", "daily/fps/SeriesComposition.hpp"],
  ["ベルレカンプマッセイ", "daily/dp/BerlekampMassey.hpp"],
  ["BM", "daily/dp/BerlekampMassey.hpp"],
  ["CHT", "daily/optimization/MonotoneConvexHullTrick.hpp"],
  ["CRT", "daily/math/ChineseRemainder.hpp"],
  ["nCk", "daily/math/PrimeCombinatorics.hpp"],
  ["xor basis", "daily/linear-algebra/XorBasis.hpp"],
  ["部分和問題", "daily/dp/BitsetSubsetSum.hpp"],
  ["単体法", "daily/optimization/SimplexLinearProgram.hpp"],
  ["整数計画", "fast/optimization/BoundedILP2.hpp"],
  ["点と直線の距離", "daily/geometry/PlanarProjection.hpp"],
  ["隣接交換最小回数", "daily/algorithm/InversionCount.hpp"],
  ["Library Checker range_affine_range_sum", "daily/data-structure/LazySegmentTree.hpp"],
  ["https://judge.yosupo.jp/problem/range_affine_range_sum", "daily/data-structure/LazySegmentTree.hpp"],
  ["https://atcoder.jp/contests/abc233/tasks/abc233_f", "daily/algorithm/LeafRoutedEdgeSwaps.hpp"],
];
for (const [query, file] of relevanceChecks) {
  assert.ok(records.some(r => r.card.dataset.kind === "library" && r.path === file), file);
  assert.equal(top(query)[0], file, query);
}

function synthetic(title, file, tags = "", body = "", rows = []) {
  const card = {
    dataset: {kind: "library", title, path: "daily/algorithm/" + file + ".hpp", tags, guideProblem: body},
    hasAttribute: () => true,
    querySelector: () => null
  };
  return makeSearchRecord(card, 0, operationMap(rows));
}
const falseAcronyms = synthetic("MaximumStrict TropicalCycle BalancedPlaylist", "MaximumStrictTropicalBalancedPlaylist", "maximum strict interval", "maximumstrict tropicalcycle");
for (const query of ["MST", "LCA", "LIS"]) {
  for (const mode of ["title", "guide", "full"])
    assert.equal(searchScore(falseAcronyms, parseQuery(query), mode, "maximumstrict tropicalcycle balancedplaylist"), -1, query + " is an accidental substring");
}
const actualAcronym = synthetic("求める LCA", "CustomLCAHelper");
assert.ok(searchScore(actualAcronym, parseQuery("LCA"), "title") >= 0);
assert.equal(searchScore(actualAcronym, parseQuery("LCA ZZZZX9"), "guide"), -1);

const samePath = "daily/algorithm/SyntheticOperationCollection.hpp";
const collection = synthetic("操作をまとめる", "SyntheticOperationCollection", "", "", [
  {path: samePath, id: "prime-check", title: "素数判定", aliases: ["素数"], problem: "素数か判定", result: ""},
  {path: samePath, id: "palindrome-check", title: "回文判定", aliases: ["回文"], problem: "回文か判定", result: ""}
]);
assert.ok(searchScore(collection, parseQuery("素数 判定"), "guide") >= 0);
assert.ok(searchScore(collection, parseQuery("回文 判定"), "guide") >= 0);
const formulaPath = "daily/algorithm/MathematicalOperationCollection.hpp";
const formulaTitle = "選択数 k に依存する費用 a_i+k b_i の予算内最大部分集合";
const formulaAlias = "a_i+k b_i、予算制約";
const mathematical = synthetic("数式を含む問題の集合", "MathematicalOperationCollection", "", "", [{
  path: formulaPath, id: "formula-budget", title: formulaTitle,
  aliases: [formulaAlias], problem: "整数列に対して部分集合を選ぶ", result: ""
}]);
assert.ok(searchScore(mathematical, parseQuery(formulaTitle), "title") >= 180,
  "Exact authored title must match even with +, underscores and short math symbols");
assert.ok(searchScore(mathematical, parseQuery(formulaAlias), "guide") >= 170,
  "Exact authored alias must retain mathematical punctuation");
assert.notEqual(parseQuery(formulaTitle).exactKey, parseQuery(formulaTitle.replace("+", "-")).exactKey);
assert.ok(mathematical.exactOperationAliases.has(parseQuery(formulaAlias).exactKey));
assert.ok(!mathematical.exactOperationAliases.has(parseQuery(formulaAlias.replace("+", "-")).exactKey));
assert.notEqual(parseQuery(formulaTitle.replace("+", "-")).exactKey, parseQuery(formulaTitle.replace("+", " ")).exactKey);
for (const mode of ["title", "guide"])
  assert.equal(searchScore(collection, parseQuery("素数 回文"), mode), -1,
    "Do not join keywords from different operations sharing a header");

const singleProblem = synthetic("異なる文字を数える", "DistinctLetters", "文字 個数");
const problemRecord = {...singleProblem, path: "daily/graph/ShortestPath.hpp", file: "distinctletters",
  card: {...singleProblem.card, dataset: {...singleProblem.card.dataset, kind: "problem"}}};
assert.equal(searchScore(problemRecord, parseQuery("ShortestPath"), "title"), -1,
  "Problem search must not inherit the implementation filename as its title");
assert.equal(searchScore(problemRecord, parseQuery("最短路"), "guide"), -1);
assert.ok(searchScore(problemRecord, parseQuery("異なる文字"), "title") >= 0);
console.log(relevanceChecks.length + " CP terminology/judge URL top-result checks; acronym, strict query and cross-operation/type isolation checks");
