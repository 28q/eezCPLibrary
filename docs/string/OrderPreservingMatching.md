---
title: 大小関係・等号関係を保つ連続部分列の照合
documentation_of: ../../daily/string/OrderPreservingMatching.hpp
---

## 問題

列 $T,P$ に対して、$T$ の各長さ $$\lvert P\rvert$$ の連続部分列のうち、任意の2位置間の大小・等しさが $$P$$ と同じものの開始位置を求める。

## API

- `eez::daily::order_preserving_occurrences(text,pattern,cmp=std::less<>{})`：一致する開始位置を0始まり昇順で返す。空パターンは全境界に一致する。
- `size()` と添字アクセスができる列を渡す。比較は列ごとにのみ行い、列をまたぐ比較は不要。
  `cmp` は、それぞれの列の要素型上で厳密弱順序を定める関数とする。両方向が偽の値は同順位。
  同じ記号の出現位置だけを比べ、大小を保つ必要がない場合は `ParameterizedMatching` を使う。

~~~cpp
#include "daily/string/OrderPreservingMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<int> t{8, 2, 3, 2, 7}, p{1, 5, 1};
    const auto hits = eez::daily::order_preserving_occurrences(t, p);
    assert(hits.size() == 1 && hits[0] == 1);
}
~~~

## 計算量

テキスト長 $N$、パターン長 $M$、パターンの値の同値類数 $D$ に対し、$D\ge2$ なら時間 $O(N+M\log D)$、$D\le1$ なら $O(N+M)$。追加空間は出力を除き $O(M)$。
