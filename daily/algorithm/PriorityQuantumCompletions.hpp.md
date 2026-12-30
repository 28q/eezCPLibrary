---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityQuantumCompletions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityQuantumCompletions.hpp
  bundledCode: "#line 2 \"daily/algorithm/PriorityQuantumCompletions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityQuantumCompletions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> priority_quantum_completions(std::span<const\
    \ std::uint64_t> work,std::uint64_t k){\n    if(!k)throw std::invalid_argument(\"\
    positive quantum\");\n    std::vector<std::uint64_t> rem;rem.reserve(work.size());for(auto\
    \ w:work){if(!w)throw std::invalid_argument(\"positive work\");rem.push_back((w-1)%k);}\n\
    \    std::vector<std::size_t> p(work.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto\
    \ i,auto j){return rem[i]!=rem[j]?rem[i]>rem[j]:i<j;});return p;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityQuantumCompletions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityQuantumCompletions.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::size_t> priority_quantum_completions(std::span<const\
    \ std::uint64_t> work,std::uint64_t k){\n    if(!k)throw std::invalid_argument(\"\
    positive quantum\");\n    std::vector<std::uint64_t> rem;rem.reserve(work.size());for(auto\
    \ w:work){if(!w)throw std::invalid_argument(\"positive work\");rem.push_back((w-1)%k);}\n\
    \    std::vector<std::size_t> p(work.size());std::iota(p.begin(),p.end(),std::size_t(0));std::sort(p.begin(),p.end(),[&](auto\
    \ i,auto j){return rem[i]!=rem[j]?rem[i]>rem[j]:i<j;});return p;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PriorityQuantumCompletions.hpp
  requiredBy:
  - tests/multiset_expansion_10_samples.cpp
  - tests/multiset_expansion_10.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PriorityQuantumCompletions.hpp
layout: document
title: "\u6700\u5927\u8981\u7D20\u304B\u3089\u56FA\u5B9A\u91CF\u3092\u6E1B\u7B97\u3057\
  \u6B63\u3067\u306A\u304F\u306A\u308B\u307E\u3067\u306E\u524A\u9664\u9806"
---

正の作業量を持つ品を処理する。毎手、残量最大（同じなら元添字が小さい）の品を選び、残量を $K$ だけ減らす。0以下の品は完了する。 全品の完了順を、手を一回ずつ再現せずに返す。

## API

`priority_quantum_completions(work,k)` は0始まりの元添字を返す。作業量・量子は正64ビット。

~~~cpp
#include "daily/algorithm/PriorityQuantumCompletions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,5,8,6}; assert((priority_quantum_completions(a,3)==std::vector<std::size_t>{3,1,2,0}));
}
~~~

## 正当性と計算量

残量が $K$ を超す品がある間は、残量が $K$ 以下の品は最大にならず、どの品もまだ完了しない。この段階が終わったとき各品の残量は $1+(w_i-1)\bmod K$。あとはその降順・同点添字順に一手ずつで完了する。

時間 $O(N\log N)$、空間 $O(N)$。
