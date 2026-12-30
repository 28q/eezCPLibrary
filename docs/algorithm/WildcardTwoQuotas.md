---
title: 任意ラベルとして扱える要素付きの二種類指定個数選択
documentation_of: ../../daily/algorithm/WildcardTwoQuotas.hpp
---

赤を $R$ 個、緑を $G$ 個きっちり選ぶ。無色の各品はどちらか一色として使える。 達成不能なら空、可能なら選ぶ価値の総和の最大値を返す。

## API

名前空間は `eez::daily`。`maximum_wildcard_quota_sum(red,green,wild,r,g)`。各価値は非負。無色の品は重複使用できない。最適値が 64 bit を超えれば `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/WildcardTwoQuotas.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_wildcard_quota_sum(A{5},A{2},A{10},1,1)==15);
}
~~~

## 正当性と計算量

最適解で使う元々赤の品は高々 $R$ 個なので元の上位 $R$ 個だけ残してよい。緑も同様。その候補と無色全部から単純に上位 $R+G$ 個を取ると、元色のどちらも定員を超えず、無色を不足側に当てて必ず実現できる。

品数 $N$ に対し時間 $O(N\log N)$、追加空間 $O(N)$。
