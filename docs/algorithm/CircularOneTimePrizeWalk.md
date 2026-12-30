---
title: 円周上の一度限りの頂点報酬−移動距離の最大化
documentation_of: ../../daily/algorithm/CircularOneTimePrizeWalk.hpp
---

## 問題

周長 $C$、原点以外の地点と非負の報酬が与えられる。原点から両向きに歩いて任意の場所で終了するとき、初めて訪れた地点の報酬和から歩行距離を引いた最大値を求める。

## API

`solve(C, stops)` に周長と、座標昇順の `(位置, 非負整数報酬)` を渡す。原点で直ちに終了してもよい。$0<C\le 2^{62}-1$、地点数は `int` の範囲。

## 計算量

時間 $O(N)$、空間 $O(N)$。

## なぜ正しいか

原点から訪問済みの部分は一つの弧である。両側を探索した軌跡は、終了しない側を往復してから、終了する側を片道で歩く形に短縮できる。一方を何地点まで往復するか決め、重ならない他方の片道利益の最大値を前計算して合成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularOneTimePrizeWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<CircularOneTimePrizeWalk::Stop> a{{2,7},{8,8}};
    assert(CircularOneTimePrizeWalk::solve(10,a)==9);
}
~~~
{% endraw %}
