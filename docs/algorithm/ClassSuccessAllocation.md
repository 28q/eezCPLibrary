---
title: 追加の成功を各集団に配って成功率の平均を最大にする
documentation_of: ../../daily/algorithm/ClassSuccessAllocation.hpp
---

各集団の成功数と試行数がある。追加の 1 個を集団に配ると、その成功数と試行数がともに 1 増える。 指定個数を配る最適な追加数ベクトルを返す。

## API

名前空間は `eez::daily`。`optimal_success_additions(passed,total,extra)`。各試行数は正で成功数以上。空に正個追加は不可。各初期試行数と追加総数の和が $10^6$ 以下の入力を扱う（超過は `length_error`）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ClassSuccessAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto d=optimal_success_additions(A{1,2},A{2,2},2); assert((d==A{2,0}));
}
~~~

## 正当性と計算量

既存の失敗数 $f$ は変化しない。試行数 $t$ からもう 1 成功を得る利得は $f/(t(t+1))$ で、同じ集団では非増加。各段階で最大の限界利得を選ぶ貪欲は、同じ追加数で利得和が最大。整数の交差積だけで比較し、同率は小さい添字から割り当てる。

集団数 $N$、追加数 $E$ として時間 $O(N+E\log N)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
