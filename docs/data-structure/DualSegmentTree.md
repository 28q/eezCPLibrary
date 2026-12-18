---
title: 双対セグメント木（順序付き区間作用と一点取得）
documentation_of: ../../daily/data-structure/DualSegmentTree.hpp
---

## 与えられるもの

初期値の列と、区間 $[l,r)$ への作用、点の値の照会が与えられます。

## 求めるもの

更新を古い順に適用した結果を、指定位置で求めます。区間全体の集約は作りません。

## 制約（適用条件）

`compose(newer,older)` は古い写像の後に新しい写像を適用します。
作用は可換でなくてもよく、集約用のモノイドや恒等作用の値は不要です。

## API

- `make_dual_segment_tree<F>(a,mapping,compose)`：作用型 `F` を指定。
- `apply(l,r,f)`：半開区間に作用。`get(i)`：現在の値。
- `set(i,x)`：その点を直接上書きし、古い作用を残しません。

```cpp
#include "daily/data-structure/DualSegmentTree.hpp"
#include <cassert>
struct F { int a,b; };
int main() {
    auto map=[](F f,int x){ return f.a*x+f.b; };
    auto compose=[](F f,F g){ return F{f.a*g.a,f.a*g.b+f.b}; };
    auto seg=eez::daily::make_dual_segment_tree<F>(std::vector<int>{2,5},map,compose);
    seg.apply(0,2,{2,3});
    seg.apply(0,1,{1,4});
    assert(seg.get(0)==11 && seg.get(1)==13);
}
```

## 計算量

- 構築と領域：$O(N)$。
- 区間作用・点取得・点代入：$O(\log N)$ 回の写像演算。
