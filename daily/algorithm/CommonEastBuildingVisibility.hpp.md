---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonEastBuildingVisibility.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonEastBuildingVisibility.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CommonEastBuildingVisibility.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonEastBuildingVisibility.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonEastBuildingVisibility.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass CommonEastBuildingVisibility {\n  int n;\n  std::vector<int>\
    \ depth;\n  std::vector<std::vector<int>> jump;\n\npublic:\n  explicit CommonEastBuildingVisibility(const\
    \ std::vector<int> &h) {\n    if (h.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n\
    \ = int(h.size());\n    std::vector<int> stack;\n    depth.assign(n + 1, 0);\n\
    \    jump.emplace_back(n + 1, n);\n    for (int i = n - 1; i >= 0; --i) {\n  \
    \    while (!stack.empty() && h[stack.back()] < h[i]) {\n        stack.pop_back();\n\
    \      }\n      if (!stack.empty()) {\n        jump[0][i] = stack.back();\n  \
    \    }\n      depth[i] = 1 + depth[jump[0][i]];\n      stack.push_back(i);\n \
    \   }\n    for (unsigned b = 1; b < unsigned(std::bit_width(unsigned(n))); ++b)\
    \ {\n      const auto &a = jump.back();\n      std::vector<int> w(n + 1);\n  \
    \    for (int j = 0; j <= n; ++j) {\n        w[j] = a[a[j]];\n      }\n      jump.push_back(std::move(w));\n\
    \    }\n  }\n  int count(int l, int r) const {\n    if (l < 0 || l >= r || r >=\
    \ n) {\n      throw std::out_of_range(\"ordered observers\");\n    }\n    int\
    \ i = l + 1;\n    for (int b = int(jump.size()) - 1; b >= 0; --b) {\n      if\
    \ (jump[b][i] <= r) {\n        i = jump[b][i];\n      }\n    }\n    return depth[jump[0][i]];\n\
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonEastBuildingVisibility.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonEastBuildingVisibility.hpp
layout: document
title: "2\u4F4D\u7F6E\u3088\u308A\u53F3\u5074\u3067\u4E21\u65B9\u306E\u53EF\u8996\u6761\
  \u4EF6\u3092\u6E80\u305F\u3059\u6DFB\u5B57\u6570"
---

高さ列に対し、建物は自分との間にそれより高い建物がなければ見える。二点 $l<r$ の指定ごとに、$r$ より右で両方から見える建物数を求める。

## API

`eez::daily::CommonEastBuildingVisibility(heights)`

count(l,r) は 0 始まりの観測点を使う。 等高の建物は遮らない。観測点自身の高さは視界を遮らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$ 時間・空間、問合せ $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CommonEastBuildingVisibility.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    CommonEastBuildingVisibility q({9,2,5,1,5}); assert(q.count(0,1)==2);
}
~~~

## 成立する理由

左の点から見えて右の点より東にあるものは、右の点からも見える。左点の直後から、次の『高さが自分以上』の建物を辿る鎖が全可視点。倍加表で右観測点以前を飛ばし、残る鎖の長さを返す。

**関連問題：** [ABC379F](https://atcoder.jp/contests/abc379/tasks/abc379_f)
