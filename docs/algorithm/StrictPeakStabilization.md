---
title: 厳密な局所最大の単位減算をまとめる
documentation_of: ../../daily/algorithm/StrictPeakStabilization.hpp
---

整数盤面で、上下左右の隣が存在し、そのすべてより厳密に高いセルを一ずつ下げる。操作不能まで続けた盤面と手数を、値の差に比例せず求める。

## API

`strict_peak_stabilization(a)`（名前空間 `eez::daily::board`）

`PeakStable{board,operations,runs}` の `runs` は `{cell,decrements}`。負数可。単一セルは隣がないので変更しない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StrictPeakStabilization.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=strict_peak_stabilization({{2,8,4}});
    assert(p.operations==4 && p.board[0][1]==4);
}
~~~
{% endraw %}

## 判定の根拠

ある初期ピークは最も高い隣と同じ値に達すると停止する。隣り合う二つの初期ピークはなく、ピークを下げてもそのどの隣よりも低くならないため、新しいピークも生じない。従って初期ピークだけを一回調べれば、操作順によらない最終盤面と回数が得られる。

## 計算量と契約

時間 $O(HW)$、返り値を除く空間 $O(1)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
