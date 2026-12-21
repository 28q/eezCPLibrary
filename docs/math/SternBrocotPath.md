---
title: Stern–Brocot 木の圧縮パス
documentation_of: ../../daily/math/SternBrocotPath.hpp
---

正の有理数に対して、Stern–Brocot 木の根 $1/1$ からのパスを連長圧縮し、逆変換・共通祖先・子孫範囲を求める。

## API

- `stern_brocot_encode(a,b)`：正の分数を `{right,count}` の列へ変換する。既約でない分数も許す。分子・分母が0なら `std::invalid_argument`。分数1のパスは空。
- `stern_brocot_decode(path)`：既約分数に戻す。`stern_brocot_bounds(path)`：部分木の開区間の両端（下端・上端の順）。対象ノード自身はその内側に含まれる。$0$ は $0/1$、無限大は $1/0$。
- `stern_brocot_common_prefix(a,b)`：最小共通祖先へのパス。`stern_brocot_ancestor_path(path,depth)`：圧縮後の組数でなく元の1歩ずつを数え、根を深さ0とする指定深さの祖先。存在しなければ `std::nullopt`。
- 分子・分母・連続移動数は符号なし64ビット。パスを渡すときは連続移動数が正で、隣の組の方向が交互であること（違反は `std::invalid_argument`）。`decode` と `bounds` は復元する分子・分母が収まらなければ `std::overflow_error`。共通接頭辞と祖先の切り出しは座標を復元せず、パスだけを返す。

## 計算量

正の分数の符号化は $U=\min(a,b)>1$ で $O(\log U)$ 回の除算。片方が1なら定数回。パスを受け取る処理は入力された圧縮列の長さに対して線形。

~~~cpp
#include "daily/math/SternBrocotPath.hpp"
#include <cassert>
int main() {
    auto p=eez::daily::stern_brocot_encode(5,3);
    const auto a=eez::daily::stern_brocot_decode(p);
    assert(a.numerator==5 && a.denominator==3);
}
~~~
