---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FaceTurnCube.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceTurnCube.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FaceTurnCube.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FaceTurnCube.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceTurnCube.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::map<char, Bits> face_turn_cube(const\
    \ std::vector<std::string> &moves) {\n  using V = std::array<int, 3>;\n  struct\
    \ Face {\n    char id, color;\n    V n, right, down;\n  };\n  const std::array<Face,\
    \ 6> fs{{{'U', 'w', {0, 1, 0}, {1, 0, 0}, {0, 0, 1}},\n                      \
    \          {'D', 'y', {0, -1, 0}, {1, 0, 0}, {0, 0, -1}},\n                  \
    \              {'F', 'r', {0, 0, 1}, {1, 0, 0}, {0, -1, 0}},\n               \
    \                 {'B', 'o', {0, 0, -1}, {-1, 0, 0}, {0, -1, 0}},\n          \
    \                      {'L', 'g', {-1, 0, 0}, {0, 0, 1}, {0, -1, 0}},\n      \
    \                          {'R', 'b', {1, 0, 0}, {0, 0, -1}, {0, -1, 0}}}};\n\
    \  auto dot = [](V a, V b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };\n\
    \  struct Sticker {\n    V p, n;\n    char c;\n  };\n  std::vector<Sticker> a;\n\
    \  for (auto f : fs) {\n    for (int i = -1; i <= 1; ++i) {\n      for (int j\
    \ = -1; j <= 1; ++j) {\n        V p = f.n;\n        for (int t = 0; t < 3; ++t)\
    \ {\n          p[t] += j * f.right[t] + i * f.down[t];\n        }\n        a.push_back({p,\
    \ f.n, f.color});\n      }\n    }\n  }\n  for (const auto &m : moves) {\n    if\
    \ (m.size() != 2 || (m[1] != '+' && m[1] != '-')) {\n      throw std::invalid_argument(\"\
    turn\");\n    }\n    auto f = std::find_if(fs.begin(), fs.end(), [&](auto x) {\
    \ return x.id == m[0]; });\n    if (f == fs.end()) {\n      throw std::invalid_argument(\"\
    face\");\n    }\n    V n = f->n;\n    int sign = m[1] == '+' ? -1 : 1;\n    auto\
    \ rot = [&](V v) {\n      V out{};\n      int proj = dot(n, v);\n      for (int\
    \ t = 0; t < 3; ++t) {\n        out[t] = proj * n[t] +\n                 sign\
    \ * (n[(t + 1) % 3] * v[(t + 2) % 3] - n[(t + 2) % 3] * v[(t + 1) % 3]);\n   \
    \   }\n      return out;\n    };\n    for (auto &x : a) {\n      if (dot(n, x.p)\
    \ == 1) {\n        x.p = rot(x.p);\n        x.n = rot(x.n);\n      }\n    }\n\
    \  }\n  std::map<char, Bits> out;\n  for (auto f : fs) {\n    Bits b(3, std::string(3,\
    \ '?'));\n    for (auto x : a) {\n      if (x.n == f.n) {\n        b[1 + dot(x.p,\
    \ f.down)][1 + dot(x.p, f.right)] = x.c;\n      }\n    }\n    out.emplace(f.id,\
    \ b);\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FaceTurnCube.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FaceTurnCube.hpp
layout: document
title: "\u8272\u4ED8\u304D\u7ACB\u65B9\u4F53\u306E\u6307\u793A\u3055\u308C\u305F\u9762\
  \u3060\u3051\u3092\u9806\u306B\u56DE\u8EE2\u3059\u308B"
---

完成状態の3×3×3立方体と既知の面回転列を与える。各手をその面の外から見た向きに適用した後の6面の色を求める。

## API

`face_turn_cube(moves)`。各手は U,D,F,B,L,R と +（時計回り）または - の2文字。戻り値の同名キーは外から見た各面の行列。初期色は順に w,y,r,o,g,b。U の上は背面、D の上は正面、側面の上は上面。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FaceTurnCube.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=face_turn_cube({"L-"});
    assert((a.at('U')==Bits{"rww","rww","rww"}));
}
~~~
{% endraw %}

## 正当性

各シールの位置と外向き法線を3次元整数ベクトルで保持する。回転軸上の座標が1の層のみ、軸への射影と外積で90度回転する。位置と法線を同時に変換するので、隣接面に渡る列も正しい向きになる。

## 計算量・制約

$K$ 手の時間 $O(K)$、補助領域 $O(1)$（54枚固定）。
