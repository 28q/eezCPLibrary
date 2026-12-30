"use strict";
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const {
  operationMap, catalogCategory, makeSearchRecord, makeProblemRecords, matchesFacets,
  categoryCounts, parseQuery, searchScore
} = require(path.resolve(process.argv[2]));
const baseUrl = "https://example.invalid/eezCPLibrary/";
const op = (id, family, title, source, anchor, alias) => ({
  id, family, title, path: source, anchor, aliases: [alias],
  problem: title + "の条件が与えられる。", result: "答えを求める。"
});
const rows = [
  op("unique-alpha", "perm", "アルファ置換の最小回数", "daily/algorithm/SwapRearrangement.hpp", "alpha", "ABC999A"),
  op("unique-beta", "perm", "ベータ置換の可否判定", "daily/algorithm/SwapRearrangement.hpp", "beta", "ABC999B")
];
const operations = operationMap(rows);
const byPath = operations.get(rows[0].path);
function library(source, status, index, examples = {}) {
  const dataset = {
    kind: "library", path: source, status,
    category: catalogCategory(source, operations.get(source)?.[0]?.family),
    title: source.split("/").at(-1), tags: "", guideExamples: JSON.stringify(examples)
  };
  return makeSearchRecord({dataset, hasAttribute: () => true, querySelector: () => null}, index, operations);
}
const libraries = [
  library(rows[0].path, "verified", 0, {point_add_range_sum: "verify/a.test.cpp"}),
  library("fast/data-structure/SegmentTree.hpp", "failed", 1, {point_add_range_sum: "verify/b.test.cpp"})
];
const problems = makeProblemRecords(libraries, operations, baseUrl);
assert.equal(problems.length, 3);
const [alpha, beta, judge] = problems;
assert.equal(alpha.problemEntry.href, baseUrl + rows[0].path + ".html#alpha");
assert.equal(beta.problemEntry.href, baseUrl + rows[1].path + ".html#beta");
assert.equal(alpha.operationRows.length, 1);
assert.equal(alpha.operationRows[0], byPath[0]);
assert.equal(alpha.namedTitles.size, 2);
assert.ok(searchScore(alpha, parseQuery("unique-alpha"), "title") >= 0);
assert.equal(searchScore(beta, parseQuery("unique-alpha"), "title"), -1);
assert.ok(searchScore(alpha, parseQuery("ABC999A"), "guide") >= 0);
assert.equal(searchScore(beta, parseQuery("ABC999A"), "guide"), -1);
for (const q of ["ABC999A", "ＡＢＣ ９９９ Ａ", "https://atcoder.jp/contests/abc999/tasks/abc999_a"]) {
  assert.ok(searchScore(alpha, parseQuery(q), "title") >= 0, q);
  assert.equal(searchScore(beta, parseQuery(q), "title"), -1, q);
}
assert.equal(searchScore(libraries[0], parseQuery("ABC999A"), "title"), -1, "library title remains title-only");
assert.equal(searchScore(alpha, parseQuery("ABC999A ZZZZX9"), "title"), -1, "extra terms must not be dropped");
assert.equal(parseQuery("https://codeforces.com/problemset/problem/1671/D").key, "cf1671d");
assert.equal(parseQuery("https://codeforces.com/contest/1671/problem/D").key, "cf1671d");
assert.equal(judge.problemEntry.href, "https://judge.yosupo.jp/problem/point_add_range_sum");
assert.equal(judge.parents.length, 2);
assert.ok(searchScore(judge, parseQuery("point_add_range_sum"), "title") >= 0);
assert.deepEqual(judge.operationRows, []);

const facets = {status: "all", category: "all", topic: null, child: null};
assert.ok(matchesFacets(judge, {...facets, category: "daily", status: "verified"}));
assert.ok(matchesFacets(judge, {...facets, category: "fast", status: "failed"}));
assert.ok(!matchesFacets(judge, {...facets, category: "daily", status: "failed"}));
assert.ok(matchesFacets(alpha, {...facets, category: "daily/sequence/transform"}));
assert.ok(!matchesFacets(alpha, {...facets, category: "fast"}));
const counts = categoryCounts([...libraries, ...problems]);
assert.equal(counts.get("problem:daily"), 3);
assert.equal(counts.get("problem:fast"), 1);
assert.equal(counts.get("all:daily"), 4);
assert.equal(counts.get("library:daily"), 1);
console.log("PASS independent problem titles, aliases, anchors, judge de-duplication and combined facets");

// Exercise every named operation from the rendered homepage, not just the
// synthetic examples above. A record must refer only to its own operation.
if (process.argv[3]) {
  const manifest = path.join(__dirname, "../../static/_data/sequence_operations");
  const allOps = fs.readdirSync(manifest).filter(f => f.endsWith(".json"))
    .flatMap(f => JSON.parse(fs.readFileSync(path.join(manifest, f), "utf8")));
  const opMap = operationMap(allOps);
  const actual = JSON.parse(fs.readFileSync(process.argv[3], "utf8")).map(([attrs, statement], i) => {
    const dataset = Object.fromEntries(Object.entries(attrs).filter(([k]) => k.startsWith("data-"))
      .map(([k, v]) => [k.slice(5).replace(/-([a-z])/g, (_, c) => c.toUpperCase()), v]));
    if (dataset.kind === "library") dataset.category = catalogCategory(dataset.path, opMap.get(dataset.path)?.[0]?.family);
    return makeSearchRecord({dataset, hasAttribute: k => Object.hasOwn(attrs, k),
      querySelector: () => statement ? {textContent: statement} : null}, i, opMap);
  });
  const testPath = /^(?:tests|benchmarks|verify|verification)\//u;
  for (const record of actual) {
    if (testPath.test(record.path)) assert.equal(record.card.dataset.kind, "verification", record.path);
    else if (record.path.endsWith(".hpp")) assert.equal(record.card.dataset.kind, "library", record.path);
  }
  const found = makeProblemRecords(actual, opMap, baseUrl);
  const operationProblems = found.filter(r => r.problemEntry.source === "operation");
  const judgeProblems = found.filter(r => r.problemEntry.source === "judge");
  assert.equal(operationProblems.length, allOps.length);
  assert.equal(new Set(operationProblems.map(r => r.problemEntry.id)).size, allOps.length);
  for (const record of operationProblems) {
    assert.equal(record.operationRows.length, 1, record.problemEntry.id);
    assert.equal(record.operationRows[0].id, record.problemEntry.id);
    assert.ok(searchScore(record, parseQuery(record.problemEntry.id), "title") >= 0, record.problemEntry.id);
    for (const alias of record.operationRows[0].aliases) {
      const q = parseQuery(alias);
      if (/^(?:(?:abc|arc|agc|ahc|cf)\d{1,6}[a-z]\d?|(?:lc|cses|uva|aoj|poj|boj)\d{1,7})$/u.test(q.key))
        assert.ok(searchScore(record, q, "title") >= 0, alias);
    }
    const url = new URL(record.problemEntry.href);
    assert.equal(url.pathname, "/" + "eezCPLibrary/" + record.path + ".html");
    assert.equal(decodeURIComponent(url.hash.slice(1)), record.operationRows[0].anchor || "");
  }
  assert.ok(judgeProblems.length > 0, "Jekyll guide.examples attributes must be rendered");
  assert.equal(new Set(judgeProblems.map(r => r.problemEntry.id)).size, judgeProblems.length);
  console.log(`PASS rendered ${operationProblems.length} individual operation IDs and ${judgeProblems.length} distinct Library Checker IDs`);
}
