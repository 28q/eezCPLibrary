---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_32.cpp
    title: tests/sequence_transforms/range2_32.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedOrBlockEraseCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominatedOrBlockEraseCost.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DominatedOrBlockEraseCost.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominatedOrBlockEraseCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedOrBlockEraseCost.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <set>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t> dominated_or_block_erase_cost(const\
    \ std::vector<int> &a,\n                                                     \
    \            const std::vector<int> &target,\n                               \
    \                                  int k, int block, int single) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0 || block < 0 ||\
    \ single < 0) {\n    throw std::invalid_argument(\"invalid operations\");\n  }\n\
    \  if (std::set<int>(a.begin(), a.end()).size() != a.size()) {\n    throw std::invalid_argument(\"\
    source values must differ\");\n  }\n  using I = std::int64_t;\n  int n = (int)a.size();\n\
    \  std::vector<int> keep{-1};\n  std::size_t cur = 0;\n  for (int i = 0; i < n;\
    \ ++i) {\n    if (cur < target.size() && a[i] == target[cur]) {\n      keep.push_back(i);\n\
    \      ++cur;\n    }\n  }\n  if (cur != target.size()) {\n    return std::nullopt;\n\
    \  }\n  keep.push_back(n);\n  I cost = 0;\n  for (std::size_t j = 1; j < keep.size();\
    \ ++j) {\n    int left = keep[j - 1], right = keep[j], len = right - left - 1;\n\
    \    if (!len) {\n      continue;\n    }\n    int top = *std::max_element(a.begin()\
    \ + left + 1, a.begin() + right);\n    bool need = (left < 0 || a[left] < top)\
    \ && (right == n || a[right] < top);\n    if (need && len < k) {\n      return\
    \ std::nullopt;\n    }\n    int blocks = I(block) < I(k) * single ? len / k :\
    \ int(need);\n    cost += I(blocks) * block + I(len - blocks * k) * single;\n\
    \  }\n  return cost;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DominatedOrBlockEraseCost.hpp
  requiredBy:
  - tests/sequence_transforms/range2_32.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DominatedOrBlockEraseCost.hpp
layout: document
title: "\u5927\u304D\u3044\u96A3\u63A5\u5024\u304C\u3042\u308B\u70B9\u306E\u5358\u72EC\
  \u524A\u9664\u3068\u56FA\u5B9A\u9577\u524A\u9664\u306B\u3088\u308B\u6700\u5C0F\u90E8\
  \u5206\u5217\u5FA9\u5143\u8CBB\u7528"
---

相異なる値の列に対し、隣接するより大きい値がある一点の削除と、長さ K の連続区間削除を許す。各操作の費用が異なるとき、指定部分列を残す最小費用を求める。

## API

`eez::daily::dominated_or_block_erase_cost(a,target,k,block,single)`

実現可能なら最少費用を返し、不可能なら nullopt。 $K>0$、費用は非負 int。左右端では存在する隣人だけを使う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+M)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DominatedOrBlockEraseCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(dominated_or_block_erase_cost({5,2,8,4},{5,4},2,3,1)==3);
}
~~~

## 成立する理由

残す要素間の隙間を独立に消す。隙間の最大値を両側の残存値が支配できなければ一括削除が一回以上必要。最大を支える残りを温存して余分な要素を単独削除すれば、必要数以上の任意の一括回数を実現できる。

**関連問題：** [CF1380D](https://codeforces.com/contest/1380/problem/D)
