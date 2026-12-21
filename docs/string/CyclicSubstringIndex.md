---
title: 巡回シフトの辞書順と周期列での照合
documentation_of: ../../daily/string/CyclicSubstringIndex.hpp
---

## 問題

円環に置かれたバイト列 $S$ とパターン $P$ に対して、全開始位置の1周の回転列を辞書順に並べ、円環を繰り返し読んだ列が $P$ で始まる位置を求める。

## API

- `eez::daily::CyclicSubstringIndex(s)`：円環を前処理する。バイトの大小は符号なしで扱う。
- `rotation_order()`：開始位置を1周の辞書順で並べた参照。等しい回転は開始位置の昇順。
- `compare_rotations(i,j)`：2つの回転の比較結果 $-1,0,1$。範囲外の開始位置には `out_of_range`。
- `interval(p)`：一致する回転の辞書順の半開区間。 `occurrences(p)`：同じ範囲を開始位置の参照で返す。空円環に開始位置はなく、空パターンは全開始位置に一致する。見つからない場合、空区間の位置は保証しない。

~~~cpp
#include "daily/string/CyclicSubstringIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::CyclicSubstringIndex index("abab");
    const auto hits = index.occurrences("bababab");
    assert(hits.size() == 2 && hits[0] == 1 && hits[1] == 3);
    assert(index.compare_rotations(0, 2) == 0);
}
~~~

## 計算量

円環長 $N$ に対し、構築時間は $O(N\log N)$、構築後の空間は $O(N)$。 $N\le1$ の場合は定数時間。
回転順の参照と回転の比較は $O(1)$。$N\ge2$ で空でないパターン長 $M$ の区間照会は $O(M+\min(M,N)\log N)$。
空パターンでも二分探索のため $O(\log N)$ かかる。空円環の照会は定数時間。$N=1$ の照会は高々パターン長に対して線形（空パターンなら定数時間）。
