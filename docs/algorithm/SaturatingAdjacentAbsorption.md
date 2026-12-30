---
title: 隣接する (x,y) の max(0,x−y) または max(0,y−x) への縮約
documentation_of: ../../daily/algorithm/SaturatingAdjacentAbsorption.hpp
---

隣接する非負整数 x,y を max(0,x−y) または max(0,y−x) の1要素へ縮約する操作を繰り返し、目標列にできるか判定する。 到達判定と元区間に対する吸収手順。

## API

`eez::daily::saturating_adjacent_absorption(p,q)`

左が右を食べると max(0,左−右)、逆なら max(0,右−左)。N≤64、初期値0～63 の小規模専用。上限超過は `std::length_error` で到達不能の `std::nullopt` と区別する。各操作は元の二つの隣接区間をまとめる。

**計算量：** 値の種類の上限を $V=64$、目標長を $M$ とすると $O(N^3V+N^2M+N^2V^2)$ 時間、$O(N^2+NM)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SaturatingAdjacentAbsorption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,5,1},q{2};
    auto a=saturating_adjacent_absorption(p,q);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

ある区間が一体に縮む最後の操作は、必ず二つの隣り合う区間の結果を併合する。各区間が作れる値を 64 ビットの集合で保存する。左の値が $a$ なら右集合を $a$ ビット右へずらすと右が勝つ差の全候補になり、逆向きも同様。小さい側を食べ手に選べば常に 0 を作れる。最後に指定された列の長さ順に元配列を分割し、区間表を逆にたどって実際の手を復元する。
