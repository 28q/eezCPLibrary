---
title: 接頭辞が 2 回続くときだけ前半を消す
documentation_of: ../../daily/string/TandemPrefixDeletionPlan.hpp
---

## 問題

現在の列が空でない $X$ で $XX$ と始まっていれば最初の $X$ を消せる。$P$ から $Q$ になる手順のうち最短と最長を求める。

## API

`tandem_prefix_deletion_plan(P,Q,max_length=8192)`（名前空間 `eez::daily`）。`optional<TandemPrefixPlan>` の `shortest` と `longest` は各手の文字数。到達不能は `nullopt`、探索する入力が上限を超える場合は `length_error`。最後に残った列を丸ごと消す操作はない。

## 判定と計算量

状態は今先頭に残る $P$ 上の添字 $i$ のみ。各接尾辞の Z 配列で長さ $d$ のブロックの隣接一致を $Z[d]\ge d$ で判定し、$i\to i+d$ の辺で最短・最長の手数を更新する。終了位置は $Q$ と等しい接尾辞の先頭で一意。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間 $O(N^2+M)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/TandemPrefixDeletionPlan.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::tandem_prefix_deletion_plan("aaaa","aa");
    assert(w && w->shortest.size()==1 && w->longest.size()==2);
}
~~~
