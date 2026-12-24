---
title: 異なる K 色を同時に取り除く
documentation_of: ../../daily/algorithm/DistinctColorRoundErase.hpp
---

色ごとの所持数 $p_i$ と目標 $q_i$ に対し、毎手ちょうど $K$ 種の色を選び各 1 個消す。 目標までの手数または不可能を求める。

## API

名前空間は `eez::daily`。`distinct_color_erase_rounds(p,q,k)` は手数または `nullopt`。ラベルは共通の添字で、長さ不一致・ゼロ幅も `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DistinctColorRoundErase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(distinct_color_erase_rounds(A{2,2,2}, A{1,1,0}, 2) == 2);
}
~~~

## 正当性と計算量

各色の余剰を $d_i$ とし、その和を $KT$ と書けなければ不可能。各色は 1 手に 1 回しか使えず $d_i\le T$ が必要。十分性は $T$ 列を円順に用意して各色の $d_i$ 個を順に並べると分かる。同色は同じ列を二度通らず、各列はちょうど $K$ 個。全列が実行可能な手になる。

色数 $D$ に対して時間 $O(D)$、追加空間 $O(1)$。
