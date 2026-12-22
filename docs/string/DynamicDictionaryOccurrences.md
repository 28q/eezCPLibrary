---
title: 未登録語を追加・削除できる辞書の部分文字列照合
documentation_of: ../../daily/string/DynamicDictionaryOccurrences.hpp
---

## 問題

辞書への語の追加・削除と、テキストに現れる現在の全辞書語の出現総数を求める照会を処理する。追加する語は前もって固定しなくてよい。

## API

- `eez::daily::DynamicDictionaryOccurrences<>`：小文字英字版。任意バイトなら `ByteDynamicDictionaryOccurrences`。
- `insert(word)`：空でない語を1個追加する。 `erase(word)`：同一の語を1個除き、存在した場合だけ真を返す。
- `count(text)`：重なりを許して全出現を数え、登録の重複は倍率として扱う。真の答えが `uint64_t` を超えると例外。
- `compact()`：現在の多重集合から構造を再構築し、削除済みの履歴を捨てる。

~~~cpp
#include "daily/string/DynamicDictionaryOccurrences.hpp"
#include <cassert>
int main() {
    eez::daily::DynamicDictionaryOccurrences dictionary;
    dictionary.insert("aba");
    dictionary.insert("ba");
    assert(dictionary.count("ababa") == 4);
    assert(dictionary.erase("ba") && dictionary.count("ababa") == 2);
}
~~~

## 計算量

圧縮後の追加・削除イベント数の合計を $H$ とする。$H\ge2$ なら、各語はその区間で $O(\log H)$ 回のオートマトン構築に参加する。
文字種数を $\Sigma$、イベントの総文字数を $L$ とすると、$H\ge2$ で累積の構築時間は $O(\Sigma(L+H)\log H)$。1イベントなら1つだけ構築し、構築時間は $O(\Sigma L)$。
$H\ge2$ で長さ $N>0$ のテキスト照会は $O(N\log H)$、空テキストでも保存した枠を調べるため $O(\log H)$。$H\le1$ なら非空テキストで $O(N)$、空なら定数時間。
