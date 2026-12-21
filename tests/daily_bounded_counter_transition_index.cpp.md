---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/BoundedCounterTransitionIndex.hpp
    title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u6709\u754C\u30AB\u30A6\u30F3\u30BF\u306E\
      \u5230\u9054\u53EF\u80FD\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/BoundedCounterTransitionIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/BoundedCounterTransitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BoundedCounterTransitionIndex {\npublic:\n \
    \   using Value = std::int64_t;\n    struct Bounds {\n        Value lo,hi;\n \
    \       bool contains(Value v) const { return lo <= v && v <= hi; }\n        friend\
    \ bool operator==(const Bounds&,const Bounds&) = default;\n    };\n    struct\
    \ Step {\n        Bounds delta;\n        Bounds before{0,std::numeric_limits<Value>::max()};\n\
    \        Bounds after{0,std::numeric_limits<Value>::max()};\n    };\n    class\
    \ Relation {\n        friend BoundedCounterTransitionIndex;\n        Bounds from_{1,0},to_{1,0},delta_{1,0};\n\
    \        Relation(Bounds f,Bounds t,Bounds d) : from_(f),to_(t),delta_(d) {}\n\
    \n    public:\n        Relation() = default;\n        bool empty() const { return\
    \ from_.lo > from_.hi; }\n        std::optional<Bounds> inputs() const { if (empty())\
    \ return std::nullopt; return from_; }\n        std::optional<Bounds> outputs()\
    \ const { if (empty()) return std::nullopt; return to_; }\n        std::optional<Bounds>\
    \ deltas() const { if (empty()) return std::nullopt; return delta_; }\n      \
    \  bool reachable(Value x,Value y) const {\n            return from_.contains(x)\
    \ && to_.contains(y) && delta_.contains(y-x);\n        }\n        std::optional<Bounds>\
    \ forward(Value x) const {\n            if (!from_.contains(x)) return std::nullopt;\n\
    \            return Bounds{std::max(to_.lo,x+delta_.lo),std::min(to_.hi,x+delta_.hi)};\n\
    \        }\n        std::optional<Bounds> inverse(Value y) const {\n         \
    \   if (!to_.contains(y)) return std::nullopt;\n            return Bounds{std::max(from_.lo,y-delta_.hi),std::min(from_.hi,y-delta_.lo)};\n\
    \        }\n    };\n\nprivate:\n    std::size_t n_,base_ = 1;\n    Value cap_;\n\
    \    std::vector<Relation> tree_;\n\n    static bool empty(Bounds b) { return\
    \ b.lo > b.hi; }\n    static Bounds intersect(Bounds a,Bounds b) {\n        return\
    \ {std::max(a.lo,b.lo),std::min(a.hi,b.hi)};\n    }\n    static Relation normalize(Bounds\
    \ a,Bounds b,Bounds d) {\n        if (empty(a) || empty(b)) return {};\n     \
    \   d = intersect(d,{b.lo-a.hi,b.hi-a.lo});\n        if (empty(d)) return {};\n\
    \        return Relation(intersect(a,{b.lo-d.hi,b.hi-d.lo}),\n               \
    \         intersect(b,{a.lo+d.lo,a.hi+d.hi}),d);\n    }\n    static Relation join(Relation\
    \ a,Relation b) {\n        if (a.empty() || b.empty()) return {};\n        const\
    \ auto middle = intersect(a.to_,b.from_);\n        if (empty(middle)) return {};\n\
    \        const auto x = intersect(a.from_,{middle.lo-a.delta_.hi,middle.hi-a.delta_.lo});\n\
    \        const auto z = intersect(b.to_,{middle.lo+b.delta_.lo,middle.hi+b.delta_.hi});\n\
    \        return normalize(x,z,{a.delta_.lo+b.delta_.lo,a.delta_.hi+b.delta_.hi});\n\
    \    }\n    Relation identity() const { return Relation({0,cap_},{0,cap_},{0,0});\
    \ }\n    Relation leaf(Step s) const {\n        if (empty(s.delta) || empty(s.before)\
    \ || empty(s.after))\n            throw std::invalid_argument(\"reversed counter\
    \ interval\");\n        return normalize(intersect(s.before,{0,cap_}),intersect(s.after,{0,cap_}),\n\
    \                         intersect(s.delta,{-cap_,cap_}));\n    }\n    void bounds(std::size_t\
    \ l,std::size_t r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    counter step range\");\n    }\n\npublic:\n    explicit BoundedCounterTransitionIndex(Value\
    \ capacity,std::span<const Step> steps)\n        : n_(steps.size()),cap_(capacity)\
    \ {\n        if (cap_ < 0 || cap_ > std::numeric_limits<Value>::max()/2)\n   \
    \         throw std::invalid_argument(\"counter capacity\");\n        while (base_\
    \ < n_) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    counter steps\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_,identity());\n\
    \        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = leaf(steps[i]);\n\
    \        for (auto p = base_; p > 1;) { --p; tree_[p] = join(tree_[2*p],tree_[2*p+1]);\
    \ }\n    }\n    std::size_t size() const { return n_; }\n    Value capacity()\
    \ const { return cap_; }\n\n    void set(std::size_t i,Step s) {\n        if (i\
    \ >= n_) throw std::out_of_range(\"counter step\");\n        auto p = base_+i;\n\
    \        tree_[p] = leaf(s);\n        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);\n\
    \    }\n    Relation relation(std::size_t l,std::size_t r) const {\n        bounds(l,r);\n\
    \        Relation a = identity(), b = identity();\n        for (l += base_,r +=\
    \ base_; l < r; l /= 2,r /= 2) {\n            if (l%2) a = join(a,tree_[l++]);\n\
    \            if (r%2) b = join(tree_[--r],b);\n        }\n        return join(a,b);\n\
    \    }\n    // Returns the lexicographically first state trace (including both\
    \ endpoints).\n    std::optional<std::vector<Value>> restore(std::size_t l,std::size_t\
    \ r,Value x,Value y) const {\n        bounds(l,r);\n        if (x < 0 || x > cap_\
    \ || y < 0 || y > cap_) return std::nullopt;\n        const auto n = r-l;\n  \
    \      std::vector<Bounds> can(n+1);\n        can[n] = {y,y};\n        for (auto\
    \ i = n; i != 0; --i) {\n            const auto& t = tree_[base_+l+i-1];\n   \
    \         const auto after = intersect(t.to_,can[i]);\n            if (empty(after))\
    \ return std::nullopt;\n            can[i-1] = intersect(t.from_,{after.lo-t.delta_.hi,after.hi-t.delta_.lo});\n\
    \            if (empty(can[i-1])) return std::nullopt;\n        }\n        if\
    \ (!can[0].contains(x)) return std::nullopt;\n        std::vector<Value> path(n+1,x);\n\
    \        for (std::size_t i = 1; i <= n; ++i) {\n            const auto& t = tree_[base_+l+i-1];\n\
    \            path[i] = std::max({can[i].lo,t.to_.lo,path[i-1]+t.delta_.lo});\n\
    \        }\n        return path;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 2 \"tests/daily_bounded_counter_transition_index.cpp\"\n\n#include <cassert>\n\
    #line 5 \"tests/daily_bounded_counter_transition_index.cpp\"\n#include <array>\n\
    #line 8 \"tests/daily_bounded_counter_transition_index.cpp\"\n#include <random>\n\
    #include <utility>\n#line 11 \"tests/daily_bounded_counter_transition_index.cpp\"\
    \n\nusing Tree = eez::daily::BoundedCounterTransitionIndex;\nusing V = Tree::Value;\n\
    using S = Tree::Step;\nusing B = Tree::Bounds;\n\nstatic bool check_step(S s,V\
    \ a,V b) {\n    return s.before.contains(a) && s.after.contains(b) && s.delta.contains(b-a);\n\
    }\nstatic std::optional<std::vector<V>> naive_path(const std::vector<S>& a,\n\
    \                                                int l,int r,int c,V x,V y) {\n\
    \    std::vector<std::optional<std::vector<V>>> cur(c+1), next(c+1);\n    cur[x]\
    \ = std::vector<V>{x};\n    for (int i = l; i < r; ++i) {\n        for (int j\
    \ = 0; j <= c; ++j) {\n            next[j].reset();\n            for (int k =\
    \ 0; k <= c; ++k) if (cur[k] && check_step(a[i],k,j)) {\n                auto\
    \ v = *cur[k];\n                v.push_back(j);\n                if (!next[j]\
    \ || v < *next[j]) next[j] = std::move(v);\n            }\n        }\n       \
    \ next.swap(cur);\n    }\n    return cur[y];\n}\nstatic void check(const Tree&\
    \ d,const std::vector<S>& a,int l,int r,int c,bool all_traces) {\n    const auto\
    \ q = d.relation(l,r);\n    std::vector<std::optional<B>> inverse(c+1);\n    std::optional<B>\
    \ from, to, delta;\n    const auto extend = [](std::optional<B>& v,V x) {\n  \
    \      if (!v) v = B{x,x};\n        else { v->lo = std::min(v->lo,x); v->hi =\
    \ std::max(v->hi,x); }\n    };\n    for (int x = 0; x <= c; ++x) {\n        std::vector<bool>\
    \ cur(c+1,false);\n        cur[x] = true;\n        for (int i = l; i < r; ++i)\
    \ {\n            std::vector<bool> next(c+1,false);\n            for (int y =\
    \ 0; y <= c; ++y)\n                for (int z = 0; z <= c; ++z)\n            \
    \        if (cur[z] && check_step(a[i],z,y)) next[y] = true;\n            cur.swap(next);\n\
    \        }\n        std::optional<B> forward;\n        for (int y = 0; y <= c;\
    \ ++y) {\n            assert(q.reachable(x,y) == cur[y]);\n            if (all_traces\
    \ || (x+y)%5 == 0) {\n                const auto w = d.restore(l,r,x,y);\n   \
    \             assert(w.has_value() == cur[y]);\n                if (w) assert(w\
    \ == naive_path(a,l,r,c,x,y));\n            }\n            if (!cur[y]) continue;\n\
    \            extend(forward,y);\n            extend(inverse[y],x);\n         \
    \   extend(from,x);\n            extend(to,y);\n            extend(delta,y-x);\n\
    \        }\n        assert(q.forward(x) == forward);\n    }\n    for (int y =\
    \ 0; y <= c; ++y) assert(q.inverse(y) == inverse[y]);\n    assert(q.empty() ==\
    \ !from && q.inputs() == from && q.outputs() == to && q.deltas() == delta);\n\
    }\nint main() {\n    const S symbols[] = {{{-1,-1}},{{0,0}},{{1,1}},{{-1,1}},{{0,1},{1,3}},\n\
    \                         {{-1,0},{0,2},{1,3}},{{0,1},{0,0},{1,1}}};\n    for\
    \ (int t = 0; t < 2401; ++t) {\n        std::vector<S> a;\n        int x = t;\n\
    \        for (int i = 0; i < 4; ++i) { a.push_back(symbols[x%7]); x /= 7; }\n\
    \        Tree d(3,a);\n        for (int l = 0; l <= 4; ++l) for (int r = l; r\
    \ <= 4; ++r) check(d,a,l,r,3,true);\n    }\n    std::mt19937 rng(21685);\n   \
    \ const auto gen = [&]() {\n        const auto b = [&]() { auto x = int(rng()%14)-4,y\
    \ = int(rng()%14)-4; return B{std::min(x,y),std::max(x,y)}; };\n        return\
    \ S{b(),b(),b()};\n    };\n    for (int t = 0; t < 470; ++t) {\n        const\
    \ int c = rng()%8, n = 1+rng()%25;\n        std::vector<S> a(n);\n        for\
    \ (auto& x : a) x = gen();\n        Tree d(c,a);\n        for (int j = 0; j <\
    \ 120; ++j) {\n            const auto pos = rng()%n;\n            d.set(pos,a[pos]\
    \ = j%3 ? symbols[rng()%7] : gen());\n            int l = rng()%(n+1), r = rng()%(n+1);\n\
    \            if (r < l) std::swap(l,r);\n            check(d,a,l,r,c,false);\n\
    \        }\n    }\n    constexpr auto max = std::numeric_limits<V>::max(), min\
    \ = std::numeric_limits<V>::min();\n    constexpr V cap = max/2;\n    std::vector<S>\
    \ extreme{{{min,max},{min,max},{min,max}},{{cap,cap}}};\n    Tree d(cap,extreme);\n\
    \    const auto q = d.relation(0,2);\n    assert((q.inputs() == B{0,cap} && q.outputs()\
    \ == B{cap,cap} && q.deltas() == B{0,cap}));\n    assert((d.restore(0,2,cap,cap)\
    \ == std::vector<V>{cap,0,cap}));\n    assert(!q.forward(min) && !q.inverse(max));\n\
    \    d.set(0,{{cap,cap}});\n    assert(d.relation(0,2).empty());\n    bool bad\
    \ = false;\n    try { d.set(0,{{1,0}}); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad && d.relation(0,2).empty());\n    const auto\
    \ temperature = [](V start, const std::vector<std::array<V,3>>& clients) {\n \
    \       V previous = 0;\n        constexpr V shift = 1000000000;\n        std::vector<S>\
    \ steps;\n        for (auto [t,l,r] : clients) {\n            steps.push_back({{previous-t,t-previous},{0,2*shift},{l+shift,r+shift}});\n\
    \            previous = t;\n        }\n        return Tree(2*shift,steps).relation(0,steps.size()).forward(start+shift).has_value();\n\
    \    };\n    assert(temperature(0,{{5,1,2},{7,3,5},{10,-1,0}}));\n    assert(!temperature(12,{{5,7,10},{10,16,20}}));\n\
    \    assert(temperature(-100,{{100,0,0},{100,-50,50},{200,100,100}}));\n    assert(!temperature(100,{{99,-100,0}}));\n\
    \n    const std::vector<S> large(200000,{{1,2}});\n    Tree e(500000,large);\n\
    \    assert((e.relation(0,200000).forward(0) == B{200000,400000}));\n    const\
    \ auto w = e.restore(0,200000,0,300000);\n    assert(w && (*w)[100000] == 100000\
    \ && (*w)[199999] == 299998);\n}\n"
  code: "#include \"../daily/data-structure/BoundedCounterTransitionIndex.hpp\"\n\n\
    #include <cassert>\n#include <algorithm>\n#include <array>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <utility>\n#include <vector>\n\
    \nusing Tree = eez::daily::BoundedCounterTransitionIndex;\nusing V = Tree::Value;\n\
    using S = Tree::Step;\nusing B = Tree::Bounds;\n\nstatic bool check_step(S s,V\
    \ a,V b) {\n    return s.before.contains(a) && s.after.contains(b) && s.delta.contains(b-a);\n\
    }\nstatic std::optional<std::vector<V>> naive_path(const std::vector<S>& a,\n\
    \                                                int l,int r,int c,V x,V y) {\n\
    \    std::vector<std::optional<std::vector<V>>> cur(c+1), next(c+1);\n    cur[x]\
    \ = std::vector<V>{x};\n    for (int i = l; i < r; ++i) {\n        for (int j\
    \ = 0; j <= c; ++j) {\n            next[j].reset();\n            for (int k =\
    \ 0; k <= c; ++k) if (cur[k] && check_step(a[i],k,j)) {\n                auto\
    \ v = *cur[k];\n                v.push_back(j);\n                if (!next[j]\
    \ || v < *next[j]) next[j] = std::move(v);\n            }\n        }\n       \
    \ next.swap(cur);\n    }\n    return cur[y];\n}\nstatic void check(const Tree&\
    \ d,const std::vector<S>& a,int l,int r,int c,bool all_traces) {\n    const auto\
    \ q = d.relation(l,r);\n    std::vector<std::optional<B>> inverse(c+1);\n    std::optional<B>\
    \ from, to, delta;\n    const auto extend = [](std::optional<B>& v,V x) {\n  \
    \      if (!v) v = B{x,x};\n        else { v->lo = std::min(v->lo,x); v->hi =\
    \ std::max(v->hi,x); }\n    };\n    for (int x = 0; x <= c; ++x) {\n        std::vector<bool>\
    \ cur(c+1,false);\n        cur[x] = true;\n        for (int i = l; i < r; ++i)\
    \ {\n            std::vector<bool> next(c+1,false);\n            for (int y =\
    \ 0; y <= c; ++y)\n                for (int z = 0; z <= c; ++z)\n            \
    \        if (cur[z] && check_step(a[i],z,y)) next[y] = true;\n            cur.swap(next);\n\
    \        }\n        std::optional<B> forward;\n        for (int y = 0; y <= c;\
    \ ++y) {\n            assert(q.reachable(x,y) == cur[y]);\n            if (all_traces\
    \ || (x+y)%5 == 0) {\n                const auto w = d.restore(l,r,x,y);\n   \
    \             assert(w.has_value() == cur[y]);\n                if (w) assert(w\
    \ == naive_path(a,l,r,c,x,y));\n            }\n            if (!cur[y]) continue;\n\
    \            extend(forward,y);\n            extend(inverse[y],x);\n         \
    \   extend(from,x);\n            extend(to,y);\n            extend(delta,y-x);\n\
    \        }\n        assert(q.forward(x) == forward);\n    }\n    for (int y =\
    \ 0; y <= c; ++y) assert(q.inverse(y) == inverse[y]);\n    assert(q.empty() ==\
    \ !from && q.inputs() == from && q.outputs() == to && q.deltas() == delta);\n\
    }\nint main() {\n    const S symbols[] = {{{-1,-1}},{{0,0}},{{1,1}},{{-1,1}},{{0,1},{1,3}},\n\
    \                         {{-1,0},{0,2},{1,3}},{{0,1},{0,0},{1,1}}};\n    for\
    \ (int t = 0; t < 2401; ++t) {\n        std::vector<S> a;\n        int x = t;\n\
    \        for (int i = 0; i < 4; ++i) { a.push_back(symbols[x%7]); x /= 7; }\n\
    \        Tree d(3,a);\n        for (int l = 0; l <= 4; ++l) for (int r = l; r\
    \ <= 4; ++r) check(d,a,l,r,3,true);\n    }\n    std::mt19937 rng(21685);\n   \
    \ const auto gen = [&]() {\n        const auto b = [&]() { auto x = int(rng()%14)-4,y\
    \ = int(rng()%14)-4; return B{std::min(x,y),std::max(x,y)}; };\n        return\
    \ S{b(),b(),b()};\n    };\n    for (int t = 0; t < 470; ++t) {\n        const\
    \ int c = rng()%8, n = 1+rng()%25;\n        std::vector<S> a(n);\n        for\
    \ (auto& x : a) x = gen();\n        Tree d(c,a);\n        for (int j = 0; j <\
    \ 120; ++j) {\n            const auto pos = rng()%n;\n            d.set(pos,a[pos]\
    \ = j%3 ? symbols[rng()%7] : gen());\n            int l = rng()%(n+1), r = rng()%(n+1);\n\
    \            if (r < l) std::swap(l,r);\n            check(d,a,l,r,c,false);\n\
    \        }\n    }\n    constexpr auto max = std::numeric_limits<V>::max(), min\
    \ = std::numeric_limits<V>::min();\n    constexpr V cap = max/2;\n    std::vector<S>\
    \ extreme{{{min,max},{min,max},{min,max}},{{cap,cap}}};\n    Tree d(cap,extreme);\n\
    \    const auto q = d.relation(0,2);\n    assert((q.inputs() == B{0,cap} && q.outputs()\
    \ == B{cap,cap} && q.deltas() == B{0,cap}));\n    assert((d.restore(0,2,cap,cap)\
    \ == std::vector<V>{cap,0,cap}));\n    assert(!q.forward(min) && !q.inverse(max));\n\
    \    d.set(0,{{cap,cap}});\n    assert(d.relation(0,2).empty());\n    bool bad\
    \ = false;\n    try { d.set(0,{{1,0}}); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad && d.relation(0,2).empty());\n    const auto\
    \ temperature = [](V start, const std::vector<std::array<V,3>>& clients) {\n \
    \       V previous = 0;\n        constexpr V shift = 1000000000;\n        std::vector<S>\
    \ steps;\n        for (auto [t,l,r] : clients) {\n            steps.push_back({{previous-t,t-previous},{0,2*shift},{l+shift,r+shift}});\n\
    \            previous = t;\n        }\n        return Tree(2*shift,steps).relation(0,steps.size()).forward(start+shift).has_value();\n\
    \    };\n    assert(temperature(0,{{5,1,2},{7,3,5},{10,-1,0}}));\n    assert(!temperature(12,{{5,7,10},{10,16,20}}));\n\
    \    assert(temperature(-100,{{100,0,0},{100,-50,50},{200,100,100}}));\n    assert(!temperature(100,{{99,-100,0}}));\n\
    \n    const std::vector<S> large(200000,{{1,2}});\n    Tree e(500000,large);\n\
    \    assert((e.relation(0,200000).forward(0) == B{200000,400000}));\n    const\
    \ auto w = e.restore(0,200000,0,300000);\n    assert(w && (*w)[100000] == 100000\
    \ && (*w)[199999] == 299998);\n}\n"
  dependsOn:
  - daily/data-structure/BoundedCounterTransitionIndex.hpp
  isVerificationFile: false
  path: tests/daily_bounded_counter_transition_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_bounded_counter_transition_index.cpp
layout: document
redirect_from:
- /library/tests/daily_bounded_counter_transition_index.cpp
- /library/tests/daily_bounded_counter_transition_index.cpp.html
title: tests/daily_bounded_counter_transition_index.cpp
---
