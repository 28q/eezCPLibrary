---
title: 共通部分列を作る添字の選び方の数え上げ
documentation_of: ../../daily/string/CommonSubsequenceEmbeddings.hpp
---

## 問題

2列 $A,B$ に対して、等しい値列になる部分列の添字の組を数える。
同じ値列でも、どちらかの添字集合が異なれば別の組とする。
全体に加え、$B$ の指定位置を最後に選ぶ組の数も求める。

## API

- `eez::daily::common_subsequence_embedding_counts(a,b,mod,eq=std::equal_to<>{})`：添字で参照できる2列、非零の `uint64_t` の法と一致判定を渡す。法が0なら `invalid_argument`。法は素数でなくてよく、1なら全結果が0になる。
- 返値の `total` は空列どうしの1組を含む。`ending_at[j]` は右列の位置 $j$ で終わる空でない組の数。どちらか一方の列が空なら空どうしの1組だけが残り、`ending_at` は長さ $$\lvert B\rvert$$ のゼロ配列になる。
- `fold_common_subsequence_embeddings(n,m,zero,empty,add,extend)`：重み付き版。`add` は単位元 `zero` の可換モノイド、`empty` は空の組の寄与。
- 各 `extend(x,i,j)` は、末尾に組 $(i,j)$ を足したときの寄与。重み付き版は元の列を受け取らないので、記号の一致条件を含む許可・禁止は `extend` 側で判定する。加法と零元を保つ写像を渡す。例えば許可する組には `x * w(i,j)`、禁止する組には `zero`。積は可換でなくてよい。

~~~cpp
#include "daily/string/CommonSubsequenceEmbeddings.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto count = eez::daily::common_subsequence_embedding_counts(
        std::vector<int>{1, 1}, std::vector<int>{1, 1}, 1000000007);
    assert(count.total == 6 && count.ending_at[0] == 2 && count.ending_at[1] == 3);
}
~~~

## 計算量

左列を一行ずつ走査する。右列の各位置について、前の行までにその位置で終わる組を集計しておく。
現在の行では、それより左で終わる組と空の組だけに末尾を足せる。

両列が非空なら時間 $O(NM)$、領域 $O(M)$。左列だけが空なら右列の初期化・集計に $O(M)$ 時間、右列が空なら定数時間・領域。一致判定や加算・拡張の1回の費用は一定とする。

## 検証問題

- [AtCoder ABC130 E: Common Subsequence](https://atcoder.jp/contests/abc130/tasks/abc130_e)
