---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/active_hull.cpp
    title: tests/active_hull.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/ActiveHull.hpp
  bundledCode: "#line 2 \"fast/geometry/ActiveHull.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Pre-register points, then toggle\
    \ each ID. Exact even on vertical sides:\n// the internal horizontal axis is x\
    \ + epsilon*y for positive infinitesimal epsilon.\nclass ActiveHull {\npublic:\n\
    \    using Point = std::pair<std::int32_t,std::int32_t>;\n\nprivate:\n    using\
    \ Wide = __int128_t;\n    struct Bridge { int a,b; };\n    struct Node {\n   \
    \     int jump = 0, first = 0;\n        Bridge link[2]{};\n    };\n    struct\
    \ Sample { long long dx,dy; Wide h; };\n\n    std::vector<Node> t_;\n    std::vector<Point>\
    \ p_;\n    std::vector<int> group_;\n    std::vector<unsigned char> active_;\n\
    \    std::vector<std::set<int>> ids_;\n    int base_ = 1, count_ = 0;\n\n    void\
    \ check(int id) const {\n        if (id < 0 || id >= int(group_.size())) throw\
    \ std::out_of_range(\"ActiveHull id\");\n    }\n    int below(int x, bool right)\
    \ const { return t_[2*x+right].jump; }\n    Wide height(int i, int split, long\
    \ long dx, long long dy) const {\n        const auto [x,y] = p_[i];\n        const\
    \ auto [s,h] = p_[split];\n        return (Wide(y)-h)*dx + (Wide(s)-x)*dy;\n \
    \   }\n    Sample sample(int x, int split, int upper) const {\n        auto [a,b]\
    \ = t_[x].link[upper];\n        long long dx = 1LL*p_[b].first-p_[a].first;\n\
    \        long long dy = 1LL*p_[b].second-p_[a].second;\n        return {dx,dy,height(a,split,dx,dy)};\n\
    \    }\n    // Find the common tangent across a split. Keep the INNER endpoint\n\
    \    // on each side on equality, so all collinear points survive.\n    Bridge\
    \ bridge(int l, int r, int upper) const {\n        int split = t_[r].first;\n\
    \        for (;;) {\n            if (l >= base_) {\n                if (r >= base_)\
    \ return {l-base_,r-base_};\n                auto b = sample(r,split,upper);\n\
    \                Wide h = height(l-base_,split,b.dx,b.dy)-b.h;\n             \
    \   r = below(r,upper ? h>0 : h<0);\n            } else if (r >= base_) {\n  \
    \              auto a = sample(l,split,upper);\n                Wide h = a.h-height(r-base_,split,a.dx,a.dy);\n\
    \                l = below(l,upper ? h>=0 : h<=0);\n            } else {\n   \
    \             auto a = sample(l,split,upper), b = sample(r,split,upper);\n   \
    \             Wide k = Wide(a.dy)*b.dx-Wide(b.dy)*a.dx;\n                Wide\
    \ h = a.h*b.dx-b.h*a.dx;\n                if (!h) h = a.h*b.dy-b.h*a.dy;\n   \
    \             if (!k && !h) {\n                    l = below(l,true);\n      \
    \              r = below(r,false);\n                } else {\n               \
    \     bool steeper = upper ? k<=0 : k>=0;\n                    bool lower = upper\
    \ ? h>0 : h<0;\n                    if (steeper != lower) l = below(l,lower);\n\
    \                    else r = below(r,lower);\n                }\n           \
    \ }\n        }\n    }\n    void pull(int x) {\n        int l = below(x,false),\
    \ r = below(x,true);\n        if (!l || !r) {\n            t_[x].jump = l ? l\
    \ : r;\n            return;\n        }\n        t_[x].jump = x;\n        t_[x].first\
    \ = t_[l].first;\n        for (int d=0; d<2; ++d) t_[x].link[d] = bridge(l,r,d);\n\
    \    }\n    void emit(int x, int d, int lo, int hi, std::vector<int>& out) const\
    \ {\n        if (x >= base_) {\n            out.push_back(x-base_);\n        \
    \    return;\n        }\n        auto [a,b] = t_[x].link[d];\n        if (lo <=\
    \ a) emit(below(x,false),d,lo,std::min(a,hi),out);\n        if (hi >= b) emit(below(x,true),d,std::max(b,lo),hi,out);\n\
    \    }\npublic:\n    explicit ActiveHull(const std::vector<Point>& points, bool\
    \ initially_active=true) {\n        if (points.size() > INT_MAX/4) throw std::length_error(\"\
    ActiveHull size\");\n        int n = int(points.size());\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ a,int b) {\n            return points[a] == points[b] ? a<b : points[a]<points[b];\n\
    \        });\n        group_.resize(n);\n        active_.assign(n,initially_active);\n\
    \        for (int i : order) {\n            if (p_.empty() || p_.back() != points[i])\
    \ p_.push_back(points[i]);\n            group_[i] = int(p_.size())-1;\n      \
    \  }\n        ids_.resize(p_.size());\n        while (base_ < int(p_.size()))\
    \ base_ *= 2;\n        t_.resize(2*base_);\n        for (int i=0; i<int(p_.size());\
    \ ++i) t_[base_+i].first = i;\n        if (initially_active) {\n            count_\
    \ = n;\n            for (int i : order) {\n                int g = group_[i];\n\
    \                ids_[g].insert(ids_[g].end(),i);\n                t_[base_+g].jump\
    \ = base_+g;\n            }\n            for (int i=base_-1; i; --i) pull(i);\n\
    \        }\n    }\n    int size() const { return count_; }\n    bool is_active(int\
    \ id) const { check(id); return active_[id]; }\n    bool set_active(int id, bool\
    \ enabled) {\n        check(id);\n        if (active_[id] == enabled) return false;\n\
    \        int g = group_[id];\n        if (enabled) ids_[g].insert(id);\n     \
    \   else ids_[g].erase(id);\n        active_[id] = enabled;\n        count_ +=\
    \ enabled ? 1 : -1;\n        int x = base_+g;\n        if (bool(t_[x].jump) ==\
    \ !ids_[g].empty()) return true;\n        t_[x].jump = enabled ? x : 0;\n    \
    \    for (x/=2; x; x/=2) pull(x);\n        return true;\n    }\n\n    // Minimize\
    \ a*x+b*y; ties in increasing (x,y,id).\n    std::optional<int> minimum(long long\
    \ a, long long b) const {\n        int x = t_[1].jump;\n        if (!x) return\
    \ std::nullopt;\n        auto cost = [&](int g) { return Wide(a)*p_[g].first+Wide(b)*p_[g].second;\
    \ };\n        while (x < base_) {\n            auto [l,r] = t_[x].link[b<0];\n\
    \            x = below(x,cost(r)<cost(l));\n        }\n        return *ids_[x-base_].begin();\n\
    \    }\n\n    // CCW starting with the lexicographic minimum. All collinear: ascending.\n\
    \    std::vector<int> boundary() const {\n        int root = t_[1].jump;\n   \
    \     if (!root) return {};\n        std::vector<int> lower,upper,answer;\n  \
    \      emit(root,0,0,int(p_.size())-1,lower);\n        emit(root,1,0,int(p_.size())-1,upper);\n\
    \        auto append = [&](int g) {\n            for (int i : ids_[g]) answer.push_back(i);\n\
    \        };\n        for (int g : lower) append(g);\n        if (lower != upper)\n\
    \            for (int i=int(upper.size())-2; i>0; --i) append(upper[i]);\n   \
    \     return answer;\n    }\n\n    // Remove one entire layer. Touch each affected\
    \ internal node only once.\n    std::vector<int> peel_boundary() {\n        auto\
    \ answer = boundary();\n        std::vector<int> dirty;\n        dirty.reserve(answer.size());\n\
    \        for (int id : answer) {\n            int g = group_[id], x = base_+g;\n\
    \            active_[id] = 0;\n            if (t_[x].jump) {\n               \
    \ t_[x].jump = 0;\n                ids_[g].clear();\n                dirty.push_back(x);\n\
    \            }\n        }\n        count_ -= int(answer.size());\n        std::sort(dirty.begin(),dirty.end());\n\
    \        while (!dirty.empty() && dirty[0] > 1) {\n            int used = 0;\n\
    \            for (int x : dirty) {\n                int p = x/2;\n           \
    \     if (used && dirty[used-1] == p) continue;\n                dirty[used++]\
    \ = p;\n                pull(p);\n            }\n            dirty.resize(used);\n\
    \        }\n        return answer;\n    }\n};\n\ninline std::vector<int> convex_layers(const\
    \ std::vector<ActiveHull::Point>& points) {\n    ActiveHull hull(points);\n  \
    \  std::vector<int> layer(points.size());\n    for (int d=1; hull.size(); ++d)\
    \ {\n        for (int i : hull.peel_boundary()) layer[i] = d;\n    }\n    return\
    \ layer;\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/ActiveHull.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/ActiveHull.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstdint>\n#include <numeric>\n#include\
    \ <optional>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast {\n\n// Pre-register points, then toggle each\
    \ ID. Exact even on vertical sides:\n// the internal horizontal axis is x + epsilon*y\
    \ for positive infinitesimal epsilon.\nclass ActiveHull {\npublic:\n    using\
    \ Point = std::pair<std::int32_t,std::int32_t>;\n\nprivate:\n    using Wide =\
    \ __int128_t;\n    struct Bridge { int a,b; };\n    struct Node {\n        int\
    \ jump = 0, first = 0;\n        Bridge link[2]{};\n    };\n    struct Sample {\
    \ long long dx,dy; Wide h; };\n\n    std::vector<Node> t_;\n    std::vector<Point>\
    \ p_;\n    std::vector<int> group_;\n    std::vector<unsigned char> active_;\n\
    \    std::vector<std::set<int>> ids_;\n    int base_ = 1, count_ = 0;\n\n    void\
    \ check(int id) const {\n        if (id < 0 || id >= int(group_.size())) throw\
    \ std::out_of_range(\"ActiveHull id\");\n    }\n    int below(int x, bool right)\
    \ const { return t_[2*x+right].jump; }\n    Wide height(int i, int split, long\
    \ long dx, long long dy) const {\n        const auto [x,y] = p_[i];\n        const\
    \ auto [s,h] = p_[split];\n        return (Wide(y)-h)*dx + (Wide(s)-x)*dy;\n \
    \   }\n    Sample sample(int x, int split, int upper) const {\n        auto [a,b]\
    \ = t_[x].link[upper];\n        long long dx = 1LL*p_[b].first-p_[a].first;\n\
    \        long long dy = 1LL*p_[b].second-p_[a].second;\n        return {dx,dy,height(a,split,dx,dy)};\n\
    \    }\n    // Find the common tangent across a split. Keep the INNER endpoint\n\
    \    // on each side on equality, so all collinear points survive.\n    Bridge\
    \ bridge(int l, int r, int upper) const {\n        int split = t_[r].first;\n\
    \        for (;;) {\n            if (l >= base_) {\n                if (r >= base_)\
    \ return {l-base_,r-base_};\n                auto b = sample(r,split,upper);\n\
    \                Wide h = height(l-base_,split,b.dx,b.dy)-b.h;\n             \
    \   r = below(r,upper ? h>0 : h<0);\n            } else if (r >= base_) {\n  \
    \              auto a = sample(l,split,upper);\n                Wide h = a.h-height(r-base_,split,a.dx,a.dy);\n\
    \                l = below(l,upper ? h>=0 : h<=0);\n            } else {\n   \
    \             auto a = sample(l,split,upper), b = sample(r,split,upper);\n   \
    \             Wide k = Wide(a.dy)*b.dx-Wide(b.dy)*a.dx;\n                Wide\
    \ h = a.h*b.dx-b.h*a.dx;\n                if (!h) h = a.h*b.dy-b.h*a.dy;\n   \
    \             if (!k && !h) {\n                    l = below(l,true);\n      \
    \              r = below(r,false);\n                } else {\n               \
    \     bool steeper = upper ? k<=0 : k>=0;\n                    bool lower = upper\
    \ ? h>0 : h<0;\n                    if (steeper != lower) l = below(l,lower);\n\
    \                    else r = below(r,lower);\n                }\n           \
    \ }\n        }\n    }\n    void pull(int x) {\n        int l = below(x,false),\
    \ r = below(x,true);\n        if (!l || !r) {\n            t_[x].jump = l ? l\
    \ : r;\n            return;\n        }\n        t_[x].jump = x;\n        t_[x].first\
    \ = t_[l].first;\n        for (int d=0; d<2; ++d) t_[x].link[d] = bridge(l,r,d);\n\
    \    }\n    void emit(int x, int d, int lo, int hi, std::vector<int>& out) const\
    \ {\n        if (x >= base_) {\n            out.push_back(x-base_);\n        \
    \    return;\n        }\n        auto [a,b] = t_[x].link[d];\n        if (lo <=\
    \ a) emit(below(x,false),d,lo,std::min(a,hi),out);\n        if (hi >= b) emit(below(x,true),d,std::max(b,lo),hi,out);\n\
    \    }\npublic:\n    explicit ActiveHull(const std::vector<Point>& points, bool\
    \ initially_active=true) {\n        if (points.size() > INT_MAX/4) throw std::length_error(\"\
    ActiveHull size\");\n        int n = int(points.size());\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ a,int b) {\n            return points[a] == points[b] ? a<b : points[a]<points[b];\n\
    \        });\n        group_.resize(n);\n        active_.assign(n,initially_active);\n\
    \        for (int i : order) {\n            if (p_.empty() || p_.back() != points[i])\
    \ p_.push_back(points[i]);\n            group_[i] = int(p_.size())-1;\n      \
    \  }\n        ids_.resize(p_.size());\n        while (base_ < int(p_.size()))\
    \ base_ *= 2;\n        t_.resize(2*base_);\n        for (int i=0; i<int(p_.size());\
    \ ++i) t_[base_+i].first = i;\n        if (initially_active) {\n            count_\
    \ = n;\n            for (int i : order) {\n                int g = group_[i];\n\
    \                ids_[g].insert(ids_[g].end(),i);\n                t_[base_+g].jump\
    \ = base_+g;\n            }\n            for (int i=base_-1; i; --i) pull(i);\n\
    \        }\n    }\n    int size() const { return count_; }\n    bool is_active(int\
    \ id) const { check(id); return active_[id]; }\n    bool set_active(int id, bool\
    \ enabled) {\n        check(id);\n        if (active_[id] == enabled) return false;\n\
    \        int g = group_[id];\n        if (enabled) ids_[g].insert(id);\n     \
    \   else ids_[g].erase(id);\n        active_[id] = enabled;\n        count_ +=\
    \ enabled ? 1 : -1;\n        int x = base_+g;\n        if (bool(t_[x].jump) ==\
    \ !ids_[g].empty()) return true;\n        t_[x].jump = enabled ? x : 0;\n    \
    \    for (x/=2; x; x/=2) pull(x);\n        return true;\n    }\n\n    // Minimize\
    \ a*x+b*y; ties in increasing (x,y,id).\n    std::optional<int> minimum(long long\
    \ a, long long b) const {\n        int x = t_[1].jump;\n        if (!x) return\
    \ std::nullopt;\n        auto cost = [&](int g) { return Wide(a)*p_[g].first+Wide(b)*p_[g].second;\
    \ };\n        while (x < base_) {\n            auto [l,r] = t_[x].link[b<0];\n\
    \            x = below(x,cost(r)<cost(l));\n        }\n        return *ids_[x-base_].begin();\n\
    \    }\n\n    // CCW starting with the lexicographic minimum. All collinear: ascending.\n\
    \    std::vector<int> boundary() const {\n        int root = t_[1].jump;\n   \
    \     if (!root) return {};\n        std::vector<int> lower,upper,answer;\n  \
    \      emit(root,0,0,int(p_.size())-1,lower);\n        emit(root,1,0,int(p_.size())-1,upper);\n\
    \        auto append = [&](int g) {\n            for (int i : ids_[g]) answer.push_back(i);\n\
    \        };\n        for (int g : lower) append(g);\n        if (lower != upper)\n\
    \            for (int i=int(upper.size())-2; i>0; --i) append(upper[i]);\n   \
    \     return answer;\n    }\n\n    // Remove one entire layer. Touch each affected\
    \ internal node only once.\n    std::vector<int> peel_boundary() {\n        auto\
    \ answer = boundary();\n        std::vector<int> dirty;\n        dirty.reserve(answer.size());\n\
    \        for (int id : answer) {\n            int g = group_[id], x = base_+g;\n\
    \            active_[id] = 0;\n            if (t_[x].jump) {\n               \
    \ t_[x].jump = 0;\n                ids_[g].clear();\n                dirty.push_back(x);\n\
    \            }\n        }\n        count_ -= int(answer.size());\n        std::sort(dirty.begin(),dirty.end());\n\
    \        while (!dirty.empty() && dirty[0] > 1) {\n            int used = 0;\n\
    \            for (int x : dirty) {\n                int p = x/2;\n           \
    \     if (used && dirty[used-1] == p) continue;\n                dirty[used++]\
    \ = p;\n                pull(p);\n            }\n            dirty.resize(used);\n\
    \        }\n        return answer;\n    }\n};\n\ninline std::vector<int> convex_layers(const\
    \ std::vector<ActiveHull::Point>& points) {\n    ActiveHull hull(points);\n  \
    \  std::vector<int> layer(points.size());\n    for (int d=1; hull.size(); ++d)\
    \ {\n        for (int i : hull.peel_boundary()) layer[i] = d;\n    }\n    return\
    \ layer;\n}\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/ActiveHull.hpp
  requiredBy:
  - tests/active_hull.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-convex-layers.test.cpp
