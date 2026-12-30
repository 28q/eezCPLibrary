---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/proximity_knapsack.cpp
    title: tests/proximity_knapsack.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/ProximityKnapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ProximityKnapsack.hpp
  bundledCode: "#line 2 \"fast/optimization/ProximityKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ProximityKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_knapsack {\n\nstruct Item {\
    \ int weight; long long value,limit; };\nstruct Solution { __int128_t value; std::vector<long\
    \ long> take; };\n\nnamespace detail {\nusing Wide = __int128_t;\nconstexpr Wide\
    \ absent = -(Wide(1)<<126);\nstruct Piece { int id; long long count; Wide gain;\
    \ };\nstruct Group { int weight; std::vector<Piece> pieces; };\nusing Groups =\
    \ std::vector<Group>;\n\ninline std::vector<Wide> costs(const Groups& g,int l,int\
    \ r,int cap) {\n    std::vector<Wide> a(cap+1,absent), b(cap+1);\n    a[0] = 0;\n\
    \    for (int j = l; j < r; ++j) {\n        int w = g[j].weight;\n        if (w\
    \ > cap) continue;\n        // In a fixed weight group the best k copies are the\
    \ first k.\n        std::vector<Wide> gain{0};\n        int remaining = cap/w;\n\
    \        for (const auto& t : g[j].pieces) {\n            int num = int(std::min<long\
    \ long>(remaining,t.count));\n            remaining -= num;\n            for (int\
    \ i = 0; i < num; ++i) gain.push_back(gain.back()+t.gain);\n            if (!remaining)\
    \ break;\n        }\n        int k = int(gain.size())-1;\n        for (int s =\
    \ 0; s < w; ++s) {\n            // Within one residue: max_i a[i] + gain[x-i].\
    \ Concavity\n            // makes the first maximizing i monotone in x. An unreachable\n\
    \            // row uses its first legal column as the tie-breaking argmax.\n\
    \            auto rec = [&](auto&& self,int p,int q,int lo,int hi)->void {\n \
    \               if (p > q) return;\n                int x = p+(q-p)/2;\n     \
    \           int best = std::max(lo,x-k);\n                Wide score = absent;\n\
    \                for (int i = best; i <= std::min(hi,x); ++i) {\n            \
    \        Wide prev = a[s+i*w];\n                    if (prev == absent) continue;\n\
    \                    Wide z = prev+gain[x-i];\n                    if (z > score)\
    \ { score = z; best = i; }\n                }\n                b[s+x*w] = score;\n\
    \                self(self,p,x-1,lo,best);\n                self(self,x+1,q,best,hi);\n\
    \            };\n            int end = (cap-s)/w;\n            rec(rec,0,end,0,end);\n\
    \        }\n        a.swap(b);\n    }\n    return a;\n}\n\n// Recompute left/right\
    \ tables only to the required exact subtotal.\n// Parent workspaces are released\
    \ before recursing on either half.\ninline void recover(const Groups& g,int l,int\
    \ r,int target,int sign,\n                    std::vector<long long>& take) {\n\
    \    if (!target) return;\n    if (r-l == 1) {\n        int left = target/g[l].weight;\n\
    \        for (const auto& t : g[l].pieces) {\n            int n = int(std::min<long\
    \ long>(left,t.count));\n            take[t.id] += sign*n;\n            left -=\
    \ n;\n            if (!left) break;\n        }\n        return;\n    }\n    int\
    \ m = l+(r-l)/2, split = 0;\n    {\n        auto a = costs(g,l,m,target), b =\
    \ costs(g,m,r,target);\n        Wide best = absent;\n        for (int i = 0; i\
    \ <= target; ++i) {\n            if (a[i] == absent || b[target-i] == absent)\
    \ continue;\n            Wide z = a[i]+b[target-i];\n            if (z > best)\
    \ { best = z; split = i; }\n        }\n    }\n    recover(g,l,m,split,sign,take);\n\
    \    recover(g,m,r,target-split,sign,take);\n}\n} // namespace detail\n\n// Maximize\
    \ sum(value * count) subject to total weight <= capacity (or ==\n// when exact).\
    \ The state limit caps the number of entries in ONE DP row.\ninline std::optional<Solution>\
    \ solve(long long capacity,const std::vector<Item>& items,\n                 \
    \                    bool exact = false,int state_limit = 2000001) {\n    using\
    \ detail::Wide;\n    if (capacity < 0 || state_limit <= 0) throw std::invalid_argument(\"\
    capacity or budget\");\n    if (items.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many items\");\n    std::vector<Item> all\
    \ = items;\n    if (!exact) all.push_back({1,0,capacity});\n    std::vector<int>\
    \ ids;\n    int w = 1;\n    for (int i = 0; i < int(all.size()); ++i) {\n    \
    \    if (all[i].weight <= 0 || all[i].limit < 0)\n            throw std::invalid_argument(\"\
    weight or limit\");\n        if (all[i].weight <= capacity && all[i].limit) {\n\
    \            ids.push_back(i);\n            w = std::max(w,all[i].weight);\n \
    \       }\n    }\n    std::sort(ids.begin(),ids.end(),[&](int i,int j) {\n   \
    \     Wide a = Wide(all[i].value)*all[j].weight;\n        Wide b = Wide(all[j].value)*all[i].weight;\n\
    \        return a != b ? a > b : i < j;\n    });\n    std::vector<long long> take(all.size());\n\
    \    long long slack = capacity;\n    bool split = false;\n    for (int i : ids)\
    \ {\n        take[i] = std::min(all[i].limit,slack/all[i].weight);\n        slack\
    \ -= take[i]*all[i].weight;\n        if (take[i] < all[i].limit) { split = true;\
    \ break; }\n    }\n    if (slack && !split) return std::nullopt;\n    if (slack)\
    \ {\n        // Nearest optimum exchanges <=2w-1 copies with the prefix, and\n\
    \        // added weight minus removed weight is slack < w. Each side <=w\xB2\
    .\n        long long bound = std::min(capacity,1LL*w*w);\n        if (bound >=\
    \ state_limit) throw std::length_error(\"proximity table budget\");\n        int\
    \ cap = int(bound), gap = int(slack);\n        auto groups = [&](bool add) {\n\
    \            std::map<int,std::vector<detail::Piece>> by_weight;\n           \
    \ for (int j = 0; j < int(ids.size()); ++j) {\n                int i = add ? ids[j]\
    \ : ids[ids.size()-1-j];\n                auto [weight,value,limit] = all[i];\n\
    \                long long count = add ? limit-take[i] : take[i];\n          \
    \      if (count && weight <= cap)\n                    by_weight[weight].push_back({i,count,add\
    \ ? Wide(value) : -Wide(value)});\n            }\n            detail::Groups result;\n\
    \            for (auto& [weight,v] : by_weight) result.push_back({weight,std::move(v)});\n\
    \            return result;\n        };\n        auto minus = groups(false), plus\
    \ = groups(true);\n        int a = int(minus.size()), b = int(plus.size()), choice\
    \ = -1;\n        {\n            auto x = detail::costs(minus,0,a,cap);\n     \
    \       auto y = detail::costs(plus,0,b,cap);\n            Wide best = detail::absent;\n\
    \            for (int i = 0; i <= cap-gap; ++i) {\n                if (x[i] ==\
    \ detail::absent || y[i+gap] == detail::absent) continue;\n                Wide\
    \ z = x[i]+y[i+gap];\n                if (z > best) { best = z; choice = i; }\n\
    \            }\n        }\n        if (choice < 0) return std::nullopt;\n    \
    \    detail::recover(minus,0,a,choice,-1,take);\n        detail::recover(plus,0,b,choice+gap,1,take);\n\
    \    }\n    take.resize(items.size());\n    Wide value = 0;\n    for (std::size_t\
    \ i = 0; i < items.size(); ++i) value += Wide(take[i])*items[i].value;\n    return\
    \ Solution{value,std::move(take)};\n}\n} // namespace eez::fast::bounded_knapsack\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ProximityKnapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/ProximityKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_knapsack {\n\nstruct Item {\
    \ int weight; long long value,limit; };\nstruct Solution { __int128_t value; std::vector<long\
    \ long> take; };\n\nnamespace detail {\nusing Wide = __int128_t;\nconstexpr Wide\
    \ absent = -(Wide(1)<<126);\nstruct Piece { int id; long long count; Wide gain;\
    \ };\nstruct Group { int weight; std::vector<Piece> pieces; };\nusing Groups =\
    \ std::vector<Group>;\n\ninline std::vector<Wide> costs(const Groups& g,int l,int\
    \ r,int cap) {\n    std::vector<Wide> a(cap+1,absent), b(cap+1);\n    a[0] = 0;\n\
    \    for (int j = l; j < r; ++j) {\n        int w = g[j].weight;\n        if (w\
    \ > cap) continue;\n        // In a fixed weight group the best k copies are the\
    \ first k.\n        std::vector<Wide> gain{0};\n        int remaining = cap/w;\n\
    \        for (const auto& t : g[j].pieces) {\n            int num = int(std::min<long\
    \ long>(remaining,t.count));\n            remaining -= num;\n            for (int\
    \ i = 0; i < num; ++i) gain.push_back(gain.back()+t.gain);\n            if (!remaining)\
    \ break;\n        }\n        int k = int(gain.size())-1;\n        for (int s =\
    \ 0; s < w; ++s) {\n            // Within one residue: max_i a[i] + gain[x-i].\
    \ Concavity\n            // makes the first maximizing i monotone in x. An unreachable\n\
    \            // row uses its first legal column as the tie-breaking argmax.\n\
    \            auto rec = [&](auto&& self,int p,int q,int lo,int hi)->void {\n \
    \               if (p > q) return;\n                int x = p+(q-p)/2;\n     \
    \           int best = std::max(lo,x-k);\n                Wide score = absent;\n\
    \                for (int i = best; i <= std::min(hi,x); ++i) {\n            \
    \        Wide prev = a[s+i*w];\n                    if (prev == absent) continue;\n\
    \                    Wide z = prev+gain[x-i];\n                    if (z > score)\
    \ { score = z; best = i; }\n                }\n                b[s+x*w] = score;\n\
    \                self(self,p,x-1,lo,best);\n                self(self,x+1,q,best,hi);\n\
    \            };\n            int end = (cap-s)/w;\n            rec(rec,0,end,0,end);\n\
    \        }\n        a.swap(b);\n    }\n    return a;\n}\n\n// Recompute left/right\
    \ tables only to the required exact subtotal.\n// Parent workspaces are released\
    \ before recursing on either half.\ninline void recover(const Groups& g,int l,int\
    \ r,int target,int sign,\n                    std::vector<long long>& take) {\n\
    \    if (!target) return;\n    if (r-l == 1) {\n        int left = target/g[l].weight;\n\
    \        for (const auto& t : g[l].pieces) {\n            int n = int(std::min<long\
    \ long>(left,t.count));\n            take[t.id] += sign*n;\n            left -=\
    \ n;\n            if (!left) break;\n        }\n        return;\n    }\n    int\
    \ m = l+(r-l)/2, split = 0;\n    {\n        auto a = costs(g,l,m,target), b =\
    \ costs(g,m,r,target);\n        Wide best = absent;\n        for (int i = 0; i\
    \ <= target; ++i) {\n            if (a[i] == absent || b[target-i] == absent)\
    \ continue;\n            Wide z = a[i]+b[target-i];\n            if (z > best)\
    \ { best = z; split = i; }\n        }\n    }\n    recover(g,l,m,split,sign,take);\n\
    \    recover(g,m,r,target-split,sign,take);\n}\n} // namespace detail\n\n// Maximize\
    \ sum(value * count) subject to total weight <= capacity (or ==\n// when exact).\
    \ The state limit caps the number of entries in ONE DP row.\ninline std::optional<Solution>\
    \ solve(long long capacity,const std::vector<Item>& items,\n                 \
    \                    bool exact = false,int state_limit = 2000001) {\n    using\
    \ detail::Wide;\n    if (capacity < 0 || state_limit <= 0) throw std::invalid_argument(\"\
    capacity or budget\");\n    if (items.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many items\");\n    std::vector<Item> all\
    \ = items;\n    if (!exact) all.push_back({1,0,capacity});\n    std::vector<int>\
    \ ids;\n    int w = 1;\n    for (int i = 0; i < int(all.size()); ++i) {\n    \
    \    if (all[i].weight <= 0 || all[i].limit < 0)\n            throw std::invalid_argument(\"\
    weight or limit\");\n        if (all[i].weight <= capacity && all[i].limit) {\n\
    \            ids.push_back(i);\n            w = std::max(w,all[i].weight);\n \
    \       }\n    }\n    std::sort(ids.begin(),ids.end(),[&](int i,int j) {\n   \
    \     Wide a = Wide(all[i].value)*all[j].weight;\n        Wide b = Wide(all[j].value)*all[i].weight;\n\
    \        return a != b ? a > b : i < j;\n    });\n    std::vector<long long> take(all.size());\n\
    \    long long slack = capacity;\n    bool split = false;\n    for (int i : ids)\
    \ {\n        take[i] = std::min(all[i].limit,slack/all[i].weight);\n        slack\
    \ -= take[i]*all[i].weight;\n        if (take[i] < all[i].limit) { split = true;\
    \ break; }\n    }\n    if (slack && !split) return std::nullopt;\n    if (slack)\
    \ {\n        // Nearest optimum exchanges <=2w-1 copies with the prefix, and\n\
    \        // added weight minus removed weight is slack < w. Each side <=w\xB2\
    .\n        long long bound = std::min(capacity,1LL*w*w);\n        if (bound >=\
    \ state_limit) throw std::length_error(\"proximity table budget\");\n        int\
    \ cap = int(bound), gap = int(slack);\n        auto groups = [&](bool add) {\n\
    \            std::map<int,std::vector<detail::Piece>> by_weight;\n           \
    \ for (int j = 0; j < int(ids.size()); ++j) {\n                int i = add ? ids[j]\
    \ : ids[ids.size()-1-j];\n                auto [weight,value,limit] = all[i];\n\
    \                long long count = add ? limit-take[i] : take[i];\n          \
    \      if (count && weight <= cap)\n                    by_weight[weight].push_back({i,count,add\
    \ ? Wide(value) : -Wide(value)});\n            }\n            detail::Groups result;\n\
    \            for (auto& [weight,v] : by_weight) result.push_back({weight,std::move(v)});\n\
    \            return result;\n        };\n        auto minus = groups(false), plus\
    \ = groups(true);\n        int a = int(minus.size()), b = int(plus.size()), choice\
    \ = -1;\n        {\n            auto x = detail::costs(minus,0,a,cap);\n     \
    \       auto y = detail::costs(plus,0,b,cap);\n            Wide best = detail::absent;\n\
    \            for (int i = 0; i <= cap-gap; ++i) {\n                if (x[i] ==\
    \ detail::absent || y[i+gap] == detail::absent) continue;\n                Wide\
    \ z = x[i]+y[i+gap];\n                if (z > best) { best = z; choice = i; }\n\
    \            }\n        }\n        if (choice < 0) return std::nullopt;\n    \
    \    detail::recover(minus,0,a,choice,-1,take);\n        detail::recover(plus,0,b,choice+gap,1,take);\n\
    \    }\n    take.resize(items.size());\n    Wide value = 0;\n    for (std::size_t\
    \ i = 0; i < items.size(); ++i) value += Wide(take[i])*items[i].value;\n    return\
    \ Solution{value,std::move(take)};\n}\n} // namespace eez::fast::bounded_knapsack\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/ProximityKnapsack.hpp
  requiredBy:
  - tests/proximity_knapsack.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/ProximityKnapsack.hpp
