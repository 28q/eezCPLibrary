---
title: 三辺それぞれの整数範囲から正三角不等式を満たす長さの選び方を数える
documentation_of: ../../daily/algorithm/IndependentRangeTriangles.hpp
---

三つの正整数閉区間を与え、それぞれから辺長を独立に一つずつ選ぶ。区間の重なりや包含を許す。 非退化な三角形となる順序付き選び方の総数を正確に返す。

## API

`independent_range_triangles(bounds)`。各端点は1以上100万以下。三つの箱は区別する。

~~~cpp
#include "daily/algorithm/IndependentRangeTriangles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::pair<int,int>,3> a{std::pair{1,2},std::pair{2,3},std::pair{3,4}}; assert(independent_range_triangles(a)==4);
}
~~~

## 正当性と計算量

全選択から一辺が残り二辺の和以上のものを引く。長さが正なので三つの違反事象は排反。辺を各下限で平行移動し、二変数の和が残る辺以下となる解数を三項の二項係数で累積する。上限を越す二変数は包除で除き、六つの端点だけで計算できる。

時間・空間ともに $O(1)$。