documentation_of: fast/geometry/ActiveHull.hpp
layout: document
title: "\u9759\u7684\u5EA7\u6A19\u306E\u70B9\u6709\u52B9\u5316\u30FB\u7121\u52B9\u5316\
  \u4ED8\u304D\u52D5\u7684\u51F8\u5305\u3068\u51F8\u5C64\u5206\u89E3"
---

先に座標を登録し、ID ごとに有効・無効を切り替えながら凸包を管理する。線形目的の最小値を実現する点の取得、境界の列挙と一括除去に対応する。未登録座標の追加や座標の編集は扱わない。

## API

名前空間は `eez::fast`。点は `ActiveHull::Point=std::pair<std::int32_t,std::int32_t>`。

- `ActiveHull(points, initially_active=true)`: 0-index ID は入力順。同一座標の複数 ID を独立に管理する。登録数が `INT_MAX/4` を超えると `std::length_error`。
- `size()`, `is_active(id)`: 有効 ID 数と指定 ID の状態。
- `set_active(id, enabled)`: 状態を変更した場合だけ true。範囲外の ID は `is_active` ともに `std::out_of_range`。
- `minimum(a,b)`: 符号付き 64 bit の係数に対する $$ax+by$$ の最小点の ID（空なら `nullopt`）。同点なら `(x,y,id)` の辞書順最小。
- `boundary()`: 凸包境界上の全有効 ID。辞書順最小座標から反時計回り。辺の途中にある点も含む。同じ座標の ID は昇順、全点が共線なら全体を `(x,y,id)` 昇順。空なら空配列。
- `peel_boundary()`: 同じ順で現在の境界を返し、その境界の ID をすべて無効化。あとで個別に再有効化できる。
- `convex_layers(points)`: 現在の境界を繰り返し剥がし、入力順に層を返す。最外層は 1、同一座標は同層。

