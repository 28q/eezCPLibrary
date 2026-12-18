---
title: 異なる部分文字列の個数・辞書順順位
documentation_of: ../../daily/string/DistinctSubstringIndex.hpp
---

## 問題

固定列 $S$ の空でない連続部分列を、内容が同じものは 1 個と数えて辞書順に並べる。
総数と長さ別の個数、指定部分列の順位、指定順位の部分列を求める。

## API

名前空間は `eez::daily`。

- `DistinctSubstringIndex(s, descending=false)`：`string_view` または整数列の `span` を前処理する。`size()` は入力の長さ。`descending=true` は各要素の大小だけを逆にする。接頭辞なら短い列が先。
- `count()`：全長さの総数。`counts_by_length()[k]`：長さ $k$ の種類数。添字 $0$ の値は $0$。総数と長さ別の個数は `uint64_t`。空入力で総数0・長さ別 `[0]`。
- `rank(l,r)`：非空の $[l,r)$ の内容が辞書順で何番目かを0始まりで返す。空区間や範囲外は `std::out_of_range`。
- `kth(k)`：0始まりの順位 $k$ の内容を表す半開区間を 1 つ返す。範囲外は `nullopt`。最左の出現に限らない。

~~~cpp
#include "daily/string/DistinctSubstringIndex.hpp"
#include <cassert>
#include <string_view>
int main() {
    std::string_view s = "aba";
    const eez::daily::DistinctSubstringIndex index(s);
    assert(index.count() == 5 && index.rank(0, 3) == 2);
    auto [l, r] = *index.kth(3);
    assert(s.substr(l, r - l) == "b");
}
~~~

## 計算量

構築は時間 $O(N\log N)$、空間 $O(N+(N/64)\log(N/64+1))$。
総数は $O(1)$、長さ別の全種類数は $O(N)$、順位・選択は各 $O(\log N)$。

## 検証

[Library Checker: Number of Substrings](https://judge.yosupo.jp/problem/number_of_substrings) は総数のみを検証。順位・選択・長さ別個数は独立の全列挙と照合。
