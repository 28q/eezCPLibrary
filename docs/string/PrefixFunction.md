---
title: 接頭辞関数と KMP 文字列検索
documentation_of: ../../daily/string/PrefixFunction.hpp
---

## 問題

列 $S$ の各接頭辞について、その接頭辞より短く、接頭部と接尾部の両方に現れる最長の長さを求める。
また、本文 $T$ とパターン $P$ に対して、$P$ と等しい連続部分列の開始位置をすべて求める。

## API

名前空間は `eez::daily`。

- `prefix_function(s)`：`pi[i]` は、長さ $i+1$ の接頭辞に対する答え。自身は除き、該当しなければ $0$。空列には空の結果を返す。
- `kmp_occurrences(text, pattern)`：開始位置を昇順に返す。重なる出現も含む。空パターンは $0$ から $|T|$ までの全境界に出現する。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。

~~~cpp
#include "daily/string/PrefixFunction.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace eez::daily;
    using namespace std::literals;
    assert(prefix_function("ababa"sv).back() == 3);
    auto positions = kmp_occurrences("ababa"sv, "aba"sv);
    assert(positions.size() == 2 && positions[0] == 0 && positions[1] == 2);
}
~~~

## 計算量

- 接頭辞関数：時間・出力込み空間 $O(|S|)$。
- 検索：時間 $O(|T|+|P|)$、出力を除く空間 $O(|P|)$。

不一致時は、すでに得た接頭辞関数をたどって一致済みの長さを短くする。
