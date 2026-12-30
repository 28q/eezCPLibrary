---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/interval_scheduling.cpp
    title: tests/interval_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineIntervalScheduling.hpp
  bundledCode: "#line 2 \"fast/data-structure/OfflineIntervalScheduling.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Record edits\
    \ in chronological order, then solve all snapshots together.\n// O(Q log^2 Q)\
    \ total time, O(Q) space. No endpoint compression by the caller.\nclass OfflineIntervalScheduling\
    \ {\n    struct Job { long long l, r; int first, past; };\n    std::vector<Job>\
    \ jobs;\n    int edits = 0;\n    static constexpr int live = std::numeric_limits<int>::max();\n\
    \n    // Implicit splay storing the projection of the parent's candidate list.\n\
    \    // A zero sum is also a lazy clear. All nodes die with this one projection.\n\
    \    struct Bits {\n        struct Node {\n            int child[2]{}, parent\
    \ = 0, size = 0, sum = 0, bit = 0;\n        };\n        std::vector<Node> t;\n\
    \        int root = 0;\n        explicit Bits(std::size_t n) {\n            t.reserve(n\
    \ + 2);\n            t.emplace_back();\n            append(1);\n        }\n  \
    \      int size() const { return t[root].size; }\n        int ones() const { return\
    \ t[root].sum; }\n        void pull(int x) {\n            auto& a = t[x];\n  \
    \          a.size = 1 + t[a.child[0]].size + t[a.child[1]].size;\n           \
    \ a.sum = a.bit + t[a.child[0]].sum + t[a.child[1]].sum;\n        }\n        void\
    \ clear(int x) { t[x].bit = t[x].sum = 0; }\n        void push(int x) {\n    \
    \        if (!t[x].sum) {\n                clear(t[x].child[0]);\n           \
    \     clear(t[x].child[1]);\n            }\n        }\n        void attach(int\
    \ x, int d, int y) {\n            t[x].child[d] = y;\n            if (y) t[y].parent\
    \ = x;\n        }\n        void rotate(int x) {\n            int p = t[x].parent,\
    \ g = t[p].parent;\n            int d = t[p].child[1] == x;\n            if (g)\
    \ attach(g, t[g].child[1] == p, x);\n            else t[x].parent = 0;\n     \
    \       attach(p, d, t[x].child[!d]);\n            attach(x, !d, p);\n       \
    \     pull(p);\n            pull(x);\n        }\n        // Splay the k-th element\
    \ (one-based). All spine tags are pushed\n        // on descent, before any rotation\
    \ can change a subtree.\n        void select(int k) {\n            int x = root;\n\
    \            for (;;) {\n                push(x);\n                int r = t[t[x].child[0]].size\
    \ + 1;\n                if (k == r) break;\n                x = t[x].child[k >\
    \ r];\n                if (k > r) k -= r;\n            }\n            while (int\
    \ p = t[x].parent) {\n                int g = t[p].parent;\n                if\
    \ (g) rotate((t[p].child[1] == x) == (t[g].child[1] == p) ? p : x);\n        \
    \        rotate(x);\n            }\n            root = x;\n        }\n       \
    \ void append(int bit) {\n            int x = int(t.size());\n            t.emplace_back();\n\
    \            t[x].bit = bit;\n            attach(x, 0, root);\n            pull(x);\n\
    \            root = x;\n        }\n        // Project a prefix. If the parent\
    \ keeps its slots we may only\n        // clear them; a parent merge actually\
    \ removes them from the list.\n        int prefix(int p, bool drop, bool zero)\
    \ {\n            if (!p) return 0;\n            select(p);\n            auto&\
    \ a = t[root];\n            int v = a.bit + t[a.child[0]].sum;\n            if\
    \ (drop) {\n                root = a.child[1];\n                t[root].parent\
    \ = 0;\n            } else if (zero) {\n                clear(a.child[0]);\n \
    \               a.bit = 0;\n                pull(root);\n            }\n     \
    \       return v;\n        }\n        int shift(int k) {\n            int b =\
    \ k % size(), v = k / size() * ones();\n            if (!b) return v;\n      \
    \      select(b);\n            int x = root;\n            root = t[x].child[1];\n\
    \            t[root].parent = 0;\n            t[x].child[1] = 0;\n           \
    \ pull(x);\n            v += t[x].sum;\n            select(size());\n        \
    \    attach(root, 1, x);\n            pull(root);\n            return v;\n   \
    \     }\n    };\n    static constexpr int merge = -1, rotate = -2;\n    struct\
    \ Op { int id, p; }; // job id if undecided, otherwise merge/rotate\n    using\
    \ Program = std::vector<Op>;\n\n    Program project(const Program& parent, int\
    \ l, int r) const {\n        Bits bits(parent.size());\n        Program out;\n\
    \        auto spin = [&](int k) {\n            if (!k) return;\n            if\
    \ (!out.empty() && out.back().id == rotate) out.back().p += k;\n            else\
    \ out.push_back({rotate, k});\n        };\n        for (auto [id, p] : parent)\
    \ {\n            if (id == rotate) {\n                spin(bits.shift(p));\n \
    \               continue;\n            }\n            if (id >= 0) {\n       \
    \         const auto& j = jobs[id];\n                if (j.past <= l || r <= j.first)\
    \ {\n                    bits.append(0);\n                    continue;\n    \
    \            }\n                if (l < j.first || j.past < r) {\n           \
    \         out.push_back({id, bits.prefix(p, false, false)});\n               \
    \     bits.append(1);\n                    continue;\n                }\n    \
    \        }\n            int v = bits.prefix(p, id == merge, true);\n         \
    \   bits.append(v > 0);\n            if (v == 1) spin(1);\n            if (v >\
    \ 1) out.push_back({merge, v});\n        }\n        return out;\n    }\n    void\
    \ divide(int l, int r, const Program& parent, std::vector<int>& ans) const {\n\
    \        auto ops = project(parent, l, r);\n        if (l + 1 == r) {\n      \
    \      ans[l] = ops.empty() ? 0 : ops.front().p;\n            return;\n      \
    \  }\n        int m = l + (r - l) / 2;\n        divide(l, m, ops, ans);\n    \
    \    divide(m, r, ops, ans);\n    }\n\npublic:\n    int insert(long long l, long\
    \ long r) {\n        if (l >= r) throw std::invalid_argument(\"expected l < r\"\
    );\n        jobs.push_back({l, r, edits, live});\n        ++edits;\n        return\
    \ int(jobs.size()) - 1;\n    }\n    bool erase(int id) {\n        if (id < 0 ||\
    \ id >= int(jobs.size()) || jobs[id].past != live) return false;\n        jobs[id].past\
    \ = edits++;\n        return true;\n    }\n    std::vector<int> solve() const\
    \ {\n        if (!edits) return {};\n        std::vector<int> order(jobs.size());\n\
    \        std::iota(order.begin(), order.end(), 0);\n        std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) {\n            return jobs[a].r == jobs[b].r\
    \ ? a < b : jobs[a].r < jobs[b].r;\n        });\n        std::vector<long long>\
    \ ends;\n        Program all;\n        for (int i : order) {\n            int\
    \ p = 1 + int(std::upper_bound(ends.begin(), ends.end(), jobs[i].l) - ends.begin());\n\
    \            all.push_back({i, p});\n            ends.push_back(jobs[i].r);\n\
    \        }\n        std::vector<int> ans(edits);\n        divide(0, edits, all,\
    \ ans);\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineIntervalScheduling.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Record edits\
    \ in chronological order, then solve all snapshots together.\n// O(Q log^2 Q)\
    \ total time, O(Q) space. No endpoint compression by the caller.\nclass OfflineIntervalScheduling\
    \ {\n    struct Job { long long l, r; int first, past; };\n    std::vector<Job>\
    \ jobs;\n    int edits = 0;\n    static constexpr int live = std::numeric_limits<int>::max();\n\
    \n    // Implicit splay storing the projection of the parent's candidate list.\n\
    \    // A zero sum is also a lazy clear. All nodes die with this one projection.\n\
    \    struct Bits {\n        struct Node {\n            int child[2]{}, parent\
    \ = 0, size = 0, sum = 0, bit = 0;\n        };\n        std::vector<Node> t;\n\
    \        int root = 0;\n        explicit Bits(std::size_t n) {\n            t.reserve(n\
    \ + 2);\n            t.emplace_back();\n            append(1);\n        }\n  \
    \      int size() const { return t[root].size; }\n        int ones() const { return\
    \ t[root].sum; }\n        void pull(int x) {\n            auto& a = t[x];\n  \
    \          a.size = 1 + t[a.child[0]].size + t[a.child[1]].size;\n           \
    \ a.sum = a.bit + t[a.child[0]].sum + t[a.child[1]].sum;\n        }\n        void\
    \ clear(int x) { t[x].bit = t[x].sum = 0; }\n        void push(int x) {\n    \
    \        if (!t[x].sum) {\n                clear(t[x].child[0]);\n           \
    \     clear(t[x].child[1]);\n            }\n        }\n        void attach(int\
    \ x, int d, int y) {\n            t[x].child[d] = y;\n            if (y) t[y].parent\
    \ = x;\n        }\n        void rotate(int x) {\n            int p = t[x].parent,\
    \ g = t[p].parent;\n            int d = t[p].child[1] == x;\n            if (g)\
    \ attach(g, t[g].child[1] == p, x);\n            else t[x].parent = 0;\n     \
    \       attach(p, d, t[x].child[!d]);\n            attach(x, !d, p);\n       \
    \     pull(p);\n            pull(x);\n        }\n        // Splay the k-th element\
    \ (one-based). All spine tags are pushed\n        // on descent, before any rotation\
    \ can change a subtree.\n        void select(int k) {\n            int x = root;\n\
    \            for (;;) {\n                push(x);\n                int r = t[t[x].child[0]].size\
    \ + 1;\n                if (k == r) break;\n                x = t[x].child[k >\
    \ r];\n                if (k > r) k -= r;\n            }\n            while (int\
    \ p = t[x].parent) {\n                int g = t[p].parent;\n                if\
    \ (g) rotate((t[p].child[1] == x) == (t[g].child[1] == p) ? p : x);\n        \
    \        rotate(x);\n            }\n            root = x;\n        }\n       \
    \ void append(int bit) {\n            int x = int(t.size());\n            t.emplace_back();\n\
    \            t[x].bit = bit;\n            attach(x, 0, root);\n            pull(x);\n\
    \            root = x;\n        }\n        // Project a prefix. If the parent\
    \ keeps its slots we may only\n        // clear them; a parent merge actually\
    \ removes them from the list.\n        int prefix(int p, bool drop, bool zero)\
    \ {\n            if (!p) return 0;\n            select(p);\n            auto&\
    \ a = t[root];\n            int v = a.bit + t[a.child[0]].sum;\n            if\
    \ (drop) {\n                root = a.child[1];\n                t[root].parent\
    \ = 0;\n            } else if (zero) {\n                clear(a.child[0]);\n \
    \               a.bit = 0;\n                pull(root);\n            }\n     \
    \       return v;\n        }\n        int shift(int k) {\n            int b =\
    \ k % size(), v = k / size() * ones();\n            if (!b) return v;\n      \
    \      select(b);\n            int x = root;\n            root = t[x].child[1];\n\
    \            t[root].parent = 0;\n            t[x].child[1] = 0;\n           \
    \ pull(x);\n            v += t[x].sum;\n            select(size());\n        \
    \    attach(root, 1, x);\n            pull(root);\n            return v;\n   \
    \     }\n    };\n    static constexpr int merge = -1, rotate = -2;\n    struct\
    \ Op { int id, p; }; // job id if undecided, otherwise merge/rotate\n    using\
    \ Program = std::vector<Op>;\n\n    Program project(const Program& parent, int\
    \ l, int r) const {\n        Bits bits(parent.size());\n        Program out;\n\
    \        auto spin = [&](int k) {\n            if (!k) return;\n            if\
    \ (!out.empty() && out.back().id == rotate) out.back().p += k;\n            else\
    \ out.push_back({rotate, k});\n        };\n        for (auto [id, p] : parent)\
    \ {\n            if (id == rotate) {\n                spin(bits.shift(p));\n \
    \               continue;\n            }\n            if (id >= 0) {\n       \
    \         const auto& j = jobs[id];\n                if (j.past <= l || r <= j.first)\
    \ {\n                    bits.append(0);\n                    continue;\n    \
    \            }\n                if (l < j.first || j.past < r) {\n           \
    \         out.push_back({id, bits.prefix(p, false, false)});\n               \
    \     bits.append(1);\n                    continue;\n                }\n    \
    \        }\n            int v = bits.prefix(p, id == merge, true);\n         \
    \   bits.append(v > 0);\n            if (v == 1) spin(1);\n            if (v >\
    \ 1) out.push_back({merge, v});\n        }\n        return out;\n    }\n    void\
    \ divide(int l, int r, const Program& parent, std::vector<int>& ans) const {\n\
    \        auto ops = project(parent, l, r);\n        if (l + 1 == r) {\n      \
    \      ans[l] = ops.empty() ? 0 : ops.front().p;\n            return;\n      \
    \  }\n        int m = l + (r - l) / 2;\n        divide(l, m, ops, ans);\n    \
    \    divide(m, r, ops, ans);\n    }\n\npublic:\n    int insert(long long l, long\
    \ long r) {\n        if (l >= r) throw std::invalid_argument(\"expected l < r\"\
    );\n        jobs.push_back({l, r, edits, live});\n        ++edits;\n        return\
    \ int(jobs.size()) - 1;\n    }\n    bool erase(int id) {\n        if (id < 0 ||\
    \ id >= int(jobs.size()) || jobs[id].past != live) return false;\n        jobs[id].past\
    \ = edits++;\n        return true;\n    }\n    std::vector<int> solve() const\
    \ {\n        if (!edits) return {};\n        std::vector<int> order(jobs.size());\n\
    \        std::iota(order.begin(), order.end(), 0);\n        std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) {\n            return jobs[a].r == jobs[b].r\
    \ ? a < b : jobs[a].r < jobs[b].r;\n        });\n        std::vector<long long>\
    \ ends;\n        Program all;\n        for (int i : order) {\n            int\
    \ p = 1 + int(std::upper_bound(ends.begin(), ends.end(), jobs[i].l) - ends.begin());\n\
    \            all.push_back({i, p});\n            ends.push_back(jobs[i].r);\n\
    \        }\n        std::vector<int> ans(edits);\n        divide(0, edits, all,\
    \ ans);\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OfflineIntervalScheduling.hpp
  requiredBy:
  - tests/interval_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OfflineIntervalScheduling.hpp