layout: document
title: "\u5C0F\u3055\u3044\u6700\u5927\u91CD\u3055\u306E\u6709\u754C\u30CA\u30C3\u30D7\
  \u30B5\u30C3\u30AF\uFF08\u8FD1\u63A5\u6027\u5B9A\u7406\uFF09"
---

各品目に重さ・価値・個数上限があるナップサックを解き、
最適値と品目ごとの使用個数を返す。
容量が巨大でも各重さが小さい場合向けで、容量全体のDP表は持たない。
ちょうど指定容量の場合と、指定容量以下の場合の両方に対応する。

## API

`#include "fast/optimization/ProximityKnapsack.hpp"`、
名前空間は `eez::fast::bounded_knapsack`。

- `Item{weight,value,limit}`: `weight` は正の `int`。
  `value` は負も許す符号付き64ビット、`limit` は非負の符号付き64ビット。
  重さが同じ品目も別々の入力IDとして扱う。
- `solve(long long capacity, const std::vector<Item>& items, bool exact = false, int state_limit = 2000001)`:
  `exact=true` はちょうど容量、既定は容量以下。
  解がなければ `std::nullopt`。容量以下では空の選択が常に可能。
- `Solution{value,take}`: `value` は符号付き128ビットの総価値。
  `take` は入力順の使用個数。複数の最適解のうちどれが返るかは不定。
