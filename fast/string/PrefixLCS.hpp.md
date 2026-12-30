---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/prefix_lcs.cpp
    title: tests/prefix_lcs.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
    title: verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/PrefixLCS.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/PrefixLCS.hpp
  bundledCode: "#line 2 \"fast/string/PrefixLCS.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/PrefixLCS.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Prefix vs substring LCS for arbitrary match predicates. A chain is\n\
    // strictly increasing in both coordinates. The column universe is fixed.\nclass\
    \ PrefixLCS {\n    using Word = std::uint64_t;\n    struct Plane {\n        int\
    \ zero = 0;\n        std::vector<Word> bits;\n        std::vector<int> before;\n\
    \        int ones(int p) const {\n            return before[p/64]+std::popcount(bits[p/64]&((Word(1)<<(p%64))-1));\n\
    \        }\n    };\n    struct Row {\n        int tail = 0;\n        std::vector<Word>\
    \ swaps;\n        std::vector<Plane> index;\n\n        void build(std::vector<int>\
    \ a) {\n            const int n = int(a.size());\n            std::vector<int>\
    \ tmp(n);\n            int h = std::bit_width(unsigned(n));\n            index.resize(h);\n\
    \            for (auto& plane : index) {\n                const int mask = 1 <<\
    \ --h;\n                auto& bits = plane.bits;\n                bits.assign(n/64+1,0);\n\
    \                for (int i = 0; i < n; ++i) {\n                    if (a[i]&mask)\
    \ bits[i/64] |= Word(1)<<(i%64);\n                    else ++plane.zero;\n   \
    \             }\n                auto& before = plane.before;\n              \
    \  before.resize(bits.size());\n                for (std::size_t i = 1; i < bits.size();\
    \ ++i)\n                    before[i] = before[i-1]+std::popcount(bits[i-1]);\n\
    \                int lo = 0, hi = plane.zero;\n                for (int x : a)\
    \ tmp[(x&mask) ? hi++ : lo++] = x;\n                tmp.swap(a);\n           \
    \ }\n        }\n\n        int less(int a,int b,int upper) const {\n          \
    \  int h = int(index.size()), ans = 0;\n            for (const auto& plane : index)\
    \ {\n                const int x = plane.ones(a), y = plane.ones(b);\n       \
    \         if ((upper>>--h)&1) {\n                    ans += (b-y)-(a-x);\n   \
    \                 a = plane.zero+x;\n                    b = plane.zero+y;\n \
    \               } else {\n                    a -= x;\n                    b -=\
    \ y;\n                }\n            }\n            return ans;\n        }\n \
    \   };\n    std::vector<int> frontier_;\n    std::deque<Row> history_;\n\n   \
    \ void check(int i,int l,int r) const {\n        if (i < 0 || i > rows() || l\
    \ < 0 || l > r || r > columns())\n            throw std::out_of_range(\"prefix\
    \ or column interval\");\n    }\n    template<class Predicate>\n    static std::optional<int>\
    \ lower(int a,int b,Predicate reaches) {\n        if (!reaches(b)) return std::nullopt;\n\
    \        while (a < b) {\n            int mid = a+(b-a)/2;\n            if (reaches(mid))\
    \ b = mid;\n            else a = mid+1;\n        }\n        return a;\n    }\n\
    \npublic:\n    explicit PrefixLCS(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative column count\");\n        frontier_.resize(n);\n        for (int i =\
    \ 0; i < n; ++i) frontier_[i] = i+1;\n    }\n    int rows() const { return int(history_.size());\
    \ }\n    int columns() const { return int(frontier_.size()); }\n\n    // For an\
    \ interval starting at l, an incoming vertical label <= l\n    // means the column\
    \ gains one. A horizontal label <= l means the\n    // row gains zero. Matching\
    \ swaps; on mismatch use AND and OR.\n    template<class Match>\n    void append(Match&&\
    \ match) {\n        if (rows() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    too many rows\");\n        Row row;\n        row.swaps.assign(columns()/64+1,0);\n\
    \        auto next = frontier_;\n        for (int j = 0; j < columns(); ++j) {\n\
    \            if (bool(match(j)) || row.tail > next[j]) {\n                row.swaps[j/64]\
    \ |= Word(1)<<(j%64);\n                std::swap(row.tail,next[j]);\n        \
    \    }\n        }\n        row.build(next);\n        history_.push_back(std::move(row));\n\
    \        frontier_.swap(next);\n    }\n    void pop() {\n        if (!rows())\
    \ throw std::out_of_range(\"empty history\");\n        Row& row = history_.back();\n\
    \        for (int j = columns(); j-- > 0;)\n            if ((row.swaps[j/64]>>(j%64))&1)\
    \ std::swap(row.tail,frontier_[j]);\n        history_.pop_back();\n    }\n\n \
    \   // Rows [0,i), columns [l,r).\n    int query(int i,int l,int r) const {\n\
    \        check(i,l,r);\n        return !i || l == r ? 0 : history_[i-1].less(l,r,l+1);\n\
    \    }\n    std::optional<int> first_row(int l,int r,int length) const {\n   \
    \     check(0,l,r);\n        if (length < 0) throw std::invalid_argument(\"negative\
    \ length\");\n        return lower(0,rows(),[&](int i) { return query(i,l,r) >=\
    \ length; });\n    }\n    std::optional<int> first_end(int i,int l,int length)\
    \ const {\n        check(i,l,l);\n        if (length < 0) throw std::invalid_argument(\"\
    negative length\");\n        return lower(l,columns(),[&](int r) { return query(i,l,r)\
    \ >= length; });\n    }\n    std::vector<std::pair<int,int>> witness(int i,int\
    \ l,int r) const {\n        std::vector<std::pair<int,int>> out(query(i,l,r));\n\
    \        for (int k = int(out.size()); k > 0; --k) {\n            // Minimize\
    \ both upper endpoints while keeping length k.\n            // Every optimal chain\
    \ now ends at their common corner.\n            i = *lower(0,i,[&](int x) { return\
    \ query(x,l,r) >= k; });\n            r = *lower(l,r,[&](int y) { return query(i,l,y)\
    \ >= k; });\n            out[k-1] = {i-1,r-1};\n            --i;\n           \
    \ --r;\n        }\n        return out;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/PrefixLCS.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/string/PrefixLCS.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// Prefix vs substring LCS for arbitrary match predicates. A chain is\n// strictly\
    \ increasing in both coordinates. The column universe is fixed.\nclass PrefixLCS\
    \ {\n    using Word = std::uint64_t;\n    struct Plane {\n        int zero = 0;\n\
    \        std::vector<Word> bits;\n        std::vector<int> before;\n        int\
    \ ones(int p) const {\n            return before[p/64]+std::popcount(bits[p/64]&((Word(1)<<(p%64))-1));\n\
    \        }\n    };\n    struct Row {\n        int tail = 0;\n        std::vector<Word>\
    \ swaps;\n        std::vector<Plane> index;\n\n        void build(std::vector<int>\
    \ a) {\n            const int n = int(a.size());\n            std::vector<int>\
    \ tmp(n);\n            int h = std::bit_width(unsigned(n));\n            index.resize(h);\n\
    \            for (auto& plane : index) {\n                const int mask = 1 <<\
    \ --h;\n                auto& bits = plane.bits;\n                bits.assign(n/64+1,0);\n\
    \                for (int i = 0; i < n; ++i) {\n                    if (a[i]&mask)\
    \ bits[i/64] |= Word(1)<<(i%64);\n                    else ++plane.zero;\n   \
    \             }\n                auto& before = plane.before;\n              \
    \  before.resize(bits.size());\n                for (std::size_t i = 1; i < bits.size();\
    \ ++i)\n                    before[i] = before[i-1]+std::popcount(bits[i-1]);\n\
    \                int lo = 0, hi = plane.zero;\n                for (int x : a)\
    \ tmp[(x&mask) ? hi++ : lo++] = x;\n                tmp.swap(a);\n           \
    \ }\n        }\n\n        int less(int a,int b,int upper) const {\n          \
    \  int h = int(index.size()), ans = 0;\n            for (const auto& plane : index)\
    \ {\n                const int x = plane.ones(a), y = plane.ones(b);\n       \
    \         if ((upper>>--h)&1) {\n                    ans += (b-y)-(a-x);\n   \
    \                 a = plane.zero+x;\n                    b = plane.zero+y;\n \
    \               } else {\n                    a -= x;\n                    b -=\
    \ y;\n                }\n            }\n            return ans;\n        }\n \
    \   };\n    std::vector<int> frontier_;\n    std::deque<Row> history_;\n\n   \
    \ void check(int i,int l,int r) const {\n        if (i < 0 || i > rows() || l\
    \ < 0 || l > r || r > columns())\n            throw std::out_of_range(\"prefix\
    \ or column interval\");\n    }\n    template<class Predicate>\n    static std::optional<int>\
    \ lower(int a,int b,Predicate reaches) {\n        if (!reaches(b)) return std::nullopt;\n\
    \        while (a < b) {\n            int mid = a+(b-a)/2;\n            if (reaches(mid))\
    \ b = mid;\n            else a = mid+1;\n        }\n        return a;\n    }\n\
    \npublic:\n    explicit PrefixLCS(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative column count\");\n        frontier_.resize(n);\n        for (int i =\
    \ 0; i < n; ++i) frontier_[i] = i+1;\n    }\n    int rows() const { return int(history_.size());\
    \ }\n    int columns() const { return int(frontier_.size()); }\n\n    // For an\
    \ interval starting at l, an incoming vertical label <= l\n    // means the column\
    \ gains one. A horizontal label <= l means the\n    // row gains zero. Matching\
    \ swaps; on mismatch use AND and OR.\n    template<class Match>\n    void append(Match&&\
    \ match) {\n        if (rows() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    too many rows\");\n        Row row;\n        row.swaps.assign(columns()/64+1,0);\n\
    \        auto next = frontier_;\n        for (int j = 0; j < columns(); ++j) {\n\
    \            if (bool(match(j)) || row.tail > next[j]) {\n                row.swaps[j/64]\
    \ |= Word(1)<<(j%64);\n                std::swap(row.tail,next[j]);\n        \
    \    }\n        }\n        row.build(next);\n        history_.push_back(std::move(row));\n\
    \        frontier_.swap(next);\n    }\n    void pop() {\n        if (!rows())\
    \ throw std::out_of_range(\"empty history\");\n        Row& row = history_.back();\n\
    \        for (int j = columns(); j-- > 0;)\n            if ((row.swaps[j/64]>>(j%64))&1)\
    \ std::swap(row.tail,frontier_[j]);\n        history_.pop_back();\n    }\n\n \
    \   // Rows [0,i), columns [l,r).\n    int query(int i,int l,int r) const {\n\
    \        check(i,l,r);\n        return !i || l == r ? 0 : history_[i-1].less(l,r,l+1);\n\
    \    }\n    std::optional<int> first_row(int l,int r,int length) const {\n   \
    \     check(0,l,r);\n        if (length < 0) throw std::invalid_argument(\"negative\
    \ length\");\n        return lower(0,rows(),[&](int i) { return query(i,l,r) >=\
    \ length; });\n    }\n    std::optional<int> first_end(int i,int l,int length)\
    \ const {\n        check(i,l,l);\n        if (length < 0) throw std::invalid_argument(\"\
    negative length\");\n        return lower(l,columns(),[&](int r) { return query(i,l,r)\
    \ >= length; });\n    }\n    std::vector<std::pair<int,int>> witness(int i,int\
    \ l,int r) const {\n        std::vector<std::pair<int,int>> out(query(i,l,r));\n\
    \        for (int k = int(out.size()); k > 0; --k) {\n            // Minimize\
    \ both upper endpoints while keeping length k.\n            // Every optimal chain\
    \ now ends at their common corner.\n            i = *lower(0,i,[&](int x) { return\
    \ query(x,l,r) >= k; });\n            r = *lower(l,r,[&](int y) { return query(i,l,y)\
    \ >= k; });\n            out[k-1] = {i-1,r-1};\n            --i;\n           \
    \ --r;\n        }\n        return out;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/string/PrefixLCS.hpp
  requiredBy:
  - tests/prefix_lcs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-string/yosupo-prefix-substring-lcs.test.cpp
