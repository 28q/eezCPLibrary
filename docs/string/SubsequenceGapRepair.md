---
title: 目標の 1 区間を取り除いて部分列にする
documentation_of: ../../daily/string/SubsequenceGapRepair.hpp
---

## 問題

文字列 $P,Q$ が与えられる。$Q$ の半開区間を 1 つだけ取り除き、残りを $P$ の部分列にする。捨てる文字数を最小化する。

## API

`subsequence_gap_repair(P,Q)`（名前空間 `eez::daily`）。`pair<size_t,size_t>`。変更不要なら `[0,0)`。$P$ に一致する文字がなくても $Q$ 全体の削除で解が存在する。

## 判定と計算量

$Q$ の各接尾辞をできるだけ右に埋めた位置を記録する。残す接頭辞を左から 1 文字ずつ最も左に埋めながら、それと衝突しない最長の残す接尾辞を単調なポインタで追えばよい。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N+M)$、領域 $O(M)$。

## 使用例

~~~cpp
#include "daily/string/SubsequenceGapRepair.hpp"
#include <array>
#include <cassert>
int main() {
    auto [l,r]=eez::daily::subsequence_gap_repair("abacaba","bzaa");
    assert(l==1 && r==2);
}
~~~
