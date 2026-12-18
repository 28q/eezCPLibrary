---
title: バイトの並べ替えを許すパターン照合
documentation_of: ../../daily/string/AnagramMatching.hpp
---

## 問題

パターン $P$ とテキスト $S$ に対して、長さ $|P|$ の各区間を並べ替えた後、$P$ と一致させるのに必要な最小置換数を求める。
置換上限以内で一致する開始位置も列挙できる。

## API

- `eez::daily::AnagramMatching(pattern)`：パターンのバイト頻度を前処理する。
- `replacement_costs(text)`：各開始位置の最小置換数を順に返す。
- `occurrences(text,max_replacements=0)`：上限以下の開始位置を0始まり昇順で返す。上限0なら完全なアナグラム照合。空パターンはすべての境界に一致する。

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

パターン長 $M$、テキスト長 $N$ に対して構築時間 $O(M+256)$、照会時間 $O(N+256)$。出力を除く空間 $O(256)$。
