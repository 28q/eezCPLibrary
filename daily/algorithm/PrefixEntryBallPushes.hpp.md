---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_06_samples.cpp
    title: tests/sequence_grid2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixEntryBallPushes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixEntryBallPushes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PrefixEntryBallPushes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixEntryBallPushes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixEntryBallPushes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct EntryBallPush {\n  bool row;\n  int index;\n};\ninline std::optional<std::vector<EntryBallPush>>\
    \ prefix_entry_ball_pushes(const Bits &g) {\n  auto [h, w] = detail::bits(g);\n\
    \  std::vector<bool> top(w, true);\n  std::vector<EntryBallPush> plan;\n  for\
    \ (int i = 0; i < h; ++i) {\n    bool left = true;\n    for (int j = 0; j < w;\
    \ ++j) {\n      if (g[i][j] == '0') {\n        left = false;\n        top[j] =\
    \ false;\n        continue;\n      }\n      if (left) {\n        plan.push_back({true,\
    \ i});\n      } else if (top[j]) {\n        plan.push_back({false, j});\n    \
    \  } else {\n        return std::nullopt;\n      }\n    }\n  }\n  return plan;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PrefixEntryBallPushes.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  - tests/sequence_grid2_06_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PrefixEntryBallPushes.hpp
layout: document
title: "\u884C\u30FB\u5217\u306E\u63A5\u982D\u8F9E\u306E\u6700\u521D\u306E 0 \u3092\
  \ 1 \u306B\u3059\u308B\u64CD\u4F5C\u306B\u3088\u308B\u884C\u5217\u69CB\u6210"
---

空の長方形に、行の左端か列の上端から球を押し込む。既に球があるセルでは元の球を奥へ押し、最初の空きセルまで進んで停止する。指定の二値盤を作る押し込み列を求める。

## API

`prefix_entry_ball_pushes(g)`。返値の各要素は `{row,index}`（rowなら左から、列なら上から）。0/1盤。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PrefixEntryBallPushes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=prefix_entry_ball_pushes({"10","11"});
    assert(p&&p->size()==3);
}
~~~
{% endraw %}

## 正当性

各1セルでは、その左側すべてまたは上側すべてが最終形でも1でなければ、そこまで押せない。この条件が成り立つなら行優先順に1セルを埋める。選んだ側の手前のセルは既にすべて1なので、このセルがちょうど最初の空きになる。

## 計算量・制約

時間 $O(HW)$、出力を除く領域 $O(W)$。幅0では行検査 $O(H)$。
