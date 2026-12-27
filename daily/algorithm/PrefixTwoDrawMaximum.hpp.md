---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixTwoDrawMaximum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixTwoDrawMaximum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrefixTwoDrawMaximum.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixTwoDrawMaximum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixTwoDrawMaximum.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<int> prefix_two_draw_maximum(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  constexpr int m = 998244353;\n\
    \  if (a.size() >= m) {\n    throw std::length_error(\"noninvertible prefix\"\
    );\n  }\n  std::vector<int> xs = a, inv(a.size() + 1), out;\n  std::sort(xs.begin(),\
    \ xs.end());\n  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());\n  FenwickTree<I>\
    \ count(xs.size()), sum(xs.size());\n  I total = 0, ordered = 0;\n  int n = 0;\n\
    \  for (int x : a) {\n    ++n;\n    inv[n] = n == 1 ? 1 : int(m - I(m / n) * inv[m\
    \ % n] % m);\n    auto p = std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();\n\
    \    I less = count.prefix_sum(p + 1), weight = sum.prefix_sum(p + 1);\n    I\
    \ partners = I(x) * less + (total - weight);\n    ordered = (ordered + 2 * (partners\
    \ % m) + x) % m;\n    if (ordered < 0) {\n      ordered += m;\n    }\n    out.push_back(int(ordered\
    \ * inv[n] % m * inv[n] % m));\n    count.add(p, 1);\n    sum.add(p, x);\n   \
    \ total += x;\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PrefixTwoDrawMaximum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixTwoDrawMaximum.hpp
layout: document
title: "\u5404\u63A5\u982D\u8F9E\u304B\u3089\u5FA9\u5143\u62BD\u51FA\u3057\u305F\u4E8C\
  \u5024\u306E\u6700\u5927\u5024\u306E\u671F\u5F85\u5024\u3092\u6C42\u3081\u308B"
---

整数列の各非空接頭辞について、そこから独立一様に 2 回取り出した値の最大値の期待値を求める。

## API

`eez::daily::prefix_two_draw_maximum(values)`

各接頭辞長順に、期待値を法 998244353 で返す。符号付き入力および値の重複を許す。 $N<998244353$。順序付き・復元抽出であり、同じ添字を 2 回選んでもよい。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixTwoDrawMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=prefix_two_draw_maximum({2,2,2}); assert((q==std::vector<int>{2,2,2}));
}
~~~

## 成立する理由

新しい値 $v$ を含む順序対は、相手が $v$ 以下なら最大が $v$、それ以外なら相手の値になる。値別の個数・和から寄与を加え、各接頭辞長の二乗で割る。

**関連問題：** [ABC276F](https://atcoder.jp/contests/abc276/tasks/abc276_f)
