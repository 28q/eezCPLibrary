---
title: 任意の三要素が三角形を作るよう、他要素の値をコピーする回数を最小化する
documentation_of: ../../daily/algorithm/UniversalTriangleCopies.hpp
---

正整数列で、各操作では一位置へ別の位置の現在値をコピーできる。相異なる任意の三位置の値が非退化三角形を作ることを要求する。 最少回数で達成するコピー先とコピー元の元添字を返す。

## API

`universal_triangle_copies(values)`。正の32ビット値。長さ2以下は操作なし。

~~~cpp
#include "daily/algorithm/UniversalTriangleCopies.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,10,10}; assert(universal_triangle_copies(a).size()==1);
}
~~~

## 正当性と計算量

変更しない値の中で小さい二値の和が最大値より大きければよい。同じ件数・同じ最大位置で、値順に連続する最大寄りの要素を取ると小さい二値は下がらない。したがって最長の実現可能窓を二ポインタで求める。残りを窓の最大値にコピーすれば、正値なので全体の三角不等式も保てる。

時間 $O(N\log N)$、空間 $O(N)$。
