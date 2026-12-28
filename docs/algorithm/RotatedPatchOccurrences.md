---
title: 長方形モチーフの四回転それぞれの出現位置を列挙する
documentation_of: ../../daily/algorithm/RotatedPatchOccurrences.hpp
---

文字盤に対し、長方形パターンを時計回りに0・90・180・270度回して一致する左上座標を各角度で求める。重なる出現も数える。

## API

`rotated_patch_occurrences(board,pattern)`。パターンは非空、文字は任意。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatedPatchOccurrences.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a;a.emplace_back("abb");Bits p;p.emplace_back("ab");assert(rotated_patch_occurrences(a,p)[0].size()==1);
}
~~~
{% endraw %}

## 正当性

各向きで全行が一致する左上座標を調べる。90度ごとに高さと幅を交換し、向きが対称でもそれぞれの結果を保つ。

## 計算量・制約

盤 $H\times W$、パッチ $h\times w$ に対し時間 $O(HWhw+hw)$、補助空間 $O(hw)$ と出力。