documentation_of: fast/string/PrefixLCS.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u3068\u90E8\u5206\u6587\u5B57\u5217\u306E LCS\uFF08\u672B\
  \u5C3E\u8FFD\u52A0\u30FB\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\uFF09"
---

列の宇宙を固定し、行を末尾から追加・削除する。
任意の現在の行接頭辞と列の部分区間について、両座標が厳密に増加する
一致セルの最大個数を求める。通常の文字列LCSに限らず、
行と列の一致条件を述語で指定できる。
行の任意位置の編集や、列の変更、行の接頭辞でない区間には対応しない。

## API

`#include "fast/string/PrefixLCS.hpp"`、型は `eez::fast::PrefixLCS`。

- `PrefixLCS(int n)`: 列数 `n >= 0` を固定。初期状態の行は0。
  `rows()` と `columns()` は現在の行数と固定列数。
- `append(match)`: 新たな1行。 `match(j)` を `j=0,...,n-1` の順に
  1回ずつ呼び、真なら一致とする。述語は保存しない。
  `pop()` は末尾1行を取り消す。この後に別の行を足してよい。
- `query(i,l,r)`: 行 `[0,i)` と列 `[l,r)` の長さ。
  空の接頭辞や列区間では0。
- `first_row(l,r,length)`: 固定した列区間で指定長以上になる最小の
  行接頭辞長。 `first_end(i,l,length)`: 固定した行接頭辞・列左端で
  指定長以上になる最小の半開区間右端。到達不能なら `std::nullopt`。
  指定長0はそれぞれ0と `l`。