```cpp
#include "fast/geometry/ActiveHull.hpp"
#include <cassert>
int main(){
    using eez::fast::ActiveHull;
    std::vector<ActiveHull::Point> points = { {0,0}, {4,0}, {0,4}, {1,1}, {0,0} };
    ActiveHull hull(points);
    assert(hull.minimum(1,1) == 0);
    assert((hull.peel_boundary() == std::vector<int>{0,4,1,2}));
    assert(hull.minimum(-1,2) == 3 && hull.size() == 1);
    assert(hull.set_active(4,true) && hull.minimum(1,1) == 4);
}
```

## 仕組み

同じ座標を一つにまとめ、座標の辞書順で平衡な区間木を作る。各ノードは子の上側・下側凸鎖を結ぶ橋だけを保持する。空でない子が一つだけならその子へ飛ばす。両子があれば、左鎖の橋までの接頭部と右鎖の橋からの接尾部が併合後の鎖になる。

縦辺を別処理せず、記号的なせん断 $$x'=x+\varepsilon y$$（正の無限小）を使う。これで辞書順の異なる点は $$x'$$ が狭義に増加し、行列式の向きは変わらない。橋探索では分割位置 $$s'$$ における直線の高さを比較する。差分の $$dx'$$ は $$dx+\varepsilon dy$$。傾き比較の交差積では $$dy_1dy_2$$ の無限小項が相殺し、直線の高さの分子 $$(y-y_s)dx'+(s'-x')dy$$ も無限小項が相殺する。高さを比較するため分子に相手の $$dx'$$ を掛けた差では、定数項が 0 のときだけ無限小項を比較する。

