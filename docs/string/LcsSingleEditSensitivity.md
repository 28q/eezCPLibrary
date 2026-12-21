---
title: 一文字の挿入・削除・置換後の最長共通部分列長
documentation_of: ../../daily/string/LcsSingleEditSensitivity.hpp
---

## 問題

2つの固定バイト列 $A,B$ に対して、$A$ に指定した1文字の挿入・削除・置換をした場合の最長共通部分列長を求める。
各照会の変更は独立で、別の照会に持ち越さない。

## API

- `eez::daily::LcsSingleEditSensitivity(source,target)`：基準列を前処理する。`source_size()` は変更対象の長さ、`baseline()` は変更前のLCS長。
- `after_insert(i,ch)`：0始まりの位置 $i$ の手前に1バイトを挿入。列長の位置への挿入は末尾追加。
- `after_erase(i)`、`after_replace(i,ch)`：元の 0-indexed 位置 $i$（$0\le i<N$）を削除・置換する。$B$ に現れないバイトの挿入では基準値と等しく、そのバイトへの置換では削除と同じ結果。
- 区間ではなく部分列への一致。値は `uint32_t`。位置が範囲外なら `out_of_range`。表の大きさや長さが型の上限を超えると `length_error`。

~~~cpp
#include "daily/string/LcsSingleEditSensitivity.hpp"
#include <cassert>
int main() {
    const eez::daily::LcsSingleEditSensitivity index("ac","abc");
    assert(index.baseline()==2 && index.after_insert(1,'b')==3);
    assert(index.after_erase(1)==1 && index.after_replace(1,'b')==2);
}
~~~

## 計算量

編集位置の前後と、$B$ の分割位置の前後を別々に照合する。
挿入・置換した文字を使う場合は、$B$ の対応文字ごとに前後のLCSを足す。使わない場合は、その文字を飛ばす。

長さ $N,M$、$B$ の異なるバイト数 $D$ に対して両方が非空なら前処理時間 $O(NM)$、ピーク領域も同じ。$N=0$ では $M$ に対して線形。
保存領域 $O((N+1)(D+1))$、各照会 $O(1)$。$B$ が空なら DP 表を作らず、構築・領域とも定数で、正しい位置への照会はすべて $0$。
