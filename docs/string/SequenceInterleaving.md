---
title: 2列の順序保存マージと目標列一致の個数・最小切替回数
documentation_of: ../../daily/string/SequenceInterleaving.hpp
---

## 問題

2つの元の列と目標列に対して、各元の列の順序を保ったまま全要素を混ぜて目標列を作る方法の個数と、元の列を切り替える最小回数を求める。

## API

- `sequence_interleaving(a,b,target,reconstruct=true)`：各列は `size()` と添字アクセスを持ち、要素を `==` で比較する。
- `embeddings` は各位置をどちらの元の列から取るかの方法数。同じ値でも選ぶ元の列が違えば別の方法。個数が `UINT64_MAX` を超えると `embeddings=UINT64_MAX`、`overflow=true`。ちょうど上限の個数は `overflow=false`。
- `min_switches` は隣接位置で元の列が変わった回数の最小値。目標長が元の2列の長さの和と異なるか、要素順を保って構成できなければ `nullopt`（方法数も0）。すべて空なら1通り、切り替え0回。
- `source` は最小回数の構成例。 `source[j]=0` は第1列、1は第2列から順に取る。 `reconstruct=false` や構成不能時は空列を返す。最小切り替え回数が同じ構成の選び方は未規定。

~~~cpp
#include "daily/string/SequenceInterleaving.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    const auto r=eez::daily::sequence_interleaving("aa"sv,"aa"sv,"aaaa"sv);
    assert(r.embeddings==6 && r.min_switches==1 && r.source.size()==4);
}
~~~

## 計算量

元の列長を $N,M$ とする。両方が非空の場合、時間 $O(NM)$、領域は復元なしで $O(\min(N,M))$、復元ありで $O(NM)$。片方だけが空なら長い側に対して線形時間で、復元なしの領域は定数、復元ありは線形。両方空なら時間・領域とも定数。

元の2列から使った長さと、最後に使った元の列を状態にして、取り方の個数と最小の切り替え回数を集計する。
