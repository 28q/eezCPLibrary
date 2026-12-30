---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_05.cpp
    title: tests/sequence_grid_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StockedStripePainting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedStripePainting.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StockedStripePainting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StockedStripePainting.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ StripeRun {\n    std::size_t color;\n    int begin, end;\n}; // half-open interval\
    \ along selected axis\nstruct StripePlan {\n    bool horizontal;\n    std::vector<StripeRun>\
    \ runs;\n};\n// Each used color paints exactly one full-width or full-height stripe\
    \ of thickness >=2, using stock per cell.\ninline std::optional<StripePlan> stocked_stripe_painting(int\
    \ h, int w,\n                                                         const std::vector<std::uint64_t>\
    \ &stock) {\n    if (h < 0 || w < 0)\n        throw std::invalid_argument(\"negative\
    \ board size\");\n    if (!h || !w)\n        return StripePlan{true, {}};\n  \
    \  for (bool horizontal : {true, false}) {\n        int span = horizontal ? w\
    \ : h, target = horizontal ? h : w;\n        std::vector<std::pair<int, std::size_t>>\
    \ caps;\n        for (std::size_t i = 0; i < stock.size(); ++i) {\n          \
    \  int v = static_cast<int>(std::min<std::uint64_t>(target, stock[i] / span));\n\
    \            if (v >= 2)\n                caps.emplace_back(v, i);\n        }\n\
    \        std::sort(caps.rbegin(), caps.rend());\n        std::int64_t sum = 0;\n\
    \        std::size_t k = 0;\n        while (k < caps.size() && sum < target)\n\
    \            sum += caps[k++].first;\n        if (sum < target || k > static_cast<std::size_t>(target\
    \ / 2))\n            continue;\n        StripePlan out{horizontal, {}};\n    \
    \    int extra = target - 2 * static_cast<int>(k), pos = 0;\n        for (std::size_t\
    \ i = 0; i < k; ++i) {\n            int d = std::min(extra, caps[i].first - 2),\
    \ nxt = pos + 2 + d;\n            extra -= d;\n            out.runs.push_back({caps[i].second,\
    \ pos, nxt});\n            pos = nxt;\n        }\n        return out;\n    }\n\
    \    return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StockedStripePainting.hpp
  requiredBy:
  - tests/sequence_grid_05.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StockedStripePainting.hpp
layout: document
title: "\u8272\u5225\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u5E452\u4EE5\u4E0A\u306E\u5358\
  \u8272\u5E2F\u306B\u3088\u308B\u5168\u76E4\u6577\u304D\u8A70\u3081"
---

高さ $H$、幅 $W$ の盤面と色別の塗料個数に対し、盤面全体を同方向の帯で覆う。各色は高々一本、帯幅は二以上、各セルが塗料一個を消費する。

## API

`stocked_stripe_painting(h,w,stock)`（名前空間 `eez::daily::board`）

`optional<StripePlan>`。`horizontal` と各 `{color,begin,end}` が軸に沿う半開区間。部分的な塗り方・縦横混在・余り一マスの帯は不可。空盤面は空の解。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StockedStripePainting.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=stocked_stripe_painting(3,5,{9,6});
    assert(v && !v->horizontal && v->runs.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

各向きで在庫を帯の長さで割り、各色の最大幅を得る。幅二未満を捨て、容量が大きい条件から目標幅に届くまで選ぶ。この最少色数を $m$ とすると、$2m$ が目標幅を超えればどの選択も不可。そうでなければ各帯に二ずつ配り、残りを各容量まで順に配れる。

## 計算量と契約

色数を $C\ge2$ として時間 $O(C\log C)$、空間 $O(C)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
