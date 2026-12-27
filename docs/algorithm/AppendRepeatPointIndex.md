---
title: 末尾追加と列全体の反復を展開せず指定要素を引く
documentation_of: ../../daily/algorithm/AppendRepeatPointIndex.hpp
---

空列から、末尾への整数追加または現在列のコピーの追加を繰り返す。巨大な列を実体化せず、指定位置の要素を答える。

## API

`eez::daily::AppendRepeatPointIndex; append(value); repeat(extra_copies); at(i); size()`

範囲内の点参照、表現可能な接頭辞長。 添字は0始まり。長さは UINT64_MAX で飽和し、その長さ未満の接頭辞だけを扱う。空列の反復と零回反復は無操作。

**計算量：** 操作追記は償却 $O(1)$、参照は $O(64\log Q)$、空間 $O(Q)$。

## 使用例

~~~cpp
#include "daily/algorithm/AppendRepeatPointIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AppendRepeatPointIndex p; p.append(9); p.append(4); p.repeat(9); assert(p.size()==20 && p.at(17)==4);
}
~~~

## 成立する理由

各操作後の長さは単調に増える。添字を初めて含む操作を二分探索し、反復なら直前長による剰余で前へ戻す。反復時に長さは少なくとも二倍になるので、64ビット添字では高々64段で追加元に達する。

**関連問題：** [CF1920D](https://codeforces.com/contest/1920/problem/D)
