---
title: 点代入・非可換区間積・境界探索（ビットセグメント木）
documentation_of: ../../fast/data-structure/BitSegmentTree.hpp
---

## 問題

**入力**：長さ $N$ の列、結合的な演算 $\circ$ と単位元 $e$。
各操作では位置と新しい値、または半開区間 $[l,r)$ が与えられる。

**求めるもの**：点代入を反映した $a_l\circ a_{l+1}\circ\cdots\circ a_{r-1}$。
たとえば一次関数の列を左から順に適用した結果を、途中の関数を書き換えながら求める。
可換性は不要。条件が初めて破れる境界も探せる。

## API

- `BitSegmentTree<S, Op, Identity> t(a)`：`std::vector<S>` から初期化。整数 $n$ を渡すと単位元で満たす。$0\le N\le 2^{29}$。範囲外の長さは `std::length_error`、添字と区間は呼び出し側が保証。
- `set(i,x)` で位置 $i$ を代入。 `get(i)` で現在値、`prod(l,r)` で左から右への積、`all_prod()` で全積。`prod(l,l)` と空列の全積は $e$。
- `max_right(l,pred)` / `min_left(r,pred)`：積が条件を満たす最大の右端／最小の左端。左端または右端を固定して範囲を延ばすと真から偽へ一度だけ切り替わる条件を渡す。純粋な述語で `pred(Identity()) == true` が必要。
- $S$ は値としてコピー・代入できればよく、デフォルト構築は不要。遅延伝播や範囲代入は非対応。C++20、AVX不要。

~~~cpp
#include "fast/data-structure/BitSegmentTree.hpp"
#include <cassert>
#include <string>
std::string join(const std::string& a,const std::string& b){return a+b;}
std::string unit(){return "";}
int main(){
    eez::fast::BitSegmentTree<std::string,join,unit> t({"a","bc","d"});
    t.set(1,"x");
    assert(t.prod(0,3)=="axd");
    assert(t.max_right(0,[](const std::string& s){return s.size()<=2;})==2);
}
~~~

## 原理と計算量

通常の二分木を配列に置く。区間積は $l$ と $r-1$ の最上位の異なるビットで左右に分割する。
前半は左から、後半は右から、それぞれ担当区間の長さの立っているビットだけを昇順に使う。
後半では既に求めた積の左に次のノードを置くため、順序を保つ。
整列した二冪長区間は保存済みのノードを直接読む。
境界探索は端点から順に区間を消費し、最初に失敗したノードだけ下降する。
演算・値コピーが定数時間なら構築・領域 $O(N)$、点代入・区間積・探索 $O(\log N)$、点取得・全積 $O(1)$。 $N\le1$ の構築・操作は定数時間。
$N>0$ では高さの基準を $P=2^{\lceil\log_2 N\rceil}$ として、ノードの格納領域は $2P\cdot\mathrm{sizeof}(S)$ バイト。

## 検証とベンチマーク

Library Checker の [Point Set Range Composite](https://judge.yosupo.jp/problem/point_set_range_composite) を 16 件、固定版の入力・答えのハッシュと公式 checker でローカル照合。
これは関数の点代入と非可換な区間積の投影で、境界探索は独立検証。
空列・二冪の前後、順序つき文字列とアフィン関数、両方向の探索を直接走査と照合した。

[AtCoder Library](https://atcoder.github.io/ac-library/production/document_en/segtree.html) と同じ型・演算・操作列で比較した。
AMD EPYC 9V74、GCC 14.2、C++20、`-O3 -DNDEBUG -march=native`、1コア固定。$Q=400{,}000$、5シードの中央値。構築後の操作のみ、入出力なし。単位は ms。各照会の答えを全件照合した。

| $N$ | 代入率 | 区間 | アフィン ACL / 本実装 | 最小値 ACL / 本実装 |
|---|---:|---|---:|---:|
| 4,093 | 0% | 一様ランダム端点 | 32.40 / 15.23 | 28.94 / 8.85 |
| 200,000 | 10% | 一様ランダム端点 | 63.10 / 38.93 | 38.95 / 11.42 |
| 200,000 | 50% | 一様ランダム端点 | 65.45 / 54.35 | 29.53 / 11.59 |
| 200,000 | 95% | 一様ランダム端点 | 68.41 / 65.11 | 14.19 / 12.03 |
| 200,000 | 10% | 幅 1–32（末尾で切り詰め） | 26.38 / 19.21 | 12.71 / 8.09 |
| 200,000 | 10% | 接頭辞 | 45.13 / 25.65 | 28.33 / 8.38 |
| 200,000 | 10% | 二冪整列（末尾で切り詰め） | 14.92 / 7.99 | 8.30 / 3.27 |
| 2,000,000 | 50% | 一様ランダム端点 | 125.15 / 128.50 | 41.28 / 22.67 |

$N=200{,}000$ の広区間・代入率10%でアフィンの構築は ACL 1.72 ms、本実装 1.98 ms、ノード領域は両者 4 MiB。
$N=2{,}000{,}000$ では 12.46 / 12.34 ms、ノード領域は両者32 MiB。大きい列で更新の多いアフィンでは速くならなかった。
最小値の専用版は [Int32MinTree](https://28q.github.io/eezCPLibrary/fast/data-structure/Int32MinTree.hpp.html) を参照。

### 再現

ACL はコミット `864245a00b00dd008d1abfdc239618fdb7d139da`。
リポジトリルートで、`/path/to/ac-library` をこの版の ACL のルートに置き換える。

~~~sh
g++ -std=c++20 -O3 -DNDEBUG -march=native -I/path/to/ac-library \
    benchmarks/point_segment_trees.cpp -o /tmp/eez-segment-bench
bash benchmarks/point_segment_trees.sh /tmp/eez-segment-bench 4
~~~

末尾の `4` は固定する CPU 番号（省略可）。出力は
`N,Q,代入率%,分布,seed` の後に、ACLアフィン・本実装アフィン・ACL最小値・本実装最小値・Int32MinTreeの順で構築秒数と操作秒数。
探索と最小値の連続書き換えの行はアフィン対象外（0）。実行順をシードごとに巡回する。
