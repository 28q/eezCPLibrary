---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_19.cpp
    title: tests/multiset_expansion_19.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_19_samples.cpp
    title: tests/multiset_expansion_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSurveyShares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSurveyShares.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoundedSurveyShares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSurveyShares.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RoundedSurveyPlan\
    \ {\n    unsigned published_sum;\n    std::vector<std::uint32_t> counts;\n};\n\
    inline RoundedSurveyPlan rounded_survey_shares(std::uint32_t n, std::vector<std::uint32_t>\
    \ c) {\n    using U = std::uint64_t;\n    if (!n || n > 1000000000)\n        throw\
    \ std::invalid_argument(\"survey total\");\n    U left = n;\n    for (auto x :\
    \ c) {\n        if (x > left)\n            throw std::invalid_argument(\"more\
    \ existing votes than total\");\n        left -= x;\n    }\n    U r = 100 % n;\n\
    \    auto ceildiv = [](U a, U b) { return a / b + (a % b != 0); };\n    if (r)\
    \ {\n        auto first = ceildiv(n, 2 * r);\n        std::vector<std::pair<U,\
    \ std::size_t>> options;\n        for (std::size_t i = 0; i < c.size(); ++i) {\n\
    \            U v = (2 * r * c[i] + n) / (2 * U(n));\n            U step = ceildiv((2\
    \ * v + 1) * n, 2 * r) - c[i];\n            if (step < first)\n              \
    \  options.emplace_back(step, i);\n        }\n        std::sort(options.begin(),\
    \ options.end());\n        for (auto [take, i] : options) {\n            if (take\
    \ > left)\n                break;\n            c[i] += static_cast<std::uint32_t>(take);\n\
    \            left -= take;\n        }\n        while (left >= first) {\n     \
    \       c.push_back(static_cast<std::uint32_t>(first));\n            left -= first;\n\
    \        }\n    }\n    if (left) {\n        if (c.empty())\n            c.push_back(0);\n\
    \        c[0] += static_cast<std::uint32_t>(left);\n    }\n    unsigned sum =\
    \ 0;\n    for (auto x : c)\n        sum += static_cast<unsigned>((200 * U(x) +\
    \ n) / (2 * U(n)));\n    return {sum, std::move(c)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedSurveyShares.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedSurveyShares.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RoundedSurveyPlan\
    \ {\n    unsigned published_sum;\n    std::vector<std::uint32_t> counts;\n};\n\
    inline RoundedSurveyPlan rounded_survey_shares(std::uint32_t n, std::vector<std::uint32_t>\
    \ c) {\n    using U = std::uint64_t;\n    if (!n || n > 1000000000)\n        throw\
    \ std::invalid_argument(\"survey total\");\n    U left = n;\n    for (auto x :\
    \ c) {\n        if (x > left)\n            throw std::invalid_argument(\"more\
    \ existing votes than total\");\n        left -= x;\n    }\n    U r = 100 % n;\n\
    \    auto ceildiv = [](U a, U b) { return a / b + (a % b != 0); };\n    if (r)\
    \ {\n        auto first = ceildiv(n, 2 * r);\n        std::vector<std::pair<U,\
    \ std::size_t>> options;\n        for (std::size_t i = 0; i < c.size(); ++i) {\n\
    \            U v = (2 * r * c[i] + n) / (2 * U(n));\n            U step = ceildiv((2\
    \ * v + 1) * n, 2 * r) - c[i];\n            if (step < first)\n              \
    \  options.emplace_back(step, i);\n        }\n        std::sort(options.begin(),\
    \ options.end());\n        for (auto [take, i] : options) {\n            if (take\
    \ > left)\n                break;\n            c[i] += static_cast<std::uint32_t>(take);\n\
    \            left -= take;\n        }\n        while (left >= first) {\n     \
    \       c.push_back(static_cast<std::uint32_t>(first));\n            left -= first;\n\
    \        }\n    }\n    if (left) {\n        if (c.empty())\n            c.push_back(0);\n\
    \        c[0] += static_cast<std::uint32_t>(left);\n    }\n    unsigned sum =\
    \ 0;\n    for (auto x : c)\n        sum += static_cast<unsigned>((200 * U(x) +\
    \ n) / (2 * U(n)));\n    return {sum, std::move(c)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoundedSurveyShares.hpp
  requiredBy:
  - tests/multiset_expansion_19_samples.cpp
  - tests/multiset_expansion_19.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundedSurveyShares.hpp
layout: document
title: "\u96C6\u8A08\u9014\u4E2D\u306E\u7968\u3092\u65E2\u5B58\u30FB\u65B0\u898F\u9805\
  \u76EE\u3078\u914D\u5206\u3057\u3066\u56DB\u6368\u4E94\u5165\u3057\u305F\u5272\u5408\
  \u5408\u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
---

総投票数 $N$ と既存の各選択肢の票数が与えられる。残りの票を任意に配り、新しい選択肢も作ってよい。各項目の百分率はちょうど半分なら切り上げる。 丸めた百分率の最大合計とそれを達成する最終票数を返す。

## API

`rounded_survey_shares(total,initial)`。$1\le N\le10^9$、既投票数合計は $N$ 以下。既存項目を先に、新項目を後に返す。

~~~cpp
#include "daily/algorithm/RoundedSurveyShares.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=rounded_survey_shares(8,{1,1,1}); assert(z.published_sum==104 && z.counts.size()==8);
}
~~~

## 正当性と計算量

各票の固定寄与 $\lfloor100/N\rfloor$ を除くと、残りは $r=100\bmod N$ による四捨五入だけである。$r>0$ のとき新項目が最初の1点を得るのに $F=\lceil N/(2r)\rceil$ 票かかる。同じ項目で次の1点までの連続する閾値間隔は少なくとも $\lfloor N/r\rfloor\ge F$。したがって既存各項目の最初の1点のうち $F$ より安いものを先に得て、残りは新項目を $F$ 票ずつ作れば最適。整数式だけで境界を扱う。

既存数 $L$、返す新項目数 $K$ に対して時間 $O(L\log L+K)$、空間 $O(L+K)$。
