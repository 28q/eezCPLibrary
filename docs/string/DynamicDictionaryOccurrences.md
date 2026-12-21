---
title: 未登録語を追加・削除できる辞書の部分文字列照合
documentation_of: ../../daily/string/DynamicDictionaryOccurrences.hpp
---

## 問題

辞書への語の追加・削除と、テキストに現れる現在の全辞書語の出現総数を求める照会を処理する。追加する語は前もって固定しなくてよい。

## API

- `eez::daily::DynamicDictionaryOccurrences<>`：小文字英字版。任意バイトなら `ByteDynamicDictionaryOccurrences`。
- `insert(word)`：空でない語を1個追加する。 `erase(word)`：同一の語を1個除き、存在した場合だけ真を返す。未登録語の削除は、空語・登録できないバイトの語でも `false`。
- `count(text)`：重なりを許して全出現を数え、登録の重複は倍率として扱う。真の答えが `uint64_t` を超えると `std::overflow_error`。英小文字版では登録する語・照会本文のどちらも英小文字以外を含めると `std::invalid_argument`。空語の登録も同じ例外。
- `compact()`：現在の多重集合からコピー数も含めて構造を再構築し、削除済みの履歴を捨てる。現在の出現総数は変わらない。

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

前回の `compact()` で再登録された現在語と、それ以降の追加・成功した削除を合わせたイベント数を $H$ とする。各語は、その区間で $O(\log(H+1)+1)$ 回のオートマトン構築に参加する。
文字種数を $\Sigma$ として、累積の構築時間はイベントの総文字数 $L$ に対して $O(\Sigma(L+H)(1+\log(H+1)))$。
長さ $N$ のテキスト照会時間は $O((N+1)(1+\log(H+1)))$。