- `state_limit` は**DPの1行あたりの要素数**の上限。
  貪欲法で最初に上限まで取れない品目があり、かつ容量に余りがある場合は
  `C+1` 枠が必要。
  `C = min(capacity, W²)`、`W` は使用可能な品目の最大重さ（最低1）。
  上限を超えると `std::length_error` で、近似や容量全体DPへの切替はしない。
  容量に一致する場合や、全品目を取り尽くしてなお厳密容量に届かない場合は
  DP自体を使わない。後者は `std::nullopt`。

負の容量・非正の表予算・非正の重さ・負の個数上限は
`std::invalid_argument`、品目数が `INT_MAX` 以上なら `std::length_error`。
容量以下には重さ1・価値0の仮品目を加え、余った容量を埋めて厳密版へ帰着する。
仮品目の個数は出力しない。

```cpp
#include "fast/optimization/ProximityKnapsack.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::fast::bounded_knapsack;
    const std::vector<Item> items{ {4,10,2}, {5,12,1}, {3,-1,1} };
    auto exact = solve(9,items,true);
    assert(exact && exact->value == 22);
    assert(exact->take[0] == 1 && exact->take[1] == 1);
    assert(!solve(2,items,true));
    assert(solve(2,items)->value == 0);
}
```

## 仕組み

