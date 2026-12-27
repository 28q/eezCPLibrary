---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_27.cpp
    title: tests/sequence_transforms/range2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumOwnerPartitionReward.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumOwnerPartitionReward.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MinimumOwnerPartitionReward.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumOwnerPartitionReward.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumOwnerPartitionReward.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct OwnerRewardPartition {\n  std::int64_t score = 0;\n  std::vector<int>\
    \ ends;\n};\ninline OwnerRewardPartition minimum_owner_partition_reward(const\
    \ std::vector<int> &a,\n                                                     \
    \      const std::vector<int> &rewards) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != rewards.size()) {\n    throw std::invalid_argument(\"different lengths\"\
    );\n  }\n  using P = std::pair<std::int64_t, int>;\n  struct Group {\n    int\
    \ minimum;\n    P predecessor, best;\n  };\n  std::vector<Group> st;\n  int n\
    \ = (int)a.size();\n  std::vector<int> from(n + 1);\n  OwnerRewardPartition out;\n\
    \  for (int i = 0; i < n; ++i) {\n    P pre{out.score, i};\n    while (!st.empty()\
    \ && a[st.back().minimum] >= a[i]) {\n      pre = std::max(pre, st.back().predecessor);\n\
    \      st.pop_back();\n    }\n    P best{pre.first + rewards[i], pre.second};\n\
    \    if (!st.empty()) {\n      best = std::max(best, st.back().best);\n    }\n\
    \    st.push_back({i, pre, best});\n    out.score = best.first;\n    from[i +\
    \ 1] = best.second;\n  }\n  for (int i = n; i > 0; i = from[i]) {\n    out.ends.push_back(i);\n\
    \  }\n  std::reverse(out.ends.begin(), out.ends.end());\n  return out;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumOwnerPartitionReward.hpp
  requiredBy:
  - tests/sequence_transforms/range2_27.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumOwnerPartitionReward.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u6700\u5C0F\u30AD\u30FC\u306E\u5F97\u70B9\u304C\u6700\
  \u5927\u306B\u306A\u308B\u5207\u308A\u65B9\u3092\u5FA9\u5143\u3059\u308B"
---

各位置がキーと得点を持つ列を非空連続区間に分割する。各区間の最小キーの位置の得点を加えた総和の最大値を求める。

## API

`eez::daily::minimum_owner_partition_reward(keys,rewards)`

最適総得点と各区間の右端。最小キーが並んだ場合は最右の位置がその区間を代表する。 キー・得点とも任意の int。得点が全て負でも列全体を分割する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumOwnerPartitionReward.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=minimum_owner_partition_reward({3,1,2},{2,-5,4}); assert(p.score==1);
}
~~~

## 成立する理由

右端を延ばしたとき、今のキー以上だった末尾側の区間最小は一斉に今の位置へ変わる。単調スタックでそれらの区間始点のうち前側の最適得点が最大のものを引き継ぎ、有効な各最小キーの総得点の最大も蓄える。

**関連問題：** [CF1482E](https://codeforces.com/contest/1482/problem/E)
