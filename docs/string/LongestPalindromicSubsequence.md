---
title: 最長回文部分列と添字の復元
documentation_of: ../../daily/string/LongestPalindromicSubsequence.hpp
---

## 問題

列 $S$ から、順序を変えずに要素を選び、前後を逆に読んでも同じになる列の最大長と一例を求める。
選んだ位置は連続でなくてよい。

## API

- `eez::daily::longest_palindromic_subsequence(s,traceback=true)`：結果の `length` は最大長、`positions` は採用した0始まり添字を昇順に並べたもの。
- `traceback=false` なら長さだけを計算し、`positions` は空。`size()`、添字アクセス、要素の等値比較が可能な列を渡す。空列では `length=0` かつ `positions` は空。
- 最大長の解が複数あるとき、辞書順最小などの選択は保証しない。連続する最長回文が必要なら `Manacher` を使う。

~~~cpp
#include "daily/string/LongestPalindromicSubsequence.hpp"
#include <cassert>
#include <string_view>
int main() {
    const auto p = eez::daily::longest_palindromic_subsequence(std::string_view("bbbab"));
    assert(p.length == 4 && p.positions.size() == 4);
}
~~~

## 計算量

長さ $N$ に対して時間 $O(N^2)$。追加空間は復元ありで $O(N^2)$、復元なしで $O(N)$。復元用の $N^2$ 要素がベクトルの最大要素数を超えると `std::length_error`。
