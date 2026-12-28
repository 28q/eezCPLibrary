---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GeneratedDurationContestScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GeneratedDurationContestScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/GeneratedDurationContestScore.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/GeneratedDurationContestScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\ngenerated_duration_contest_score(std::uint64_t n, std::uint64_t\
    \ time, std::uint32_t a, std::uint32_t b,\n                                 unsigned\
    \ c, unsigned t, std::uint32_t mod = 1000000007) {\n    using U = std::uint64_t;\n\
    \    if (!c || c > 1000000 || !t || t > c || !mod)\n        throw std::invalid_argument(\"\
    generator\");\n    std::vector<int> first(c + 1, -1);\n    std::vector<unsigned>\
    \ seq;\n    while (seq.size() < n && first[t] < 0) {\n        first[t] = static_cast<int>(seq.size());\n\
    \        seq.push_back(t);\n        t = 1 + static_cast<unsigned>((U(a) * t +\
    \ b) % c);\n    }\n    std::vector<U> f(c + 1);\n    for (auto x : seq)\n    \
    \    ++f[x];\n    if (seq.size() < n) {\n        auto start = static_cast<std::size_t>(first[t]),\
    \ len = seq.size() - start;\n        U extra = n - seq.size();\n        for (auto\
    \ i = start; i < seq.size(); ++i)\n            f[seq[i]] += extra / len + (i -\
    \ start < extra % len);\n    }\n    U elapsed = 0, solved = 0, s = 0;\n    auto\
    \ mul = [&](U x, U y) { return (x % mod) * (y % mod) % mod; };\n    for (unsigned\
    \ x = 1; x <= c; ++x) {\n        U k = std::min(f[x], (time - elapsed) / x);\n\
    \        if (!k)\n            continue;\n        auto u = k % 2 ? k : k / 2, v\
    \ = k % 2 ? k / 2 + 1 : k + 1;\n        s = (s + mul(k, elapsed) + mul(x, mul(u,\
    \ v))) % mod;\n        elapsed += k * x;\n        solved += k;\n    }\n    return\
    \ {solved, static_cast<std::uint32_t>(s)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GeneratedDurationContestScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GeneratedDurationContestScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint32_t>\ngenerated_duration_contest_score(std::uint64_t n, std::uint64_t\
    \ time, std::uint32_t a, std::uint32_t b,\n                                 unsigned\
    \ c, unsigned t, std::uint32_t mod = 1000000007) {\n    using U = std::uint64_t;\n\
    \    if (!c || c > 1000000 || !t || t > c || !mod)\n        throw std::invalid_argument(\"\
    generator\");\n    std::vector<int> first(c + 1, -1);\n    std::vector<unsigned>\
    \ seq;\n    while (seq.size() < n && first[t] < 0) {\n        first[t] = static_cast<int>(seq.size());\n\
    \        seq.push_back(t);\n        t = 1 + static_cast<unsigned>((U(a) * t +\
    \ b) % c);\n    }\n    std::vector<U> f(c + 1);\n    for (auto x : seq)\n    \
    \    ++f[x];\n    if (seq.size() < n) {\n        auto start = static_cast<std::size_t>(first[t]),\
    \ len = seq.size() - start;\n        U extra = n - seq.size();\n        for (auto\
    \ i = start; i < seq.size(); ++i)\n            f[seq[i]] += extra / len + (i -\
    \ start < extra % len);\n    }\n    U elapsed = 0, solved = 0, s = 0;\n    auto\
    \ mul = [&](U x, U y) { return (x % mod) * (y % mod) % mod; };\n    for (unsigned\
    \ x = 1; x <= c; ++x) {\n        U k = std::min(f[x], (time - elapsed) / x);\n\
    \        if (!k)\n            continue;\n        auto u = k % 2 ? k : k / 2, v\
    \ = k % 2 ? k / 2 + 1 : k + 1;\n        s = (s + mul(k, elapsed) + mul(x, mul(u,\
    \ v))) % mod;\n        elapsed += k * x;\n        solved += k;\n    }\n    return\
    \ {solved, static_cast<std::uint32_t>(s)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GeneratedDurationContestScore.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GeneratedDurationContestScore.hpp
layout: document
title: "\u6F38\u5316\u5F0F\u3067\u751F\u6210\u3059\u308B\u5927\u91CF\u306E\u554F\u984C\
  \u304B\u3089\u3001\u5236\u9650\u6642\u9593\u5185\u306E\u6700\u591A\u6B63\u89E3\u6570\
  \u3068\u6700\u5C0F\u30DA\u30CA\u30EB\u30C6\u30A3\u3092\u6C42\u3081\u308B"
---

各所要時間は $t_{i+1}=1+(At_i+B)\bmod C$。解く順は自由で、ペナルティは完了時刻の総和である。 最多正解数と、そのときの最小ペナルティを指定法で返す。

## API

`generated_duration_contest_score(n,time,a,b,c,t0,mod=1000000007)`。$1\le t_0\le C\le10^6$。件数と時間は64ビット。

~~~cpp
#include "daily/algorithm/GeneratedDurationContestScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=generated_duration_contest_score(100,15,0,2,3,3);assert(z.first==5 && z.second==45);
}
~~~

## 正当性と計算量

所要時間の初出から同じ状態の再訪までを記録すれば、周期の回数だけ出現頻度に足せる。短いものから解くと解数最大、時刻和最小になる。同じ長さは等差数列の和でまとめる。

時間・空間 $O(C)$。
