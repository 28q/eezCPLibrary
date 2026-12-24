---
title: 時刻を一度ずつ加算し全値を指定数の倍数にする
documentation_of: ../../daily/algorithm/CounterRemainderJobs.hpp
---

時刻 $x=0$ から始まる。各時刻に未使用の個体一つに $x$ を足すか、何もしない。次に時刻が 1 進む。 全値を $K$ の倍数にするまでの最短経過時間を求める。

## API

名前空間は `eez::daily`。`minimum_counter_remainder_time(values,k)`。$K=0$ は `invalid_argument`。初めから全て倍数なら時間 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CounterRemainderJobs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_counter_remainder_time(A{1,1,2},3)==6);
}
~~~

## 正当性と計算量

倍数でない個体は必要な正の剰余 $r=K-a_i\bmod K$ の時間枠を一つ使う。異なる剰余類は競合しない。同じ $r$ の個体が $c$ 個なら、利用する最終の最短枠は $r+(c-1)K$。全剰余類の最大の最終枠に、そこで操作する 1 ステップを足す。

要素数 $N$、出現する必要剰余の種類 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
