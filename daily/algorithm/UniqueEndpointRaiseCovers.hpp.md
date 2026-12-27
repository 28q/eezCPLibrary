---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueEndpointRaiseCovers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueEndpointRaiseCovers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UniqueEndpointRaiseCovers.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueEndpointRaiseCovers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueEndpointRaiseCovers.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline int unique_endpoint_raise_covers(const std::vector<int> &a, int height,\
    \ int mod) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  if (mod <= 0) {\n    throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n  }\n  if (a.empty()) {\n    return 1 % mod;\n  }\n  I prev = static_cast<I>(height)\
    \ - a[0];\n  if (prev < 0 || prev > 1) {\n    return 0;\n  }\n  I ways = 1 % mod;\n\
    \  for (int i = 1; i < (int)a.size(); ++i) {\n    I v = static_cast<I>(height)\
    \ - a[i];\n    if (v < 0 || v > prev + 1 || v < prev - 1) {\n      return 0;\n\
    \    }\n    if (v == prev) {\n      ways = ways * (prev + 1) % mod;\n    } else\
    \ if (v == prev - 1) {\n      ways = ways * prev % mod;\n    }\n    prev = v;\n\
    \  }\n  return prev > 1 ? 0 : (int)ways;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniqueEndpointRaiseCovers.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniqueEndpointRaiseCovers.hpp
layout: document
title: "\u59CB\u70B9\u30FB\u7D42\u70B9\u3092\u5404\u4E00\u5EA6\u3057\u304B\u4F7F\u3048\
  \u306A\u3044\u533A\u9593\u52A0\u7B97\u3067\u9AD8\u3055\u3092\u63C3\u3048\u308B"
---

連続区間に一を足す。各開始位置は高々一回、各終了位置も高々一回しか使わない。全要素を指定高にする相異なる区間集合の個数を求める。

## API

`eez::daily::unique_endpoint_raise_covers(a,height,mod)`

操作順を区別しない区間集合の個数を正の指定法で返す。 長さ一の区間も可。値・目標は任意の int。空列は空の区間集合一通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UniqueEndpointRaiseCovers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(unique_endpoint_raise_covers({0,0,0},1,100)==4);
}
~~~

## 成立する理由

必要被覆数が隣へ一増えれば新区間を開始する。一減ればそこを覆う区間のどれか一つを閉じる。同数なら何もしないか、一つを閉じて次の位置で一つ開始できる。左右端の被覆数にも開始・終了の上限一がかかる。

**関連問題：** [CF466D](https://codeforces.com/contest/466/problem/D)
