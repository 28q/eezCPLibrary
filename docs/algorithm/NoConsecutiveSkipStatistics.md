---
title: 連続二点をともに捨てずに残す列の平均・中央値を最大化する
documentation_of: ../../daily/algorithm/NoConsecutiveSkipStatistics.hpp
---

整数列から非空な部分列を選ぶ。元の任意の隣接二点から少なくとも一方を残す条件で、残存値の平均と下側中央値をそれぞれ最大化する。

## API

`eez::daily::no_consecutive_skip_statistics(a)`

最大下側中央値とその添字列、最大平均の近似とその実現添字列。二つは別々に最適化する。 入力は非空。中央値は偶数長で小さい側、平均は long double の数値近似（厳密有理数ではない）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 固定70回の平均探索と中央値の値域探索で $O(N(70+\log N))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoConsecutiveSkipStatistics.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=no_consecutive_skip_statistics({1,9,1}); assert(p.median==9 && p.average==9);
}
~~~

## 成立する理由

平均の候補を引いた重みの総和が非負となるか、二連続スキップ禁止の二状態DPで調べる。中央値候補では値以上を +1、それ未満を -1 として総和が厳密に正になることが必要十分。各目的で別々の親を追跡する。

**関連問題：** [ABC236E](https://atcoder.jp/contests/abc236/tasks/abc236_e)
