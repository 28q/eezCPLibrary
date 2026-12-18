---
title: 辞書語への区切り方の最小語数・個数・復元
documentation_of: ../../daily/string/DictionarySegmentation.hpp
---

## 問題

辞書とテキストに対して、各接頭辞を辞書語の連結として表せるか判定し、最小語数、その区切り方、可能な区切り方の総数を求める。

## API

- `eez::daily::DictionarySegmentation<>(words)`：小文字英字の辞書。全バイトを使う場合は `ByteDictionarySegmentation`。辞書は `span<const string_view>` で渡し、空語は許さない。重複語には最初のIDを使う。
- `analyze(text,mod=1000000007)`：各接頭辞の `min_words` と法 `mod>0` での `ways` を返す。不可能な接頭辞の最小語数は `unreachable`。
- 結果の `decomposition(prefix)`：最小語数を達成する `{word,begin,end}` の列。 `word` は入力辞書の0始まりID。区間は半開。不可能なら `nullopt`。

~~~cpp
#include "daily/string/DictionarySegmentation.hpp"
#include <cassert>
#include <string_view>
int main() {
    const std::string_view words[]{"a", "aa", "aa"};
    const eez::daily::DictionarySegmentation dict(words);
    const auto r = dict.analyze("aaa", 100);
    assert(r.min_words[3] == 2 && r.ways[3] == 3);
    assert(r.decomposition(3)->size() == 2);
}
~~~

## 計算量

構築は辞書の総長 $D$、オートマトンの状態数 $S$、文字種数 $\Sigma$ に対して時間 $O(D+S\Sigma)$、空間 $O(D+S\Sigma+1)$。
テキスト長 $N$、重複IDも含む全一致数 $E$ に対して照会時間 $O(N+E+1)$、追加空間 $O(N+1)$。復元は使う語数に比例する。
