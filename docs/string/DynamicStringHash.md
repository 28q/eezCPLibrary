---
title: 1文字更新と双方向区間ハッシュ
documentation_of: ../../daily/string/DynamicStringHash.hpp
---

## 問題

1バイトずつ更新される固定長の列に対して、区間の双方向ハッシュを求め、等しさ・回文性・共通接頭辞長を推定する。

## API

- `eez::daily::DynamicStringHash(s,bases)`：法 $10^9+7$ と $10^9+9$ で前処理する。基数を指定する場合、各法 $p$ に対して $2\le b\le p-2$ が必要で、違反には `invalid_argument`。
- `get(i)`・`set(i,byte)` の添字は0始まりで、値は `unsigned char`。`size()` はバイト長。
- `query(l,r)`：半開区間の `forward` と `reverse` のハッシュ。それぞれ長さと2つの剰余を含む。
- `probably_equal(l,r,a,b)` と `probably_palindrome(l,r)`：半開区間どうしの一致、または回文性を推定する。長さが異なれば一致しない。
- `probable_lcp(l,r,a,b)`：2つの半開区間の共通接頭辞の長さを推定する。結果は短い区間の長さ以下で、いずれかが空なら0。不正な区間・添字には `out_of_range`。
- 基数は既定でも固定値で、敵対的入力に対する誤り確率は保証しない。ハッシュが異なれば不一致は確実だが、同じ場合は衝突しうる。異なる索引のハッシュを直接比較する場合は両方の基数を一致させる。暗号用途や厳密照合には使わない。

~~~cpp
#include "daily/string/DynamicStringHash.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicStringHash index("abac");
    assert(index.probably_palindrome(0, 3));
    index.set(3, 'b');
    assert(index.probable_lcp(0, 2, 2, 4) == 2);
}
~~~

## 計算量

長さ $N$ に対し、構築時間・空間 $O(N)$（空列は定数）。取得 $O(1)$。
更新・区間ハッシュ・等しさ・回文性の照会は $N\ge2$ で $O(\log N)$、$N\le1$ では定数時間。共通接頭辞長は、短い側の長さ $M$ に対し $M\ge2$ なら $O(\log M\log N)$、$M=1$ なら区間ハッシュの比較1回、$M=0$ なら定数時間。
