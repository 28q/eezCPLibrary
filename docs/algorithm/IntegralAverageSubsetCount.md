---
title: 平均が整数になる空でない選択の個数を求める
documentation_of: ../../daily/algorithm/IntegralAverageSubsetCount.hpp
---

整数の袋から空でない添字集合を選ぶ。選択した値の平均が整数となることを要求する。 条件を満たす選び方の個数を指定の正の法で求める。

## API

`integer_average_subset_count(values,mod)`。入力は符号付き64ビット。等しい値の異なる添字は別。公式同様に小さい $N$（100 程度）が対象。法 1 なら 0。

~~~cpp
#include "daily/algorithm/IntegralAverageSubsetCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{2,6,2}; assert(integer_average_subset_count(a,998244353)==6);
}
~~~

## 正当性と計算量

選択個数 $s$ を先に固定すると平均が整数であることは合計が $s$ の倍数であることと同値。選択数と合計の $s$ による剰余だけを持つDPで、各品を一度だけ追加するか飛ばす。$s$ 個選び余り 0 の値を、全ての $s$ について足す。負数も最初に非負剰余に直す。

時間 $O(N^4)$、空間 $O(N^2)$。
