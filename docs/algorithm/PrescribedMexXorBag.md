---
title: MEXと全要素のXORが指定値になる最短の非負整数袋を構成する
documentation_of: ../../daily/algorithm/PrescribedMexXorBag.hpp
---

二つの非負整数 $A,B$ に対し、最小未出現値が $A$、全体の排他的論理和が $B$ になる多重集合を選ぶ。 最小件数の解を、必須の連続範囲と高々二つの追加値で表して返す。

## API

`prescribed_mex_xor_bag(a,b)`。32ビット非負。返却の `prefix_size` は0以上その値未満を各一回、`extra` は追加値。

~~~cpp
#include "daily/algorithm/PrescribedMexXorBag.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=prescribed_mex_xor_bag(1,1); assert(z.size()==3 && (z.extra[0]^z.extra[1])==1);
}
~~~

## 正当性と計算量

MEX条件により $0,\ldots,A-1$ は必須。これらのXORを閉形式で求め、残る差が0なら完成、禁止値 $A$ と異なればその値を一つ足す。一致すると一追加では不可能だが、入力より大きい新たなビットを立てた二値に分けて達成できる。

時間・空間ともに $O(1)$。
