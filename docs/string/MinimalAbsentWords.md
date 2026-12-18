---
title: 極小欠如語の列挙
documentation_of: ../../daily/string/MinimalAbsentWords.hpp
---

## 問題
バイト列 \(S\) とアルファベット \(\Sigma\) が与えられる。\(S\) の連続部分列として現れず、任意の真の連続部分列は現れる非空の語を、\(\Sigma\) 上ですべて求める。

長さが 2 以上なら、先頭または末尾を 1 バイト削った列の出現を確かめればよい。接尾辞オートマトンで、各状態と接尾辞リンク先の右拡張の差を列挙する。

## API
- `minimal_absent_words(S, alphabet)`: 各語を一度、順序未規定で返す。アルファベット中の重複は無視する。
- `for_each_minimal_absent_word(S, alphabet, emit)`: 同じ列挙をコールバックへ渡す。コールバック実行中に入力を変更しない。
- 要素 `{begin,prefix_length,last}` は `S.substr(begin,prefix_length)` の後ろにバイト `last` を付けた語を表す。長さ 1 の語は `begin=prefix_length=0`。
- \(S\) の全バイトが \(\Sigma\) に含まれなければ `std::invalid_argument`。\(|S|\le (\mathrm{INT\_MAX}-1)/2\)。

## 計算量
\(N=|S|\)、\(A\) をアルファベットの入力長、\(\sigma=|\Sigma|\)、結果数を \(Z\) とする。
時間 \(O(A+1+N(1+\sigma)+Z)\)、出力以外の領域 \(O(N+1)\)。コールバック自体の時間は含まない。

[Crochemore et al., Automata and forbidden words](https://www-igm.univ-mlv.fr/~mac/REC/9806-MF.html)

~~~cpp
#include "daily/string/MinimalAbsentWords.hpp"
#include <cassert>
#include <set>
#include <string>

int main() {
    const std::string text="aba";
    std::set<std::string> words;
    for(const auto [i,len,c]:eez::daily::minimal_absent_words(text,"abc"))
        words.insert(text.substr(i,len)+static_cast<char>(c));
    const std::set<std::string> expected={"aa","bab","bb","c"};
    assert(words==expected);
}
~~~
