---
title: 指定点を書き換えて和 0 の接頭辞を最大化する
documentation_of: ../../daily/algorithm/MaximumZeroPrefixRepairs.hpp
---

指定された位置に限って任意整数を代入し、先頭からの和が 0 になる非空接頭辞をできるだけ多くする。 最大個数と書換え済み列。

## API

`eez::daily::maximum_zero_prefix_repairs(p,can)`

can[i]=1 の位置は任意、0 は固定。不正マスク・長さ不一致は std::nullopt。N≤INT_MAX。

**計算量：** 各ブロック内の相異和数の最大を $U$ として $O(N\log(U+2))$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumZeroPrefixRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,0,1,-1},can{0,1,0,0};
    auto a=maximum_zero_prefix_repairs(p,can);
    assert(a && a->count==2 && a->values[1]==-2);
}
~~~

## 成立する理由

変更可能位置から次の直前までを一ブロックとする。ブロックの初点の値は以後の全接頭辞和を同じ定数だけずらすため、相対和の最頻値を 0 に合わせれば最適。次の変更点が前ブロックからのずれを打ち消せるので、この選択は独立である。
