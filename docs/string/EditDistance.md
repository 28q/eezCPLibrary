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
- `edit_distance_at_most(a, b, d)`：非負の上限 `std::size_t d` を渡す。距離が $d$ 以下なら正確な値を `std::optional<std::size_t>` で返し、超える場合は `std::nullopt`。小さい上限では、添字差が $d$ を超える DP 状態を計算しない。
- `edit_alignment(a, b)`：`distance` と `operations` を返す。`Match` / `Replace` は両方を 1 要素、`Erase` は a だけ、`Insert` は b だけを 1 要素ずつ左から消費する。操作列は一致の `Match` も含むため、`operations.size()` は編集距離ではない。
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

$$N=\lvert A\rvert$$、$$M=\lvert B\rvert$$、許容距離を $$D$$ とする。

- 距離のみ：時間 $O(NM)$、空間 $O(M)$。空列は定数時間。
- 上限付き：$$\lvert N-M\rvert>D$$ または片方が空なら定数時間。それ以外は、時間 $$O(N\min(M,D+1))$$、空間 $$O(\min(M,D+1))$$。この式の $$D+1$$ は $$D=0$$ の対角状態も含める。
- 復元あり：両方が非空なら時間・空間 $O(NM)$。片方が空の場合も残りの挿入・削除列を出力するので、長い側に対して時間・空間は線形（両方が空なら定数）。距離のみでよければ表全体は不要。
