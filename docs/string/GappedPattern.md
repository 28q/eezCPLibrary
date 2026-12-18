---
title: 文字ブロックを指定範囲の間隔でつなぐ照合
documentation_of: ../../daily/string/GappedPattern.hpp
---

## 問題

固定した文字列ブロックの並びと、隣り合うブロック間に置ける文字数の上下限に対して、テキスト内で全ブロックを順に照合できる終端と、その配置の一例を求める。

## API

- `eez::daily::GappedPattern<>(blocks,gaps)`：小文字英字版。任意バイトなら `ByteGappedPattern`。空でないブロックを $K\ge1$ 個と、ちょうど $K-1$ 個の `Gap{min,max}` を渡す。各間隔は非負の閉区間。ブロック不足、空ブロック、個数不一致、逆転した間隔は `std::invalid_argument`。
- `analyze(text)`：最後のブロックの半開区間右端を、重複なしの昇順で `ends` に返す。最も早く終わる配置1つを `earliest_ending` に、ブロック順の半開区間の列で返す。一致がなければ `ends` は空、`earliest_ending` は `std::nullopt`。
- 間隔は、前ブロックの半開区間の右端と次の左端との差。ブロックの外側には制約を課さない。小文字英字版ではブロック・テキストともに英小文字以外を含めると `std::invalid_argument`。

~~~cpp
#include "daily/string/GappedPattern.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view p[]{"ab", "cd"};
    const eez::daily::GappedPattern<>::Gap gap[] = { {1, 2} };
    const eez::daily::GappedPattern matcher(p, gap);
    const auto a = matcher.analyze("abxcdabcd");
    assert(a.ends.size() == 1 && a.ends[0] == 5);
}
~~~

## 計算量

ブロック総長 $D$、文字種数 $\Sigma$、オートマトン状態数 $S$ に対して構築時間 $O(D+S\Sigma)$、保持領域 $O(S\Sigma+K)$。
テキスト長 $N$、一致イベント総数 $E$（同じ文字列が別のブロックにある場合は別々に数える）、ブロック数 $K$ に対して、1照会の時間 $O(N+E+K)$、追加空間 $O(E+K)$。
