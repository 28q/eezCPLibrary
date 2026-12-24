"use strict";
const {canonical,words} = require(require("node:path").resolve(process.argv[2]));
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
