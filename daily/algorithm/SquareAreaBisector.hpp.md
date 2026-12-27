---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareAreaBisector.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareAreaBisector.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquareAreaBisector.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareAreaBisector.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareAreaBisector.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct SquareAreaLevel {\n  std::int64_t base_y,\
    \ numerator, denominator;\n};\ninline std::optional<SquareAreaLevel>\nsquare_area_bisector(const\
    \ std::vector<std::array<int, 3>> &squares, bool union_only = true) {\n  if (squares.empty())\
    \ {\n    return {};\n  }\n  if (squares.size() > 200000) {\n    throw std::length_error(\"\
    squares\");\n  }\n  using I = std::int64_t;\n  struct Event {\n    int y, x, r,\
    \ d;\n  };\n  struct Band {\n    int lo, hi;\n    I width;\n  };\n  std::vector<int>\
    \ xs;\n  std::vector<Event> ev;\n  for (auto [x, y, l] : squares) {\n    if (x\
    \ < 0 || y < 0 || x > 1000000000 || y > 1000000000 || l <= 0 || l > 1000000000)\
    \ {\n      throw std::invalid_argument(\"square\");\n    }\n    xs.push_back(x);\n\
    \    xs.push_back(x + l);\n    ev.push_back({y, x, x + l, 1});\n    ev.push_back({y\
    \ + l, x, x + l, -1});\n  }\n  std::sort(xs.begin(), xs.end());\n  xs.erase(std::unique(xs.begin(),\
    \ xs.end()), xs.end());\n  std::sort(ev.begin(), ev.end(), [](auto a, auto b)\
    \ { return a.y < b.y; });\n  std::vector<int> cnt(xs.size() * 4);\n  std::vector<I>\
    \ covered(xs.size() * 4);\n  auto update = [&](auto &&self, int p, int l, int\
    \ r, int a, int b, int d) -> void {\n    if (b <= l || r <= a) {\n      return;\n\
    \    }\n    if (a <= l && r <= b) {\n      cnt[p] += d;\n    } else {\n      int\
    \ m = (l + r) / 2;\n      self(self, 2 * p, l, m, a, b, d);\n      self(self,\
    \ 2 * p + 1, m, r, a, b, d);\n    }\n    covered[p] = cnt[p] ? I(xs[r]) - xs[l]\
    \ : (r - l == 1 ? 0 : covered[2 * p] + covered[2 * p + 1]);\n  };\n  std::vector<Band>\
    \ bands;\n  I total = 0, width = 0;\n  int prev = ev[0].y;\n  for (std::size_t\
    \ i = 0; i < ev.size();) {\n    int y = ev[i].y;\n    if (prev < y && width) {\n\
    \      if (width > (INT64_MAX - total) / (y - prev)) {\n        throw std::overflow_error(\"\
    square area\");\n      }\n      total += width * (y - prev);\n      bands.push_back({prev,\
    \ y, width});\n    }\n    do {\n      auto e = ev[i++];\n      if (union_only)\
    \ {\n        int l = std::lower_bound(xs.begin(), xs.end(), e.x) - xs.begin(),\n\
    \            r = std::lower_bound(xs.begin(), xs.end(), e.r) - xs.begin();\n \
    \       update(update, 1, 0, int(xs.size()) - 1, l, r, e.d);\n        width =\
    \ covered[1];\n      } else {\n        width += I(e.d) * (e.r - e.x);\n      }\n\
    \    } while (i < ev.size() && ev[i].y == y);\n    prev = y;\n  }\n  I sofar =\
    \ 0, half = total / 2 + total % 2;\n  for (auto b : bands) {\n    I v = b.width\
    \ * (b.hi - b.lo);\n    if (v >= half - sofar) {\n      return SquareAreaLevel{b.lo,\
    \ total - 2 * sofar, 2 * b.width};\n    }\n    sofar += v;\n  }\n  throw std::logic_error(\"\
    no area\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareAreaBisector.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareAreaBisector.hpp
layout: document
title: "\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u306E\u9762\u7A4D\u3092\u4E8C\u7B49\u5206\
  \u3059\u308B\u6700\u3082\u4F4E\u3044\u6C34\u5E73\u7DDA\u3092\u6C42\u3081\u308B"
---

軸平行正方形の集合から、上下に同じ面積が来る最小の高さを求める。重なりを1回だけ数える和集合と、重複して数える面積和を同じAPIで選べる。

## API

`square_area_bisector(squares,union_only)`。各要素は{x,y,side}、0≤x,y≤10⁹、1≤side≤10⁹、高々20万個、採用モードの総面積がint64に収まること。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareAreaBisector.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::array<int,3>> s{{0,0,2},{1,1,1}}; auto y=square_area_bisector(s,true); assert(y && y->base_y*y->denominator+y->numerator==y->denominator);
}
~~~
{% endraw %}

## 正当性

全ての底辺・上辺を下から順に処理すると、その間の水平帯で被覆幅は一定。重複ありなら活動中の辺長の総和、和集合なら座標圧縮区間木の被覆長を使う。面積累計が初めて半分に達する帯の中で一次式を解き、空白帯をまたぐときも最低の高さが得られる。

## 計算量・制約

正方形数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。
