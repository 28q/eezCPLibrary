---
title: 9×9 数独の解の有無と一意性
documentation_of: ../../daily/algorithm/SudokuNineCompletion.hpp
---

与えられた9×9の数字盤の空所を埋め、各行、列、3×3ブロックで1～9が一度ずつ現れるようにする。解なし・唯一・複数を判定する。

## API

`sudoku_nine_completion(P,limit=1000000)`（名前空間 `eez::daily::board`）

`.` は空き、`1`～`9` は固定値。`example` は発見済みの解、`visited` は探索局面数。`search_limit` は証明未完であって解なしではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SudokuNineCompletion.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    Bits empty(9,std::string(9,'.')); auto r=sudoku_nine_completion(empty,0); assert(r.verdict==SudokuVerdict::search_limit);
}
~~~
{% endraw %}

## 判定の根拠

制約から候補を除き、候補が最も少ない空所から分岐する。二解発見で複数は確定し、打ち切らず全探索できた場合だけ解なし・唯一を確定する。固定値同士の衝突は探索前に弾く。

## 計算量と契約

訪問数 $T$、81マス固定として時間 $O(81T)$、探索スタック深さは高々82。上限は壁時計時間ではなく訪問局面数。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
