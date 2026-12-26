---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdFloodProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdFloodProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThresholdFloodProfile.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdFloodProfile.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdFloodProfile.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\nclass ThresholdFloodProfile {\n  std::vector<int>\
    \ order_;\n\npublic:\n  ThresholdFloodProfile(const Matrix &a, Cell s) {\n   \
    \ auto [h, w] = detail::shape(a);\n    if (s.r < 0 || s.r >= h || s.c < 0 || s.c\
    \ >= w) {\n      throw std::invalid_argument(\"source\");\n    }\n    std::vector<bool>\
    \ seen(h * w);\n    using P = std::pair<int, int>;\n    std::priority_queue<P,\
    \ std::vector<P>, std::greater<P>> q;\n    auto push = [&](int r, int c) {\n \
    \     int v = r * w + c;\n      if (!seen[v]) {\n        seen[v] = true;\n   \
    \     q.push({a[r][c], v});\n      }\n    };\n    push(s.r, s.c);\n    int high\
    \ = std::numeric_limits<int>::min();\n    while (!q.empty()) {\n      auto [x,\
    \ v] = q.top();\n      q.pop();\n      high = std::max(high, x);\n      order_.push_back(high);\n\
    \      for (int i = 0; i < 4; ++i) {\n        int y = v / w + detail::dr[i], c\
    \ = v % w + detail::dc[i];\n        if (y >= 0 && y < h && c >= 0 && c < w) {\n\
    \          push(y, c);\n        }\n      }\n    }\n  }\n  int count_below(std::int64_t\
    \ k) const {\n    return static_cast<int>(std::lower_bound(order_.begin(), order_.end(),\
    \ k) - order_.begin());\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThresholdFloodProfile.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThresholdFloodProfile.hpp
layout: document
title: "\u5024\u304C\u95BE\u5024\u672A\u6E80\u306E\u30BB\u30EB\u3060\u3051\u3092\u6B69\
  \u3051\u308B\u3068\u304D\u306E\u5230\u9054\u6570\u3092\u5404\u95BE\u5024\u3067\u6C42\
  \u3081\u308B"
---

値付き盤と始点に対し、指定閾値より小さいセルだけを4近傍移動して初訪問できるセル数を求める。閾値を変える複数回の問い合わせに対応する。

## API

`ThresholdFloodProfile p(a,start); p.count_below(k)`。閾値は int64。盤の値は負でもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThresholdFloodProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    ThresholdFloodProfile p({{2,6},{1,5}},{0,0});
    assert(p.count_below(5)==2 && p.count_below(6)==3);
}
~~~
{% endraw %}

## 正当性

到達済み領域と接する未採用セルを値の小さい順に取り出す。現在までに取り出した値の最大がその地点への経路に必要なボトルネックで、次に取り出す前に残る経路はいずれも境界を少なくとも1回越える。従って記録した非減少の必要値列に対して二分探索できる。

## 計算量・制約

$S=HW$ として前処理時間 $O(S\log S)$、領域 $O(S)$、1問 $O(\log S)$。
