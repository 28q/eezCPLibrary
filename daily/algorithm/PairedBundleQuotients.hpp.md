---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedBundleQuotients.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedBundleQuotients.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairedBundleQuotients.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedBundleQuotients.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PairedBundlePlan {\n    std::uint64_t total;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> pairs;\n};\ninline PairedBundlePlan paired_bundle_quotients(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    if (!k || a.size() % 2 || a.size()\
    \ > 1000000)\n        throw std::invalid_argument(\"even count and positive price\"\
    );\n    PairedBundlePlan z{0, {}};\n    std::vector<std::pair<unsigned, std::size_t>>\
    \ p;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        z.total += a[i]\
    \ / k;\n        p.emplace_back(a[i] % k, i);\n    }\n    std::sort(p.begin(),\
    \ p.end());\n    std::vector<std::size_t> rest;\n    std::size_t l = 0, r = p.size();\n\
    \    while (r - l >= 2) {\n        if (std::uint64_t(p[l].first) + p[r - 1].first\
    \ >= k) {\n            ++z.total;\n            z.pairs.emplace_back(p[l].second,\
    \ p[r - 1].second);\n            ++l;\n            --r;\n        } else\n    \
    \        rest.push_back(p[l++].second);\n    }\n    if (l < r)\n        rest.push_back(p[l].second);\n\
    \    for (std::size_t i = 0; i < rest.size(); i += 2)\n        z.pairs.emplace_back(rest[i],\
    \ rest[i + 1]);\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedBundleQuotients.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedBundleQuotients.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PairedBundlePlan {\n    std::uint64_t total;\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> pairs;\n};\ninline PairedBundlePlan paired_bundle_quotients(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    if (!k || a.size() % 2 || a.size()\
    \ > 1000000)\n        throw std::invalid_argument(\"even count and positive price\"\
    );\n    PairedBundlePlan z{0, {}};\n    std::vector<std::pair<unsigned, std::size_t>>\
    \ p;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        z.total += a[i]\
    \ / k;\n        p.emplace_back(a[i] % k, i);\n    }\n    std::sort(p.begin(),\
    \ p.end());\n    std::vector<std::size_t> rest;\n    std::size_t l = 0, r = p.size();\n\
    \    while (r - l >= 2) {\n        if (std::uint64_t(p[l].first) + p[r - 1].first\
    \ >= k) {\n            ++z.total;\n            z.pairs.emplace_back(p[l].second,\
    \ p[r - 1].second);\n            ++l;\n            --r;\n        } else\n    \
    \        rest.push_back(p[l++].second);\n    }\n    if (l < r)\n        rest.push_back(p[l].second);\n\
    \    for (std::size_t i = 0; i < rest.size(); i += 2)\n        z.pairs.emplace_back(rest[i],\
    \ rest[i + 1]);\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairedBundleQuotients.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedBundleQuotients.hpp
layout: document
title: "\u5168\u54C1\u3092\u4E8C\u500B\u305A\u3064\u7D44\u306B\u3057\u3066\u3001\u7D44\
  \u3054\u3068\u306E\u307E\u3068\u3081\u58F2\u308A\u5358\u4F4D\u6570\u306E\u5408\u8A08\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

偶数個の非負整数を二個ずつ組にする。各組 $(x,y)$ の販売単位数は $\lfloor(x+y)/K\rfloor$。 全組の合計の最大値と、実現する元添字対を返す。

## API

`paired_bundle_quotients(values,k)`。値・単価は32ビット、単価は正、長さは偶数かつ100万以下。

~~~cpp
#include "daily/algorithm/PairedBundleQuotients.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,2,1,1}; assert(paired_bundle_quotients(a,3).total==2);
}
~~~

## 正当性と計算量

単独の整数商の総和は組分けによらない。残る利得は二つの余りの合計が $K$ 以上になる組数。最小の余りと最大の余りを見て不達なら最小の余りは誰とも成功しない。達すれば、最適解中の二組を交換してこのペアを採用できる。残った不成功要素は自由に組ませる。

時間 $O(N\log N)$、空間 $O(N)$。
