---
title: 絶対誤差を最小にする単調回帰
documentation_of: ../../daily/optimization/IsotonicL1.hpp
---

整数列 $a$ に対し、広義増加列 $b$ のうち $$\sum_i \lvert a_i-b_i\rvert$$ が最小のものを求める。

## API

- `eez::daily::isotonic_l1(a)`：`std::span<const std::int64_t>` を受け取り、最小誤差 `cost` と、同じ長さの最適な整数列の一つ `values` を返す。空列では空の列と費用0。

## 使用例

列を並べ替えるのではなく、値を変更して非減少にする。この入力では最小誤差は2。

~~~cpp
#include "daily/optimization/IsotonicL1.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>

int main() {
    using namespace eez::daily;
    const std::int64_t a[]{3,1,2};
    const auto r = isotonic_l1(a);
    assert(r.cost == 2 && std::is_sorted(r.values.begin(), r.values.end()));
}
~~~

## 制約（適用条件）

- 入力値と出力値は符号付き64ビット。符号付き範囲全体の値を使えるが、最小誤差が `std::uint64_t` に収まらないと `std::overflow_error`。非減少・重みなしの問題を扱い、同じ最小値を達成する他の列は列挙しない。
- 最大ヒープから接頭辞の最適な末尾を求め、後ろから次の値以下になるよう復元する。
- 列長 $N\ge2$ で時間 $O(N\log N)$、追加領域 $O(N)$。$N\le1$ は定数時間。
