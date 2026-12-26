---
title: 大小の向きが交互の次候補へ跳んで終点に着く始点
documentation_of: ../../daily/algorithm/AlternatingSuccessorJumps.hpp
---

## 問題

奇数手は現在値以上の最小値、偶数手は現在値以下の最大値を持つ右の位置へ跳ぶ。同値なら最左を選ぶ。全始点・手番から終点に届くか。

## API

`alternating_successor_jumps(values)` は `AlternatingJumpEnds{up,down}`。`up[i]` は最初が現在値以上を選ぶ手、`down[i]` は以下を選ぶ手の成功可否（0/1）。空列なら空列二つ。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

右側で各値の最左番号を連想配列で保持し、右から該当する最小以上・最大以下の候補を決める。全ジャンプは右へ進むので、移動先で逆手番の答えを参照すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingSuccessorJumps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> a{10,13,12,14,15};auto x=alternating_successor_jumps(a);
    assert((x.up==std::vector<int>{0,0,0,1,1}));
}
~~~
{% endraw %}
