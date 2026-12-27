---
title: 一点を任意の整数に置き換えた後の最長増加部分列を求める
documentation_of: ../../daily/algorithm/OneReplacementLisPrefixes.hpp
---

整数列の各非空接頭辞で、高々一つの値を任意の整数に置換できる。得られる狭義増加部分列の最大長を求める。

## API

`eez::daily::one_replacement_lis_prefixes(a)`

出力 [i] は長さ i+1 の接頭辞に対する答え。置換値は整数全域から選べる。 各接頭辞の変更は他と独立。入力の int の範囲外の整数も数学的な置換値に含む。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneReplacementLisPrefixes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=one_replacement_lis_prefixes({1,8,5,6}); assert(z.back()==4);
}
~~~

## 成立する理由

変更位置が列の途中なら、その直前・直後に使う元の値は2以上離れ、添字の間も一つ以上空く。直前の一位置分を遅らせた最大値木を併用してこの条件を処理する。先頭と末尾への変更は別に加える。

**関連問題：** [ABC360G](https://atcoder.jp/contests/abc360/tasks/abc360_g)
