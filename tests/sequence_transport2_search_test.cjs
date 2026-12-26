"use strict";
// Exercise every authored transport alias through the actual public engine.
// The card deliberately omits extra guide prose, so a missing match cannot be
// masked by a coincidentally similar phrase elsewhere on the page.
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const root = path.resolve(__dirname, "..");
const dir = path.join(root, ".verify-helper/docs/static/_data/sequence_operations");
const {operationMap, makeSearchRecord, searchScore, parseQuery} =
  require(path.join(root, ".verify-helper/docs/static/assets/js/site.js"));
const rows = fs.readdirSync(dir).filter(p => /^transport2_\d+\.json$/.test(p))
  .flatMap(p => JSON.parse(fs.readFileSync(path.join(dir, p), "utf8")));
const ops = operationMap(rows);
let checks = 0;
for (const row of rows) {
  const card = {dataset: {path: row.path, kind: "library", title: row.title},
    hasAttribute: () => false, querySelector: () => null};
  const record = makeSearchRecord(card, 0, ops);
  for (const alias of [row.id, row.title, ...row.aliases]) {
    assert.ok(searchScore(record, parseQuery(alias), "guide") >= 0, row.id + ": " + alias);
    ++checks;
  }
}
console.log(checks + " transport ID/title/alias queries matched their own guide");
