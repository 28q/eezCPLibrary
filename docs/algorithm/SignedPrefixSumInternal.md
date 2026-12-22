---
title: 符号付き累積和の内部補助
documentation_of: ../../daily/algorithm/detail/SignedPrefixSum.hpp
---

## 内部 API

`eez::daily::signed_prefix_detail` は区間和ライブラリの内部実装。単体の公開 API ではない。

- `prefix(a)` は、初項が0で長さが $$N+1$$ の符号付き64ビット累積和を作る。途中の累積和が64ビットの範囲外なら `std::overflow_error`。
- `checked_add(x,y)`、`checked_difference(x,y)` は、和・差を計算する前にあふれを検査する。
- `difference_less(x,y,k)`、`difference_greater(x,y,k)` は、差 $$x-y$$ が64ビットに収まらない場合でも正しく比較する。

## 計算量

累積和は $$O(N)$$ 時間・領域（空入力でも初項0を一つ返す）。補助の加減算・比較は $$O(1)$$。
