---
title: 接頭辞関数と KMP 文字列検索
documentation_of: ../../daily/string/PrefixFunction.hpp
---

## 問題

列の各接頭辞に対して、接頭部と接尾部が一致する最長の長さを自身を除いて求める。また、本文とパターンに対して一致する開始位置をすべて求める。

## API

名前空間は `eez::daily`。

- `prefix_function(s)`：`pi[i]` は、長さ $i+1$ の接頭辞に対する答え。自身は除き、該当しなければ $0$。空列には空の結果を返す。
- `kmp_occurrences(text, pattern)`：0始まりの開始位置を昇順に返す。重なる出現も含む。空パターンは $0$ から $$\lvert T\rvert$$ までの全境界に出現し、本文も空なら `{0}`。空でないパターンが本文より長ければ空の結果を返す。
- 入力は `size()` と添字アクセスを備え、比較には `==` を用いる（例：`std::string_view`、`std::vector<int>`）。本文とパターンの型は異なってもよいが、パターン要素どうしと、本文要素・パターン要素を等値比較できること。返す長さ・添字は `size_t`。

~~~cpp
#include "daily/string/PrefixFunction.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace eez::daily;
    using namespace std::literals;
    assert(prefix_function("ababa"sv).back() == 3);
    auto positions = kmp_occurrences("ababa"sv, "aba"sv);
    assert(positions.size() == 2 && positions[0] == 0 && positions[1] == 2);
}
~~~

## 計算量

- 接頭辞関数：非空なら時間・出力込み空間 $$O(\lvert S\rvert)$$、空なら定数時間・空間。
- 検索：$$1\le \lvert P\rvert\le \lvert T\rvert$$ で時間 $$O(\lvert T\rvert+\lvert P\rvert)$$、出力を除く領域 $$O(\lvert P\rvert)$$。$$\lvert P\rvert>\lvert T\rvert$$ では定数時間。空パターンは $$\lvert T\rvert+1$$ 個の境界を返すのに $$O(\lvert T\rvert)$$ 時間（本文も空なら定数時間）。

不一致時は、すでに得た接頭辞関数をたどって一致済みの長さを短くする。
