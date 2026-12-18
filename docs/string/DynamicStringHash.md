---
title: 1文字更新と双方向区間ハッシュ
documentation_of: ../../daily/string/DynamicStringHash.hpp
---

## 問題

バイト列を1文字ずつ更新しながら、区間の等しさ、回文性、2区間の共通接頭辞長を多項式ハッシュで推定する。

## API

- `eez::daily::DynamicStringHash(s,bases)`：2種類の固定素数法で前処理する。基数の指定は省略可能。 `get(i)`・`set(i,byte)` は0始まり。
- `query(l,r)`：半開区間の `forward` と `reverse` のハッシュ。それぞれ長さと2つの剰余を含む。
- `probably_equal(l,r,a,b)`、`probably_palindrome(l,r)`、`probable_lcp(l,r,a,b)`：ハッシュ一致を用いた照会。
- 衝突の可能性がある。異なる索引のハッシュを直接比較する場合は両方の基数を一致させる。暗号用途や厳密照合には使わない。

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

長さ $N$ に対し、構築時間・空間 $O(N+1)$。取得 $O(1)$。更新と区間ハッシュは $O(\log(N+1)+1)$、共通接頭辞長は $O((\log(N+1)+1)^2)$。
