---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/dynamic_interval_scheduling.cpp
    title: tests/dynamic_interval_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicIntervalScheduling.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicIntervalScheduling.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <numeric>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Maximum\
    \ number of disjoint active intervals contained in [l, r).\n// IDs are input positions.\
    \ Touching endpoints are compatible.\nclass DynamicIntervalScheduling {\n    using\
    \ Time = long long;\n    struct Entry {\n        Time start, end;\n        int\
    \ id, next, length;\n        Time finish;\n    };\n    std::vector<std::pair<Time,\
    \ Time>> jobs;\n    std::vector<int> order, block;\n    std::vector<char> active;\n\
    \    int width;\n    std::vector<std::vector<Entry>> blocks;\n\n    void rebuild(int\
    \ b) {\n        auto& a = blocks[b];\n        a.clear();\n        const int first\
    \ = b * width;\n        const int size = std::min(width, int(order.size()) - first);\n\
    \        for (int k = first; k < first + size; ++k) {\n            int id = order[k];\n\
    \            auto [s, e] = jobs[id];\n            // An earlier finish with a\
    \ later/equal start dominates this job.\n            if (active[id] && (a.empty()\
    \ || a.back().start < s))\n                a.push_back({s, e, id, 0, 1, e});\n\
    \        }\n        // Both starts and ends are monotone, and start < end ensures\
    \ next > i.\n        int n = int(a.size()), j = 0;\n        for (auto& x : a)\
    \ {\n            while (j < n && a[j].start < x.end) ++j;\n            x.next\
    \ = j;\n        }\n        for (int i = n - 1; i >= 0; --i) {\n            if\
    \ (a[i].next == n) continue;\n            const auto& y = a[a[i].next];\n    \
    \        a[i].length += y.length;\n            a[i].finish = y.finish;\n     \
    \   }\n    }\n\n    int query(Time l, Time r, std::vector<int>* ids) const {\n\
    \        int ans = 0;\n        for (const auto& a : blocks) {\n            if\
    \ (l >= r) break;\n            if (a.empty() || a.back().start < l) continue;\n\
    \            auto it = l <= a.front().start ? a.begin() : std::lower_bound(a.begin(),\
    \ a.end(), l,\n                [](const Entry& x, Time t) { return x.start < t;\
    \ });\n            if (!ids && it->finish <= r) {\n                ans += it->length;\n\
    \                l = it->finish;\n                continue;\n            }\n \
    \           // Only the final, truncated chain needs traversal for count().\n\
    \            for (; it != a.end(); it = a.begin() + it->next) {\n            \
    \    if (it->end > r) return ans;\n                if (ids) ids->push_back(it->id);\n\
    \                ++ans;\n                l = it->end;\n            }\n       \
    \ }\n        return ans;\n    }\n\npublic:\n    explicit DynamicIntervalScheduling(std::vector<std::pair<Time,\
    \ Time>> intervals,\n                                       bool initially_active\
    \ = true)\n        : jobs(std::move(intervals)), order(jobs.size()), block(jobs.size()),\n\
    \          active(jobs.size(), initially_active), width(1 + int(std::sqrt(jobs.size()))),\n\
    \          blocks((jobs.size() + width - 1) / width) {\n        std::iota(order.begin(),\
    \ order.end(), 0);\n        std::sort(order.begin(), order.end(), [&](int i, int\
    \ j) {\n            auto [s, e] = jobs[i];\n            auto [t, f] = jobs[j];\n\
    \            return e != f ? e < f : s != t ? s > t : i < j;\n        });\n  \
    \      for (int k = 0; k < int(order.size()); ++k) {\n            int id = order[k];\n\
    \            assert(jobs[id].first < jobs[id].second);\n            block[id]\
    \ = k / width;\n        }\n        for (int b = 0; b < int(blocks.size()); ++b)\
    \ rebuild(b);\n    }\n\n    void set(int id, bool enabled) {\n        assert(0\
    \ <= id && id < int(jobs.size()));\n        if (active[id] == enabled) return;\n\
    \        active[id] = enabled;\n        rebuild(block[id]);\n    }\n\n    int\
    \ count(Time l, Time r) const { return query(l, r, nullptr); }\n\n    std::vector<int>\
    \ select(Time l, Time r) const {\n        std::vector<int> ids;\n        query(l,\
    \ r, &ids);\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicIntervalScheduling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <numeric>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Maximum\
    \ number of disjoint active intervals contained in [l, r).\n// IDs are input positions.\
    \ Touching endpoints are compatible.\nclass DynamicIntervalScheduling {\n    using\
    \ Time = long long;\n    struct Entry {\n        Time start, end;\n        int\
    \ id, next, length;\n        Time finish;\n    };\n    std::vector<std::pair<Time,\
    \ Time>> jobs;\n    std::vector<int> order, block;\n    std::vector<char> active;\n\
    \    int width;\n    std::vector<std::vector<Entry>> blocks;\n\n    void rebuild(int\
    \ b) {\n        auto& a = blocks[b];\n        a.clear();\n        const int first\
    \ = b * width;\n        const int size = std::min(width, int(order.size()) - first);\n\
    \        for (int k = first; k < first + size; ++k) {\n            int id = order[k];\n\
    \            auto [s, e] = jobs[id];\n            // An earlier finish with a\
    \ later/equal start dominates this job.\n            if (active[id] && (a.empty()\
    \ || a.back().start < s))\n                a.push_back({s, e, id, 0, 1, e});\n\
    \        }\n        // Both starts and ends are monotone, and start < end ensures\
    \ next > i.\n        int n = int(a.size()), j = 0;\n        for (auto& x : a)\
    \ {\n            while (j < n && a[j].start < x.end) ++j;\n            x.next\
    \ = j;\n        }\n        for (int i = n - 1; i >= 0; --i) {\n            if\
    \ (a[i].next == n) continue;\n            const auto& y = a[a[i].next];\n    \
    \        a[i].length += y.length;\n            a[i].finish = y.finish;\n     \
    \   }\n    }\n\n    int query(Time l, Time r, std::vector<int>* ids) const {\n\
    \        int ans = 0;\n        for (const auto& a : blocks) {\n            if\
    \ (l >= r) break;\n            if (a.empty() || a.back().start < l) continue;\n\
    \            auto it = l <= a.front().start ? a.begin() : std::lower_bound(a.begin(),\
    \ a.end(), l,\n                [](const Entry& x, Time t) { return x.start < t;\
    \ });\n            if (!ids && it->finish <= r) {\n                ans += it->length;\n\
    \                l = it->finish;\n                continue;\n            }\n \
    \           // Only the final, truncated chain needs traversal for count().\n\
    \            for (; it != a.end(); it = a.begin() + it->next) {\n            \
    \    if (it->end > r) return ans;\n                if (ids) ids->push_back(it->id);\n\
    \                ++ans;\n                l = it->end;\n            }\n       \
    \ }\n        return ans;\n    }\n\npublic:\n    explicit DynamicIntervalScheduling(std::vector<std::pair<Time,\
    \ Time>> intervals,\n                                       bool initially_active\
    \ = true)\n        : jobs(std::move(intervals)), order(jobs.size()), block(jobs.size()),\n\
    \          active(jobs.size(), initially_active), width(1 + int(std::sqrt(jobs.size()))),\n\
    \          blocks((jobs.size() + width - 1) / width) {\n        std::iota(order.begin(),\
    \ order.end(), 0);\n        std::sort(order.begin(), order.end(), [&](int i, int\
    \ j) {\n            auto [s, e] = jobs[i];\n            auto [t, f] = jobs[j];\n\
    \            return e != f ? e < f : s != t ? s > t : i < j;\n        });\n  \
    \      for (int k = 0; k < int(order.size()); ++k) {\n            int id = order[k];\n\
    \            assert(jobs[id].first < jobs[id].second);\n            block[id]\
    \ = k / width;\n        }\n        for (int b = 0; b < int(blocks.size()); ++b)\
    \ rebuild(b);\n    }\n\n    void set(int id, bool enabled) {\n        assert(0\
    \ <= id && id < int(jobs.size()));\n        if (active[id] == enabled) return;\n\
    \        active[id] = enabled;\n        rebuild(block[id]);\n    }\n\n    int\
    \ count(Time l, Time r) const { return query(l, r, nullptr); }\n\n    std::vector<int>\
    \ select(Time l, Time r) const {\n        std::vector<int> ids;\n        query(l,\
    \ r, &ids);\n        return ids;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicIntervalScheduling.hpp
  requiredBy:
  - tests/dynamic_interval_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicIntervalScheduling.hpp
layout: document
title: "\u52D5\u7684\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\u30F3\u30B0 (DynamicIntervalScheduling)"
---

予約候補の有効・無効を切り替えながら、指定した時間帯に収まる
重ならない予約の最大件数と、その選び方を求めます。
区間は半開区間で、前の予約の終了時刻と次の開始時刻は一致しても構いません。

全体の最大件数だけを知りたい場合は、fast の [オンラインで件数を維持](https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineIntervalScheduling.hpp.html)・[更新列を一括処理](https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineIntervalScheduling.hpp.html) も使えます。

```cpp
#include "daily/data-structure/DynamicIntervalScheduling.hpp"

int main() {
    eez::daily::DynamicIntervalScheduling d({ {0, 3}, {0, 1}, {1, 3}, {3, 5}});
    int n = d.count(0, 5);       // 3
    d.set(1, false);
    auto ids = d.select(0, 5);   // {2, 3}
    int m = d.count(0, 4);       // 1（[3, 5) は収まらない）
    return n != 3 || ids != std::vector<int>{2, 3} || m != 1;
}
```

## API

名前空間は `eez::daily`。時刻はすべて `long long` です。

- `DynamicIntervalScheduling(intervals, initially_active = true)`
  `intervals` は `std::vector<std::pair<long long, long long>>`。
  各組は開始・終了時刻で、開始は終了より前とします。
  ID は入力順に 0 から振り、同じ区間でも別の ID として扱います。
  件数は `int` に収まること。開始と終了が同じ候補も不可。候補の正しい境界と有効な ID は前提で、例外による検査はしない。第 2 引数が `false` なら全件無効で始めます。
- `void set(int id, bool enabled)`
  登録済みの ID を有効または無効にします。同じ状態の再指定も可能です。
- `int count(long long l, long long r) const`
  有効な区間のうち、開始が `l` 以上、終了が `r` 以下のものから選べる最大件数です。
- `std::vector<int> select(long long l, long long r) const`
  最大件数を達成する ID 列を時刻順に返します。
  選択可能な中で終了が最も早いものを選び、
  同着なら開始が遅いもの、さらに同じなら ID が小さいものを優先します。

`l >= r` なら件数は 0、ID 列は空です。
候補は構築時にすべて登録します。重み付き最大化には対応しない。候補の時刻自体の変更や、構築後の ID の追加・削除はできない。

## 仕組みと計算量

最適解の先頭を、選択可能な中で終了が最も早い区間に置き換えても、
後続の区間はすべて選べます。この操作を繰り返す貪欲法が最適です。

候補を終了時刻順に並べ、連続する B 件ずつに分けます。
各ブロック内で、有効な区間の開始時刻がそれまでの最大値を更新したものだけを残します。
それ以外は、より前に同じか遅い時刻に始まる候補があり、貪欲法では選ばれません。

残った列では開始・終了とも単調なので、各区間の次に選ぶ区間を尺取り法で求められます。
後ろから選択件数と最後の終了時刻も記録すれば、
ブロック内の最初の候補を二分探索した後、まとめて件数を加算できます。
右端を超える最後のブロックだけは、次の区間を順にたどります。

候補数を N、ブロック幅を `B = 1 + floor(sqrt(N))`、
ブロック数を M、出力件数を K とします。

| 操作 | 時間計算量 |
| --- | --- |
| 構築 | O(N log N) |
| set | O(B) |
| count | $O(M\log B+B)$ |
| select | $O(M\log B+K)$ |

登録が1件以上なら $B\ge2$。登録が0件のときの照会・復元は定数時間。保持領域は $O(N)$。C++20 で動作し、AVX2 は不要です。
