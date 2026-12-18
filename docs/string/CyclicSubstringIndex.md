---
title: 巡回シフトの辞書順と周期列での照合
documentation_of: ../../daily/string/CyclicSubstringIndex.hpp
---

## 問題

固定バイト列 $S$ を円環上に置く。すべての開始位置から1周ぶんを読んだ列を辞書順に並べ、照会パターンをその位置から何周でも読める開始位置を求める。

## API

- `eez::daily::CyclicSubstringIndex(s)`：円環を前処理する。バイトの大小は符号なしで扱う。
- `rotation_order()`：開始位置を1周の辞書順で並べた参照。等しい回転は開始位置の昇順。
- `compare_rotations(i,j)`：2つの回転の比較結果 $-1,0,1$。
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

円環長 $N$ に対して構築時間 $O(N\log(N+1)+1)$、構築後の空間 $O(N+1)$。
パターン長 $M$ の照会は時間 $O(M+\min(M,N)\log(N+1)+1)$。
