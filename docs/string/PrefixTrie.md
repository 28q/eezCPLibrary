---
title: 接頭辞トライ（多重集合・順位）
documentation_of: ../../daily/string/PrefixTrie.hpp
---

## 問題

列の多重集合と列を1個ずつ追加・削除する操作に対して、完全一致・接頭辞一致の個数および辞書順の順位と列を求める。

## API

名前空間は `eez::daily`。`PrefixTrie<T, Less>` の既定の要素型は `char`。

- `insert(word)` / `erase(word)`：1 個追加・削除する。`insert` の戻り値はなし。`erase` は削除できたときに `true`、該当なしなら `false`。同じ列も別々に数える。
- `size()` / `count(word)` / `count_prefix(prefix)`：総数、完全一致の個数、接頭辞が一致する個数。
- `longest_prefix_length(text)`：登録列のうち text の接頭辞であるものの最長長。該当なしは `std::nullopt`。空列が登録済みで他に一致しなければ、値0を返す。
- `order_of_key(word)`：word より辞書順で小さい登録列の個数。`kth(k)`：0 始まりで k 番目の列を `vector<T>` で返す。範囲外は `std::nullopt`。比較関数で同値の別表記は区別せず、`kth` は保持された辺ラベルを返す。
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

列長を $L$、操作前後における一ノードの最大分岐数を $\sigma$ とする。
非空列の追加・削除・個数・最長一致は、$\sigma\ge2$ で $O(L\log\sigma)$、$\sigma\le1$ で $O(L)$（追加・削除は償却）。空列の操作は定数時間。根しかないトライへの**照会・削除**は定数時間だが、非空列の追加は列全体を読む。`erase` の経路記録は作業領域 $O(L)$。
順位・選択は訪れたノードの分岐も走査し、訪問長 $L>0$・分岐数 $\sigma>0$ なら最悪 $O(L\sigma)$。順位の $L$ は照会列長、選択の $L$ は結果の列長。
空間は同時に保持したトライの最大ノード数に比例する。削除したノードは再利用する。
