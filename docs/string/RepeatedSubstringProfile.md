---
title: 出現数の下限ごとの最長部分文字列
documentation_of: ../../daily/string/RepeatedSubstringProfile.hpp
---

## 問題

固定列 $S$ に対して、少なくとも $K$ 回現れる連続部分列のうち最長のものを求める。
複数の最長解があれば、内容が辞書順で最小の解を選ぶ。出現位置は重なってよい。

## API

- `eez::daily::RepeatedSubstringProfile(s)`：バイト列または整数列の `span` を前処理する。
- `query(k)`：解を表す元の列の半開区間を返す。 $K\geq 1$ とし、該当する非空部分列がなければ `nullopt`。同じ内容の出現なら位置は任意。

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

長さ $N$ に対して、構築時間 $O(N\log(N+1)+1)$、構築後の空間 $O(N+1)$。照会 $O(1)$。
