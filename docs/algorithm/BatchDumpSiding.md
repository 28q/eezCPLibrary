---
title: スタックへの挿入・全要素一括削除による指定列変換
documentation_of: ../../daily/algorithm/BatchDumpSiding.hpp
---

## 問題

到着順 $P$ と目標 $Q$ が与えられる。連続する何台かを積み、スタックを空になるまで出す操作だけで $Q$ を作る最少の出庫バッチ数を求める。

## API

`batch_dump_siding(p,q)` は可否・バッチの終端（最少バッチ分割）を返す。

返り値は各半開区間の右端。各区間は空でなく、左端は直前の右端か0。重複番号可。両列が空なら空の計画。

## 計算量

$N$ は入力要素数。 時間 $O(N^2)$、領域 $O(N)$。

## なぜ正しいか

バッチ [i,j) が合法なのは片方を反転して二つの区間が等しいときに限る。各 j で P[i] から右、Q[j-1] から左の一致長をひとつ前の列から線形更新する。有効区間を辺とする添字DPの最短路が最少バッチ数。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BatchDumpSiding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,3,4}, q{2,1,4,3};
    auto s=batch_dump_siding(p,q); assert(s && *s==std::vector<int>({2,4}));
}
~~~
{% endraw %}