layout: document
title: "\u30AA\u30D5\u30E9\u30A4\u30F3\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\
  \u30FC\u30EA\u30F3\u30B0\uFF08\u6700\u5927\u975E\u91CD\u8907\u533A\u9593\u6570\uFF09"
---

予約を追加・削除するたびに、1 台で処理できる最大件数を求めます。
更新列を先に読めるとき、全時刻の答えを合計 **O(Q log² Q) 時間・O(Q) 空間** で返します。
答えに応じて次の入力が変わる場合は [オンライン版](https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineIntervalScheduling.hpp.html)、
時間帯を指定したり選んだ ID を復元したりする場合は [daily 版](https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html) が使えます。

```cpp
#include "fast/data-structure/OfflineIntervalScheduling.hpp"
#include <cassert>
#include <vector>

int main() {
    eez::fast::OfflineIntervalScheduling s;
    s.insert(2, 4);
    s.insert(3, 5);
    s.insert(4, 6);
    s.insert(5, 7);
    int a = s.insert(0, 2), b = s.insert(1, 3);
    s.erase(a);  // [1,3), [3,5), [5,7) の 3 件
    s.erase(b);  // [2,4), [4,6) の 2 件
    assert((s.solve() == std::vector<int>{1,1,2,2,3,3,3,2}));
}
```

