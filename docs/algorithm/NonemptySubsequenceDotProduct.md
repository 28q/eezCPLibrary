---
title: 二列の同じ長さの非空部分列どうしの内積を最大化する
documentation_of: ../../daily/algorithm/NonemptySubsequenceDotProduct.hpp
---

二つの整数列から、それぞれ同じ正の長さの部分列を選ぶ。対応位置の積の総和の最大値を求める。

## API

`eez::daily::nonempty_subsequence_dot_product(a,b)`

最大内積を int64_t で返す。どちらかの列が空なら nullopt、真の最大値が表現不能なら overflow_error。 0 を便宜的な空の答えとはしないので、最適値が負の入力にも対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NM)$ 時間、短い方の列長を $S$ として $O(S)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NonemptySubsequenceDotProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nonempty_subsequence_dot_product({2,1,-2,5},{3,0,-6})==18);
}
~~~

## 成立する理由

末尾同士を組にする場合はその積に、両端を除く接頭辞の最適値の正の部分を足す。組にしない場合はどちらかの末尾を捨てる。新しい組から開始できるが、最終答案に空列は混ぜない。

**関連問題：** [LC1458](https://leetcode.com/problems/max-dot-product-of-two-subsequences/)
