---
title: 正しい括弧列の補完数・辞書順順位・順位選択
documentation_of: ../../daily/string/BalancedParenthesesRank.hpp
---

## 問題

括弧の組数 $N$ に対して、正しい括弧列のうち指定の接頭辞を持つ列の個数、指定列の辞書順順位、指定順位にある括弧列を求める。

## API

- `eez::daily::BalancedParenthesesRank(n)`：組数 $N$ を指定する。 `'('` が `')'` より先。
- `count(prefix="")`：接頭辞を補完できる個数。補完できない接頭辞には0を返す。 `rank(word)`：全体での0始まりの順位。正しい長さの括弧列でなければ `nullopt`。
- `kth(k,prefix="")`：その接頭辞を持つ列だけに限り、0始まり順位 $k$ の列を返す。順位が範囲外か、接頭辞を補完できない場合は `nullopt`。$N=0$ では空列だけが順位0を持つ。
- 個数・順位は `value` に64ビット符号なしで返す。数学的な値が `UINT64_MAX` を超える場合だけ `overflow` が真となり、`value` は飽和する。

~~~cpp
#include "daily/string/BalancedParenthesesRank.hpp"
#include <cassert>
int main() {
    const eez::daily::BalancedParenthesesRank index(3);
    assert(index.count("((").value == 3);
    const auto s = index.kth(4);
    assert(s && *s == "()()()" && index.rank(*s)->value == 4);
}
~~~

## 計算量

構築は時間・空間 $O(N^2)$。接頭辞長 $M$ の個数照会は時間 $O(M)$、順位と順位選択は時間 $O(N)$。$N=0$ と空接頭辞の個数照会は定数時間。
