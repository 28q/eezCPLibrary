---
title: 既出値からの接尾辞削除を周期列に適用した最終列
documentation_of: ../../daily/algorithm/PeriodicDuplicateStackErasure.hpp
---

整数列を $K$ 回繰り返して順に読む。読んだ値がスタックにないなら追加し、あるならその位置から末尾までを消して今回は追加しない。最終スタックを求める。

## API

`eez::daily::periodic_duplicate_stack_erasure(a,repeats)`

スタック底からの値を返す。 拡張長 $NK$ は uint64_t に収まる必要がある。空の入力と 0 回も可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。$K$ に比例する展開は不要。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicDuplicateStackErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=periodic_duplicate_stack_erasure({1,2,1},1); assert(q.empty());
}
~~~

## 成立する理由

空から最初の値を読んだ後、その値の次の出現までは底を消せず、次の出現で全消去される。空に戻る遷移の位相は高々 $N$ 種類なので周回を飛ばし、一跳躍未満しか残らない末尾だけを実行する。

**関連問題：** [AGC036B](https://atcoder.jp/contests/agc036/tasks/agc036_b)