## API

空集合から始めます。区間は重みなし、半開区間で端点の接触・包含・同一区間の重複を許します。
成功した更新数を Q とし、Q は int に収まるものとします。

| 操作 | 戻り値 | 時間 |
| --- | --- | --- |
| `insert(long long l, long long r)` | 挿入順に 0 から振った ID。l ≥ r なら invalid_argument | 償却 O(1) |
| `erase(int id)` | 有効な ID なら削除して true。不正・削除済みなら false で記録しない | O(1) |
| `solve() const` | 更新直後の件数を順に並べた vector&lt;int&gt;。空なら空列 | 1 回あたり O(Q log² Q) |

solve 後も追記できます。呼ぶたびに全履歴を解き直すので、基本的には最後に 1 回呼びます。

## 右端順の走査を、複数の時刻で共有する

各時刻の貪欲法は、最後に選んだ右端 x（最初は負の無限大）を覚えます。
右端順に区間を見て、存在し、かつ x ≤ l なら選んで x を r に変えます。
最適解の先頭を終了最早の候補に交換しても後続は残るので最適です。

時刻をまとめ、あり得る x の候補を昇順の列で表します。各時刻はそのうち 1 枠にいます。
x ≤ l となる先頭 p 枠からだけ新しい右端へ遷移できます。右端順なので新しい枠は常に末尾です。
同じ枠に合流しても、それまでの個数は各時刻に別々に加算します。

