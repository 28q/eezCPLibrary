---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_08.cpp
    title: tests/sequence_grid_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCompassSurvival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCompassSurvival.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCompassSurvival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCompassSurvival.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board {\n\
    struct CompassRegion {\n    int top, bottom, left, right;\n    bool contains(Cell\
    \ p) const { return top <= p.r && p.r < bottom && left <= p.c && p.c < right;\
    \ }\n};\ninline CompassRegion adversarial_compass_survival(int h, int w, const\
    \ std::string &s, const std::string &t) {\n    detail::positive(h, w);\n    if\
    \ (s.size() != t.size())\n        throw std::invalid_argument(\"commands of unequal\
    \ length\");\n    auto dir = [](char ch) {\n        switch (ch) {\n        case\
    \ 'U':\n            return Cell{-1, 0};\n        case 'D':\n            return\
    \ Cell{1, 0};\n        case 'L':\n            return Cell{0, -1};\n        case\
    \ 'R':\n            return Cell{0, 1};\n        default:\n            throw std::invalid_argument(\"\
    invalid compass command\");\n        }\n    };\n    for (char ch : s)\n      \
    \  dir(ch);\n    for (char ch : t)\n        dir(ch);\n    CompassRegion a{0, h,\
    \ 0, w};\n    for (auto k = s.size(); k--;) {\n        auto d = dir(t[k]);\n \
    \       if (d.r < 0 && a.bottom < h)\n            ++a.bottom;\n        if (d.r\
    \ > 0 && a.top > 0)\n            --a.top;\n        if (d.c < 0 && a.right < w)\n\
    \            ++a.right;\n        if (d.c > 0 && a.left > 0)\n            --a.left;\n\
    \        d = dir(s[k]);\n        if (d.r < 0)\n            ++a.top;\n        if\
    \ (d.r > 0)\n            --a.bottom;\n        if (d.c < 0)\n            ++a.left;\n\
    \        if (d.c > 0)\n            --a.right;\n        if (a.top >= a.bottom ||\
    \ a.left >= a.right)\n            return {0, 0, 0, 0};\n    }\n    return a;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdversarialCompassSurvival.hpp
  requiredBy:
  - tests/sequence_grid_08.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialCompassSurvival.hpp
layout: document
title: "\u65B9\u5411\u6307\u5B9A\u306E\u4EFB\u610F\u79FB\u52D5\u3092\u4EA4\u4E92\u306B\
  \u884C\u3046\u30B2\u30FC\u30E0\u306E\u76E4\u5185\u6B8B\u5B58\u4FDD\u8A3C\u9818\u57DF"
---

縦 $H$、横 $W$ の盤で、各手番に攻撃側が指定方向へ押すか見送り、防御側が別の指定方向へ戻すか見送る。途中で盤外に出ないことを防御側が保証できる開始位置を求める。

## API

`adversarial_compass_survival(h,w,attack,defend)`（名前空間 `eez::daily::board`）

方向は `UDLR`、盤の両辺は正、命令列の長さは等しい。返す領域は上下左右すべて半開。`contains(cell)` で判定する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialCompassSurvival.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=adversarial_compass_survival(2,3,"R","L"); assert(r.contains({0,1}) && !r.contains({0,2}));
}
~~~
{% endraw %}

## 判定の根拠

安全な長方形から逆算する。防御手は移動前後の和集合を盤内に切り、攻撃手はどちらを選ばれても残る共通部分を取る。どちらも長方形のままで、空集合は以後空。

## 計算量と契約

命令数を $T$ として時間 $O(T)$、追加領域 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
