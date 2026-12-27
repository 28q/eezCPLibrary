---
title: 二列への区間加算後に区間内積を照会する
documentation_of: ../../daily/algorithm/RangeAddPairedDotIndex.hpp
---

同じ長さの二整数列に別々の区間加算を繰り返す。任意の半開区間について、対応する要素どうしの積の和を求める。

## API

`eez::daily::RangeAddPairedDotIndex(a,b,mod); add(l,r,da,db); dot(l,r)`

一操作で二列それぞれの増分を与えられる。区間内積は指定した正の法で返す。 値と増分は任意の int。法 1 や合成数でもよく、除算を使わない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、区間加算・内積照会 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeAddPairedDotIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeAddPairedDotIndex p({1,2},{3,4},100); p.add(0,2,1,-1); assert(p.dot(0,2)==13);
}
~~~

## 成立する理由

節点には長さ・二列それぞれの和・積和を置く。増分 $u,v$ による積和の増分は $u\sum b+v\sum a+uv\,n$。加算は成分ごとに合成できる。

**関連問題：** [ABC357F](https://atcoder.jp/contests/abc357/tasks/abc357_f)
