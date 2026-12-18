---
title: 辞書順最小の文字列インターリーブ
documentation_of: ../../daily/string/LexicographicShuffle.hpp
---

## 問題
\(K\) 本のバイト列が与えられる。各列の内部順序を保ったまま全バイトを混ぜて得られる列のうち、辞書順最小のものを求める。

残りの列を、すべてのバイトより大きい終端記号つきで比較する。たとえば `B` と `BA` では `BA` を先に取ると `BAB` になる。2 列の場合の貪欲規則は、多列の最適解でも先頭を取る 2 列だけを再配置する交換法で使える。

## API
- `lexicographic_shuffle(words, trace=false)`: `text` に最小の列を返す。符号なしバイト順で比較する。空列は無視する。
- `trace=true` なら `source[i]` に出力の第 \(i\) バイトの入力番号を格納する。同じ残りの列なら小さい入力番号を優先する（トレース全体の辞書順最小性は保証しない）。
- 総バイト数と非空列数の和は \(\mathrm{INT\_MAX}-256\) 以下。

## 計算量
総バイト数を \(N\) として、時間 \(O(K+N\log(N+1))\)、追加領域 \(O(N\log(N+1))\)。後者には共有の接尾辞索引を含む。

[HackerRank – Morgan and a String（2列版）](https://www.hackerrank.com/challenges/morgan-and-a-string/problem)

~~~cpp
#include "daily/string/LexicographicShuffle.hpp"
#include <array>
#include <cassert>

int main() {
    const std::array<std::string_view,3> words{"B","BA","C"};
    const auto result=eez::daily::lexicographic_shuffle(words,true);
    assert(result.text=="BABC");
    assert(result.source[0]==1);
}
~~~
