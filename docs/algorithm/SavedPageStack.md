---
title: スタックをページ別に保存・復帰して末尾値を参照する
documentation_of: ../../daily/algorithm/SavedPageStack.hpp
---

整数列に対する末尾追加・削除に加えて、現在の列をページ番号に上書き保存し、任意のページを読み込む。各操作の直後の末尾と必要な時点の列全体を求める。

## API

`eez::daily::SavedPageStack`

append(x), pop(), save(page), load(page), top(), values() を提供する。 空への pop は変化なし、未保存ページを load すると空列、空の top は nullopt。ページ番号には負の int も使用できる。

**計算量：** 追加は償却 $O(1)$、削除・末尾は $O(1)$、保存・復帰は $O(\log(P+1))$、列の復元は $O(L)$。空間 $O(A+P)$（追加数 $A$、ページ数 $P$）。

## 使用例

~~~cpp
#include "daily/algorithm/SavedPageStack.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    SavedPageStack q; q.append(7); q.save(3); q.append(8); q.load(3); assert(q.top()==7);
}
~~~

## 成立する理由

追加時に値と直前の末尾番号だけを持つ不変ノードを作る。削除は親へ戻るだけで、ページには末尾番号を一つ記録する。後続の追加が以前の親列や別ページの内容を変更することはない。

**関連問題：** [ABC273E](https://atcoder.jp/contests/abc273/tasks/abc273_e)
