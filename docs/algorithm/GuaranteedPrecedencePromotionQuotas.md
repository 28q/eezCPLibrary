---
title: 半順序制約下の各要素の可能順位区間と順位閾値の確定数
documentation_of: ../../daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp
---

## 問題

矛盾のない優先関係が与えられる。全員の最善・最悪順位と、各選抜枠で確定する人数・入れない人数を求める。

## API

`analyze(n,precedence)`。辺 `(u,v)` は $u$ が先。`earliest[v],latest[v]` は 1 始まり順位、`certain[k],impossible[k]` は上位 $k$ 人の場合の集計。閉路は例外。

## 計算量

時間 $O(N(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

ある人より先にすべき全員を先頭に置いてから本人を置けば最善順位、後にすべき全員を末尾に置けば最悪順位に達する。到達関係を始点ごとに探索して上下界を得て、順位別頻度の累積和で各定員の人数をまとめる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GuaranteedPrecedencePromotionQuotas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=GuaranteedPrecedencePromotionQuotas::analyze(3,{{0,1},{0,2}});
    assert(a.certain[1]==1 && a.impossible[1]==2);
}
~~~
{% endraw %}
