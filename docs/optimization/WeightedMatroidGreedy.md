---
title: 独立性オラクルによる最大重みマトロイド貪欲法
documentation_of: ../../daily/optimization/WeightedMatroidGreedy.hpp
---

要素の重みと、マトロイドの独立集合に要素を追加するオラクルに対して、最大重みの独立集合・基底、または指定ランクの独立集合を求める。

## API

- `weighted_matroid_greedy(weights,try_add,mode,target_rank,trace)`：`try_add(i)` は要素 $i$ を追加できるときだけ集合を変更して真を返す。最初は空集合を持たせる。失敗時は状態を変更しない。重み列は `span<const int64_t>`、採用した0始まりの番号は `selected` に処理順で返す。
- ランク指定なしの `positive_only` は正重みのみを扱い、個数の制約なしで重みを最大化する。`basis` は負重みを含めて最大ランクまで伸ばし、その中で最大重みにする。
- `target_rank=k` は上記モードによらず、要素数 $k$ の最大重み独立集合を求める。到達しない場合も得られた部分結果を返し、`attained_requested_rank=false` になる。
  指定ランクが0ならオラクルを一度も呼ばない。指定なしでは `attained_requested_rank=true`。
- `trace=true` なら、調べた各要素での採否と、その時点までに調べた**重み順の接頭辞**のランクを返す。早期終了後の要素は `trace` に含まれない。重み同値の要素は入力順に調べる。

## 使用例

各グループから高々1個選ぶ。判定関数は、採用したときだけグループを使用済みに変える。

~~~cpp
#include "daily/optimization/WeightedMatroidGreedy.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::int64_t weights[]{8,7,4};
    const int group[]{0,0,1};
    bool used[2]{};
    const auto r = weighted_matroid_greedy(weights, [&](std::size_t i) {
        if (used[group[i]]) return false;
        used[group[i]] = true;
        return true;
    });
    assert(r.selected == (std::vector<std::size_t>{0,2}));
}
~~~

## 制約（適用条件）

- 独立集合族にはマトロイドの交換公理が必要。任意の独立制約で最適とは限らない。重みの総和はこの API では計算しない。
- 要素数 $N$ で、オラクル以外の時間 $O(N\log N)$（$N\ge2$、$N\le1$ は定数時間）、空間 $O(N)$、オラクル呼び出しは最大 $N$ 回。

検索例：負辺も含む最大重み全域森、重み付き基底、weighted matroid greedy with rank target.
