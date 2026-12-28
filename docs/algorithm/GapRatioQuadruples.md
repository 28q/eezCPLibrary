---
title: 指定間隔を空けて取った四項の積の等式を数える
documentation_of: ../../daily/algorithm/GapRatioQuadruples.hpp
---

正整数列から $p<q<r<s$ を選ぶ。各隣接添字の差を $G$ 以上とし、$a_pa_r=a_qa_s$ を満たす組数を求める。

## API

`eez::daily::gap_ratio_quadruples(a,gap=2)`

添字四つ組の個数を uint64 で返す。積自体の乗算は不要。 $N\le10^5,\;G\ge1$。

**計算量：** 最大値 $V$ に対して $O(N^2(\log N+\log(V+1)))$ 時間、異なる既約比数 $D$ に対し $O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/GapRatioQuadruples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(gap_ratio_quadruples({1,2,3,4,3,6,1})==1);
}
~~~

## 成立する理由

r を増やすたび、新たに使える (p,q) を追加する。左比 a[p]/a[q] を既約化して個数を持てば、右比 a[s]/a[r] と等しいものを掛け合わせずに数えられる。

**関連問題：** [LC3404](https://leetcode.com/problems/count-special-subsequences/)
