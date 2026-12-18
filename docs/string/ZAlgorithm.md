---
title: 各位置と接頭辞の最長一致（Z アルゴリズム）
documentation_of: ../../daily/string/ZAlgorithm.hpp
---

## 問題

列 $S$ に対して、各位置 $i$ から始まる接尾辞と、列全体の最長共通接頭辞の長さを求める。

## API

名前空間は `eez::daily`。

- `z_algorithm(s)`：`z[i]` に $S$ と $S[i:]$ の最長共通接頭辞長を返す。`z[0]` は $|S|$。空列なら空の結果を返す。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。

~~~cpp
#include "daily/string/ZAlgorithm.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    auto z = eez::daily::z_algorithm("ababa"sv);
    assert(z[0] == 5 && z[1] == 0 && z[2] == 3);
}
~~~

## 計算量

時間・出力込み空間 $O(|S|)$。すでに見つけた最も右まで届く一致区間を使い、既知の部分の比較を省く。

## 検証

[Library Checker: Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm)