- `witness(i,l,r)`: 長さ最大の一致セル列を、0始まりの
  `(row,column)` のペアで返す。長さ0なら空。

不正な接頭辞・区間または空履歴の `pop` は `std::out_of_range`。
負の列数・指定長は `std::invalid_argument`、
行数が `INT_MAX` のときの追加は `std::length_error`。
これは型上の上限で、実用上は保存する行数と列数の積に注意。

```cpp
#include "fast/string/PrefixLCS.hpp"
#include <cassert>
#include <string>

int main() {
    const std::string pattern = "cab";
    eez::fast::PrefixLCS q(int(pattern.size()));
    for (char x : std::string("ab")) q.append([&](int j){return x == pattern[j];});
    assert(q.query(2,0,3) == 2 && q.query(1,0,3) == 1);
    assert(q.first_end(2,1,2) == 3);
    assert(q.witness(2,1,3).size() == 2);
    q.pop();
    q.append([&](int j){return pattern[j] == 'c';});
    assert(q.query(2,0,3) == 1);
}
```

## 仕組み

ある列左端 `l` を固定した通常の LCS 表で、セル上辺に
「列を1つ伸ばして長さが1増えたか」`V`、左辺には
「行を1つ伸ばしても長さが増えなかったか」`H` を対応させる。
一致セルでは対角から1伸ばすので、新しい `(V,H)` は `(H,V)`。
不一致なら上と左の最大を取るため `(V AND H, V OR H)` になる。

