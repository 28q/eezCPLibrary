---
title: 不一致数上限付きの部分文字列照合
documentation_of: ../../daily/string/HammingMatching.hpp
---

## 問題

同じ長さの 2 つの連続部分列に対して、異なる要素の位置数を求める。
また、本文 $S$ に対して、パターン $P$ との不一致が高々 $K$ 個となる開始位置をすべて求める。
置換で説明できる差だけを数え、挿入や削除によるずれは許さない。

## API

名前空間は `eez::daily`。

- `HammingIndex(s)`：文字列、または整数列の `span` を前処理する。同一列上の複数の問い合わせに使える。
- `distance_at_most(a,b,len,k)`：$[a,a+len)$ と $[b,b+len)$ の不一致数。$k$ を超える場合は `nullopt`。
- `mismatch_positions(a,b,len,k)`：不一致になった区間先頭からの相対位置を昇順で返す。上限超過は `nullopt`。
- `hamming_matches(text,pattern,k)`：不一致が $k$ 個以下の開始位置を昇順で返す。空パターンは全境界に一致する。

~~~cpp
#include "daily/string/HammingMatching.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const HammingIndex index("abaabb");
    assert((index.mismatch_positions(0, 3, 3, 1) == std::vector<int>{2}));
    assert((hamming_matches("abxab", "abc", 1) == std::vector<int>{0}));
}
~~~

## 計算量

索引の長さを $N$ とし、構築は時間 $O(N\log N)$、空間 $O(N+(N/64)\log(N/64+1))$。
問い合わせでは接尾辞配列に基づく完全一致長で一致区間を飛ばし、出力を含め時間 $O(K+1)$。
全開始位置の照合は $S$、$P$ を連結して前処理し、その後は位置ごとに同じ操作を行う。
前処理長は `INT_MAX` 未満。ハッシュは使わない。
