---
title: 一様に辺を選んで端点を平均化する反復後の期待値列
documentation_of: ../../daily/algorithm/RandomRoadEndpointLoadAveraging.hpp
---

## 問題

毎回一様独立に道路を選び、両端の積荷量を二駅の平均値に更新する。K 回後の各駅の期待値を法の下で求める。

## API

`RandomRoadEndpointLoadAveraging::solve<P>(loads, edges, k)`。省略時 $P=10^9+7$。初期量は符号付き64 bit。`k>0` は道路を一本以上必要とし、$2M$ が法 $P$ で可逆でない場合は例外。平行道路はそれぞれ一票。

## 計算量

時間 $O(M+N^2+N^3\log(K+1))$、空間 $O(N^2)$。$K=0$ で初期値を返す。

## なぜ正しいか

一本の辺 $(u,v)$ が選ばれると $u$ の値の増分は $(a_v-a_u)/2$。全辺にわたり平均すれば、期待量の更新は固定行列による線形写像になる。線形性と各手の独立性より、その $K$ 乗を初期ベクトルに掛けてよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RandomRoadEndpointLoadAveraging.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::int64_t> a{2,8};const std::vector<std::pair<int,int>> e{{0,1}};
    assert((RandomRoadEndpointLoadAveraging::solve(a,e,3)==std::vector<std::uint32_t>{5,5}));
}
~~~
{% endraw %}
