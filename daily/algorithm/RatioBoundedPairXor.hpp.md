---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_60.cpp
    title: tests/sequence_transforms/range2_60.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RatioBoundedPairXor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatioBoundedPairXor.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RatioBoundedPairXor.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatioBoundedPairXor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RatioBoundedPairXor.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RatioXorPair\
    \ {\n  std::uint32_t value;\n  int first, second;\n};\ninline std::optional<RatioXorPair>\
    \ ratio_bounded_pair_xor(const std::vector<std::uint32_t> &a) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty()) {\n    return\
    \ std::nullopt;\n  }\n  int n = int(a.size());\n  std::vector<std::pair<std::uint32_t,\
    \ int>> seq;\n  for (int i = 0; i < n; ++i) {\n    seq.emplace_back(a[i], i);\n\
    \  }\n  std::sort(seq.begin(), seq.end());\n  struct Node {\n    std::array<std::size_t,\
    \ 2> ch{};\n    int cnt = 0, idx = -1;\n  };\n  std::vector<Node> trie(1);\n \
    \ auto update = [&](std::uint32_t x, int i, int delta) {\n    std::size_t u =\
    \ 0;\n    for (int b = 31; b >= 0; --b) {\n      unsigned v = (x >> b) & 1u;\n\
    \      if (!trie[u].ch[v]) {\n        trie[u].ch[v] = trie.size();\n        trie.emplace_back();\n\
    \      }\n      u = trie[u].ch[v];\n      trie[u].cnt += delta;\n    }\n    if\
    \ (delta > 0) {\n      trie[u].idx = i;\n    }\n  };\n  int l = 0;\n  RatioXorPair\
    \ ans{0, 0, 0};\n  for (int j = 0; j < n; ++j) {\n    auto [x, id] = seq[j];\n\
    \    update(x, id, 1);\n    while (std::uint64_t(seq[l].first) * 2 < x) {\n  \
    \    update(seq[l].first, seq[l].second, -1);\n      ++l;\n    }\n    std::size_t\
    \ u = 0;\n    for (int b = 31; b >= 0; --b) {\n      unsigned v = (x >> b) & 1u;\n\
    \      auto t = trie[u].ch[v ^ 1];\n      u = (t && trie[t].cnt) ? t : trie[u].ch[v];\n\
    \    }\n    int other = trie[u].idx;\n    if ((x ^ a[other]) > ans.value) {\n\
    \      ans = {x ^ a[other], id, other};\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RatioBoundedPairXor.hpp
  requiredBy:
  - tests/sequence_transforms/range2_60.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RatioBoundedPairXor.hpp
layout: document
title: "\u4E8C\u500D\u4EE5\u5185\u306E\u4E8C\u5024\u304B\u3089\u6392\u4ED6\u7684\u8AD6\
  \u7406\u548C\u304C\u6700\u5927\u306E\u7D44\u3092\u9078\u3076"
---

非負32ビット列から $\max(x,y)\le2\min(x,y)$ を満たす二項を選び、その XOR の最大値と添字を求める。

## API

`eez::daily::ratio_bounded_pair_xor(a)`

非空なら value と元の添字 first,second。空列は nullopt。 同じ添字を二度選んでよい。暗黙の補数・負値は扱わない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+WN)$ 時間、$O(WN)$ 空間（$W=32$）。

## 使用例

~~~cpp
#include "daily/algorithm/RatioBoundedPairXor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ratio_bounded_pair_xor({1,2,3,4,5})->value==7);
}
~~~

## 成立する理由

値順に右端を走査し、現在の半分未満を窓から取り除く。残る値はすべて条件を満たす。個数付き二分トライで上位から異なるビットを優先すると XOR が最大になる。

**関連問題：** [LC2935](https://leetcode.com/problems/maximum-strong-pair-xor-ii/)
