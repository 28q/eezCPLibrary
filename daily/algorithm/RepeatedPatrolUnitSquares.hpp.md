---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPatrolUnitSquares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPatrolUnitSquares.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedPatrolUnitSquares.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPatrolUnitSquares.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPatrolUnitSquares.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <set>\nnamespace eez::daily::board {\ninline std::int64_t repeated_patrol_unit_squares(const\
    \ std::string &moves, std::int64_t k) {\n  using I = std::int64_t;\n  using P\
    \ = std::pair<I, I>;\n  if (k < 0 || moves.size() > 1000000 ||\n      (moves.size()\
    \ && k > (std::numeric_limits<I>::max() - 4000000) / I(moves.size()))) {\n   \
    \ throw std::invalid_argument(\"walk budget\");\n  }\n  I x = 0, y = 0;\n  std::vector<P>\
    \ pts{{0, 0}};\n  for (char c : moves) {\n    if (c == 'N') {\n      ++y;\n  \
    \  } else if (c == 'S') {\n      --y;\n    } else if (c == 'W') {\n      --x;\n\
    \    } else if (c == 'E') {\n      ++x;\n    } else {\n      throw std::invalid_argument(\"\
    direction\");\n    }\n    pts.emplace_back(x, y);\n  }\n  if (!k || moves.empty())\
    \ {\n    return 0;\n  }\n  const std::array<P, 4> corners{{{0, 0}, {1, 0}, {0,\
    \ 1}, {1, 1}}};\n  if (!x && !y) {\n    std::set<P> s(pts.begin(), pts.end());\n\
    \    I ans = 0;\n    for (auto [a, b] : s) {\n      if (s.count({a + 1, b}) &&\
    \ s.count({a, b + 1}) && s.count({a + 1, b + 1})) {\n        ++ans;\n      }\n\
    \    }\n    return ans;\n  }\n  auto norm = [&](I a, I b) {\n    I v = x ? a :\
    \ b, d = x ? x : y, u = std::abs(d), rem = v % u;\n    if (rem < 0) {\n      rem\
    \ += u;\n    }\n    I q = (v - rem) / d;\n    return std::pair{P{a - q * x, b\
    \ - q * y}, q};\n  };\n  std::map<P, std::vector<P>> paths;\n  for (auto [a, b]\
    \ : pts) {\n    auto [key, t] = norm(a, b);\n    paths[key].emplace_back(t, t\
    \ + k);\n  }\n  for (auto &[key, z] : paths) {\n    (void)key;\n    std::sort(z.begin(),\
    \ z.end());\n    std::vector<P> m;\n    for (auto [l, r] : z) {\n      if (m.empty()\
    \ || m.back().second < l) {\n        m.emplace_back(l, r);\n      } else {\n \
    \       m.back().second = std::max(m.back().second, r);\n      }\n    }\n    z.swap(m);\n\
    \  }\n  I total = 0;\n  for (const auto &[base, unused] : paths) {\n    (void)unused;\n\
    \    std::array<const std::vector<P> *, 4> v{};\n    std::array<I, 4> offset{};\n\
    \    bool ok = true;\n    for (int j = 0; j < 4; ++j) {\n      auto [a, b] = corners[j];\n\
    \      auto [other, q] = norm(base.first + a, base.second + b);\n      auto it\
    \ = paths.find(other);\n      if (it == paths.end()) {\n        ok = false;\n\
    \        break;\n      }\n      v[j] = &it->second;\n      offset[j] = q;\n  \
    \  }\n    if (!ok) {\n      continue;\n    }\n    std::array<std::size_t, 4> at{};\n\
    \    while (true) {\n      I l = std::numeric_limits<I>::min(), r = std::numeric_limits<I>::max();\n\
    \      bool end = false;\n      for (int j = 0; j < 4; ++j) {\n        if (at[j]\
    \ == v[j]->size()) {\n          end = true;\n          break;\n        }\n   \
    \     auto [a, b] = (*v[j])[at[j]];\n        l = std::max(l, a - offset[j]);\n\
    \        r = std::min(r, b - offset[j]);\n      }\n      if (end) {\n        break;\n\
    \      }\n      if (r > l) {\n        total += r - l;\n      }\n      for (int\
    \ j = 0; j < 4; ++j) {\n        if ((*v[j])[at[j]].second - offset[j] == r) {\n\
    \          ++at[j];\n        }\n      }\n    }\n  }\n  return total;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedPatrolUnitSquares.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedPatrolUnitSquares.hpp
layout: document
title: "\u540C\u4E00\u79FB\u52D5\u5217\u3092 K \u56DE\u9023\u7D50\u3057\u305F\u8ECC\
  \u8DE1\u304C\u5168\u9802\u70B9\u3092\u8986\u3046\u5358\u4F4D\u6B63\u65B9\u5F62\u6570"
---

東西南北の移動列を K 回、前の終点から続ける。始点を含めて訪れた点で四頂点が全て覆われる単位正方形を、重複なく数える。

## API

`repeated_patrol_unit_squares(moves,k)`。N,S,E,Wからなる長さ100万以下の列。全歩数に符号付き64ビットで400万の余裕が必要。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatedPatrolUnitSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(repeated_patrol_unit_squares("ENW",3)==3);
}
~~~
{% endraw %}

## 正当性

一日の変位が非零なら、各点を変位で平行移動して得る点列の代表と整数回数に一意分解できる。一日分の訪問点が K 日にわたって覆う回数は連続区間。同じ点列で区間を合併し、四頂点の点列をその回数のずれで補正して共通区間長を数える。変位ゼロでは一日だけ調べればよい。

## 計算量・制約

一日の歩数 $N$ として時間 $O(N\log(N+1))$、空間 $O(N)$。各区間列は四隅それぞれで高々一回の走査。
