---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleToggleComponentProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleToggleComponentProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleToggleComponentProfile.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleToggleComponentProfile.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleToggleComponentProfile.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include \"../graph/BlockCutForest.hpp\"\nnamespace eez::daily::board {\ninline\
    \ std::pair<int, Matrix> single_toggle_component_profile(const Bits &a) {\n  auto\
    \ [h, w] = detail::bits(a);\n  int n = h * w;\n  std::vector<int> id(n, -1), comp(n,\
    \ -1);\n  std::vector<std::pair<int, int>> edges;\n  int K = 0;\n  for (int i\
    \ = 0; i < n; ++i) {\n    if (a[i / w][i % w] == '1') {\n      id[i] = K++;\n\
    \      if (i >= w && id[i - w] >= 0) {\n        edges.emplace_back(id[i], id[i\
    \ - w]);\n      }\n      if (i % w && id[i - 1] >= 0) {\n        edges.emplace_back(id[i],\
    \ id[i - 1]);\n      }\n    }\n  }\n  eez::daily::BlockCutForest cut(K, edges);\n\
    \  int base = cut.components();\n  for (int i = 0; i < n; ++i) {\n    if (id[i]\
    \ >= 0 && comp[i] < 0) {\n      comp[i] = i;\n      std::vector<int> q{i};\n \
    \     for (std::size_t j = 0; j < q.size(); ++j) {\n        for (int k = 0; k\
    \ < 4; ++k) {\n          int r = q[j] / w + detail::dr[k], c = q[j] % w + detail::dc[k];\n\
    \          if (r >= 0 && r < h && c >= 0 && c < w && id[r * w + c] >= 0 && comp[r\
    \ * w + c] < 0) {\n            comp[r * w + c] = i;\n            q.push_back(r\
    \ * w + c);\n          }\n        }\n      }\n    }\n  }\n  Matrix out(h, std::vector<std::int32_t>(w));\n\
    \  for (int i = 0; i < n; ++i) {\n    if (id[i] >= 0) {\n      out[i / w][i %\
    \ w] = cut.components_without(id[i]);\n    } else {\n      std::array<int, 4>\
    \ ids{};\n      int d = 0;\n      for (int k = 0; k < 4; ++k) {\n        int r\
    \ = i / w + detail::dr[k], c = i % w + detail::dc[k];\n        if (r >= 0 && r\
    \ < h && c >= 0 && c < w && comp[r * w + c] >= 0 &&\n            std::find(ids.begin(),\
    \ ids.begin() + d, comp[r * w + c]) == ids.begin() + d) {\n          ids[d++]\
    \ = comp[r * w + c];\n        }\n      }\n      out[i / w][i % w] = base + 1 -\
    \ d;\n    }\n  }\n  return {base, std::move(out)};\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleToggleComponentProfile.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleToggleComponentProfile.hpp
layout: document
title: "\u4EFB\u610F\u306E\u4E00\u30DE\u30B9\u3092\u53CD\u8EE2\u3057\u305F\u5F8C\u306E\
  \u9023\u7D50\u6210\u5206\u6570\u3092\u5168\u3066\u6C42\u3081\u308B"
---

二値盤に対し、他のマスを保ち一マスだけ0↔1と反転する。1の四近傍連結成分数が各マスの反転によっていくつになるかを求める。

## API

`single_toggle_component_profile(occupied)` は `{initial, after}`。全セルの結果はそれぞれ元の盤からの独立な1操作。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleToggleComponentProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [base,after]=single_toggle_component_profile({"111"}); assert(base==1 && after[0][1]==2);
}
~~~
{% endraw %}

## 正当性

追加では隣りの異なる成分数 d を数え、成分数を1−dだけ変える。削除では点双連結分解でその1頂点を除いた成分数を求める。これらから一様な単点塗り・消去後の期待値も計算できる。

## 計算量・制約

時間・空間 $O(HW)$。
