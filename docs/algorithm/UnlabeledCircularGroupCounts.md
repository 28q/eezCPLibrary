---
title: 指定した人数ごとに輪へ分け、回転と同サイズの輪の交換を除いた配置数を求める
documentation_of: ../../daily/algorithm/UnlabeledCircularGroupCounts.hpp
---

全員を区別し、各グループの大きさの多重集合を与える。一つの輪の回転、同じ人数の輪の交換は同じ配置として数える。 厳密整数または指定法での配置数を返す。鏡映は区別する。

## API

`unlabeled_circular_group_counts(sizes,mod)`。法なしは20人以下、32ビットの正の法ありは100万人以下。

~~~cpp
#include "daily/algorithm/UnlabeledCircularGroupCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{2,2};assert(unlabeled_circular_group_counts(a)==3 && unlabeled_circular_group_counts(a,2)==1);
}
~~~

## 正当性と計算量

一列に並べた $N!$ 通りを、サイズ $s$ の輪ごとの回転 $s$ 倍、同サイズ $m$ 個の交換 $m!$ 倍で割る。素因数指数で先に差を取れば法が合成数でも逆元は不要。

時間 $O(N\log(N+2))$、空間 $O(N)$。
