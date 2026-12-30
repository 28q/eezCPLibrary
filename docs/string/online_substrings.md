---
title: 末尾追加付き異なる部分文字列数とパターン検索（SAM）
documentation_of: ../../fast/string/OnlineSubstrings.hpp
---

バイト列を末尾から伸ばしながら、出現回数・異なる部分文字列数・同一内容の出現ペア数を取得する。固定文字列向けの接尾辞配列とは異なり、追加ごとに索引を再構築しない。削除・中間置換・復元はない。

## API

`eez::fast::OnlineSubstrings` の初期状態は空。位置は 0 始まりで、NUL や 0xff も通常のバイトとして使える。

| 操作 | 内容 |
| --- | --- |
| `append(unsigned char c)` | 末尾に 1 バイト追加 |
| `size()` | 現在の長さ |
| `distinct()` | 非空部分文字列の内容の種類数（`std::uint64_t`） |
| `equal_pairs()` | 同じ非空部分文字列を表す異なる出現位置の**順序なし**ペアの総数（`__uint128_t`）。重なりも数える |
| `find(std::string_view pattern)` | `Match{count,first}`。最初の開始位置は不在なら −1。空パターンは各境界に出現し `{n+1,0}` |
| `longest_common(std::string_view other) const` | 共通**部分文字列**を `Common{text,other,length}` で返す。最長の中で `other` 側の開始位置、次に現在の文字列側の位置が最小。非空の共通部分がなければ全て 0 |

`find` は内部の補助木を更新するため非 const。追加後の長さが `INT_MAX/4` を超える場合と、LCS の相手の長さが `INT_MAX` を超える場合は `std::length_error`。これは表現上の上限で、実用上はメモリが先に制約になる。

実際に現れるバイト種類数を σ（最大 256）とすると、追加は償却 $O(σ+\log n)$、成功する検索は償却 $$O(σ\lvert pattern\rvert+\log n)$$、LCS は $$O(σ\lvert other\rvert)$$、3 つの統計の取得は $$O(1)$$。空など探索不要な場合はさらに短い。補助木は splay なので単発操作の対数時間を保証しない。SAM の状態・遷移、補助木、反復処理の作業領域は合計 $$O(n)$$。

```cpp
#include "fast/string/OnlineSubstrings.hpp"
#include <cassert>
#include <string_view>

int main() {
    eez::fast::OnlineSubstrings text;
    for (unsigned char c : std::string_view("ababa")) text.append(c);
    const auto m = text.find("aba");
    assert(m.count == 2 && m.first == 0); // [0,3) と [2,5)
    assert(text.distinct() == 9 && text.equal_pairs() == 7);
    const auto p = text.longest_common("zzabab");
    assert(p.text == 0 && p.other == 2 && p.length == 4);
}
```

## 原理

接尾辞オートマトン（SAM）の状態は終了位置集合を共有する。状態 `v` の長さと接尾辞リンク先の長さの差を span とすると、その状態が表す異なる非空部分文字列は span 個。各状態の最初の終了位置から最初の開始位置を得る。LCS は相手を左から走査し、遷移がなければ接尾辞リンクをたどる。最長値を初めて更新した時点が相手側の最左で、その状態の最初の終了位置を使う。

追加により新しい終了位置を持つのは、新文字列の接尾辞、すなわち新しい状態から根へのパス上の状態。各状態の既存出現回数を `count` とすると、増えるペアは `span * count` 個。リンク・カット木でこの積和を読んだ後、そのパスの `count` に一括で 1 を足す。クローンは生成時点で元と同じ過去の終了位置を持つので回数と最初の終了位置を継承し、元の span を 2 状態へ分けるだけ。新しい種類はクローンからでなく新たな状態の span から増える。

長さ $n$ でのペア数は最大 $n(n-1)(n+1)/6$（単一バイト反復で等号）。5,000,000 バイトの反復では 20,833,333,333,332,500,000 となり 64 ビット符号なしでも足りない。

## 検証・計測

Library Checker の Number of Substrings 24 件、Longest Common Substring 28 件をローカルで照合。対象は最終時点の種類数・LCS のみ。途中の統計、検索、最左条件、バイナリ入力、重なりは独立な直接計算と照合した。オンライン提出ではない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 回の中央値。4 種類・各 1,200 バイトの文字列 3 本で、各追加後の種類数・ペア数・検索を処理すると約 10.2 ms、毎回独立に静的 SAM を再構築して検索も走査すると約 525 ms。一方、8 バイト×1,000 本の検索だけなら直接走査 0.31 ms、索引検索 0.84 ms（追加処理は別に 1.77 ms）。

50 万バイトの単一バイト反復・4 種類ランダム・256 種類ランダムでは追加が約 0.121 / 1.61 / 3.32 s、別計測した索引単体のピーク RSS は約 32 / 56 / 42 MiB。大規模ケースの検索は 50 サンプルを直接照合、最終統計は独立 SAM（単一バイトは閉形式）と照合した。最終時点だけなら同じランダム入力の静的 SAM が約 0.71 / 0.73 s で有利。
