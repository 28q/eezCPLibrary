---
title: 三連続値の中で件数と総和を保ち、共通多重集合を最小化する
documentation_of: ../../daily/algorithm/WidthTwoMeanRedistribution.hpp
---

整数多重集合の幅は高々2。元の最小値と最大値の範囲内で、件数と総和を変えず新しい多重集合を選ぶ。 元との共通要素数（重複を数える）の最小値と最適な新しい列を返す。

## API

`width_two_mean_redistribution(values)`。符号付き32ビット整数、空列にも対応。元の幅が2超なら例外。列の位置ごとの一致数ではない。

~~~cpp
#include "daily/algorithm/WidthTwoMeanRedistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{3,5}; auto z=width_two_mean_redistribution(a); assert(z.shared==0 && (z.values==std::vector<std::int32_t>{4,4}));
}
~~~

## 正当性と計算量

値が二種類以下で幅1以下なら頻数は総和と件数で確定。幅2なら下・中・上の頻数の変動は必ず $(t,-2t,t)$。共通数は $N-2|t|$ なので、$t$ の許容範囲の端のうち絶対値が大きい方が最適。

時間 $O(N)$、返す列以外の空間 $O(1)$。
