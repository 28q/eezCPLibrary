---
title: 出現数の下限ごとの最長部分文字列
documentation_of: ../../daily/string/RepeatedSubstringProfile.hpp
---

## 問題

固定列と出現数の下限に対して、下限以上に出現する最長の連続部分列を求める。
複数の最長解があれば、内容が辞書順で最小の解を選ぶ。出現位置は重なってよい。

## API

- `eez::daily::RepeatedSubstringProfile(s)`：バイト列または整数型の `std::span` を前処理する。バイト列は符号なしバイト順、整数列は要素の整数順で比較する。長さは `INT_MAX` 未満。
- `query(k)`：解を表す元の列の0始まり半開区間を返す。$K=0$ は `invalid_argument`。該当する非空部分列がなければ `nullopt`。同じ内容の出現なら位置は任意。
- 非空列で $K=1$ なら列全体。空列や $K>N$ なら該当なし。

~~~cpp
#include "daily/string/RepeatedSubstringProfile.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view s = "banana";
    const eez::daily::RepeatedSubstringProfile index(s);
    const auto [l, r] = *index.query(2);
    assert(s.substr(l, r - l) == "ana");
}
~~~

## 計算量

長さ $N$ に対して、構築時間 $O(N\log N)$、構築後の空間 $O(N)$、照会 $O(1)$。$N\le1$ の構築は定数時間・領域。
