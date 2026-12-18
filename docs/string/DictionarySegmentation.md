---
title: 辞書語への区切り方の最小語数・個数・復元
documentation_of: ../../daily/string/DictionarySegmentation.hpp
---

## 問題

辞書とテキストに対して、各接頭辞を辞書語で区切る方法の個数・最小語数・最小語数を達成する区切り方を求める。

## API

- `eez::daily::DictionarySegmentation<>(words)`：小文字英字の辞書。全バイトを使う場合は `ByteDictionarySegmentation`。辞書は `span<const string_view>` で渡す。空語は `invalid_argument`。同じ語の登録は1語として数え、復元に最初のIDを使う。
- `analyze(text,mod=1000000007)`：長さ $N+1$ の `min_words` と `ways` を返し、添字は接頭辞の長さ。`ways` は最小語数に限らない全区切り方の個数を正の法 `mod` で割った剰余。法0は `invalid_argument`。
- 結果の `decomposition(prefix)`：最小語数を達成する `{word,begin,end}` の列。 `word` は入力辞書の0始まりID。区間は0始まりの半開区間。不可能なら `nullopt`、空接頭辞なら空列、長さが $N$ を超えると `out_of_range`。
- 分割可能性は `min_words[prefix] != unreachable` で判定する。`ways[prefix]==0` でも分割可能な場合がある。長さ0の最小語数は0、個数は $1\bmod\mathrm{mod}$。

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

構築は辞書の総長 $D$、オートマトンの状態数 $S$、文字種数 $\Sigma$ に対して時間 $O(D+S\Sigma)$、空間 $O(D+S\Sigma)$。
テキスト長 $N>0$ に対して解析時間 $O(N+E)$、追加空間 $O(N)$。$E$ は内部で列挙する一致イベント数で、結果の個数では重複語を数えないが、時間には重複IDの分も含まれる。
復元は返す語数に比例する。空のテキストの解析や空接頭辞の復元は定数時間。