全ての `l` を一度に扱うため、真になる条件を `label <= l` で表す。
各列の初期ラベルは列番号+1、各行の左から入るラベルは0。
問い合わせ左端より前の列ではラベルが列番号+1以下なので、
閾値 `l` ではそこまでの水平値を真に保ち、区間の初期条件に合う。
一致はラベル交換、不一致の AND/OR はラベルの最大/最小。
その行で交換した位置と最後の水平ラベルを保存すると、
`pop` で交換を右から逆に行い直前の縦ラベルを復元できる。

行の処理後、列区間内で `label <= l` の列を数えると、
その行接頭辞に対する列方向の増分和、すなわち LCS 長になる。
各履歴をビット列付きの wavelet matrix にして範囲内個数を求める。
背景は Alexander Tiskin,
[Semi-local string comparison: algorithmic techniques and applications](https://arxiv.org/abs/0707.3619)。
ここでの末尾ロールバックと接頭辞の実装は上の差分遷移による。

証人の復元は、現在の長さを保ったまま最初に行上限を最小化し、
次に列上限を最小化する。どの最長列もこの二つの境界に達しなければ
さらに縮められるため、最後の一致はその交点にある。
その一致を出力し、両上限を小さくして一つ短い証人を同様に探す。

## 計算量と実測

列数 `n`、現履歴の行数 `m`、証人の長さ `k`。
構築 `O(n)`、追加は述語の評価時間に加えて
`O(n log n)`、取り消し `O(n)`。
長さ照会 `O(log n)`、最小行接頭辞は
`O(log m · log n)`、最小列右端は `O(log² n)`。
証人は `O((k+1)log n · (log m + log n))`。
履歴はビット列と64ビット語単位の累積個数を持つため、
領域はワード単位で
`O(n + m(1+(n/64+1)log n))`。
行追加の一時領域にはさらに `O(n)`。

Linux GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、3シード中央値。
文字種13で追加・取り消し各約5%、短い証人約5%、他は過去の行接頭辞と
任意列区間の長さ照会。各欄は構築 / 混合操作。
全窓表は各左端ごとの通常DPを持ち、長さは定数時間だが二次個の
列区間を各行につき保持する。

| 列 / 初期行 / 操作数 | 本実装 | 逐次DP | 全窓表 |
| --- | ---: | ---: | ---: |
| 12 / 12 / 20,000 | 0.009 / 2.60 ms | — / 2.23 ms | 0.027 / 0.639 ms |
| 120 / 100 / 12,000 | 0.325 / 8.47 ms | — / 26.6 ms | 10.1 / 8.53 ms |
| 3,500 / 2,100 / 60,000 | 0.332 / 0.659 s（約23.8 MiB） | 未計測 | 未計測 |

逐次DPは長さと証人の妥当性の検査時間で、証人の再構成はしない。
全窓表は証人も復元する。小さい入力では全窓表や逐次DPの方が速い。
大規模例では各シード約600件の長さを逐次DPと照合し、
全ての短い証人の一致・増加順を検証した。

Library Checker の `prefix_substring_lcs` の公式生成11ケースを
ローカル公式チェッカーで確認。任意の一致述語、取り消し、最初に
到達する端点、証人は独立テストで確認した。オンライン提出はしていない。
