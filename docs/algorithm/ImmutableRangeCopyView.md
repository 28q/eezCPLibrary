---
title: 固定元列の任意区間を上書き複写して現在点を照会する
documentation_of: ../../daily/algorithm/ImmutableRangeCopyView.hpp
---

固定元列 $A$ の任意の区間を、同じ長さだけ別列 $B$ の指定位置へコピーできる。上書きの重なる操作後に $B_i$ の値と由来を求める。

## API

`eez::daily::ImmutableRangeCopyView(source, initial); copy(src, dst, length); at(i)`

現在値と元列での添字。初期 $B_i$ のままなら由来は `nullopt`。 0 始まり。二列の長さは異なってもよい（各々 INT_MAX/2 以下）。範囲違反は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(|A|+|B|)$、区間複写・一点照会は $O(\log(|B|+2))$。

## 使用例

~~~cpp
#include "daily/algorithm/ImmutableRangeCopyView.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ImmutableRangeCopyView p({8,4,9},{1,2,3}); p.copy(1,0,2); assert(p.at(1).value==9 && p.at(1).source==2 && !p.at(2).source);
}
~~~

## 成立する理由

コピーを区間木の標準区間に分け、各節点に（更新時刻、元と先の添字差）を記録する。ある位置の葉から根までで最も新しい更新が最後に書いたコピーに一致し、元列は変わらないので差だけで元の値を取り出せる。

**関連問題：** [CF292E](https://codeforces.com/problemset/problem/292/E)
