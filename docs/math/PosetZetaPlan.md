---
title: 半順序の Zeta・Möbius 変換
documentation_of: ../../daily/math/PosetZetaPlan.hpp
---

## 問題

半順序を表す関係の辺と要素ごとの値が与えられる。各要素の下集合・上集合での和、またはその逆変換を求める。

## API

`PosetZetaPlan(edges), less(i,j), lower_zeta, upper_zeta, lower_mobius, upper_mobius`

番号はトポロジカル順。各辺は \(i<j\) を満たす。推移済みの辺や重複辺が混ざってもよい。
変換には要素自身を含む。`less(i,j)` は真の順序関係のみ返す。
係数型は加算・減算ができるものを使う。\(B=\lceil n/64\rceil\) は各行のワード数、\(P\) は厳密に比較可能な組の数、\(m\) は辺数。

## 計算量

構築 \(O((n+m)B)\)、変換ごと \(O(nB+P)\)、領域 \(O(nB)\)。

## 使用例

~~~cpp
#include "daily/math/PosetZetaPlan.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const eez::daily::PosetZetaPlan p({ {1,2},{2},{} });
    const std::vector<int> a{2,5,11};
    const auto z=p.lower_zeta<int>(a);
    assert(z==std::vector<int>({2,7,18}) && p.lower_mobius<int>(z)==a);
}
~~~
