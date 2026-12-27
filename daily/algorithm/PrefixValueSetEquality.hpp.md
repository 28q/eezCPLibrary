---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixValueSetEquality.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixValueSetEquality.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrefixValueSetEquality.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixValueSetEquality.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixValueSetEquality.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include\
    \ <map>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass PrefixValueSetEquality {\n  std::vector<int> left_count,\
    \ right_count, right_max;\n\npublic:\n  PrefixValueSetEquality(const std::vector<int>\
    \ &a, const std::vector<int> &b) {\n    if (std::max(a.size(), b.size()) > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    std::map<int,\
    \ int> id;\n    left_count.push_back(0);\n    for (int x : a) {\n      if (!id.contains(x))\
    \ {\n        int s = int(id.size()) + 1;\n        id.emplace(x, s);\n      }\n\
    \      left_count.push_back(int(id.size()));\n    }\n    right_count.push_back(0);\n\
    \    right_max.push_back(0);\n    std::set<int> all;\n    for (int x : b) {\n\
    \      all.insert(x);\n      auto it = id.find(x);\n      int rank = it == id.end()\
    \ ? int(id.size()) + 1 : it->second;\n      right_count.push_back(int(all.size()));\n\
    \      right_max.push_back(std::max(right_max.back(), rank));\n    }\n  }\n  bool\
    \ equal(int x, int y) const {\n    if (x < 0 || x >= int(left_count.size()) ||\
    \ y < 0 || y >= int(right_count.size())) {\n      throw std::out_of_range(\"invalid\
    \ prefix length\");\n    }\n    return left_count[x] == right_count[y] && left_count[x]\
    \ == right_max[y];\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixValueSetEquality.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixValueSetEquality.hpp
layout: document
title: "\u4E8C\u5217\u306E\u6307\u5B9A\u63A5\u982D\u8F9E\u304C\u540C\u3058\u5024\u96C6\
  \u5408\u3092\u6301\u3064\u304B\u53B3\u5BC6\u306B\u5224\u5B9A\u3059\u308B"
---

整数列 $A,B$ を固定し、$A$ の先頭 $x$ 項と $B$ の先頭 $y$ 項に現れる値の集合が等しいかを複数回判定する。

## API

`eez::daily::PrefixValueSetEquality(a,b)`

equal(x,y) は重複個数と出現順を無視する。ハッシュ衝突を仮定しない厳密判定。 二列の長さは異なってよい。どちらにも長さ 0 の接頭辞を指定できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 全長 $S$ に対して構築 $O(S\log S)$、照会 $O(1)$、空間 $O(S)$。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixValueSetEquality.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    PrefixValueSetEquality q({4,5,4},{5,4}); assert(q.equal(3,2) && !q.equal(1,1));
}
~~~

## 成立する理由

$A$ の初出順に 1 から番号を振る。$A$ の接頭辞の集合は常に先頭 $d$ 番まで。$B$ 側の相異数と最大番号がともに $d$ ならちょうど同じ集合である。未登場値にはすべて範囲外の番を与える。

**関連問題：** [ABC250E](https://atcoder.jp/contests/abc250/tasks/abc250_e)
