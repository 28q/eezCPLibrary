---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantSubjectStaffing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedundantSubjectStaffing.hpp
  bundledCode: "#line 2 \"daily/algorithm/RedundantSubjectStaffing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantSubjectStaffing.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StaffSkillOffer {\n    std::uint32_t wage, skills;\n    bool required;\n\
    };\ninline std::optional<std::uint64_t> redundant_subject_staffing(std::span<const\
    \ unsigned> demand,\n                                                        \
    \       std::span<const StaffSkillOffer> staff) {\n    using U = std::uint64_t;\n\
    \    if (demand.size() > 15 || staff.size() > 1000)\n        throw std::length_error(\"\
    staff dimensions\");\n    unsigned n = 1;\n    std::vector<unsigned> stride;\n\
    \    for (auto q : demand) {\n        if (q > 3 || n > 200000 / (q + 1))\n   \
    \         throw std::length_error(\"coverage states\");\n        stride.push_back(n);\n\
    \        n *= q + 1;\n    }\n    auto advance = [&](unsigned s, unsigned mask)\
    \ {\n        for (unsigned j = 0; j < demand.size(); ++j)\n            if ((mask\
    \ >> j & 1) && s / stride[j] % (demand[j] + 1) < demand[j])\n                s\
    \ += stride[j];\n        return s;\n    };\n    unsigned base = 0;\n    U wage\
    \ = 0;\n    for (auto t : staff) {\n        if (t.skills >> demand.size())\n \
    \           throw std::invalid_argument(\"unknown subject\");\n        if (t.required)\
    \ {\n            base = advance(base, t.skills);\n            wage += t.wage;\n\
    \        }\n    }\n    auto inf = std::numeric_limits<U>::max();\n    std::vector<U>\
    \ d(n, inf);\n    d[base] = wage;\n    for (auto t : staff)\n        if (!t.required)\n\
    \            for (unsigned s = n; s--;)\n                if (d[s] != inf) {\n\
    \                    auto to = advance(s, t.skills);\n                    d[to]\
    \ = std::min(d[to], d[s] + t.wage);\n                }\n    if (d.back() == inf)\n\
    \        return std::nullopt;\n    return d.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedundantSubjectStaffing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantSubjectStaffing.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct StaffSkillOffer {\n    std::uint32_t wage, skills;\n    bool required;\n\
    };\ninline std::optional<std::uint64_t> redundant_subject_staffing(std::span<const\
    \ unsigned> demand,\n                                                        \
    \       std::span<const StaffSkillOffer> staff) {\n    using U = std::uint64_t;\n\
    \    if (demand.size() > 15 || staff.size() > 1000)\n        throw std::length_error(\"\
    staff dimensions\");\n    unsigned n = 1;\n    std::vector<unsigned> stride;\n\
    \    for (auto q : demand) {\n        if (q > 3 || n > 200000 / (q + 1))\n   \
    \         throw std::length_error(\"coverage states\");\n        stride.push_back(n);\n\
    \        n *= q + 1;\n    }\n    auto advance = [&](unsigned s, unsigned mask)\
    \ {\n        for (unsigned j = 0; j < demand.size(); ++j)\n            if ((mask\
    \ >> j & 1) && s / stride[j] % (demand[j] + 1) < demand[j])\n                s\
    \ += stride[j];\n        return s;\n    };\n    unsigned base = 0;\n    U wage\
    \ = 0;\n    for (auto t : staff) {\n        if (t.skills >> demand.size())\n \
    \           throw std::invalid_argument(\"unknown subject\");\n        if (t.required)\
    \ {\n            base = advance(base, t.skills);\n            wage += t.wage;\n\
    \        }\n    }\n    auto inf = std::numeric_limits<U>::max();\n    std::vector<U>\
    \ d(n, inf);\n    d[base] = wage;\n    for (auto t : staff)\n        if (!t.required)\n\
    \            for (unsigned s = n; s--;)\n                if (d[s] != inf) {\n\
    \                    auto to = advance(s, t.skills);\n                    d[to]\
    \ = std::min(d[to], d[s] + t.wage);\n                }\n    if (d.back() == inf)\n\
    \        return std::nullopt;\n    return d.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RedundantSubjectStaffing.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RedundantSubjectStaffing.hpp
layout: document
title: "\u65E2\u4EFB\u3092\u542B\u3081\u3001\u5168\u79D1\u76EE\u3092\u5FC5\u8981\u4EBA\
  \u6570\u4EE5\u4E0A\u304C\u62C5\u5F53\u3067\u304D\u308B\u6700\u5B89\u306E\u63A1\u7528\
  \u3092\u6C42\u3081\u308B"
---

教員は担当可能な全科目を兼任できる。必須の既任と追加で雇える候補に給与があり、各科目に必要担当人数が定まる。 全科目の人数を満たす最小給与総額を返す。達成不可能なら解なし。

## API

`redundant_subject_staffing(demand,staff)`。科目数15以下、必要人数は0〜3。混合基数状態20万以下、職員1000人以下。StaffSkillOfferは給与、科目ビットマスク、必須か。

~~~cpp
#include "daily/algorithm/RedundantSubjectStaffing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>d{2,2};std::vector<StaffSkillOffer>a{ {10,1,true},{20,2,true},{30,3,false} };assert(redundant_subject_staffing(d,a)==60);
}
~~~

## 正当性と計算量

採用した人が全担当可能科目に同時に貢献する。各科目の担当人数を必要数で打ち切ると、それ以上の人数は将来に影響しない。既任を全採用した初期状態から、任意の候補ごとに採用する場合としない場合の最小費用を比較する。

科目数 $S$、教員数 $N$、状態数 $D=\prod_j(r_j+1)$ として時間 $O(NSD)$、空間 $O(D+S)$。
