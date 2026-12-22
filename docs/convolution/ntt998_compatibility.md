---
title: 998244353 の畳み込み（旧 include 名）
documentation_of: ../../daily/ntt998.hpp
---

## API

`daily/ntt998.hpp` は既存コード用の互換ヘッダ。
[標準の include 先](https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html) に転送するだけで、
名前空間や関数は同じ。新しいコードは `daily/convolution/ntt998.hpp` を直接使う。

`eez::daily::ntt998::convolution(a,b)`、`convolution_mod(a,b)`、`square(a)` を使える。
`fast/convolution/ntt998.hpp` とは別の実装。

## 計算量

結果長 $$L\ge2$$ では時間 $$O(L\log L)$$、領域 $$O(L)$$。短い列や空列の扱いは
[標準ヘッダの説明](https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html) と同じ。

~~~cpp
#include "daily/ntt998.hpp"
#include <cassert>
#include <vector>

int main() {
    const std::vector<int> a{1,2}, b{3,4};
    assert((eez::daily::ntt998::convolution_mod(a,b) == std::vector<int>{3,10,8}));
}
~~~
