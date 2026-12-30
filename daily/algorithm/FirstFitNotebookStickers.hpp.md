---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstFitNotebookStickers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstFitNotebookStickers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FirstFitNotebookStickers.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstFitNotebookStickers.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstFitNotebookStickers.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct NotebookPlacement {\n  Cell corner;\n  int quarter_turns;\n};\nstruct\
    \ NotebookStickers {\n  Bits board;\n  std::vector<std::optional<NotebookPlacement>>\
    \ placement;\n};\ninline NotebookStickers first_fit_notebook_stickers(int h, int\
    \ w,\n                                                    const std::vector<Bits>\
    \ &stickers) {\n  if (h < 0 || w < 0 || std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ - 1) {\n    throw std::invalid_argument(\"notebook size\");\n  }\n  NotebookStickers\
    \ out{Bits(h, std::string(w, '0')), {}};\n  for (auto s : stickers) {\n    auto\
    \ [a, b] = detail::bits(s);\n    bool ink = false;\n    for (auto const &row :\
    \ s) {\n      ink |= row.find('1') != std::string::npos;\n    }\n    if (!ink)\
    \ {\n      throw std::invalid_argument(\"blank sticker\");\n    }\n    std::optional<NotebookPlacement>\
    \ placed;\n    for (int rot = 0; rot < 4 && !placed; ++rot) {\n      for (int\
    \ r = 0; r <= h - a && !placed; ++r) {\n        for (int c = 0; c <= w - b &&\
    \ !placed; ++c) {\n          bool ok = true;\n          for (int y = 0; y < a\
    \ && ok; ++y) {\n            for (int x = 0; x < b; ++x) {\n              if (s[y][x]\
    \ == '1' && out.board[r + y][c + x] == '1') {\n                ok = false;\n \
    \               break;\n              }\n            }\n          }\n        \
    \  if (ok) {\n            placed = NotebookPlacement{{r, c}, rot};\n         \
    \   for (int y = 0; y < a; ++y) {\n              for (int x = 0; x < b; ++x) {\n\
    \                if (s[y][x] == '1') {\n                  out.board[r + y][c +\
    \ x] = '1';\n                }\n              }\n            }\n          }\n\
    \        }\n      }\n      if (!placed && rot < 3) {\n        Bits next(b, std::string(a,\
    \ '0'));\n        for (int y = 0; y < a; ++y) {\n          for (int x = 0; x <\
    \ b; ++x) {\n            next[x][a - y - 1] = s[y][x];\n          }\n        }\n\
    \        s = std::move(next);\n        std::swap(a, b);\n      }\n    }\n    out.placement.push_back(placed);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstFitNotebookStickers.hpp
  requiredBy:
  - tests/sequence_grid2_11.cpp
  - tests/sequence_grid2_11_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstFitNotebookStickers.hpp
layout: document
title: "\u56F3\u5F62\u306E 90 \u5EA6\u56DE\u8EE2\u4ED8\u304D\u8F9E\u66F8\u9806\u6700\
  \u521D\u306E\u975E\u4EA4\u5DEE\u914D\u7F6E\u306E\u9010\u6B21\u69CB\u6210"
---

空の方眼ノートと二値シール列に対し、各シールを0・90・180・270度の順、各向きでは左上座標の行優先順で試す。既存の着色部と重ならない最初の位置に貼り、なければ飛ばす。

## API

`first_fit_notebook_stickers(h,w,stickers)`。貼るのはシールの1セルだけだが、0を含めた外形矩形全体がノート内に収まること。シールは非空・1を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FirstFitNotebookStickers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=first_fit_notebook_stickers(2,1,{{"11"}});
    assert(x.placement[0]->quarter_turns==1 && (x.board==Bits{"1","1"}));
}
~~~
{% endraw %}

## 正当性

向きと座標の優先順位に従って全候補を調べ、着色集合が交わらない最初の候補を即時確定する。その確定盤を次の入力として繰り返せば逐次規則に厳密に一致する。

## 計算量・制約

シール面積を $A_i$ として時間 $O(HW+\sum_i (HW+1)A_i)$、出力以外の領域 $O(\max_i A_i)$。
