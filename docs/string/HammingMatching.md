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

- `HammingIndex(s)`：文字列（バイト単位）、または同じ整数型の要素を並べた `std::span` を前処理する。同一列上の複数の問い合わせに使える。
- `distance_at_most(a,b,len,k)`：$[a,a+len)$ と $[b,b+len)$ の正確な不一致数を、$k$ 以下の場合に返す。$k$ を超える場合は `std::nullopt`。
- `mismatch_positions(a,b,len,k)`：不一致になった区間先頭からの相対位置を昇順で返す。上限超過は `std::nullopt`。開始位置と長さは非負で各区間が列に収まること。負の上限を含む範囲違反は `std::out_of_range`。末尾での長さ0は可。
- `hamming_matches(text,pattern,k)`：不一致が $k$ 個以下の開始位置を昇順で返す。空パターンは全境界に一致する。本文より長いパターンの結果は空。負の上限は `std::out_of_range`。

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
問い合わせでは接尾辞配列に基づく一致長で一致区間を飛ばし、長さ $L$・上限 $K$ に対し出力込みで $O(1+\min(L,K))$。
全開始位置の照合は $S,P$ の連結を構築して、位置ごとに同じ照会を行う。$K\ge|P|$ なら全開始位置をそのまま返し、連結の前処理はしない。
照合で扱う開始位置のため本文長は `INT_MAX` 未満。通常分岐で索引を作るときは連結長にも同じ上限を使う。ハッシュは使わない。
