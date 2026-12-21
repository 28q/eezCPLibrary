---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OnlineIntervalThresholdIndex.hpp
    title: "\u672A\u767B\u9332\u5EA7\u6A19\u3067\u306E\u533A\u9593\u88AB\u8986\u3068\
      \u91CD\u306A\u308A\u95BE\u5024\u63A2\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OnlineIntervalThresholdIndex.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineIntervalThresholdIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dynamic\
    \ multiset of half-open intervals in [0,n), with no coordinate\n// registration.\
    \ Removal matches previously inserted endpoints.\nclass OnlineIntervalThresholdIndex\
    \ {\npublic:\n    using Index=std::uint64_t;\n    using Count=std::uint64_t;\n\
    \    struct Stats {\n        Index covered=0;\n        Count minimum=0,maximum=0;\n\
    \        bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using\
    \ Id=std::uint32_t;\n    struct Node {\n        Count own=0,min=0,max=0;\n   \
    \     Index covered=0;\n        Id left=0,right=0;\n    };\n    Index n_;\n  \
    \  Count size_=0;\n    Id root_=0;\n    std::map<std::pair<Index,Index>,Count>\
    \ active_;\n    std::deque<Node> pool_{Node{}};\n    std::vector<Id> free_;\n\n\
    \    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"\
    interval threshold range\");\n    }\n    Id take() {\n        if (!free_.empty())\
    \ {\n            auto p=free_.back();\n            free_.pop_back();\n       \
    \     pool_[p]=Node{};\n            return p;\n        }\n        if (pool_.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"interval threshold arena\");\n        const auto p=static_cast<Id>(pool_.size());\n\
    \        pool_.emplace_back();\n        return p;\n    }\n    Id update(Id p,Index\
    \ a,Index b,Index l,Index r,Count amount,bool add) {\n        if (!p) p=take();\n\
    \        auto& node=pool_[p];\n        if (l<=a && b<=r) {\n            if (add)\
    \ node.own+=amount; else node.own-=amount;\n        } else {\n            const\
    \ auto m=a+(b-a)/2;\n            if (l<m) node.left=update(node.left,a,m,l,r,amount,add);\n\
    \            if (m<r) node.right=update(node.right,m,b,l,r,amount,add);\n    \
    \    }\n        if (!node.own && !node.left && !node.right) { free_.push_back(p);\
    \ return 0; }\n        const auto& x=pool_[node.left];\n        const auto& y=pool_[node.right];\n\
    \        node.min=node.own+std::min(x.min,y.min);\n        node.max=node.own+std::max(x.max,y.max);\n\
    \        node.covered=node.own?b-a:x.covered+y.covered;\n        return p;\n \
    \   }\n    Stats query(Id p,Index a,Index b,Index l,Index r,Count inherited) const\
    \ {\n        const auto& n=pool_[p];\n        if (l<=a && b<=r) return {inherited?b-a:n.covered,inherited+n.min,inherited+n.max};\n\
    \        if (n.min==n.max) {\n            const auto v=inherited+n.min;\n    \
    \        return {v?std::min(b,r)-std::max(a,l):0,v,v};\n        }\n        const\
    \ auto m=a+(b-a)/2;\n        inherited+=n.own;\n        if (r<=m) return query(n.left,a,m,l,r,inherited);\n\
    \        if (m<=l) return query(n.right,m,b,l,r,inherited);\n        const auto\
    \ x=query(n.left,a,m,l,m,inherited),y=query(n.right,m,b,m,r,inherited);\n    \
    \    return {x.covered+y.covered,std::min(x.minimum,y.minimum),std::max(x.maximum,y.maximum)};\n\
    \    }\n    std::optional<Index> first(Id p,Index a,Index b,Index l,Index r,Count\
    \ inherited,Count threshold,bool high) const {\n        if (r<=a || b<=l) return\
    \ std::nullopt;\n        const auto& n=pool_[p];\n        if (high?inherited+n.max<threshold:inherited+n.min>=threshold)\
    \ return std::nullopt;\n        if (n.min==n.max) return std::max(a,l);\n    \
    \    const auto m=a+(b-a)/2;\n        inherited+=n.own;\n        if (auto x=first(n.left,a,m,l,r,inherited,threshold,high))\
    \ return x;\n        return first(n.right,m,b,l,r,inherited,threshold,high);\n\
    \    }\npublic:\n    explicit OnlineIntervalThresholdIndex(Index n):n_(n) {}\n\
    \    Index domain_size() const { return n_; }\n    Count size() const { return\
    \ size_; }\n    std::size_t live_nodes() const { return pool_.size()-1-free_.size();\
    \ }\n    std::size_t allocated_nodes() const { return pool_.size()-1; }\n\n  \
    \  void insert(Index l,Index r,Count amount=1) {\n        check(l,r);\n      \
    \  if (l==r || !amount) return;\n        if (amount>std::numeric_limits<Count>::max()-size_)\
    \ throw std::overflow_error(\"interval multiplicity\");\n        root_=update(root_,0,n_,l,r,amount,true);\n\
    \        active_[{l,r}]+=amount;\n        size_+=amount;\n    }\n    bool erase(Index\
    \ l,Index r,Count amount=1) {\n        check(l,r);\n        if (!amount) return\
    \ true;\n        auto it=active_.find({l,r});\n        if (it==active_.end() ||\
    \ it->second<amount) return false;\n        root_=update(root_,0,n_,l,r,amount,false);\n\
    \        if (!(it->second-=amount)) active_.erase(it);\n        size_-=amount;\n\
    \        return true;\n    }\n    Count multiplicity(Index l,Index r) const {\n\
    \        check(l,r);\n        const auto it=active_.find({l,r});\n        return\
    \ it==active_.end()?0:it->second;\n    }\n    Stats all() const {\n        const\
    \ auto& n=pool_[root_];\n        return {n.covered,n.min,n.max};\n    }\n    Stats\
    \ query(Index l,Index r) const {\n        check(l,r);\n        return l==r?Stats{}:query(root_,0,n_,l,r,0);\n\
    \    }\n    Count coverage(Index x) const {\n        if (x>=n_) throw std::out_of_range(\"\
    interval threshold point\");\n        return query(root_,0,n_,x,x+1,0).maximum;\n\
    \    }\n    std::optional<Index> first_at_least(Index l,Index r,Count x) const\
    \ {\n        check(l,r);\n        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,true);\n\
    \    }\n    std::optional<Index> first_below(Index l,Index r,Count x) const {\n\
    \        check(l,r);\n        return l==r?std::nullopt:first(root_,0,n_,l,r,0,x,false);\n\
    \    }\n    std::optional<Index> kth_covered(Index k) const {\n        auto p=root_;\n\
    \        if (k>=pool_[p].covered) return std::nullopt;\n        Index a=0,b=n_;\n\
    \        for (;;) {\n            const auto& node=pool_[p];\n            if (node.own)\
    \ return a+k;\n            const auto m=a+(b-a)/2,left=pool_[node.left].covered;\n\
    \            if (k<left) { b=m; p=node.left; }\n            else { a=m; k-=left;\
    \ p=node.right; }\n        }\n    }\n};\n\n} // namespace eez::daily\n#line 3\
    \ \"tests/daily_online_interval_threshold_index.cpp\"\n#include <cassert>\n#line\
    \ 8 \"tests/daily_online_interval_threshold_index.cpp\"\n#include <random>\n#line\
    \ 12 \"tests/daily_online_interval_threshold_index.cpp\"\n\nusing eez::daily::OnlineIntervalThresholdIndex;\n\
    using D=OnlineIntervalThresholdIndex;\nusing U=std::uint64_t;\nstd::mt19937_64\
    \ rng(813884);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\nD::Stats\
    \ brute(const std::vector<U>& a,int l,int r) {\n    D::Stats want;\n    if(l<r)\
    \ want.minimum=a[l];\n    for(int i=l;i<r;++i) {\n        want.minimum=std::min(want.minimum,a[i]);\n\
    \        want.maximum=std::max(want.maximum,a[i]);\n        want.covered+=(a[i]!=0);\n\
    \    }\n    return want;\n}\nvoid random_cases() {\n    for(int t=0;t<380;++t)\
    \ {\n        int n=pick(150);\n        D ds(n);\n        std::vector<U> ref(n);\n\
    \        std::map<std::pair<int,int>,U> exact;\n        U size=0;\n        for(int\
    \ q=0;q<750;++q) {\n            int l=pick(n+1),r=pick(n+1);\n            if(l>r)\
    \ std::swap(l,r);\n            if(q%5==1 && !exact.empty() && q%2==0) {\n    \
    \            auto it=exact.begin();\n                std::advance(it,pick(exact.size()));\n\
    \                l=it->first.first; r=it->first.second;\n            }\n     \
    \       U a=pick(26);\n            auto it=exact.find({l,r});\n            auto\
    \ previous=it==exact.end()?0:it->second;\n            if(q%5==0) {\n         \
    \       ds.insert(l,r,a);\n                if(l<r && a) {\n                  \
    \  exact[{l,r}]+=a;\n                    size+=a;\n                    for(int\
    \ i=l;i<r;++i) ref[i]+=a;\n                }\n            }\n            if(q%5==1)\
    \ {\n                if(previous && q%3==0) a=previous;\n                bool\
    \ ok=a<=previous;\n                assert(ds.erase(l,r,a)==ok);\n            \
    \    if(ok && a) {\n                    if(a==previous) exact.erase(it);\n   \
    \                 else it->second-=a;\n                    size-=a;\n        \
    \            for(int i=l;i<r;++i) ref[i]-=a;\n                }\n            }\n\
    \            assert(ds.size()==size);\n            assert(ds.all()==brute(ref,0,n));\n\
    \            it=exact.find({l,r});\n            assert(ds.multiplicity(l,r)==(it==exact.end()?0:it->second));\n\
    \            assert(ds.query(l,r)==brute(ref,l,r));\n            U threshold=q%4==0?0:pick(300);\n\
    \            std::optional<U> below,at_least;\n            for(int i=l;i<r;++i)\
    \ {\n                if(ref[i]<threshold && !below) below=i;\n               \
    \ if(ref[i]>=threshold && !at_least) at_least=i;\n            }\n            assert(ds.first_at_least(l,r,threshold)==at_least);\n\
    \            assert(ds.first_below(l,r,threshold)==below);\n            if(n)\
    \ {\n                int i=pick(n);\n                assert(ds.coverage(i)==ref[i]);\n\
    \            }\n            if(q%7==0) {\n                U k=0;\n           \
    \     for(int i=0;i<n;++i) if(ref[i]) assert(ds.kth_covered(k++)==U(i));\n   \
    \             assert(!ds.kth_covered(k));\n            }\n        }\n        for(auto\
    \ [interval,multiplicity]:exact)\n            assert(ds.erase(interval.first,interval.second,multiplicity));\n\
    \        assert(ds.live_nodes()==0 && ds.size()==0 && ds.all()==D::Stats{});\n\
    \    }\n}\nvoid extremes() {\n    constexpr U m=std::numeric_limits<U>::max();\n\
    \    D ds(m);\n    ds.insert(0,m,m-2);\n    ds.insert(100,300,2);\n    assert((ds.all()==D::Stats{m,m-2,m}));\n\
    \    assert(ds.first_at_least(0,m,m)==100 && ds.first_below(100,m,m)==300);\n\
    \    assert(ds.coverage(m-1)==m-2 && ds.kth_covered(m-1)==m-1);\n    assert((ds.query(100,200)==D::Stats{100,m,m}));\n\
    \    assert(ds.multiplicity(100,300)==2);\n    bool bad=false;\n    try { ds.insert(0,1);\
    \ } catch(const std::overflow_error&) { bad=true; }\n    assert(bad && ds.size()==m\
    \ && ds.coverage(0)==m-2);\n    assert(ds.erase(100,300));\n    ds.insert(400,402);\n\
    \    assert(ds.erase(0,m,m-2));\n    assert(ds.all().covered==202 && ds.kth_covered(200)==400\
    \ && !ds.kth_covered(202));\n    assert(ds.first_below(101,301,1)==300 && ds.first_at_least(301,m,1)==400);\n\
    \    assert(!ds.erase(99,300) && !ds.erase(100,300,2));\n    assert(ds.erase(100,300)\
    \ && ds.erase(400,402));\n    assert(ds.allocated_nodes() && !ds.live_nodes());\n\
    }\nvoid stress() {\n    constexpr U n=400000;\n    D ds(n);\n    for(U i=0;i<n;i+=2)\
    \ ds.insert(i,i+1);\n    auto arena=ds.allocated_nodes();\n    assert(ds.size()==n/2\
    \ && ds.kth_covered(100000)==200000 && ds.first_below(100,200,1)==101);\n    assert((ds.all()==D::Stats{n/2,0,1}));\n\
    \    for(U i=0;i<n;i+=2) assert(ds.erase(i,i+1));\n    assert(ds.live_nodes()==0\
    \ && ds.allocated_nodes()==arena);\n    for(U i=0;i<n;i+=2) ds.insert(i,i+1);\n\
    \    assert(ds.allocated_nodes()==arena && ds.live_nodes()==arena);\n}\nint main(){random_cases();\
    \ extremes(); stress();}\n"
  code: "#include \"../daily/data-structure/OnlineIntervalThresholdIndex.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <random>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nusing eez::daily::OnlineIntervalThresholdIndex;\n\
    using D=OnlineIntervalThresholdIndex;\nusing U=std::uint64_t;\nstd::mt19937_64\
    \ rng(813884);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\nD::Stats\
    \ brute(const std::vector<U>& a,int l,int r) {\n    D::Stats want;\n    if(l<r)\
    \ want.minimum=a[l];\n    for(int i=l;i<r;++i) {\n        want.minimum=std::min(want.minimum,a[i]);\n\
    \        want.maximum=std::max(want.maximum,a[i]);\n        want.covered+=(a[i]!=0);\n\
    \    }\n    return want;\n}\nvoid random_cases() {\n    for(int t=0;t<380;++t)\
    \ {\n        int n=pick(150);\n        D ds(n);\n        std::vector<U> ref(n);\n\
    \        std::map<std::pair<int,int>,U> exact;\n        U size=0;\n        for(int\
    \ q=0;q<750;++q) {\n            int l=pick(n+1),r=pick(n+1);\n            if(l>r)\
    \ std::swap(l,r);\n            if(q%5==1 && !exact.empty() && q%2==0) {\n    \
    \            auto it=exact.begin();\n                std::advance(it,pick(exact.size()));\n\
    \                l=it->first.first; r=it->first.second;\n            }\n     \
    \       U a=pick(26);\n            auto it=exact.find({l,r});\n            auto\
    \ previous=it==exact.end()?0:it->second;\n            if(q%5==0) {\n         \
    \       ds.insert(l,r,a);\n                if(l<r && a) {\n                  \
    \  exact[{l,r}]+=a;\n                    size+=a;\n                    for(int\
    \ i=l;i<r;++i) ref[i]+=a;\n                }\n            }\n            if(q%5==1)\
    \ {\n                if(previous && q%3==0) a=previous;\n                bool\
    \ ok=a<=previous;\n                assert(ds.erase(l,r,a)==ok);\n            \
    \    if(ok && a) {\n                    if(a==previous) exact.erase(it);\n   \
    \                 else it->second-=a;\n                    size-=a;\n        \
    \            for(int i=l;i<r;++i) ref[i]-=a;\n                }\n            }\n\
    \            assert(ds.size()==size);\n            assert(ds.all()==brute(ref,0,n));\n\
    \            it=exact.find({l,r});\n            assert(ds.multiplicity(l,r)==(it==exact.end()?0:it->second));\n\
    \            assert(ds.query(l,r)==brute(ref,l,r));\n            U threshold=q%4==0?0:pick(300);\n\
    \            std::optional<U> below,at_least;\n            for(int i=l;i<r;++i)\
    \ {\n                if(ref[i]<threshold && !below) below=i;\n               \
    \ if(ref[i]>=threshold && !at_least) at_least=i;\n            }\n            assert(ds.first_at_least(l,r,threshold)==at_least);\n\
    \            assert(ds.first_below(l,r,threshold)==below);\n            if(n)\
    \ {\n                int i=pick(n);\n                assert(ds.coverage(i)==ref[i]);\n\
    \            }\n            if(q%7==0) {\n                U k=0;\n           \
    \     for(int i=0;i<n;++i) if(ref[i]) assert(ds.kth_covered(k++)==U(i));\n   \
    \             assert(!ds.kth_covered(k));\n            }\n        }\n        for(auto\
    \ [interval,multiplicity]:exact)\n            assert(ds.erase(interval.first,interval.second,multiplicity));\n\
    \        assert(ds.live_nodes()==0 && ds.size()==0 && ds.all()==D::Stats{});\n\
    \    }\n}\nvoid extremes() {\n    constexpr U m=std::numeric_limits<U>::max();\n\
    \    D ds(m);\n    ds.insert(0,m,m-2);\n    ds.insert(100,300,2);\n    assert((ds.all()==D::Stats{m,m-2,m}));\n\
    \    assert(ds.first_at_least(0,m,m)==100 && ds.first_below(100,m,m)==300);\n\
    \    assert(ds.coverage(m-1)==m-2 && ds.kth_covered(m-1)==m-1);\n    assert((ds.query(100,200)==D::Stats{100,m,m}));\n\
    \    assert(ds.multiplicity(100,300)==2);\n    bool bad=false;\n    try { ds.insert(0,1);\
    \ } catch(const std::overflow_error&) { bad=true; }\n    assert(bad && ds.size()==m\
    \ && ds.coverage(0)==m-2);\n    assert(ds.erase(100,300));\n    ds.insert(400,402);\n\
    \    assert(ds.erase(0,m,m-2));\n    assert(ds.all().covered==202 && ds.kth_covered(200)==400\
    \ && !ds.kth_covered(202));\n    assert(ds.first_below(101,301,1)==300 && ds.first_at_least(301,m,1)==400);\n\
    \    assert(!ds.erase(99,300) && !ds.erase(100,300,2));\n    assert(ds.erase(100,300)\
    \ && ds.erase(400,402));\n    assert(ds.allocated_nodes() && !ds.live_nodes());\n\
    }\nvoid stress() {\n    constexpr U n=400000;\n    D ds(n);\n    for(U i=0;i<n;i+=2)\
    \ ds.insert(i,i+1);\n    auto arena=ds.allocated_nodes();\n    assert(ds.size()==n/2\
    \ && ds.kth_covered(100000)==200000 && ds.first_below(100,200,1)==101);\n    assert((ds.all()==D::Stats{n/2,0,1}));\n\
    \    for(U i=0;i<n;i+=2) assert(ds.erase(i,i+1));\n    assert(ds.live_nodes()==0\
    \ && ds.allocated_nodes()==arena);\n    for(U i=0;i<n;i+=2) ds.insert(i,i+1);\n\
    \    assert(ds.allocated_nodes()==arena && ds.live_nodes()==arena);\n}\nint main(){random_cases();\
    \ extremes(); stress();}\n"
  dependsOn:
  - daily/data-structure/OnlineIntervalThresholdIndex.hpp
  isVerificationFile: false
  path: tests/daily_online_interval_threshold_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_interval_threshold_index.cpp
layout: document
redirect_from:
- /library/tests/daily_online_interval_threshold_index.cpp
- /library/tests/daily_online_interval_threshold_index.cpp.html
title: tests/daily_online_interval_threshold_index.cpp
---
