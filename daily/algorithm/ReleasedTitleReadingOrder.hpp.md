---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTitleReadingOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReleasedTitleReadingOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReleasedTitleReadingOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTitleReadingOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <queue>\n#include <span>\n#include <string>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ReleasedTitleBook {\n  std::uint32_t arrival;\n  std::string\
    \ title;\n  std::uint32_t length;\n};\ninline std::vector<std::uint64_t>\nreleased_title_reading_order(std::span<const\
    \ ReleasedTitleBook> books) {\n  std::vector<std::size_t> idx(books.size());\n\
    \  std::iota(idx.begin(), idx.end(), std::size_t{0});\n  std::sort(idx.begin(),\
    \ idx.end(),\n            [&](auto i, auto j) { return books[i].arrival < books[j].arrival;\
    \ });\n  auto cmp = [&](auto i, auto j) {\n    return books[i].title != books[j].title\
    \ ? books[i].title > books[j].title : i > j;\n  };\n  std::priority_queue<std::size_t,\
    \ std::vector<std::size_t>, decltype(cmp)> q(cmp);\n  std::vector<std::uint64_t>\
    \ out(books.size());\n  std::uint64_t now = 0;\n  std::size_t i = 0;\n  while\
    \ (i < idx.size() || !q.empty()) {\n    if (q.empty()) {\n      now = std::max(now,\
    \ std::uint64_t(books[idx[i]].arrival));\n    }\n    while (i < idx.size() &&\
    \ books[idx[i]].arrival <= now) {\n      q.push(idx[i++]);\n    }\n    auto j\
    \ = q.top();\n    q.pop();\n    now += books[j].length;\n    out[j] = now;\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReleasedTitleReadingOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTitleReadingOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <queue>\n#include <span>\n#include <string>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ReleasedTitleBook {\n  std::uint32_t arrival;\n  std::string\
    \ title;\n  std::uint32_t length;\n};\ninline std::vector<std::uint64_t>\nreleased_title_reading_order(std::span<const\
    \ ReleasedTitleBook> books) {\n  std::vector<std::size_t> idx(books.size());\n\
    \  std::iota(idx.begin(), idx.end(), std::size_t{0});\n  std::sort(idx.begin(),\
    \ idx.end(),\n            [&](auto i, auto j) { return books[i].arrival < books[j].arrival;\
    \ });\n  auto cmp = [&](auto i, auto j) {\n    return books[i].title != books[j].title\
    \ ? books[i].title > books[j].title : i > j;\n  };\n  std::priority_queue<std::size_t,\
    \ std::vector<std::size_t>, decltype(cmp)> q(cmp);\n  std::vector<std::uint64_t>\
    \ out(books.size());\n  std::uint64_t now = 0;\n  std::size_t i = 0;\n  while\
    \ (i < idx.size() || !q.empty()) {\n    if (q.empty()) {\n      now = std::max(now,\
    \ std::uint64_t(books[idx[i]].arrival));\n    }\n    while (i < idx.size() &&\
    \ books[idx[i]].arrival <= now) {\n      q.push(idx[i++]);\n    }\n    auto j\
    \ = q.top();\n    q.pop();\n    now += books[j].length;\n    out[j] = now;\n \
    \ }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReleasedTitleReadingOrder.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReleasedTitleReadingOrder.hpp
layout: document
title: "\u6642\u523B\u4ED8\u304D\u3067\u5897\u3048\u308B\u672C\u3092\u984C\u540D\u9806\
  \u306B\u8AAD\u307F\u3001\u5404\u518A\u306E\u8AAD\u4E86\u6642\u523B\u3092\u6C42\u3081\
  \u308B"
---

各冊の到着時刻・題名・長さに対して、手が空くと到着済みのうち題名が最小の本を選び、途中で中断しない。 入力順に各冊の読了時刻を返す。同じ題名の本は入力順を優先する。

## API

<code>released_title_reading_order(books)</code>。時刻と長さは非負32ビット。読了時刻ちょうどに届く本も次の候補に含める。

~~~cpp
#include "daily/algorithm/ReleasedTitleReadingOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<ReleasedTitleBook>b{ {0,"Z",2},{0,"B",3},{3,"A",1} };assert((released_title_reading_order(b)==std::vector<std::uint64_t>{6,3,4}));
}
~~~

## 正当性と計算量

未到着の本は到着順に処理する。手が空いた時刻までに到着したすべてを題名順の集合に移し、その先頭を読めば指定の規則通り。集合が空なら次の到着を待つ。

時間 $O(N\log N)$、空間 $O(N)$。題名比較を除く。
