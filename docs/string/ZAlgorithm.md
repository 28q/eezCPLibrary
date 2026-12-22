---
title: 各位置と接頭辞の最長一致（Z アルゴリズム）
documentation_of: ../../daily/string/ZAlgorithm.hpp
---

## 問題

列 $S$ に対して、各位置 $i$ から始まる接尾辞と、列全体の最長共通接頭辞の長さを求める。

## API

名前空間は `eez::daily`。

- `z_algorithm(s)`：長さ $$\lvert S\rvert$$ の `std::vector<std::size_t>` を返す。`z[i]` に $$S$$ と $$S[i:]$$ の最長共通接頭辞長を返す。空でなければ `z[0]` は $$\lvert S\rvert$$（0を入れる実装とは異なる）。空列の結果は空。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。

~~~cpp
#include "daily/string/ZAlgorithm.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    auto z = eez::daily::z_algorithm("ababa"sv);
    assert(z[0] == 5 && z[1] == 0 && z[2] == 3);
}
~~~

## 計算量

比較・添字アクセスを定数時間とすると時間 $O(|S|)$、結果以外の追加空間 $O(1)$。
パターンとテキストの照合にも使える。両方に現れない区切り値を挟んで連結し、テキスト側でパターン長以上の一致を探す。すでに見つけた最も右まで届く一致区間を使い、既知の部分の比較を省く。

## 検証

[Library Checker: Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm)
