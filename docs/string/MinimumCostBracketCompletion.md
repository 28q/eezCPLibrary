---
title: 開き括弧・閉じ括弧の費用がある括弧列補完
documentation_of: ../../daily/string/MinimumCostBracketCompletion.hpp
---

## 問題

各位置に開き括弧・閉じ括弧を置く費用と可否が与えられる。
全接頭辞で開き括弧が閉じ括弧より少なくならず、全体で個数が等しい括弧列について、最小費用と達成する列を1つ求める。

## API

- `eez::daily::minimum_cost_bracket_completion(choices)`：`BracketChoiceCost{open,close}` の列を渡す。各費用は `optional<int64_t>` で、`nullopt` はその括弧が置けないことを表す。
- 解があれば `MinimumCostBracketCompletion{cost,word}`、なければ `nullopt`。同じ費用の解の中で辞書順最小は保証しない。空列の費用は0。奇数長や、ある位置で両方が禁止されている場合に解はない。
- 費用は $[-10^{12},10^{12}]$。範囲外なら `invalid_argument`。列長が $9\times10^6$ を超えると `length_error`。負の費用も可。解が存在しない長さでも、費用の範囲検査は先に行う。

~~~cpp
#include "daily/string/MinimumCostBracketCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const BracketChoiceCost costs[]{ {0, std::nullopt}, {1,2}, {2,8}, {std::nullopt,0} };
    const auto result = minimum_cost_bracket_completion(costs);
    assert(result && result->cost == 4 && result->word == "()()");
}
~~~

## 計算量

両方の括弧が置ける位置には最初は閉じ括弧を置く。
開き括弧が不足する接頭辞では、その接頭辞内で変更費用が最小の位置を開き括弧に変える。
以前の接頭辞は、それまでに確定した変更だけで条件を満たす。

長さ $N$ に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。

## 検証問題

- [Codeforces 3D: Least Cost Bracket Sequence](https://codeforces.com/problemset/problem/3/D)
