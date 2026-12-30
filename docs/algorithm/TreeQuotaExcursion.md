---
title: 木で K 指定頂点以上を含む根発着の最短閉歩道
documentation_of: ../../daily/algorithm/TreeQuotaExcursion.hpp
---

## 問題

重み付き木の根から歩き、印のある頂点を少なくとも K 個訪れて根に戻る。最小移動距離を求める。

## API

`tree_quota_excursion(parent,edge,mark,quota,budget=20000000)` は最小距離、印不足なら `nullopt`を返す。

根は parent が−1の頂点。edge は親までの非負32ビット費用で根の値は未使用。配列予算を超えると length_error。

## 計算量

N は頂点数、K は目標個数。 時間 $O(NK^2+N)$、領域 $O(NK+N)$。

## なぜ正しいか

帰還する歩行の使用辺は根付き連結部分木で、各辺を両方向に最低一度通る。必要な辺だけの往復でこの下界に一致するため、子部分木の回収数をナップサックで併合できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeQuotaExcursion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=tree_quota_excursion(std::vector<int>{-1,0,0},std::vector<std::uint32_t>{0,5,2},std::vector<int>{0,1,1},1); assert(v && *v==4);
}
~~~
{% endraw %}
