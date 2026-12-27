---
title: 各窓で出現頻度上位 X 種の値の総和を求める
documentation_of: ../../daily/algorithm/WindowTopFrequencyWeight.hpp
---

整数列の幅 $K$ の各窓で、出現頻度が高い順に異なる値を $X$ 種まで選ぶ。同頻度なら大きい値を優先し、選んだ値の全出現の和を求める。

## API

`eez::daily::window_top_frequency_weight(values,k,x)`

各窓の重み付き総和を 64 bit で返す。値の大きさ上位を選ぶ問題ではない。 $1\le K\le N$、$X\ge0$。値は負でもよい。相異値が $X$ に満たなければ全値を選ぶ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(K+1))$ 時間、出力以外 $O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WindowTopFrequencyWeight.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=window_top_frequency_weight({1,1,2,2,3,4,2,3},6,2); assert((q==std::vector<std::int64_t>{6,10,12}));
}
~~~

## 成立する理由

相異値を (頻度,値) の大小で上位集合と残りに分ける。窓を一つずらすたびに該当値の古い組を消して新しい組を挿入し、境界を修復しながら上位集合の総和を更新する。

**関連問題：** [LC3321](https://leetcode.com/problems/find-x-sum-of-all-k-long-subarrays-ii/)
