---
title: K 本以上の文字列に共通する最長部分文字列
documentation_of: ../../daily/string/MultiStringCommonSubstring.hpp
---

## 問題

$Q$ 本の文字列と整数 $K$ に対して、異なる入力 ID のうち少なくとも $K$ 本に現れる最長の連続部分列を求める。
同じ入力内の複数回の出現は、1 本と数える。同一内容でも異なる入力 ID は別々に数える。

## API

名前空間は `eez::daily`。

- `longest_shared_substring(words,k)`：$1\le k\le Q$ に対し、答えの一つを `{word,start,length}` で返す。$k$ がこの範囲外なら `std::out_of_range`。
- `word` と `start` はそれぞれ元の文字列IDとその中での開始位置（どちらも0始まり）。`length` はバイト数。
- 非空の候補がないときは `{0,0,0}`。$k=1$ では最長の入力文字列を返し、同じ長さなら入力順の最初。空文字列や NUL を含むバイト列も可。
- 全文字列の長さと区切り文字数の合計は `INT_MAX` 未満、文字列数は `INT_MAX-256` 以下。超過は `std::length_error`。

~~~cpp
#include "daily/string/MultiStringCommonSubstring.hpp"
#include <cassert>
#include <string_view>
#include <vector>
int main() {
    using namespace std::literals;
    const std::vector words{"ababc"sv, "zzabx"sv, "xabyy"sv};
    const auto [id, start, length] = eez::daily::longest_shared_substring(words, 3);
    assert(length == 2 && words[id].substr(start, length) == "ab");
}
~~~

## 計算量

区切りを含めた合計長を $T$ とする。
時間 $O(T\log T)$、領域 $O(T+(T/64)\log(T/64+1))$。$k=1$ や非空の入力が $k$ 本未満の場合は、文字列数に線形の検査だけで、接尾辞配列を作らない。
接尾辞配列上の区間を左右に動かし、含まれる入力 ID が $K$ 個以上ある間、隣接 LCP の最小値を調べる。

## 検証

[Library Checker: Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) は 2 本のケース。
3 本以上、重複、空列、バイト列は独立の全列挙と照合。
