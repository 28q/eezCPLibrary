---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/CanonicalPersistentArray.hpp
    title: "\u5185\u5BB9\u306E\u7B49\u4FA1\u5224\u5B9A\u3068\u4E09\u8005\u30DE\u30FC\
      \u30B8\u304C\u3067\u304D\u308B\u6C38\u7D9A\u914D\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/CanonicalPersistentArray.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/CanonicalPersistentArray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Exact hash-free\
    \ interning of immutable, fixed-coordinate arrays.\ntemplate<class T,class Less\
    \ = std::less<>>\nclass CanonicalPersistentArray {\npublic:\n    using Index =\
    \ std::uint64_t;\n\nprivate:\n    using Id = std::size_t;\n\npublic:\n    class\
    \ Version {\n        friend CanonicalPersistentArray;\n        const CanonicalPersistentArray*\
    \ owner_ = nullptr;\n        Id root_ = 0;\n        Version(const CanonicalPersistentArray*\
    \ owner,Id root) : owner_(owner),root_(root) {}\n    public:\n        Version()\
    \ = default;\n        friend bool operator==(const Version&,const Version&) =\
    \ default;\n    };\n    struct MergeResult {\n        std::optional<Version> version;\n\
    \        std::optional<Index> conflict;\n    };\n\nprivate:\n    struct Node {\n\
    \        const T* uniform = nullptr;\n        Id left = 0,right = 0;\n    };\n\
    \    Index n_;\n    std::map<T,Id,Less> leaves_;\n    std::map<std::pair<Id,Id>,Id>\
    \ forks_;\n    std::vector<Node> nodes_;\n    Id initial_;\n\n    Id leaf(const\
    \ T& value) {\n        auto [it,created] = leaves_.try_emplace(value,nodes_.size());\n\
    \        if (created) {\n            try { nodes_.push_back({std::addressof(it->first),0,0});\
    \ }\n            catch (...) { leaves_.erase(it); throw; }\n        }\n      \
    \  return it->second;\n    }\n    Id branch(Id l,Id r) {\n        if (l == r &&\
    \ nodes_[l].uniform) return l;\n        auto [it,created] = forks_.try_emplace(std::pair{l,r},nodes_.size());\n\
    \        if (created) {\n            try { nodes_.push_back({nullptr,l,r}); }\n\
    \            catch (...) { forks_.erase(it); throw; }\n        }\n        return\
    \ it->second;\n    }\n    Id child(Id v,bool right) const {\n        return nodes_[v].uniform\
    \ ? v : right ? nodes_[v].right : nodes_[v].left;\n    }\n    void check(Version\
    \ v) const {\n        if (v.owner_ != this) throw std::invalid_argument(\"foreign\
    \ canonical array version\");\n    }\n    void bounds(Index l,Index r) const {\n\
    \        if (l > r || r > n_) throw std::out_of_range(\"canonical array range\"\
    );\n    }\n    Id overlay(Id dst,Id src,Index a,Index b,Index l,Index r) {\n \
    \       if (dst == src || b <= l || r <= a) return dst;\n        if (l <= a &&\
    \ b <= r) return src;\n        const auto m = a+(b-a)/2;\n        const auto lower\
    \ = overlay(child(dst,false),child(src,false),a,m,l,r);\n        const auto upper\
    \ = overlay(child(dst,true),child(src,true),m,b,l,r);\n        return branch(lower,upper);\n\
    \    }\n    std::optional<Index> first(Id x,Id y,Index a,Index b,Index l,Index\
    \ r) const {\n        if (x == y || b <= l || r <= a) return std::nullopt;\n \
    \       if (nodes_[x].uniform && nodes_[y].uniform) return std::max(a,l);\n  \
    \      const auto m = a+(b-a)/2;\n        if (auto p = first(child(x,false),child(y,false),a,m,l,r))\
    \ return p;\n        return first(child(x,true),child(y,true),m,b,l,r);\n    }\n\
    \    std::optional<Index> conflict(Id o,Id x,Id y,Index a,Index b,Index l,Index\
    \ r) const {\n        if (o == x || o == y || x == y || b <= l || r <= a) return\
    \ std::nullopt;\n        if (nodes_[o].uniform && nodes_[x].uniform && nodes_[y].uniform)\
    \ return std::max(a,l);\n        const auto m = a+(b-a)/2;\n        if (auto p\
    \ = conflict(child(o,false),child(x,false),child(y,false),a,m,l,r)) return p;\n\
    \        return conflict(child(o,true),child(x,true),child(y,true),m,b,l,r);\n\
    \    }\n    Id meld(Id o,Id x,Id y,Index a,Index b,Index l,Index r) {\n      \
    \  if (b <= l || r <= a) return o;\n        if (o == x) return overlay(o,y,a,b,l,r);\n\
    \        if (o == y || x == y) return overlay(o,x,a,b,l,r);\n        const auto\
    \ m = a+(b-a)/2;\n        const auto lower = meld(child(o,false),child(x,false),child(y,false),a,m,l,r);\n\
    \        const auto upper = meld(child(o,true),child(x,true),child(y,true),m,b,l,r);\n\
    \        return branch(lower,upper);\n    }\n\npublic:\n    explicit CanonicalPersistentArray(Index\
    \ n,const T& value,Less less = {})\n        : n_(n),leaves_(std::move(less)),initial_(leaf(value))\
    \ {}\n    CanonicalPersistentArray(const CanonicalPersistentArray&) = delete;\n\
    \    CanonicalPersistentArray& operator=(const CanonicalPersistentArray&) = delete;\n\
    \n    Index size() const { return n_; }\n    std::size_t nodes() const { return\
    \ nodes_.size(); }\n    Version initial() const { return Version(this,initial_);\
    \ }\n    const T& get(Version v,Index i) const {\n        check(v);\n        if\
    \ (i >= n_) throw std::out_of_range(\"canonical array index\");\n        Index\
    \ a = 0,b = n_;\n        auto p = v.root_;\n        while (!nodes_[p].uniform)\
    \ {\n            const auto m = a+(b-a)/2;\n            if (i < m) { p = nodes_[p].left;\
    \ b = m; }\n            else { p = nodes_[p].right; a = m; }\n        }\n    \
    \    return *nodes_[p].uniform;\n    }\n    Version fill(Version v,Index l,Index\
    \ r,const T& value) {\n        check(v);\n        bounds(l,r);\n        return\
    \ l == r ? v : Version(this,overlay(v.root_,leaf(value),0,n_,l,r));\n    }\n \
    \   Version set(Version v,Index i,const T& value) {\n        if (i >= n_) throw\
    \ std::out_of_range(\"canonical array index\");\n        return fill(v,i,i+1,value);\n\
    \    }\n    Version copy(Version dst,Version src,Index l,Index r) {\n        check(dst);\n\
    \        check(src);\n        bounds(l,r);\n        return l == r ? dst : Version(this,overlay(dst.root_,src.root_,0,n_,l,r));\n\
    \    }\n    std::optional<Index> first_difference(Version x,Version y,Index l,Index\
    \ r) const {\n        check(x);\n        check(y);\n        bounds(l,r);\n   \
    \     if (l == r) return std::nullopt;\n        return first(x.root_,y.root_,0,n_,l,r);\n\
    \    }\n    MergeResult merge(Version base,Version left,Version right,Index l,Index\
    \ r) {\n        check(base);\n        check(left);\n        check(right);\n  \
    \      bounds(l,r);\n        if (l == r) return {base,std::nullopt};\n       \
    \ if (auto p = conflict(base.root_,left.root_,right.root_,0,n_,l,r)) return {std::nullopt,p};\n\
    \        return {Version(this,meld(base.root_,left.root_,right.root_,0,n_,l,r)),std::nullopt};\n\
    \    }\n    MergeResult merge(Version base,Version left,Version right) {\n   \
    \     return merge(base,left,right,0,n_);\n    }\n};\n\n}  // namespace eez::daily\n\
    #line 2 \"tests/daily_canonical_persistent_array.cpp\"\n\n#line 4 \"tests/daily_canonical_persistent_array.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <numeric>\n#line 10 \"tests/daily_canonical_persistent_array.cpp\"\
    \n#include <random>\n#line 12 \"tests/daily_canonical_persistent_array.cpp\"\n\
    \nusing I = eez::daily::CanonicalPersistentArray<int>;\nstruct State { I::Version\
    \ v; std::vector<int> oracle; };\n\nstatic State patch(I& p,State dst,const State&\
    \ src,std::size_t l,std::size_t r) {\n    dst.v = p.copy(dst.v,src.v,l,r);\n \
    \   for (auto i = l; i < r; ++i) dst.oracle[i] = src.oracle[i];\n    return dst;\n\
    }\nstatic State independent_merge(I& p,const State& o,const State& a,const State&\
    \ b,\n                               std::size_t l,std::size_t r) {\n    auto\
    \ ref = o.oracle;\n    std::optional<std::size_t> conflict;\n    for (auto i =\
    \ l; i < r; ++i) {\n        if (a.oracle[i] == o.oracle[i]) ref[i] = b.oracle[i];\n\
    \        else if (b.oracle[i] == o.oracle[i] || a.oracle[i] == b.oracle[i]) ref[i]\
    \ = a.oracle[i];\n        else { conflict = i; break; }\n    }\n    const auto\
    \ nodes = p.nodes();\n    auto got = p.merge(o.v,a.v,b.v,l,r);\n    assert(got.conflict\
    \ == conflict);\n    if (conflict) {\n        assert(!got.version && nodes ==\
    \ p.nodes());\n        return o;\n    }\n    assert(got.version);\n    return\
    \ {*got.version,std::move(ref)};\n}\nstatic void check(I& p,const State& a,const\
    \ State& b,std::size_t l,std::size_t r) {\n    std::optional<I::Index> first;\n\
    \    for (auto i = l; i < r; ++i) if (a.oracle[i] != b.oracle[i]) { first = i;\
    \ break; }\n    assert((a.v == b.v) == (a.oracle == b.oracle));\n    assert(p.first_difference(a.v,b.v,l,r)\
    \ == first);\n    for (std::size_t i = 0; i < a.oracle.size(); ++i) assert(p.get(a.v,i)\
    \ == a.oracle[i]);\n}\nint main() {\n    I empty(0,2);\n    const auto v0 = empty.initial();\n\
    \    assert(empty.fill(v0,0,0,5) == v0 && empty.merge(v0,v0,v0).version == v0);\n\
    \    I foreign(0,2);\n    bool bad = false;\n    try { (void)empty.copy(v0,foreign.initial(),0,0);\
    \ }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    const auto abs_cmp = [](int a,int b){return (a<0?-a:a)<(b<0?-b:b);};\n  \
    \  eez::daily::CanonicalPersistentArray<int,decltype(abs_cmp)> equivalent(6,2,abs_cmp);\n\
    \    assert(equivalent.fill(equivalent.initial(),1,4,-2) == equivalent.initial());\n\
    \n    for (int n = 1; n <= 5; ++n) {\n        I p(n,0);\n        std::vector<State>\
    \ candidates;\n        for (int mask = 0; mask < (1<<n); ++mask) {\n         \
    \   const auto v0n = p.initial();\n            State x{v0n,std::vector<int>(n)};\n\
    \            for (int i = 0; i < n; ++i) x.v = p.set(x.v,i,x.oracle[i] = (mask>>i)&1);\n\
    \            auto backward = v0n;\n            for (int i = n; i-- > 0;) backward\
    \ = p.set(backward,i,x.oracle[i]);\n            assert(backward == x.v);\n   \
    \         candidates.push_back(std::move(x));\n        }\n        for (const auto&\
    \ a : candidates) for (const auto& b : candidates) {\n            for (int l =\
    \ 0; l <= n; ++l) for (int r = l; r <= n; ++r) check(p,a,b,l,r);\n           \
    \ for (const auto& o : candidates) {\n                const auto m = independent_merge(p,o,a,b,0,n);\n\
    \                check(p,m,o,0,n);\n            }\n        }\n    }\n    I three(3,0);\n\
    \    std::vector<State> ternary;\n    for (int mask = 0; mask < 27; ++mask) {\n\
    \        auto v = three.initial();\n        std::vector<int> a(3);\n        for\
    \ (int i = 0,x = mask; i < 3; ++i,x /= 3) v = three.set(v,i,a[i]=x%3);\n     \
    \   ternary.push_back({v,std::move(a)});\n    }\n    for (const auto& o : ternary)\
    \ for (const auto& a : ternary) for (const auto& b : ternary)\n        for (int\
    \ l = 0; l <= 3; ++l) for (int r = l; r <= 3; ++r) {\n            const auto m\
    \ = independent_merge(three,o,a,b,l,r);\n            check(three,m,o,0,3);\n \
    \       }\n\n    std::mt19937 rng(625001);\n    for (int t = 0; t < 180; ++t)\
    \ {\n        const auto n = 1+rng()%71;\n        I p(n,0);\n        std::vector<State>\
    \ states{{p.initial(),std::vector<int>(n)}};\n        for (int step = 0; step\
    \ < 560; ++step) {\n            auto l = rng()%(n+1), r = rng()%(n+1);\n     \
    \       if (r < l) std::swap(l,r);\n            const auto a = rng()%states.size(),\
    \ b = rng()%states.size(), o = rng()%states.size();\n            State x = states[a];\n\
    \            if (step%3 == 0) {\n                const int key = int(rng()%9)-4;\n\
    \                x.v = p.fill(x.v,l,r,key);\n                std::fill(x.oracle.begin()+l,x.oracle.begin()+r,key);\n\
    \            } else if (step%3 == 1) x = patch(p,x,states[b],l,r);\n         \
    \   else x = independent_merge(p,states[o],states[a],states[b],l,r);\n       \
    \     check(p,x,states[o],l,r);\n            check(p,states[a],states[b],l,r);\n\
    \            states.push_back(std::move(x));\n        }\n    }\n    constexpr\
    \ auto max = std::numeric_limits<I::Index>::max();\n    I enormous(max,9);\n \
    \   const auto initial = enormous.initial();\n    const auto a = enormous.fill(initial,1,max-1,3);\n\
    \    assert(enormous.first_difference(initial,a,0,max) == 1);\n    const auto\
    \ b = enormous.set(initial,max-1,4);\n    const auto merge = enormous.merge(initial,a,b);\n\
    \    assert(merge.version && enormous.get(*merge.version,max-1) == 4);\n    const\
    \ auto c = enormous.fill(initial,max/2,max,2);\n    assert(enormous.merge(initial,a,c).conflict\
    \ == max/2);\n    assert(enormous.fill(*merge.version,0,max,9) == initial);\n\
    \    assert(enormous.copy(a,b,0,max) == b);\n}\n"
  code: "#include \"../daily/data-structure/CanonicalPersistentArray.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <random>\n#include\
    \ <vector>\n\nusing I = eez::daily::CanonicalPersistentArray<int>;\nstruct State\
    \ { I::Version v; std::vector<int> oracle; };\n\nstatic State patch(I& p,State\
    \ dst,const State& src,std::size_t l,std::size_t r) {\n    dst.v = p.copy(dst.v,src.v,l,r);\n\
    \    for (auto i = l; i < r; ++i) dst.oracle[i] = src.oracle[i];\n    return dst;\n\
    }\nstatic State independent_merge(I& p,const State& o,const State& a,const State&\
    \ b,\n                               std::size_t l,std::size_t r) {\n    auto\
    \ ref = o.oracle;\n    std::optional<std::size_t> conflict;\n    for (auto i =\
    \ l; i < r; ++i) {\n        if (a.oracle[i] == o.oracle[i]) ref[i] = b.oracle[i];\n\
    \        else if (b.oracle[i] == o.oracle[i] || a.oracle[i] == b.oracle[i]) ref[i]\
    \ = a.oracle[i];\n        else { conflict = i; break; }\n    }\n    const auto\
    \ nodes = p.nodes();\n    auto got = p.merge(o.v,a.v,b.v,l,r);\n    assert(got.conflict\
    \ == conflict);\n    if (conflict) {\n        assert(!got.version && nodes ==\
    \ p.nodes());\n        return o;\n    }\n    assert(got.version);\n    return\
    \ {*got.version,std::move(ref)};\n}\nstatic void check(I& p,const State& a,const\
    \ State& b,std::size_t l,std::size_t r) {\n    std::optional<I::Index> first;\n\
    \    for (auto i = l; i < r; ++i) if (a.oracle[i] != b.oracle[i]) { first = i;\
    \ break; }\n    assert((a.v == b.v) == (a.oracle == b.oracle));\n    assert(p.first_difference(a.v,b.v,l,r)\
    \ == first);\n    for (std::size_t i = 0; i < a.oracle.size(); ++i) assert(p.get(a.v,i)\
    \ == a.oracle[i]);\n}\nint main() {\n    I empty(0,2);\n    const auto v0 = empty.initial();\n\
    \    assert(empty.fill(v0,0,0,5) == v0 && empty.merge(v0,v0,v0).version == v0);\n\
    \    I foreign(0,2);\n    bool bad = false;\n    try { (void)empty.copy(v0,foreign.initial(),0,0);\
    \ }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    const auto abs_cmp = [](int a,int b){return (a<0?-a:a)<(b<0?-b:b);};\n  \
    \  eez::daily::CanonicalPersistentArray<int,decltype(abs_cmp)> equivalent(6,2,abs_cmp);\n\
    \    assert(equivalent.fill(equivalent.initial(),1,4,-2) == equivalent.initial());\n\
    \n    for (int n = 1; n <= 5; ++n) {\n        I p(n,0);\n        std::vector<State>\
    \ candidates;\n        for (int mask = 0; mask < (1<<n); ++mask) {\n         \
    \   const auto v0n = p.initial();\n            State x{v0n,std::vector<int>(n)};\n\
    \            for (int i = 0; i < n; ++i) x.v = p.set(x.v,i,x.oracle[i] = (mask>>i)&1);\n\
    \            auto backward = v0n;\n            for (int i = n; i-- > 0;) backward\
    \ = p.set(backward,i,x.oracle[i]);\n            assert(backward == x.v);\n   \
    \         candidates.push_back(std::move(x));\n        }\n        for (const auto&\
    \ a : candidates) for (const auto& b : candidates) {\n            for (int l =\
    \ 0; l <= n; ++l) for (int r = l; r <= n; ++r) check(p,a,b,l,r);\n           \
    \ for (const auto& o : candidates) {\n                const auto m = independent_merge(p,o,a,b,0,n);\n\
    \                check(p,m,o,0,n);\n            }\n        }\n    }\n    I three(3,0);\n\
    \    std::vector<State> ternary;\n    for (int mask = 0; mask < 27; ++mask) {\n\
    \        auto v = three.initial();\n        std::vector<int> a(3);\n        for\
    \ (int i = 0,x = mask; i < 3; ++i,x /= 3) v = three.set(v,i,a[i]=x%3);\n     \
    \   ternary.push_back({v,std::move(a)});\n    }\n    for (const auto& o : ternary)\
    \ for (const auto& a : ternary) for (const auto& b : ternary)\n        for (int\
    \ l = 0; l <= 3; ++l) for (int r = l; r <= 3; ++r) {\n            const auto m\
    \ = independent_merge(three,o,a,b,l,r);\n            check(three,m,o,0,3);\n \
    \       }\n\n    std::mt19937 rng(625001);\n    for (int t = 0; t < 180; ++t)\
    \ {\n        const auto n = 1+rng()%71;\n        I p(n,0);\n        std::vector<State>\
    \ states{{p.initial(),std::vector<int>(n)}};\n        for (int step = 0; step\
    \ < 560; ++step) {\n            auto l = rng()%(n+1), r = rng()%(n+1);\n     \
    \       if (r < l) std::swap(l,r);\n            const auto a = rng()%states.size(),\
    \ b = rng()%states.size(), o = rng()%states.size();\n            State x = states[a];\n\
    \            if (step%3 == 0) {\n                const int key = int(rng()%9)-4;\n\
    \                x.v = p.fill(x.v,l,r,key);\n                std::fill(x.oracle.begin()+l,x.oracle.begin()+r,key);\n\
    \            } else if (step%3 == 1) x = patch(p,x,states[b],l,r);\n         \
    \   else x = independent_merge(p,states[o],states[a],states[b],l,r);\n       \
    \     check(p,x,states[o],l,r);\n            check(p,states[a],states[b],l,r);\n\
    \            states.push_back(std::move(x));\n        }\n    }\n    constexpr\
    \ auto max = std::numeric_limits<I::Index>::max();\n    I enormous(max,9);\n \
    \   const auto initial = enormous.initial();\n    const auto a = enormous.fill(initial,1,max-1,3);\n\
    \    assert(enormous.first_difference(initial,a,0,max) == 1);\n    const auto\
    \ b = enormous.set(initial,max-1,4);\n    const auto merge = enormous.merge(initial,a,b);\n\
    \    assert(merge.version && enormous.get(*merge.version,max-1) == 4);\n    const\
    \ auto c = enormous.fill(initial,max/2,max,2);\n    assert(enormous.merge(initial,a,c).conflict\
    \ == max/2);\n    assert(enormous.fill(*merge.version,0,max,9) == initial);\n\
    \    assert(enormous.copy(a,b,0,max) == b);\n}\n"
  dependsOn:
  - daily/data-structure/CanonicalPersistentArray.hpp
  isVerificationFile: false
  path: tests/daily_canonical_persistent_array.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_canonical_persistent_array.cpp
layout: document
redirect_from:
- /library/tests/daily_canonical_persistent_array.cpp
- /library/tests/daily_canonical_persistent_array.cpp.html
title: tests/daily_canonical_persistent_array.cpp
---