- 範囲内で常に不在なら省略します。
- 常に存在する場合の M(p) は先頭 p 枠を取り除いて 1 枠を末尾に追加します。p = 0 は何もしません。
- 存在が変わる場合の U(id,p) は元の枠も残して 1 枠追加します。存在して先頭 p 枠にいる時刻だけが移ります。
- M(1) は枠を左に 1 回転させるので、連続分を R(k) にまとめます。k は選択回数に効くため周回分も残します。

初期列は全区間を U とし、p は負の無限大の 1 枠に、右端が l 以下の区間数を足したものです。
各挿入の生存期間は挿入時刻以上、削除時刻未満です。時刻の範囲を二分し、子での生存期間に応じて以下の変換を行います。

## 親の操作列から子を作る

親の候補ごとに子でも残すかをビットで持ち、初期値を [1] とします。
先頭 p ビットの和を v、v が正なら h = 1、そうでなければ h = 0 とします。

| 親の操作 | 子に出力 | ビット列の変更 |
| --- | --- | --- |
| U で子でも未確定 | U(id,v) | 末尾に 1 |
| U で子では不在 | なし | 末尾に 0 |
| U で子では常に存在 | M(v) | 先頭 p 枠を 0 にして末尾に h |
| M(p) | M(v) | 先頭 p 枠を消して末尾に h |

R(k) では親の枠数を m、k = am + b（0 ≤ b < m）とし、子の回転数を
「a × 全ビットの和 ＋ 先頭 b ビットの和」とします。ビット列自体は左に b 枠回します。
親で先頭に来たビットが 1 の場合に限って子も回転するためです。

上の各変換は親から 0 の枠を除いた列と子の列の対応、各時刻の現在位置と選択数を保ちます。
葉では未確定区間がなく、候補が 1 枠だけなので残った回転数が答えです。

## 計算量

未確定区間 K 個が 1 枠ずつ増やすので、2 枠以上を併合する M は高々 K 回です。
隣り合う R を足せば、操作数は高々 4K + 1 個です。時刻の幅が m なら内部で変わる区間は高々 m 個。
各段で親の列を 2 回ずつ走査しても総操作数は O(Q) です。ビット列は部分木和と 0 代入を持つ
Splay 木で、1 操作償却 O(log Q)。O(log Q) 段で合計 O(Q log² Q) となります。
深さ優先で変換用の木を都度解放するため、同時に保持する長さの和は O(Q) です。
