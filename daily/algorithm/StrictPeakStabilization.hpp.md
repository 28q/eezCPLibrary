---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_07.cpp
    title: tests/sequence_grid_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictPeakStabilization.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictPeakStabilization.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictPeakStabilization.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictPeakStabilization.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ PeakRun {\n    Cell cell;\n    std::int64_t decrements;\n};\nstruct PeakStable\
    \ {\n    Matrix board;\n    std::int64_t operations;\n    std::vector<PeakRun>\
    \ runs;\n};\n// Repeatedly decrease by 1 a cell strictly greater than ALL its\
    \ orthogonal neighbours (at least one neighbour).\ninline PeakStable strict_peak_stabilization(const\
    \ Matrix &a) {\n    auto [h, w] = detail::shape(a);\n    PeakStable out{a, 0,\
    \ {}};\n    for (int i = 0; i < h; ++i)\n        for (int j = 0; j < w; ++j) {\n\
    \            bool has = false;\n            auto m = INT32_MIN;\n            for\
    \ (int d = 0; d < 4; ++d) {\n                int r = i + detail::dr[d], c = j\
    \ + detail::dc[d];\n                if (r >= 0 && c >= 0 && r < h && c < w) {\n\
    \                    has = true;\n                    m = std::max(m, a[r][c]);\n\
    \                }\n            }\n            if (has && a[i][j] > m) {\n   \
    \             auto k = std::int64_t(a[i][j]) - m;\n                out.board[i][j]\
    \ = m;\n                out.operations += k;\n                out.runs.push_back({{i,\
    \ j}, k});\n            }\n        }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictPeakStabilization.hpp
  requiredBy:
  - tests/sequence_grid_07.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictPeakStabilization.hpp
layout: document
title: "\u53B3\u5BC6\u306A\u5C40\u6240\u6700\u5927\u306E\u5358\u4F4D\u6E1B\u7B97\u3092\
  \u307E\u3068\u3081\u308B"
---

整数盤面で、上下左右の隣が存在し、そのすべてより厳密に高いセルを一ずつ下げる。操作不能まで続けた盤面と手数を、値の差に比例せず求める。

## API

`strict_peak_stabilization(a)`（名前空間 `eez::daily::board`）

`PeakStable{board,operations,runs}` の `runs` は `{cell,decrements}`。負数可。単一セルは隣がないので変更しない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StrictPeakStabilization.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=strict_peak_stabilization({{2,8,4}});
    assert(p.operations==4 && p.board[0][1]==4);
}
~~~
{% endraw %}

## 判定の根拠

ある初期ピークは最も高い隣と同じ値に達すると停止する。隣り合う二つの初期ピークはなく、ピークを下げてもそのどの隣よりも低くならないため、新しいピークも生じない。従って初期ピークだけを一回調べれば、操作順によらない最終盤面と回数が得られる。

## 計算量と契約

時間 $O(HW)$、返り値を除く空間 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
