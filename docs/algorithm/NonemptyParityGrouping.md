---
title: 非空グループの和の偶奇を指定して分ける
documentation_of: ../../daily/algorithm/NonemptyParityGrouping.hpp
---

整数の多重集合をすべて使い、非空グループを奇数和 $O$ 個、偶数和 $E$ 個に分ける。 可能かを判定する。

## API

名前空間は `eez::daily`。`prescribed_parity_groups(values,odd_groups,even_groups)`。グループ数が 0 のときは入力が空の場合だけ成功。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/NonemptyParityGrouping.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(prescribed_parity_groups(A{1,3,2,4},0,3));
}
~~~

## 正当性と計算量

奇数和グループには奇数を 1 個ずつ置く。残余の奇数は偶数個でなければならず、2 個を対にして偶数和の種にできる。偶数和グループの種は偶数 1 個または奇数 2 個から作るので必要な個数が用意できればよい。余った偶数と奇数対は既存の任意のグループに吸収できる。

要素数 $N$ として時間 $O(N)$、追加空間 $O(1)$。
