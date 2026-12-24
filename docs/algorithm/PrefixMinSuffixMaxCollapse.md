---
title: 接頭辞最小・接尾辞最大へ縮めて一点にする
documentation_of: ../../daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
---

接頭辞全体を最小値一個に、あるいは接尾辞全体を最大値一個に縮約し、指定値一個を残す。 最短の縮約手順。成功時は高々二手。

## API

`eez::daily::prefix_min_suffix_max_collapse(p,target)`

重複値も扱う。length は実行時点の列で測る。空列・到達不能は `std::nullopt`。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixMinSuffixMaxCollapse.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,1,3,0};
    auto a=prefix_min_suffix_max_collapse(p,1);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

値 $t$ が接頭最小として現れるなら、その後ろに $t$ 以上の値がある場合は後半を最大へ縮めてから全体を最小へ、なければその接頭辞を先に縮めて全体を最大へまとめる。接尾最大として現れる場合も対称。逆に候補が一つもなければ、最左の $t$ より前に小さい値、最右の $t$ より後に大きい値がある。これらを各側だけで縮めても小さい・大きい障壁は残る。$t$ に触れる縮約は障壁側が勝ち、最後の $t$ を残せない。一手で終わるのは全体の最小か最大が目標の場合だけ。

関連問題：[Codeforces 2123C](https://codeforces.com/problemset/problem/2123/C)（異なる値の列）。
