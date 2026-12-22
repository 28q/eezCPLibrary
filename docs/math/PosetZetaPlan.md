---
title: 半順序の Zeta・Möbius 変換
documentation_of: ../../daily/math/PosetZetaPlan.hpp
---

## 問題

半順序を表す関係の辺と要素ごとの値が与えられる。各要素の下集合・上集合での和、またはその逆変換を求める。

## API

`PosetZetaPlan(edges), less(i,j), lower_zeta, upper_zeta, lower_mobius, upper_mobius`

`edges[i]` に要素 $i$ から上の要素へ向かう辺の終点を列挙する。番号は0始まりのトポロジカル順で、各辺は $i<j<n$ を満たす。
推移済みの辺や重複辺を含めてよい。辺の向きや番号が不正なら `std::invalid_argument`。
変換には要素自身を含む。下側の変換は $i$ 以下の要素の和、上側は $i$ 以上の要素の和を添字 $i$ に返す。
`less(i,j)` は直接辺に限らず、推移閉包上で $i<j$ が成り立つかを判定する。自分自身に対しては偽、範囲外番号には `std::out_of_range`。
変換は $n$ 要素の `span<const T>` を受け取り、長さが違えば `std::invalid_argument`。
係数型は加算・減算ができるものを使う。$$B=\lceil n/64\rceil$$ は各行のワード数、$$P$$ は厳密に比較可能な組の数、$$m$$ は辺数。

## 計算量

構築 $$O((n+m)B)$$、変換ごと $$O(nB+P)$$、`less` は $O(1)$、領域 $$O(nB)$$。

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
