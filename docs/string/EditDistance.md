---
title: 編集距離と編集手順
documentation_of: ../../daily/string/EditDistance.hpp
---

## 問題

列 $A$、$B$ に対して、$A$ を $B$ に変える挿入・削除・置換の最小回数を求める。
各操作の費用は $1$。隣接交換は使わない。

## API

名前空間は `eez::daily`。

- `edit_distance(a, b)`：最小回数（Levenshtein 距離）。
- `edit_distance_at_most(a, b, d)`：距離が d 以下なら正確な距離を返す。超える場合は `nullopt`。上限が小さいときは差が大きい状態を計算しない。
- `edit_alignment(a, b)`：`distance` と `operations` を返す。`Match` / `Replace` は両方を 1 要素、`Erase` は a だけ、`Insert` は b だけを 1 要素ずつ左から消費する。
- 入力は `size()` と添字アクセスを備える。要素比較は `==`、空列も可。

~~~cpp
#include "daily/string/EditDistance.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    using namespace eez::daily;
    assert(edit_distance("kitten"sv, "sitting"sv) == 3);
    assert(!edit_distance_at_most("kitten"sv, "sitting"sv, 2));
    auto result = edit_alignment("a"sv, "ba"sv);
    assert(result.distance == 1 && result.operations[0] == EditOp::Insert);
}
~~~

## 計算量

$N=|A|$、$M=|B|$、許容距離を $D$ とする。

- 距離のみ：時間 $O(NM)$、空間 $O(M)$。空列は定数時間。
- 上限付き：$|N-M|>D$ なら定数時間。それ以外では、時間 $O(N\min(M+1,D+1))$、空間 $O(\min(M+1,D+1))$。
- 復元あり：時間・空間 $O((N+1)(M+1))$。距離のみでよければ表全体は不要。
