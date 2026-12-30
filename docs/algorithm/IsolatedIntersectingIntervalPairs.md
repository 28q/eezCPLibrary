---
title: 同じ組の二区間は交差し異なる組は交差しない最大組数
documentation_of: ../../daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
---

閉区間の列から何本かを削る。残りを、同じ組の二本は共通点を持ち、異なる組の区間は共通点を持たないよう分ける。最大数の組を残す。

## API

`eez::daily::isolated_intersecting_interval_pairs(intervals)`

残す元添字の組。最少削除数は入力本数からその二倍を引いたもの。 端点は符号付き整数で、同一点の閉区間や同一内容の別入力を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IsolatedIntersectingIntervalPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=isolated_intersecting_interval_pairs({ {0,2},{2,4},{5,7},{6,8} }); assert(p.size()==2);
}
~~~

## 成立する理由

右端の昇順で最後のペアを確定する。現在の区間と交差する以前の候補は右端順の連続範囲。その中で左端が最大の相手はペア全体の左端を最も右にでき、それ以前の確定ペア数で他の相手に劣らない。

**関連問題：** [CF1841D](https://codeforces.com/contest/1841/problem/D)
