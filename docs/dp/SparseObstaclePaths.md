---
title: 疎な通行禁止点を避ける格子経路数
documentation_of: ../../daily/dp/SparseObstaclePaths.hpp
---

## 問題

通行禁止点の座標に対して、
原点から終点まで、片方の座標だけを1増やす操作を繰り返し、禁止点を通らない経路数を求める。

## API

`sparse_obstacle_paths<Count>(goal, blocked, choose)`:
座標は `std::pair<std::uint64_t,std::uint64_t>`。禁止点一覧は値渡しで、原点と終点の間の閉長方形の外を無視し、重複点をまとめる。
終点の座標の和が型に収まらなければ、禁止点の検査より先に `std::overflow_error`。始点または終点が禁止ならコールバックを呼ばず `Count{}`（0）を返す。禁止されていない始点＝終点では `choose(0,0)` により空経路を1通りと数える。
`choose(n,k)` は $\binom nk$ を返す。型 `Count` はゼロ初期化・`-=`・乗算を備える。
余りも扱えるが、固定幅型の途中値のオーバーフローは検査しない。

## 計算量

入力禁止点数を $K$、範囲内の相異なる禁止点数を $B$、二項係数の計算時間を $C$ とする。
入力の走査は $O(K)$。残った重複込みの点数を $F$ とすると、整列に $F\ge2$ で $O(F\log F)$。DP は $O((B+1)^2(1+C))$、入力のコピーを除く補助空間は $O(B+1)$。
座標順に、自由経路からそれぞれの先行禁止点を最初に踏む経路を引く。
これを終点にも適用する。

## 使用例

~~~cpp
#include "daily/dp/SparseObstaclePaths.hpp"
#include <cassert>
int main() {
    const auto choose=[](std::uint64_t n,std::uint64_t k) {
        int r=1;
        for (std::uint64_t i=1;i<=k;++i) r=r*int(n+1-i)/int(i);
        return r;
    };
    assert(eez::daily::sparse_obstacle_paths<int>({2,2},{ {1,1} },choose)==2);
}
~~~

[AtCoder Educational DP Contest Y - Grid 2](https://atcoder.jp/contests/dp/tasks/dp_y) の公開例で確認した。
