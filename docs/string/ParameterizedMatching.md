---
title: 記号の一対一置換で一致する連続部分列の照合
documentation_of: ../../daily/string/ParameterizedMatching.hpp
---

## 問題

列 $T,P$ に対して、$T$ の長さ $$\lvert P\rvert$$ の連続部分列のうち、使われる記号を一対一に置換すると $$P$$ になるものの開始位置をすべて求める。

## API

名前空間は `eez::daily`。

- `parameterized_occurrences(text,pattern)`：一致の開始位置を0始まり昇順で返す。空パターンは全境界に一致する。
- バイト列は `string_view` または `string` を渡す。一般の記号列は`std::span` を渡す。配列や `vector` は `std::span{列}` に変換する。
  各列を別々に `std::less` で比較し、その順序で同値の記号は区別しない。両列で型は異なってよく、列をまたぐ比較は不要。
  対応で記号の大小関係は保たなくてよい。大小も保つ照合には `OrderPreservingMatching` を使う。
- 出現間隔を符号化し、部分列の先頭より前にある前回の出現を無視して照合する。

~~~cpp
#include "daily/string/ParameterizedMatching.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const auto hits = eez::daily::parameterized_occurrences("abcbcd"sv, "xyx"sv);
    assert(hits.size() == 2 && hits[0] == 1 && hits[1] == 2);
}
~~~

## 計算量

テキスト長 $N$、パターン長 $M$ に対し、バイト列で時間 $O(N+M)$（固定の256種バイト表）。
一般の記号列では異なる記号の種類数 $D\ge2$ で時間 $O((N+M)\log D)$、$D\le1$ で $O(N+M)$。追加空間は $O(N+M)$。
