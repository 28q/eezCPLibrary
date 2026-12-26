---
title: より高い障害に遮られず低い地点へ跳んで最多地点を訪れる
documentation_of: ../../daily/algorithm/DescendingViewJumps.hpp
---

## 問題

距離上限内で現在地より低い地点に跳び、途中に現在以上の高さがあってはならない。各始点の最多訪問数を求める。

## API

`descending_view_jumps(height,limit)`。各位置から、距離 `limit` 以内で、現在以上の障壁を飛び越えない低い位置へ移る。訪問数は出発位置を含み、`limit=0` なら全要素 1。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

両側で最初に現れる現在以上の高さを単調スタックで求める。これらの障壁内で距離上限を満たす区間からだけ跳べる。低い高さを先に処理すれば、範囲最大 DP の値に 1 を足した数が答え。等高点は同じグループとして後から登録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DescendingViewJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>h{6,4,14,6,8,13,9,7,10,6,12};auto x=descending_view_jumps(h,2);
    assert(*std::max_element(x.begin(),x.end())==4);
}
~~~
{% endraw %}
