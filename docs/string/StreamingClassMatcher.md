---
title: バイト集合パターンの逐次照合
documentation_of: ../../daily/string/StreamingClassMatcher.hpp
---

## 問題

パターンの各位置について許されるバイト集合と、不一致数の上限 $K$ が与えられる。本文を1バイトずつ受け取り、現在位置で終わる連続部分列がパターンに一致するかを求める。集合に含まれないバイトを1不一致と数え、挿入・削除は行わない。

## API

- `StreamingClassMatcher(pattern, k=0)`：各位置の集合を `span<const Class>`（`Class = std::bitset<256>`）で指定する。
  集合に含むバイトがなければ必ずその位置で1不一致。`length()` はパターン長、`limit()` はパターン長で上限を切った許容数を返す。
- `push(byte)`：1バイトを追加し、末尾で終わる長さ $M$ の照合結果を返す。同じインスタンスに続けて追加すれば、入力の分割位置をまたぐ一致も検出する。
- `mismatches()`：現在の末尾での実際の不一致数（上限以内の場合だけ取得可能）。本文が短いか上限を超える場合は `nullopt`。空パターンはすべての境界で0。
- `reset()`：本文の状態を空に戻す。パターンは変わらない。

~~~cpp
#include "daily/string/StreamingClassMatcher.hpp"
#include <cassert>
int main() {
    using M = eez::daily::StreamingClassMatcher;
    M::Class p[2];
    p[0].set('a').set('b');
    p[1].set('0').set('1');
    M matcher(p);
    assert(!matcher.push('b'));
    assert(matcher.push('1') && matcher.mismatches()==0);
}
~~~

## 計算量

パターン長を $M$、$W=\lceil M/64\rceil$、$E=\min(K,M)$ とする（空パターンは定数時間）。
構築時間 $O(256M+(E+1)W)$、領域 $O((256+E)W)$ ワード。
各バイトの追加とリセットは $O((E+1)W)$、不一致数の照会は $O(E+1)$。

許容集合をバイト別のマスクに変換し、許す不一致数ごとに Shift-And の状態を多倍長ビット列で更新する。
