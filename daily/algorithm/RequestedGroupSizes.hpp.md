---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_05.cpp
    title: tests/sequence_operations_multiset_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RequestedGroupSizes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequestedGroupSizes.hpp
  bundledCode: "#line 2 \"daily/algorithm/RequestedGroupSizes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RequestedGroupSizes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace requested_size_teams_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace requested_size_teams_detail\ninline std::vector<std::vector<std::size_t>>\n\
    requested_size_teams(std::span<const std::uint32_t> sizes) {\n    using namespace\
    \ requested_size_teams_detail;\n\n    check(sizes.size());\n    std::map<std::uint32_t,\
    \ std::vector<std::size_t>> bins;\n    std::vector<std::vector<std::size_t>> ans;\n\
    \    for (std::size_t i = 0; i < sizes.size(); ++i)\n        if (auto s = sizes[i])\
    \ {\n            auto &v = bins[s];\n            v.push_back(i);\n           \
    \ if (v.size() == s) {\n                ans.push_back({});\n                ans.back().swap(v);\n\
    \            }\n        }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequestedGroupSizes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RequestedGroupSizes.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nnamespace requested_size_teams_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace requested_size_teams_detail\ninline std::vector<std::vector<std::size_t>>\n\
    requested_size_teams(std::span<const std::uint32_t> sizes) {\n    using namespace\
    \ requested_size_teams_detail;\n\n    check(sizes.size());\n    std::map<std::uint32_t,\
    \ std::vector<std::size_t>> bins;\n    std::vector<std::vector<std::size_t>> ans;\n\
    \    for (std::size_t i = 0; i < sizes.size(); ++i)\n        if (auto s = sizes[i])\
    \ {\n            auto &v = bins[s];\n            v.push_back(i);\n           \
    \ if (v.size() == s) {\n                ans.push_back({});\n                ans.back().swap(v);\n\
    \            }\n        }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RequestedGroupSizes.hpp
  requiredBy:
  - tests/sequence_operations_multiset_05.cpp
  timestamp: '2026-12-25 02:13:36+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RequestedGroupSizes.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u4EBA\u6570\u306E\u73ED\u3060\u3051\u306B\u53C2\u52A0\
  \u3067\u304D\u308B\u4EBA\u3092\u6700\u5927\u9650\u307E\u3068\u3081\u308B"
---

各人が希望する正の班人数が与えられる。その人を採用するには、希望人数ちょうどの班に入れる必要がある。 採用人数最大の班分けを元添字で返す。

## API

名前空間は `eez::daily`。`requested_size_teams(sizes)`。0 人希望はどの非空班にも入れず、未採用。全員採用の可否は戻り値の総人数を比較する。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RequestedGroupSizes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto g=requested_size_teams(A{2,2,1,2}); assert(g.size()==2);
}
~~~

## 正当性と計算量

サイズ $s$ の班には希望 $s$ の人しか入れない。その集合は他サイズと独立で、人数を $f_s$ とすると $\lfloor f_s/s\rfloor$ 班が上限かつ構成可能。その個体の元添字を $s$ 個ずつ区切るだけでよい。

人数 $N$、希望の種類 $D$ に対して時間 $O(N\log D)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
