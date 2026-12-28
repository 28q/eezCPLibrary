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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistrictWastedVoteLedger.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistrictWastedVoteLedger.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistrictWastedVoteLedger.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistrictWastedVoteLedger.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DistrictVoteLedger {\n  struct Row {\n    bool a_wins;\n    std::uint64_t\
    \ wasted_a, wasted_b;\n  };\n  std::vector<Row> district;\n  std::uint64_t gap_numerator\
    \ = 0, total = 0;\n};\ninline DistrictVoteLedger district_wasted_vote_ledger(\n\
    \    std::size_t n,\n    std::span<const std::tuple<std::size_t, std::uint32_t,\
    \ std::uint32_t>> precincts) {\n  using U = std::uint64_t;\n  std::vector<std::pair<U,\
    \ U>> v(n);\n  for (auto [d, a, b] : precincts) {\n    auto &z = v.at(d);\n  \
    \  z.first += a;\n    z.second += b;\n  }\n  DistrictVoteLedger out;\n  U wa =\
    \ 0, wb = 0;\n  for (auto [a, b] : v) {\n    if (a == b) {\n      throw std::invalid_argument(\"\
    tied district\");\n    }\n    auto total = a + b, win = total / 2 + 1;\n    bool\
    \ first = a > b;\n    auto x = first ? a - win : a, y = first ? b : b - win;\n\
    \    out.district.push_back({first, x, y});\n    out.total += total;\n    wa +=\
    \ x;\n    wb += y;\n  }\n  out.gap_numerator = wa >= wb ? wa - wb : wb - wa;\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistrictWastedVoteLedger.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistrictWastedVoteLedger.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct DistrictVoteLedger {\n  struct Row {\n    bool a_wins;\n    std::uint64_t\
    \ wasted_a, wasted_b;\n  };\n  std::vector<Row> district;\n  std::uint64_t gap_numerator\
    \ = 0, total = 0;\n};\ninline DistrictVoteLedger district_wasted_vote_ledger(\n\
    \    std::size_t n,\n    std::span<const std::tuple<std::size_t, std::uint32_t,\
    \ std::uint32_t>> precincts) {\n  using U = std::uint64_t;\n  std::vector<std::pair<U,\
    \ U>> v(n);\n  for (auto [d, a, b] : precincts) {\n    auto &z = v.at(d);\n  \
    \  z.first += a;\n    z.second += b;\n  }\n  DistrictVoteLedger out;\n  U wa =\
    \ 0, wb = 0;\n  for (auto [a, b] : v) {\n    if (a == b) {\n      throw std::invalid_argument(\"\
    tied district\");\n    }\n    auto total = a + b, win = total / 2 + 1;\n    bool\
    \ first = a > b;\n    auto x = first ? a - win : a, y = first ? b : b - win;\n\
    \    out.district.push_back({first, x, y});\n    out.total += total;\n    wa +=\
    \ x;\n    wb += y;\n  }\n  out.gap_numerator = wa >= wb ? wa - wb : wb - wa;\n\
    \  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistrictWastedVoteLedger.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistrictWastedVoteLedger.hpp
layout: document
title: "\u5730\u533A\u5225\u306E\u6295\u7968\u8A18\u9332\u304B\u3089\u52DD\u8005\u3068\
  \u4F59\u5270\u7968\u30FB\u6B7B\u7968\u3092\u96C6\u8A08\u3059\u308B"
---

地区IDと二候補の票数が投票所ごとに与えられる。各地区につき、敗者の全票と勝者の過半数に要る票を超えた分を数える。 地区ごとの勝者・両候補の無効用票と、合計差の絶対値・総投票数を返す。比はこの二整数の商。

## API

<code>district_wasted_vote_ledger(n,precincts)</code>。地区は0始まり。同票・空の地区は例外。票は非負32ビット、全合計は64ビットに収まること。

~~~cpp
#include "daily/algorithm/DistrictWastedVoteLedger.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::tuple<std::size_t,std::uint32_t,std::uint32_t>>p{ {0,7,3},{0,1,0} };auto r=district_wasted_vote_ledger(1,p);assert(r.district[0].wasted_a==2 && r.gap_numerator==1);
}
~~~

## 正当性と計算量

地区の勝者を決めるのは地区内の票の合計で、投票所の分割に依存しない。勝者には過半数に必要な分だけを有効として残す。

地区数 $D$、投票所数 $P$ に対して時間 $O(D+P)$、空間 $O(D)$。
