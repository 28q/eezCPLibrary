---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WindowHistogramAdvertisement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowHistogramAdvertisement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WindowHistogramAdvertisement.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowHistogramAdvertisement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WindowHistogramAdvertisement.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::int64_t> window_histogram_advertisement(const std::vector<int>\
    \ &a,\n                                                                int width)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (width\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive width\");\n  }\n  for\
    \ (int h : a) {\n    if (h < 0) {\n      throw std::invalid_argument(\"negative\
    \ height\");\n    }\n  }\n  int n = (int)a.size();\n  if (width > n) {\n    return\
    \ {};\n  }\n  using I = std::int64_t;\n  int wins = n - width + 1;\n  std::vector<int>\
    \ lo(n), hi(n), st;\n  for (int i = 0; i < n; ++i) {\n    while (!st.empty() &&\
    \ a[st.back()] >= a[i]) {\n      st.pop_back();\n    }\n    lo[i] = st.empty()\
    \ ? 0 : st.back() + 1;\n    st.push_back(i);\n  }\n  st.clear();\n  for (int i\
    \ = n - 1; i >= 0; --i) {\n    while (!st.empty() && a[st.back()] >= a[i]) {\n\
    \      st.pop_back();\n    }\n    hi[i] = st.empty() ? n : st.back();\n    st.push_back(i);\n\
    \  }\n  struct Line {\n    I m = 0, b = 0;\n    I at(int x) const { return m *\
    \ x + b; }\n  };\n  if (static_cast<std::size_t>(wins) > std::vector<Line>().max_size()\
    \ / 4) {\n    throw std::length_error(\"too many windows\");\n  }\n  std::vector<Line>\
    \ tree(static_cast<std::size_t>(wins) * 4);\n  auto line = [&](auto &&self, std::size_t\
    \ v, int l, int r, Line f) -> void {\n    int m = l + (r - l) / 2;\n    if (f.at(m)\
    \ > tree[v].at(m)) {\n      std::swap(f, tree[v]);\n    }\n    if (r - l == 1)\
    \ {\n      return;\n    }\n    if (f.at(l) > tree[v].at(l)) {\n      self(self,\
    \ 2 * v, l, m, f);\n    } else if (f.at(r - 1) > tree[v].at(r - 1)) {\n      self(self,\
    \ 2 * v + 1, m, r, f);\n    }\n  };\n  auto add = [&](auto &&self, std::size_t\
    \ v, int l, int r, int ql, int qr, Line f) -> void {\n    if (qr <= l || r <=\
    \ ql || ql >= qr) {\n      return;\n    }\n    if (ql <= l && r <= qr) {\n   \
    \   line(line, v, l, r, f);\n      return;\n    }\n    int m = l + (r - l) / 2;\n\
    \    self(self, 2 * v, l, m, ql, qr, f);\n    self(self, 2 * v + 1, m, r, ql,\
    \ qr, f);\n  };\n  for (int i = 0; i < n; ++i) {\n    int L = lo[i], R = hi[i],\
    \ u = std::min(L, R - width), w = std::max(L, R - width);\n    I h = a[i];\n \
    \   add(add, 1, 0, wins, L - width + 1, u, {h, h * (width - L)});\n    add(add,\
    \ 1, 0, wins, u, w + 1, {0, h * std::min(width, R - L)});\n    add(add, 1, 0,\
    \ wins, w + 1, R, {-h, h * R});\n  }\n  std::vector<I> out(wins);\n  for (int\
    \ x = 0; x < wins; ++x) {\n    int l = 0, r = wins;\n    std::size_t v = 1;\n\
    \    for (;;) {\n      out[x] = std::max(out[x], tree[v].at(x));\n      if (r\
    \ - l == 1) {\n        break;\n      }\n      int m = l + (r - l) / 2;\n     \
    \ if (x < m) {\n        r = m;\n        v *= 2;\n      } else {\n        l = m;\n\
    \        v = 2 * v + 1;\n      }\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WindowHistogramAdvertisement.hpp
  requiredBy:
  - tests/sequence_transforms/range2_30.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WindowHistogramAdvertisement.hpp
layout: document
title: "\u5404\u56FA\u5B9A\u9577\u7A93\u306B\u53CE\u307E\u308B\u30D2\u30B9\u30C8\u30B0\
  \u30E9\u30E0\u5185\u306E\u6700\u5927\u9577\u65B9\u5F62"
---

高さが非負の板を並べたヒストグラムに対し、幅 $K$ の各窓内に完全に収まる軸平行長方形の最大面積を求める。

## API

`eez::daily::window_histogram_advertisement(heights,width)`

左端順の最大面積列を int64_t で返す。窓が配列より長ければ空列。 各板幅は 1。高さは非負 int、窓幅は正の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log^2 N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WindowHistogramAdvertisement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((window_histogram_advertisement({2,1,4,4},3)==std::vector<std::int64_t>{4,8}));
}
~~~

## 成立する理由

一枚を高さの基準に、その高さ以上が続く最大区間を左右の単調スタックで求める。その区間と窓との重なり幅は、窓の移動に対して増加・一定・減少の三部分になる。各部分の面積を線分として登録し、窓ごとに最大値を取る。

**関連問題：** [CSES3227](https://cses.fi/problemset/task/3227)
