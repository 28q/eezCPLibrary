---
title: バイトの並べ替えを許すパターン照合
documentation_of: ../../daily/string/AnagramMatching.hpp
---

## 問題

パターン $P$ とテキスト $S$ に対して、長さ $|P|$ の各区間を並べ替えた後、$P$ と一致させるのに必要な最小置換数を求める。
置換上限以内で一致する開始位置も列挙できる。

## API

- `eez::daily::AnagramMatching(pattern)`：`std::string_view` のバイト頻度を前処理する。パターン自体は保持しない。
- `replacement_costs(text)`：各開始位置の最小置換数を `std::vector<std::size_t>` で返す。不足しているバイトの個数の和であり、同じ位置の文字が違う数（通常のハミング距離）ではない。
- `occurrences(text,max_replacements=0)`：上限以下の開始位置を0始まり昇順で返す。上限0なら完全なアナグラム照合。空パターンは全 $N+1$ 境界に費用0で一致する。本文がパターンより短ければ結果は空。NUL を含むテキストは長さ付きビューで渡せる。

~~~cpp
#include "daily/string/AnagramMatching.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::AnagramMatching index("abc");
    assert((index.occurrences("cbaebabacd") == std::vector<std::size_t>{0, 6}));
}
~~~

## 計算量

256種類のバイトを固定長配列で保持する。パターン長 $M$ に対して構築は $O(M)$、テキスト長 $N$ に対して照会は $O(N)$（空パターンの出力も含む上界）。出力を除く空間 $O(1)$。構築・照会とも対象の列が空なら定数時間。