価値密度の降順に取り、最初に上限まで取れない品目では
容量に収まる最大整数個だけ取って止める。全品目を取り尽くしても容量に
届かない厳密問題は、ここで解なしと分かる。
最初に取れない品目があるとき、ここまでの選択を基準とし、余りを `δ` とすると、
`0 <= δ < W`。余りが0なら分割可能な緩和でも最適なので、そのまま返す。
余りが正なら、基準から外す品物と新たに取る品物を別々に考える。

基準との差分個数が最小の最適解を選ぶ。
追加の重さを正、除外の重さを負として差分を並べる。
総和は `δ`。もし非空の差分部分集合の和が0なら、同じ重さを
基準へ戻せる。除外側は追加側以上の価値密度なので、価値を減らさず
差分個数を減らせて矛盾する。
部分和が正なら負を、そうでなければ正を選んで並べると、部分和は
`[1-W,W]` に留まる。一方が尽きた後も最終値 `δ` まで単調に進む。
部分和が重複できないため差分は高々 `2W-1` 個。
差分の絶対重さの合計は高々 `W(2W-1)` で、その差は `δ` なので、
追加・除外それぞれの総重さは `W²` 以下で足りる。

追加側と除外側で重さごとに品目をまとめる。同じ重さの最良 `k` 個の
価値は利得を降順に取った接頭和で、離散凹列となる。
剰余類ごとの DP 遷移は凹列との max-plus 畳み込みなので、
最小添字の最適列が行に対して単調となり、分割統治で計算できる。
到達不能の行は最初の合法列を選ぶ。合法列範囲の両端は行とともに
単調で、到達可能な前行の最適列が到達不能行の範囲に残ることはない。
その左端は次の到達可能行の合法列より右にもならないので、
到達不能でも分割統治の単調性は壊れない。

