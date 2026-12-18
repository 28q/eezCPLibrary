---
title: ランレングス圧縮のままパターンを照合
documentation_of: ../../daily/string/RunLengthPatternMatching.hpp
---

## 問題

ランレングス符号化されたテキストとパターンに対して、展開したときに一致する開始位置を求める。
位置が連続する場合は区間のまま返す。

## API

名前空間は `eez::daily`。

- `TextRun<T>{symbol,length}`：同じ記号の連続。長さ0のランは無視し、同じ記号の隣接ランは結合する。
- `run_length_occurrences<T>(text,pattern)`：`span<const TextRun<T>>` を2つ渡す。
  開始位置の集合を、昇順の閉区間 `[first,last]` を表す `vector<pair<uint64_t,uint64_t>>` で返す。位置は0始まり。空パターンは $[0,N]$ に一致する。
- どちらかの展開長が `UINT64_MAX` を超えると `std::length_error`。ちょうど上限なら有効で、空パターンには開始位置を列挙せず $[0,N]$ を1区間で返す。
  2ラン以上のパターンでは、先頭と末尾がテキストランの途中にあってよい。内部ランでは記号とラン長の両方が一致する必要がある。

~~~cpp
#include "daily/string/RunLengthPatternMatching.hpp"
#include <cassert>
int main() {
    using eez::daily::TextRun;
    const TextRun<char> text[]{ {'a', 8}, {'b', 3}}, pat[]{ {'a', 2}};
    const auto a = eez::daily::run_length_occurrences<char>(text, pat);
    assert(a.size() == 1 && a[0].first == 0 && a[0].second == 6);
}
~~~

## 計算量

テキスト・パターンの入力ラン数 $R,P$ に対して時間・空間 $O(R+P)$（両入力が空なら $O(1)$）。展開長には依存しない。
