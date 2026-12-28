---
title: 加算できる位置を制限して、一要素とそれを除く下側中央値の和を最大化する
documentation_of: ../../daily/algorithm/BoostedExcludedMedianScore.hpp
---

非負整数列の印のある位置だけに合計 $K$ 回まで1を加え、一要素を選ぶ。 選択値と残りの下側中央値の和を最大化した値を返す。

## API

`boosted_excluded_median_score(a,flags,k)`。長さ2〜100万、予算 $10^{18}$ 以下。

~~~cpp
#include "daily/algorithm/BoostedExcludedMedianScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,5,3};std::vector<unsigned>f{1,0,1};assert(boosted_excluded_median_score(a,f,2)==8);
}
~~~

## 正当性と計算量

選択値を加算可能なら、中央値に1を足すのに一手以上かかるから全加算を選択値に使える。加算不能の候補では最大値を選べばよい。より大きな候補に差し替えた際の中央値の低下は候補差以下。残りの必要人数を閾値まで上げるには加算可能な大きい値から先に使い、達成可能な閾値を二分探索する。

時間 $O(N\log N+N\log(V+K+2))$、空間 $O(N)$。$V$ は最大初期値。
