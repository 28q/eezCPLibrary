---
title: 強制遷移付き一次元点列で上限 D の任意加算を使う最少手順
documentation_of: ../../daily/algorithm/PortalDieRoute.hpp
---

## 問題

直線の盤、各マスの強制ワープ先、出目の最大値 $D$ が与えられる。1から $D$ の任意の目を選んで進み、ワープが尽きるまで移る操作で終点への最少手順を求める。

## API

`portal_die_route(portal,die)` は最少手数の出目列、または不可能を返す。

−1はワープなし。0番から開始し、最初の出目より前にはワープしない。盤外に出る目は選べない。終点はワープなし、途中のワープ閉路は罠。始点が終点なら空手順。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

まず全着地マスのワープ連鎖をまとめ、終端または罠を記録する。幅優先探索で各出目の着地範囲を処理する際、一度検査した着地マスはどの出発点でも同じ終端になる。後継集合から外して以後は飛ばし、出目数の全列挙を避ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PortalDieRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> board{-1,3,-1,-1};auto s=portal_die_route(board,1);
    assert(s && *s==std::vector<int>{1});
}
~~~
{% endraw %}
