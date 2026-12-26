---
title: 三つ組多数決の根を指定値にする最小費用の葉反転
documentation_of: ../../daily/algorithm/TernaryMajorityLeafEdits.hpp
---

長さが三の冪の二値列を連続する三つごとの多数決で縮め、最後の一点を得る。各点に反転費用があるとき、結果を指定ビットにする最小費用と変更する葉を求める。

## API

`eez::daily::ternary_majority_leaf_edits(bits,price,target)`

最小費用と反転する0始まりの葉。 長さ一を許す。費用は非負、目標と葉は0または1。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TernaryMajorityLeafEdits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ternary_majority_leaf_edits({1,1,0},{8,2,7},0); assert(p.cost==2 && p.indices==std::vector<int>{1});
}
~~~

## 成立する理由

親を値 $b$ にするには、三つの子のうち少なくとも二つを $b$ にすればよい。未選択の子は変更しなくてよいから、子の最小費用のうち安い二つの合計が達成可能な下界。その選択を葉まで逆にたどる。

**関連問題：** [ABC391E](https://atcoder.jp/contests/abc391/tasks/abc391_e)
