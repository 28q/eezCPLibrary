---
title: Stern–Brocot 木の圧縮パス
documentation_of: ../../daily/math/SternBrocotPath.hpp
---

正の有理数に対して、Stern–Brocot 木の根 $1/1$ からのパスを連長圧縮し、逆変換・共通祖先・子孫範囲を求める。

## API

- `stern_brocot_encode(a,b)`：正の分数を `{right,count}` の列へ変換する。既約でない分数も許す。
- `stern_brocot_decode(path)`：既約分数に戻す。`stern_brocot_bounds(path)`：部分木の開区間の両端。$0$ は $0/1$、無限大は $1/0$。
- `stern_brocot_common_prefix(a,b)`：最小共通祖先へのパス。`stern_brocot_ancestor_path(path,depth)`：根を深さ0とする指定深さの祖先。存在しなければ `std::nullopt`。
- 分子・分母・連続移動数は符号なし64ビット。復元値が収まらない場合は例外。

## 計算量

正の分数の符号化は $O(\log(1+\min(a,b)))$ 回の除算。パスを受け取る処理は入力された圧縮列の長さに対して線形。

~~~cpp
#include "daily/math/SternBrocotPath.hpp"
#include <cassert>
int main() {
    auto p=eez::daily::stern_brocot_encode(5,3);
    const auto a=eez::daily::stern_brocot_decode(p);
    assert(a.numerator==5 && a.denominator==3);
}
~~~
