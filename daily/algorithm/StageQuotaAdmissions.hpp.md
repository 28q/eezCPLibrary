---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StageQuotaAdmissions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StageQuotaAdmissions.hpp
  bundledCode: "#line 2 \"daily/algorithm/StageQuotaAdmissions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StageQuotaAdmissions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct AdmissionRound {\n    std::size_t seats;\n  \
    \  std::vector<std::int64_t> scores;\n};\nstruct StageAdmissionResult {\n    std::vector<std::optional<std::size_t>>\
    \ stage;\n    std::vector<std::vector<std::size_t>> by_stage;\n};\ninline StageAdmissionResult\
    \ stage_quota_admissions(std::size_t n, std::span<const AdmissionRound> rounds)\
    \ {\n    StageAdmissionResult z;\n    z.stage.resize(n);\n    for (auto const\
    \ &q : rounds) {\n        if (q.scores.size() != n)\n            throw std::invalid_argument(\"\
    one score per candidate\");\n        std::vector<std::size_t> ord;\n        for\
    \ (std::size_t i = 0; i < n; ++i)\n            if (!z.stage[i])\n            \
    \    ord.push_back(i);\n        std::sort(ord.begin(), ord.end(), [&](auto i,\
    \ auto j) {\n            return q.scores[i] == q.scores[j] ? i < j : q.scores[i]\
    \ > q.scores[j];\n        });\n        ord.resize(std::min(q.seats, ord.size()));\n\
    \        for (auto j : ord)\n            z.stage[j] = z.by_stage.size();\n   \
    \     z.by_stage.push_back(std::move(ord));\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StageQuotaAdmissions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StageQuotaAdmissions.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct AdmissionRound {\n    std::size_t seats;\n  \
    \  std::vector<std::int64_t> scores;\n};\nstruct StageAdmissionResult {\n    std::vector<std::optional<std::size_t>>\
    \ stage;\n    std::vector<std::vector<std::size_t>> by_stage;\n};\ninline StageAdmissionResult\
    \ stage_quota_admissions(std::size_t n, std::span<const AdmissionRound> rounds)\
    \ {\n    StageAdmissionResult z;\n    z.stage.resize(n);\n    for (auto const\
    \ &q : rounds) {\n        if (q.scores.size() != n)\n            throw std::invalid_argument(\"\
    one score per candidate\");\n        std::vector<std::size_t> ord;\n        for\
    \ (std::size_t i = 0; i < n; ++i)\n            if (!z.stage[i])\n            \
    \    ord.push_back(i);\n        std::sort(ord.begin(), ord.end(), [&](auto i,\
    \ auto j) {\n            return q.scores[i] == q.scores[j] ? i < j : q.scores[i]\
    \ > q.scores[j];\n        });\n        ord.resize(std::min(q.seats, ord.size()));\n\
    \        for (auto j : ord)\n            z.stage[j] = z.by_stage.size();\n   \
    \     z.by_stage.push_back(std::move(ord));\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StageQuotaAdmissions.hpp
  requiredBy:
  - tests/multiset_expansion_20_samples.cpp
  - tests/multiset_expansion_20.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StageQuotaAdmissions.hpp
layout: document
title: "\u8907\u6570\u306E\u8A55\u4FA1\u5217\u3068\u500B\u6570\u4E0A\u9650\u306B\u3088\
  \u308B\u6BB5\u968E\u7684\u306A\u8981\u7D20\u9078\u629E"
---

同じ候補者集合に対して複数段階の得点と定員が与えられる。段階順に、まだ採用されていない人を得点降順・同点なら元番号順で採る。 各候補の採用段階と段階別の採用順を返す。

## API

`stage_quota_admissions(n,stages)`。各段階の得点列は長さ $N$。定員に未選抜者数が足りない段階は全員を採用する。未採用者の段階は `nullopt`。

~~~cpp
#include "daily/algorithm/StageQuotaAdmissions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<AdmissionRound>a{ {1,{8,8,1}},{1,{9,2,7}} }; auto z=stage_quota_admissions(3,a); assert(z.stage[0]==0 && z.stage[2]==1 && !z.stage[1]);
}
~~~

## 正当性と計算量

各段階の直前に未採用者だけをその段階の順序でソートし、必要な先頭部分を確定する。前段階の採用は取り消せず、後段階での比較には含まれない。

段階数 $H$ に対し時間 $O(HN\log N)$、出力以外の空間 $O(N)$。
