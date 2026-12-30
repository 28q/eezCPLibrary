---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_55.cpp
    title: tests/sequence_transforms/range2_55.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBalancedAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBalancedAllocation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DyadicBalancedAllocation.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBalancedAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBalancedAllocation.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\n\
    namespace eez::daily {\nclass DyadicBalancedAllocation {\n  using U = std::uint64_t;\n\
    \  int depth_;\n  U total_;\n\npublic:\n  DyadicBalancedAllocation(int depth,\
    \ U total) : depth_(depth), total_(total) {\n    if (depth < 0 || depth > 63)\
    \ {\n      throw std::invalid_argument(\"depth must be 0..63\");\n    }\n  }\n\
    \  U size() const { return U(1) << depth_; }\n  U subtree_sum(int d, U index)\
    \ const {\n    if (d < 0 || d > depth_ || index >= (U(1) << d)) {\n      throw\
    \ std::out_of_range(\"node\");\n    }\n    U rank = 0;\n    for (int j = 0; j\
    \ < d; ++j) {\n      rank = rank * 2 + (index & 1);\n      index >>= 1;\n    }\n\
    \    return (total_ >> d) + (rank < (total_ & ((U(1) << d) - 1)));\n  }\n  U at(U\
    \ i) const { return subtree_sum(depth_, i); }\n  int optimum_spread() const {\
    \ return (total_ & (size() - 1)) != 0; }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicBalancedAllocation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_55.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicBalancedAllocation.hpp
layout: document
title: "\u3069\u306E\u4E8C\u5206\u6728\u30EC\u30D9\u30EB\u3067\u3082\u548C\u304C\u6700\
  \u3082\u5747\u7B49\u306A\u6574\u6570\u5217\u3092\u4F5C\u308B"
---

総和 K、長さ 2^d の非負整数列を構成する。隣接する互いに重ならない2項を一斉に和へ縮約した各段階について、最大値と最小値の差の最大を最小化する。

## API

`eez::daily::DyadicBalancedAllocation(depth,total)`

optimum_spread、各葉 at(i)、深さ t のノード和 subtree_sum(t,i) を列を展開せず取得できる。 $0\le d\le63$、総和は uint64。葉と根はそれぞれ深さ d と0。

**計算量：** 構築・領域 $O(1)$、深さ $t$ の参照 $O(t)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/DyadicBalancedAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DyadicBalancedAllocation a(3,11); assert(a.optimum_spread()==1 && a.subtree_sum(1,0)==6 && a.at(0)==2);
}
~~~

## 成立する理由

各ノードを床と天井に均等分割すれば、各段の総和の差は高々1。葉が全て等しくなる場合だけ差0。余りを左から交互に割り振る際、位置の下位桁から読んだ順が余分な1を受け取る順位になる。

**関連問題：** [ABC422D](https://atcoder.jp/contests/abc422/tasks/abc422_d)
