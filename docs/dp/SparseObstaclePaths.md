---
title: 疎な通行禁止点を避ける格子経路数
documentation_of: ../../daily/dp/SparseObstaclePaths.hpp
---

## 問題

通行禁止点の座標に対して、
原点から終点まで右・下に進み、禁止点を通らない経路数を求める。

## API

`sparse_obstacle_paths<Count>(goal, blocked, choose)`:
座標は非負の uint64_t。対象長方形の外にある禁止点を無視し、重複点を一つにまとめる。
始点または終点が禁止ならゼロを返し、禁止点のない空経路は一通りと数える。
座標和が型に収まらなければ std::overflow_error。
choose(n,k) は \\(\binom nk\\) を返し、Count はゼロ初期化・減算・乗算を備える。
余りも扱えるが、固定幅型の途中値のオーバーフローは検査しない。

## 計算量

入力禁止点数を \\(K\\)、範囲内の相異なる禁止点数を \\(B\\)、二項係数の計算時間を \\(C\\) とする。
時間は \\(O(K\log K+(B+1)^2(1+C))\\)、入力のコピーを除く補助空間は \\(O(B+1)\\)。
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
