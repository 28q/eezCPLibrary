---
title: 接頭辞トライ（多重集合・順位）
documentation_of: ../../daily/string/PrefixTrie.hpp
---

## 問題

列の多重集合に追加・削除がある。
指定列の出現数、指定の接頭辞をもつ列の個数、辞書順での順位や列を求める。

## API

名前空間は `eez::daily`。`PrefixTrie<T, Less>` の既定の要素型は `char`。

- `insert(word)` / `erase(word)`：1 個追加・削除する。erase は存在しなければ `false`。同じ列も別々に数える。
- `size()` / `count(word)` / `count_prefix(prefix)`：総数、完全一致の個数、接頭辞が一致する個数。
- `longest_prefix_length(text)`：登録列のうち text の接頭辞であるものの最長長。該当なしは `nullopt`。
- `order_of_key(word)`：word より辞書順で小さい登録列の個数。`kth(k)`：0 始まりで k 番目の列を `vector<T>` で返す。範囲外は `nullopt`。
- 空列も登録できる。空接頭辞での `count_prefix` は総数。要素の同値は `Less` で両方向とも偽のとき。入力には `std::string_view` や `std::vector` を使える。削除対象は添字アクセスも必要。総数は `size_t` に収まること。

~~~cpp
#include "daily/string/PrefixTrie.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    eez::daily::PrefixTrie trie;
    trie.insert("ab"sv);
    trie.insert("a"sv);
    trie.insert("ab"sv);
    assert(trie.count_prefix("a"sv) == 3 && trie.count("ab"sv) == 2);
    assert(trie.order_of_key("ab"sv) == 1 && trie.kth(0)->size() == 1);
    assert(trie.longest_prefix_length("abc"sv) == 2 && trie.erase("ab"sv));
}
~~~

## 計算量

列長を $L$、一ノードの最大分岐数を $\sigma$ とする。
追加・削除・個数・最長一致は $O(L\log(\sigma+1))$（追加は償却）。
順位・選択は訪れたノードの分岐も走査し、最悪 $O(L\sigma)$。
空間は同時に保持したトライの最大ノード数に比例する。削除したノードは再利用する。
