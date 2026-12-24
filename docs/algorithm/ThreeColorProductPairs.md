---
title: 異なる 2 色をペアにして積の和を最大化する
documentation_of: ../../daily/algorithm/ThreeColorProductPairs.hpp
---

非負整数の重みを持つ品が 3 色に分かれている。異色 2 品を取り除くと重みの積が得点になる。 得点総和の最大を求める。

## API

名前空間は `eez::daily`。`maximum_three_color_pair_score(red,green,blue,cell_limit=8000000)`。色別の個体が入力。DP 表が上限を超えれば `length_error`、最適値が 64 bit 超なら `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ThreeColorProductPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_three_color_pair_score(A{2,4},A{3},A{5})==26);
}
~~~

## 正当性と計算量

各色を降順にする。ある組の使用前に同色のより大きい品が未使用なら置き換えて損しない。さらに残る全品で最も重い品 $a$ と、別色の最も重い品 $b$ を必ず組むのではなく、3 色対すべてを試す。最適解の使用品の中の最大 $a$ とその相手を考え、相手色の最大値を $b$ とする。$b$ が別の $c$ と組んでいても、元の相手と $c$ は異色であり、$a$ の方が $c$ 以上なら組み替えで積和は減らない。従って各色の先頭どうしを何らかの順で用いる最適解がある。

色別の個数を $R,G,B$ として時間・空間とも $O((R+1)(G+1)(B+1))$（各色の整列に別途 $O(N\log N)$ 時間）。
