---
title: 全水平・垂直極大連続区間の回文制約による強制ラベル
documentation_of: ../../daily/algorithm/PalindromicCrosswordFill.hpp
---

壁と一部の大文字が書かれた盤で、縦横の各極大な連続非壁区間を回文にする。矛盾の有無と、全ての完成盤で共通に定まる文字を求める。

## API

`palindromic_crossword_fill(P)`（名前空間 `eez::daily::board`）

`.` は空欄、`#` は壁、他は `A`～`Z`。`filled` は確定した文字だけ埋め、未確定を `.` のまま残す。`forced` は新規確定マス数。矛盾は `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromicCrosswordFill.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=palindromic_crossword_fill({"A.",".."}); assert(r && r->forced==3 && r->filled[1]=="AA");
}
~~~
{% endraw %}

## 判定の根拠

回文の対称位置は同じ文字でなければならない。それを縦横すべてでUnion-Findに記録する。同一成分に固定文字が二種なら矛盾、一種なら全点が強制、なければ成分ごとに文字を自由に選べる。

## 計算量と契約

時間 $O(HW\,\alpha(HW)+H+W)$、領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