下側を例に、傾き $$t$$ に対し左・右各側で $$y+(s'-x')t$$ の最小値を取ると、左は増加、右は非増加。両側の値が一致する傾きが共通接線になる。双方の候補辺の傾きと分割位置での高さを比較すると、少なくとも片側で共通接線の傾きが候補辺より上か下か定まり、凸鎖の一方の子を除外できる。例えば左候補の傾きが右以上で左の高さが右より小さければ、右候補の傾きで左はさらに低いので右探索は傾きの大きい側へ進む。上側は $$y$$ を反転した場合に対応する。片側が点なら同じ高さ比較を使う。同じ直線の場合は左鎖の右寄り、右鎖の左寄りの端を残し、橋と共線な途中の点が外れないようにする。

座標差は絶対値 $$2^{32}$$ 未満、高さの分子は $$2^{65}$$ 未満、高さを分母で交差乗算した比較値も $$2^{98}$$ 未満。符号付き 64 bit 係数による目的値は絶対値 $$2^{96}$$ 以下。すべて符号付き 128 bit で比較する。問い合わせでは橋両端の目的値の比較から、最適点が含まれる側だけを辿る。同値なら左を選ぶので辞書順最小になる。

## 計算量と実測

登録 ID 数 $$n$$。構築 $$O(n\log n)$$、記憶量 $$O(n)$$。橋の更新は木の高さに比例し、単点変更 $$O(\log^2 n)$$、最小点 $$O(\log n)$$。境界に $$k$$ ID があれば列挙は $$O(k\log n)$$。一括除去は影響を受けるノードを各高さで重複なく更新する（総計 $$O(k\log^2 n)$$ 上界）。全層 $$O(n\log^2 n)$$。境界が空なら列挙も除去も定数時間。

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値。1.8 万点で 2,400 回の切替＋支持点、257 回ごとの境界照合は動的版 29.2 ms、全点走査＋Andrew 法 219 ms（別途構築 4.02 ms、全出力一致）。12 点・2 万回、境界を 64 回ごとに求めると動的版 4.67 ms、走査＋Andrew 法 1.83 ms で小規模は直接法が有利。20 万点・20 万回の動的実験では 5.48 秒、約 52 MiB。一部の支持点と 257 回ごとの全境界を独立照合した。

20 万点の全層分解では、バッチで除去する版と境界の各点を個別無効化する版を同じ入力で比較した。乱数点 1.17 秒対 2.56 秒、500×400 格子 0.294 秒対 1.95 秒、5 万層の同心正方形 0.452 秒対 0.783 秒、全点共線 0.0431 秒対 0.192 秒。共線を線形走査で直接確認して単一層を返す専用法は 0.00208 秒で、既知の特殊形状には専用法が有利。

[Library Checker: Convex Layers](https://judge.yosupo.jp/problem/convex_layers) の相異なる点を使う公式 21 ケースをローカル照合した。独立検証の最も遅い例は個別無効化 3.78 秒から一括除去 1.40 秒。重複 ID・切替・最小点の API は独立テストで検証する。
