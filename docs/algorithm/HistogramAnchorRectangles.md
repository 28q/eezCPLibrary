---
title: 指定した各棒を必ず含む最大長方形を求める
documentation_of: ../../daily/algorithm/HistogramAnchorRectangles.hpp
---

非負の高さからなるヒストグラムに対して、各位置を必ずまたぐ長方形の最大面積とその区間をすべて求める。

## API

`eez::daily::histogram_anchor_rectangles(h)`

各要素の area は面積、[l,r) はその位置を含む実現区間。 高さは非負の int。複数解ではいずれか一つを返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/HistogramAnchorRectangles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=histogram_anchor_rectangles({2,1,3}); assert(v[0].area==3 && v[1].area==3);
}
~~~

## 成立する理由

各棒が区間最小値を代表できる範囲を既存の単調スタックで求める。高さが非負なのでその全幅が最善。各位置を含む代表範囲のうち面積最大のものを、左からの掃引と最大ヒープで選ぶ。

**関連問題：** [LC1793](https://leetcode.com/problems/maximum-score-of-a-good-subarray/)
