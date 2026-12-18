---
title: ストリーム末尾に一致する部分文字列の編集距離
documentation_of: ../../daily/string/StreamingSubstringEditDistance.hpp
---

## 問題

固定パターンと逐次入力されるバイト列に対して、入力の現在位置で終わる連続部分列との最小編集距離を求める。空の部分列も候補とし、挿入・削除・置換は各1回と数える。

## API

- `StreamingSubstringEditDistance(pattern, mode)`：既定の `StreamingEditMode::any_suffix` では入力の連続した接尾辞（空も含む）を自由に選ぶ。`entire_prefix` は入力済みの全体と比較する。
- `push(byte)`：1バイト追加後の距離を返す。`distance()`：現在の距離を `std::size_t` で返す。入力前はパターン長。空パターンなら `any_suffix` は常に $0$、`entire_prefix` は入力済みバイト数。
- `reset()`：本文の状態を空に戻す。パターンは変わらない。
- バイト単位で比較する。照合の開始位置や編集手順は返さない。`entire_prefix` では処理数が `SIZE_MAX` に達した後の追加が `std::length_error`。

~~~cpp
#include "daily/string/StreamingSubstringEditDistance.hpp"
#include <cassert>
int main() {
    eez::daily::StreamingSubstringEditDistance d("abc");
    for (unsigned char c : std::string_view("xxxab")) d.push(c);
    assert(d.distance()==1);
    assert(d.push('c')==0);
}
~~~

## 計算量

パターン長を $M$、異なるバイトの種類数を $A$、$W=\lceil M/64\rceil$ とする。
構築時間 $O(1+M+(A+1)W)$、領域 $O(1+(A+1)W)$ ワード（バイト表は固定長）。1バイト追加とリセットは $O(1+W)$。距離の参照と空パターンの操作は $O(1)$。

Myers のビットベクトル法で DP の隣接差分を保持する。入力のどこからでも照合を始める場合は、空パターンと入力済み全体を比較する境界値を常に0とする。
