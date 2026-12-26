---
title: 各組の値幅が上限以下になるよう最少数の組に分ける
documentation_of: ../../daily/algorithm/BoundedDiameterGroups.hpp
---

全品を空でないグループへ分け、同じ組の最大値と最小値の差を $K$ 以下にする。元の位置順の制約はない。 必要な最少グループ数と、各品の所属を求める。

## API

`bounded_width_groups(values,k)` は元順の組番号。番号は値の小さい側から0始まり。空なら空列、非空なら最大番号に1を足すと最小組数。値は符号付き32ビット、$K$ は非負32ビット。

~~~cpp
#include "daily/algorithm/BoundedDiameterGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,6,1,2,5}; auto g=bounded_width_groups(a,2); assert(*std::max_element(g.begin(),g.end())+1==2);
}
~~~

## 正当性と計算量

未所属の最小値 $x$ が属す組に入れられるのは $[x,x+K]$ の中だけ。他の組からその範囲内の要素を全て移しても制約を破らず、組数を増やさない。よってこの範囲を一組にして取り除くことを繰り返せば最適。

時間 $O(N\log N)$、空間 $O(N)$。
