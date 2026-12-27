---
title: 最大和かつ辞書順最小の部分列の指定要素を求める
documentation_of: ../../daily/algorithm/OptimalRankedSubsequenceQueries.hpp
---

整数列の長さ $K$ の部分列で和を最大にし、値列として辞書順が最小のものを採る。複数の $(K,P)$ に対し選ばれた列の位置 $P$ の元添字と値を返す。

## API

`eez::daily::optimal_ranked_subsequence_queries(a,queries)`

各問い合わせの (元添字,値)。同じ値の選択が複数なら先の出現を優先する。 $K$ は1以上、$P$ は0始まり。問い合わせは独立、回答順は入力順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log(N+Q))$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OptimalRankedSubsequenceQueries.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=optimal_ranked_subsequence_queries({2,5,2,7},{ {3,0},{2,1} }); assert(q[0]==std::pair(0,2) && q[1]==std::pair(3,7));
}
~~~

## 成立する理由

最大和なら上位 $K$ 個の値を全て採る。足切りと同値な出現を早いものに交換すると、間にはそれ以上の値しかないので値列は辞書順で大きくならない。$K$ の昇順に位置を有効化し、元の位置順の第 $P$ 要素を数え上げ木で選ぶ。

**関連問題：** [CF1227D2](https://codeforces.com/contest/1227/problem/D2)
