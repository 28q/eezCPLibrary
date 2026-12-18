---
title: K 本以上の文字列に共通する最長部分文字列
documentation_of: ../../daily/string/MultiStringCommonSubstring.hpp
---

## 問題

$Q$ 本の文字列と整数 $K$ に対して、異なる入力 ID のうち少なくとも $K$ 本に現れる最長の連続部分列を求める。
同じ入力内の複数回の出現は、1 本と数える。同一内容でも異なる入力 ID は別々に数える。

## API

名前空間は `eez::daily`。

- `longest_shared_substring(words,k)`：$1\le k\le Q$ に対し、答えの一つを `{word,start,length}` で返す。
- `word` は元の文字列 ID。`start` はその文字列での開始位置。
- 非空の候補がないときは長さ $0$。空文字列や NUL を含むバイト列も可。
- 全文字列の長さと区切り文字数の合計は `INT_MAX` 未満とする。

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
時間 $O(T\log T)$、領域 $O(T+(T/64)\log(T/64+1))$。
接尾辞配列上の区間を左右に動かし、含まれる入力 ID が $K$ 個以上ある間、隣接 LCP の最小値を調べる。

## 検証

[Library Checker: Longest Common Substring](https://judge.yosupo.jp/problem/longest_common_substring) は 2 本のケース。
3 本以上、重複、空列、バイト列は独立の全列挙と照合。
