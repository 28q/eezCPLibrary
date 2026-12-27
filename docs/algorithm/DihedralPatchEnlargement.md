---
title: 回転・鏡映を同一視する2×2・3×3タイル置換で絵を拡大する
documentation_of: ../../daily/algorithm/DihedralPatchEnlargement.hpp
---

二値正方形を辺長が偶数なら2×2、そうでなければ3×3に分割する。各小片を回転・鏡映同値な書換表の対応する3×3・4×4絵柄に置き換え、指定回数後の盤を求める。出力タイルは回さずそのまま置く。

## API

`dihedral_patch_enlargement(seed,rules,steps,side_limit=4096)`。各規則は入力・出力の0/1盤の対。矛盾規則や寸法上限超過は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DihedralPatchEnlargement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits in{"00","01"}, tile{"110","100","000"}; auto p=dihedral_patch_enlargement(in,{{in,tile}},1); assert(p && *p==tile);
}
~~~
{% endraw %}

## 正当性

入力パターンを反転の有無と4回転で全8通りに展開し、各ビット符号へ同じ出力タイルを登録する。各段で区切ったタイルは交わらず、出力全体を過不足なく組み立てられる。

## 計算量・制約

規則数 $R$、各段の辺長 $S_t$ として時間 $O(R+\sum_t S_t^2)$、空間 $O(\max_t S_t^2+R)$。