除外重量 `x` と追加重量 `x+δ` の最良の組を選ぶ。
復元は Hirschberg 型で、品目の重さグループを半分に分けて表を
必要重量まで再計算し、左右の最適な重量の分け方だけ残して再帰する。

## 計算量と数値範囲

品目数 `N`、有効な重さの種類数を `G <= W` とすると、
時間 `O(N log N + GC log C)`、領域 `O(N+C)`。
復元の再帰レベルでは部分問題の目標重量の和が増えず、
各部分問題のグループ数は半分ずつになるため同じ時間上界。
DPの分割統治・復元のスタックは対数深さ。
実際の有効重さの上限が大きい場合は、通常の容量DPや別方式が適する。

使用数は正の整数重さから合計で容量以下。絶対値が高々 `2^63` の価値を
最大でも `2^63-1` 個加えるため、答えの絶対値は `2^126` 未満になる。
DPの中間値は1行の添字上限からさらに小さく、到達不能の印
`-2^126` とは衝突しない。密度比較の交差積や、最小の64ビット値を
除外利得にする際の符号反転も128ビットで行う。

## 実測

Linux GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、各3シード中央値。
表は**本実装／容量添字の単調キューDP**の順。
厳密容量・容量以下を交互に実行し、本実装は解の復元と検証込み、
比較側は最適値を求める時間。全て貪欲後の余りを1にした。

| 容量と最大重さ | 回数 | 本実装 | 容量DP |
| --- | ---: | ---: | ---: |
| 40、W=6 | 2,000 | 10.4 ms | 6.46 ms |
| 約2,000、W=30 | 40 | 17.6 ms | 23.2 ms |
| 約10万、W=40 | 4 | 4.64 ms | 200 ms |
| 約10の15乗、W=100 | 2 | 46.5 ms | 未計測 |
| 符号付き64ビット上限付近、W=250 | 2 | 864 ms（約6.5 MiB） | 未計測 |

重さ1の入力品目を除き、重さ2を外して重さ3を足す最適修正が必要な
別の構造化入力では、上限付近・W=250の2回が1.26秒。
どちらの大容量例も価値密度による上界と構成解で正確な最適値を照合した。
分布によって表の有効状態や復元コストは変わり、小容量なら通常DPが速いこともある。
一般の組合せは独立全列挙で検証した。直接対応するオンライン提出は行っていない。
