---
title: 時刻ごとの威力条件を満たす連続詠唱の最小魔力を求める
documentation_of: ../../daily/algorithm/ConsecutiveSpellDemands.hpp
---

整数時刻ごとに待機・威力1で再始動・直前より威力を1増やして継続のいずれかを選ぶ。指定時刻の最低威力を満たす魔力合計を最小化する。

## API

`eez::daily::consecutive_spell_demands(demands)`

最小魔力 `mana` とリスタートで区切った詠唱の半開区間 `runs`。 各入力は `{時刻,必要威力}`。負時刻も可、時刻下限なし。威力非負、同時刻可。最小値が64ビットに入らなければ `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ConsecutiveSpellDemands.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=consecutive_spell_demands({ {3,2},{6,3} });
    assert(x.mana==9 && x.runs.size()==2);
}
~~~

## 成立する理由

時刻 $t$ に威力 $p>0$ を得るには $[t-p+1,t]$ の途中で詠唱を切れない。要求区間が一点でも重なると一続きにする必要があり、接するだけの半開区間は別の詠唱に分けられる。各必須区間の長さを $s$ として魔力 $s(s+1)/2$ が必要十分。

**関連問題：** [CF1626C](https://codeforces.com/problemset/problem/1626/C)
