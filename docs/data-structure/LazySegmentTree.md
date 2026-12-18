---
title: 遅延セグメント木（区間作用・区間積・境界探索）
documentation_of: ../../daily/data-structure/LazySegmentTree.hpp
---

## 与えられるもの

数列と、区間 $[l,r)$ の全要素に写像 $f$ を適用する操作、点代入、区間の照会が与えられます。

## 求めるもの

更新後の区間積を順序どおりに求めます。例えば $a_i\gets ba_i+c$ の適用後、指定区間の和を求めます。

## 制約（適用条件）

- `op` は結合的で、両側単位元が必要です。作用 `mapping(f,s)` は集約と分配法則を満たす必要があります。
  すなわち $f(x\star y)=f(x)\star f(y)$ が成り立つこと。
- `compose(newer,older)` は **古い作用の後に新しい作用**。作用が可換である必要はありません。恒等作用の値を渡す必要はありません。
- 空の集約に作用しても単位元です。区間和へのアフィン作用では、集約値に区間長を持たせます。
- 境界探索の条件は単位元に対して真で、区間を広げたとき真から偽へ高々一度だけ変化します。
  探索に渡す述語は `const` で呼び出せる必要があります。単位元に対して偽なら `std::invalid_argument`。

## API

- `make_lazy_segment_tree<F>(a,identity,op,mapping,compose)`：作用の型 `F` を指定して構築。 長さ `n` だけを渡すコンストラクタは単位元で全葉を初期化します。
  長さも持つ区間和で値 $0$ の列を作る場合は、各葉を `{0,1}` とした配列を渡します（単位元 `{0,0}` とは別です）。
- `apply(l,r,f)` / `apply(i,f)`：区間 / 1 点に作用します。
- `set(i,x)` / `get(i)`：これまでの作用を反映した上で点代入・取得。
- `fold(l,r)`、`all_fold()`、`max_right(l,pred)`、`min_left(r,pred)`：区間積、全体積、境界探索。`max_right` は条件を満たす最大の右端、`min_left` は最小の左端です。
  範囲外の端点は `std::out_of_range`。`fold`・`get`・境界探索は遅延を伝播するため非 `const` です。

```cpp
#include "daily/data-structure/LazySegmentTree.hpp"
#include <cassert>
struct S { long long sum, len; };
int main() {
    auto op=[](S x,S y){ return S{x.sum+y.sum,x.len+y.len}; };
    auto map=[](long long x,S s){ return S{s.sum+x*s.len,s.len}; };
    auto compose=[](long long f,long long g){ return f+g; };
    auto seg=eez::daily::make_lazy_segment_tree<long long>(
        std::vector<S>{ {1,1},{2,1},{3,1} },S{0,0},op,map,compose);
    seg.apply(0,2,4);
    assert(seg.fold(0,3).sum == 14);
}
```

## 計算量

- 構築・領域：$O(N)$。
- 点・区間更新、区間積、点取得、境界探索：$O(\log N)$ 回の演算。全体積は $O(1)$。$N\le1$ なら、有効な操作での演算回数は定数です。
