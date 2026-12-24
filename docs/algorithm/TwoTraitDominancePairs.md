---
title: 2 属性とも小さい品を大きい品に 1 対 1 で収める
documentation_of: ../../daily/algorithm/TwoTraitDominancePairs.hpp
---

赤と青の 2 種類の品はそれぞれ 2 属性を持つ。赤の両属性が青より厳密に小さいときのみまとめて消費できる。 最大個数の対応を元添字ペアで返す。

## API

名前空間は `eez::daily`。`strict_dominance_bag_pairs(red_x,red_y,blue_x,blue_y)`。同色内での属性配列長不一致は `invalid_argument`。属性の同値は不可。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoTraitDominancePairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto w=strict_dominance_bag_pairs(A{1,2},A{2,1},A{2,3},A{3,2}); assert(w.size()==2);
}
~~~

## 正当性と計算量

青を第 1 属性の昇順で処理し、赤の候補として第 1 属性が厳密に小さい品だけを加える。第 2 属性が許す候補の最大を選ぶ。元の最適解で別の候補を使っていたなら、それより難しい（第 2 属性の大きい）赤をここで消費し、容易な赤を後の対応に回せる。これは組数を減らさない。

総品数 $N$ として時間 $O(N\log N)$、出力を含む追加空間 $O(N)$。
