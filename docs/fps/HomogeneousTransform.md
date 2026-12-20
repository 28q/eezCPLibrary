---
title: 二項形式の線形変換・一次分数変換の反復
documentation_of: ../../daily/fps/HomogeneousTransform.hpp
---

## 問題

多項式に一次分数式を代入し、分母を払った係数を一括で求める。
同じ変換を非常に多く繰り返した結果も、小さな行列の累乗で求められる。

## API

- `HomogeneousTransform h{a,b,c,d}` に対し `h(f)` は、長さ N+1 の f を
  $\sum_{i=0}^N f_i (aX+b)^i(cX+d)^{N-i}$ に変換する。
  末尾の 0 も次数に数える。分母の定数項が 0 の場合や特異行列にも対応する。空列は空列を返す。
- `h.pow(k)(f)` は非負の 64 bit 整数 k 回の反復。`(h*g)(f)` は `g(h(f))` と同じ。
- c が非零なら $u=a/c$ で平行移動すると残りは $(b-ud)/(cX+d)$。
  係数のスケール、反転、平行移動でもう一度多項式に戻す。

## 計算量

変換は $O(N\log N)$ 時間、$O(N)$ 領域。反復回数に対して追加で $O(\log(k+2))$ 時間。
畳み込みの全長 $2N+1$ は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/HomogeneousTransform.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    HomogeneousTransform h{1,1,1,-1};
    Series f{1,0,1};
    assert(h(f)==Series({2,0,2}));
    assert(h.pow(2)(f)==f*4);
}
~~~
