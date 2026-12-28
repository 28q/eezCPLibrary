---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPairMinimumSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPairMinimumSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PeriodicPairMinimumSum.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicPairMinimumSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicPairMinimumSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <numeric>\n#include\
    \ <utility>\nnamespace eez::daily {\ninline int periodic_pair_minimum_sum(const\
    \ std::vector<int> &a, const std::vector<int> &b,\n                          \
    \           std::uint64_t k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (b.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  if (a.empty() || b.empty()) {\n    throw std::invalid_argument(\"\
    empty period\");\n  }\n  using I = std::int64_t;\n  constexpr I M = 998244353;\n\
    \  auto norm = [](I x) {\n    x %= 998244353;\n    return x < 0 ? x + 998244353\
    \ : x;\n  };\n  int n = int(a.size()), m = int(b.size()), g = std::gcd(n, m),\
    \ len = m / g;\n  std::vector<int> pos(m), begin(m), ci(n), cj(m);\n  int it =\
    \ 0;\n  for (int s = 0; s < g; ++s) {\n    int z = s;\n    for (int t = 0; t <\
    \ len; ++t) {\n      pos[z] = it++;\n      begin[z] = s * len;\n      z = (z +\
    \ n) % m;\n    }\n  }\n  std::iota(ci.begin(), ci.end(), 0);\n  std::iota(cj.begin(),\
    \ cj.end(), 0);\n  std::sort(ci.begin(), ci.end(), [&](int x, int y) { return\
    \ a[x] < a[y]; });\n  std::sort(cj.begin(), cj.end(), [&](int x, int y) { return\
    \ b[x] < b[y]; });\n  std::vector<int> cnt(m + 1);\n  std::vector<I> sum(m + 1);\n\
    \  auto pref = [&](int r) {\n    int c = 0;\n    I s = 0;\n    for (; r; r -=\
    \ r & -r) {\n      c += cnt[r];\n      s = (s + sum[r]) % M;\n    }\n    return\
    \ std::pair{c, s};\n  };\n  int p = 0;\n  I ans = 0;\n  for (int i : ci) {\n \
    \   while (p < m && b[cj[p]] <= a[i]) {\n      int u = cj[p++];\n      for (std::size_t\
    \ t = pos[u] + 1; t < cnt.size(); t += t & -t) {\n        ++cnt[t];\n        sum[t]\
    \ = norm(sum[t] + b[u]);\n      }\n    }\n    if (std::uint64_t(i) >= k) {\n \
    \     continue;\n    }\n    auto steps = (k - 1 - i) / n + 1;\n    int u = i %\
    \ m, l = begin[u], e = l + len, st = pos[u], rem = int(steps % len);\n    auto\
    \ part = [&](int l1, int r1) {\n      auto [c, s] = pref(r1);\n      auto [d,\
    \ v] = pref(l1);\n      return norm(s - v + I(r1 - l1 - c + d) * a[i]);\n    };\n\
    \    int t = std::min(rem, e - st);\n    ans = (ans + I((steps / len) % M) * part(l,\
    \ e) + part(st, st + t) + part(l, l + rem - t)) % M;\n  }\n  return int(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PeriodicPairMinimumSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PeriodicPairMinimumSum.hpp
layout: document
title: "\u7570\u306A\u308B\u5468\u671F\u306E\u4E8C\u5217\u3092\u540C\u671F\u3057\u3066\
  \u5C0F\u3055\u3044\u65B9\u3092\u5DE8\u5927\u306A\u533A\u9593\u3067\u8DB3\u3059"
---

周期列 $A,B$ が与えられる。先頭から $K$ 項について、対応する値の小さい方の和を求める。周期の最小公倍数は展開しない。

## API

`eez::daily::periodic_pair_minimum_sum(a,b,k)`

結果は 998244353 で割った非負剰余。二つの周期は非空の符号付き int 列、K は uint64_t。

**計算量：** $O((N+M)\log(N+M))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicPairMinimumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(periodic_pair_minimum_sum({3,1,4},{1,5},5)==7);
}
~~~

## 成立する理由

A の同じ添字に対応する B の位置は N ずつ巡る軌道をなす。軌道を並べて全周と端数に分解し、A の値以下の B の個数・和を Fenwick 木で得れば、両者の min の寄与が求まる。

**関連問題：** [ABC438G](https://atcoder.jp/contests/abc438/tasks/abc438_g)
