---
title: Cartesian木の形が等しい連続部分列の照合
documentation_of: ../../daily/string/CartesianTreeMatching.hpp
---

## 問題

本文列とパターン列に対して、パターンと同じ形のCartesian木を持つ連続部分列の開始位置を求める。
各区間で比較器による最小の要素を根にし、同値なら最も左の位置を根にする。

## API

- `eez::daily::cartesian_tree_occurrences(text,pattern,cmp=std::less<>{})`：添字と長さで参照できる列から、一致する0始まりの位置を昇順で返す。空パターンは全境界に一致する。
- `CartesianTreeMatcher<Token,Compare>(pattern,cmp)`：ストリーム版。`push(token)` で1要素追加し、その直後の境界でパターン長の一致が終わる場合に真を返す。空パターンでは追加前の境界0も一致する。
- `reset()` は本文だけを消去する。`processed()` は処理済み要素数、`pattern_size()` はパターン長。
- 比較器は厳密弱順序。値そのものやすべての位置対の大小関係ではなく、再帰的な最小位置の構造だけを比較する。

~~~cpp
#include "daily/string/CartesianTreeMatching.hpp"
#include <cassert>
int main() {
    const std::vector<int> t{7,3,5,1,4},p{2,1,4};
    const auto hit=eez::daily::cartesian_tree_occurrences(t,p);
    assert((hit==std::vector<std::size_t>{0,2}));
}
~~~

## 計算量

各位置から、左にある直近の「自分より大きくない」要素までの距離を使う。
比較対象の窓の外にある先行要素は存在しないものとして、KMPの接頭辞長を更新する。

本文長 $N$、パターン長 $M$ に対して時間 $O(N+M)$、出力以外の領域 $O(M)$。
ストリームの追加1回は償却 $O(1)$。比較・要素のコピー1回は定数時間とする。

参考：[Park らの Cartesian Tree Matching and Indexing](https://doi.org/10.4230/LIPIcs.CPM.2019.16)。
