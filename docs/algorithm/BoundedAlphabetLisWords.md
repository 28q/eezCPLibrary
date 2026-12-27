---
title: 有限アルファベットの列を最長増加部分列の長さ別に数える
documentation_of: ../../daily/algorithm/BoundedAlphabetLisWords.hpp
---

長さ $N$ の列に $M$ 種の整数を自由に置く。最長の狭義増加部分列長が $0$ から $K$ までの各値になる列の数を求める。

## API

`eez::daily::bounded_alphabet_lis_words(n,m,k)`

指定の上限を超えた列は含めず、法 998244353 で長さ別の個数を返す。 $N\ge0,0\le K\le M\le16$。空の語の LIS は 0。

**計算量：** 状態数 $S=\sum_{j=0}^K\binom{M}{j}$ として $O(2^M+(N+1)MS)$ 時間、$O(2^M+MS)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedAlphabetLisWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=bounded_alphabet_lis_words(2,2,2); assert((q==std::vector<int>{0,3,1}));
}
~~~

## 成立する理由

patience sorting の各山頂は狭義に増えるので値のビット集合で表せる。追加した字以上で最小の山頂だけを入れ替え、無ければ山を一つ増やす。山数は減らないため上限超過を捨ててもよい。

**関連問題：** [ABC237F](https://atcoder.jp/contests/abc237/tasks/abc237_f)
