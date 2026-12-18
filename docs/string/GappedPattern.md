---
title: 文字ブロックを指定範囲の間隔でつなぐ照合
documentation_of: ../../daily/string/GappedPattern.hpp
---

## 問題

固定した文字列ブロックの並びと、隣り合うブロック間に置ける文字数の上下限に対して、テキスト内で全ブロックを順に照合できる終端と、その配置の一例を求める。

## API

- `eez::daily::GappedPattern<>(blocks,gaps)`：小文字英字版。任意バイトなら `ByteGappedPattern`。空でないブロックを1個以上渡し、各 `Gap{min,max}` は閉区間。
- `analyze(text)`：最後のブロックの半開区間右端を、重複なしの昇順で `ends` に返す。構成できれば最も早く終わる配置1つを `earliest_ending` に返す。
- 間隔は、前ブロックの半開区間の右端と次の左端との差。ブロックの外側には制約を課さない。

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

ブロック総長 $D$、文字種数 $\Sigma$、オートマトン状態数 $S$ に対して構築 $O(D+S\Sigma)$。
テキスト長 $N$、一致イベント総数 $E$（同じ文字列が別のブロックにある場合は別々に数える）、ブロック数 $K$ に対して、1照会の時間 $O(N+E+K)$、追加空間 $O(E+K)$。
