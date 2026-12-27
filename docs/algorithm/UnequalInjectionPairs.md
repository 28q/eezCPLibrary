---
title: 各列内に重複がなく対応位置も異なる二列の組数を求める
documentation_of: ../../daily/algorithm/UnequalInjectionPairs.hpp
---

$M$ 種類から長さ $N$ の列を二つ選ぶ。各列内では値を重複させず、すべての対応位置が異なるような順序付きの組数を求める。

## API

`eez::daily::unequal_injection_pairs(n,m)`

法 $10^9+7$ の個数。値をすべて使わない $N<M$ にも対応する。 $0\le N\le M<10^9+7$。$N=0$ なら空列の組が 1 通り。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnequalInjectionPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(unequal_injection_pairs(2,3)==18);
}
~~~

## 成立する理由

一列目は下降階乗通り。二列目で一致を強制した $j$ 位置を選ぶと、残りは $M-j$ 色から $N-j$ 個の単射で埋まる。その寄与を一致事象の包除で足す。

**関連問題：** [ABC172E](https://atcoder.jp/contests/abc172/tasks/abc172_e)
