---
title: 長さ指定の辞書順最小・最大部分列
documentation_of: ../../daily/string/LexicographicSubsequence.hpp
---

## 問題

大小比較できる列に対して、要素の順番を保ってちょうど $k$ 個を選ぶ。
得られる部分列が辞書順で最小になる位置列を求める。
値列が等しいときは位置列が辞書順で最小のものを選ぶ。

## API

名前空間は `eez::daily`。

- `lexicographic_subsequence_indices(s,k,less={})`：列全体から最適な位置を `std::optional<std::vector<std::size_t>>` で返す。
- `LexicographicSubsequenceIndex(s,less={})` の `choose(l,r,k)`：前処理した固定列の $[l,r)$ から選び、元の列での位置を `std::optional<std::vector<int>>` で返す。多数の区間に対して使える。
- `std::greater<>{}` を渡すと辞書順最大を選ぶ。`less` は狭義弱順序、位置は 0 始まり。個数不足や無効な区間は `std::nullopt`。$k=0$ は、区間が正しい場合に限り長さ0の位置列。

~~~cpp
#include "daily/string/LexicographicSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<int> s{3, 1, 2, 1, 4};
    assert((lexicographic_subsequence_indices(s, 2) == std::vector<std::size_t>{1, 3}));
    const LexicographicSubsequenceIndex index(s);
    assert((index.choose(2, 5, 2) == std::vector<int>{3, 4}));
}
~~~

## 計算量

- 単発：単調スタックで時間 $O(N)$、出力を含む空間 $O(k)$。
- 区間索引：区間最小を前処理し、構築時間・領域 $O(N+(N/64)\log(N/64+1))$、1 回の選択に $O(k)$。その件数が $0$ の場合は定数時間。
