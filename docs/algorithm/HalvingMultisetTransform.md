---
title: 要素を切り捨て半減して 2 つの多重集合を一致させる
documentation_of: ../../daily/algorithm/HalvingMultisetTransform.hpp
---

## 問題

非負整数列 $P,Q$ が与えられる。$P$ の要素を 1 個選び、その値 $x$ を $\lfloor x/2\rfloor$ に置き換える。並べ替えは無料とする。$P$ を多重集合として $Q$ に一致させられるかを判定し、可能なら最小操作数と各要素の行き先を求める。$Q$ の値は変更しない。

例えば $P=(8,7,0), Q=(0,3,2)$ は 3 手。$8\to4\to2$ に 2 手、$7\to3$ に 1 手で、元の 0 はそのまま残す。$P=(4,5),Q=(2,3)$ は不可。どちらも 2 にはできるが、3 にはできない。

## API

- `halving_multiset_can_transform(P,Q)`：到達できるときだけ `true`。
- `halving_multiset_min_operations(P,Q)`：到達可能なら最小操作数、そうでなければ `nullopt`。
- `halving_multiset_plan(P,Q)`：最小操作数 `operations` と、入力順の対応 `by_source` を返す。`by_source[i] = {j,d}` は $P_i$ を $d$ 回半減して $Q_j$ にすることを表す。$j$ は 0 始まりで重複しない。同値の要素の対応は一意とは限らない。

引数は `span<const uint64_t>`。長さ不一致は不可。空列同士は 0 手。総操作数が `uint64_t` に収まらない場合は、操作数を返す 2 関数だけが `overflow_error` を投げる。1 要素の半減回数は最大 64。C++ の 64 ビット整数に対する 64 ビットシフトは未定義なので、復元では次のように繰り返し 2 で割ればよい。

~~~cpp
#include "daily/algorithm/HalvingMultisetTransform.hpp"
#include <cassert>
#include <cstdint>
#include <vector>
int main() {
    const std::vector<std::uint64_t> p{8,7,0}, q{0,3,2};
    auto w = eez::daily::halving_multiset_plan(p,q);
    assert(w && w->operations == 3);
    for (std::size_t i=0; i<p.size(); ++i) {
        auto [j,d] = w->by_source[i];
        auto v = p[i];
        while (d != 0) { v /= 2; --d; }
        assert(v == q[j]);
    }
}
~~~

## 必要十分条件と計算量

0 を根、正整数 $v$ の親を $\lfloor v/2\rfloor$ とする木を考える。$P_i$ は自分自身を含む祖先にだけ移れる。従って長さが等しく、各部分木の中で **入力の要素数が目標の要素数以上** であることが必要である。これは十分でもある。目標を値の降順（子孫から祖先）に処理すると、目標 $v$ の部分木では、それまでにその部分木内の目標の数だけ入力が使われている。まだ必要な入力が少なくとも 1 個残るので、その中の任意の 1 個を使える。

正整数を先頭の 1 を含む二進列とみなすと、部分木は同じ接頭辞を持つ列の連続区間になる。二進列を 64 桁に左詰めした値、桁数、元の位置の順に未使用入力を平衡木に保持し、目標の部分木の先頭を 1 回の二分探索で探す。0 はすべての要素を含む根として扱う。

$h(x)$ を二進表記の桁数（$h(0)=0$）とする。正の値を 1 回半減するたびに $h$ はちょうど 1 減る。従って可能な対応ならどれを選んでも、不要な $0\to0$ を除いた手数は $\sum_i h(P_i)-\sum_j h(Q_j)$ に等しく、最小である。長さ $N$ に対して時間 $O(N\log N)$、追加領域 $O(N)$。
