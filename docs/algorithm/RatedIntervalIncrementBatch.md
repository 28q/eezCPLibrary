---
title: 値が指定区間内の要素すべてへの +1 の一括更新
documentation_of: ../../daily/algorithm/RatedIntervalIncrementBatch.hpp
---

整数列と指定閉区間の列が与えられる。各閉区間を順に処理し、その時点の値が区間内にある要素をすべて1増やす。最終列を元の添字順で求める。

## API

`eez::daily::rated_interval_increment_batch(initial,rounds)`

最終値の列を int64_t で返す。等しい初期値の人も元の順番に戻る。 初期値・閉区間端点は int。空の人数・空の更新列も許す。左端が右端より大きい更新は無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(Q\log Q+N\log Q)$ 時間、$O(Q)$ 空間（$Q$ 人、$N$ 更新、空入力を除く）。

## 使用例

~~~cpp
#include "daily/algorithm/RatedIntervalIncrementBatch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=rated_interval_increment_batch({2,1,3},{ {1,2},{2,2} }); assert((a==std::vector<std::int64_t>{3,3,3}));
}
~~~

## 成立する理由

整数値への条件付き 1 加算は順序を逆転させない。初期値の昇順に並べると、対象は毎回一つの連続区間になる。隣接差を Fenwick 木に載せ、累積和探索で両境界を得てから差分二点を更新する。

**関連問題：** [ABC389F](https://atcoder.jp/contests/abc389/tasks/abc389_f)
