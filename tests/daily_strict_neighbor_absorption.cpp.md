---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/StrictNeighborAbsorption.hpp
    title: "\u5927\u5C0F\u306E\u7570\u306A\u308B\u96A3\u63A5\u5BFE\u306E\u548C\u3078\
      \u306E\u7E2E\u7D04\u306B\u3088\u308B\u5217\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/StrictNeighborAbsorption.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictNeighborAbsorption.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One step: a strictly larger positive weight absorbs a smaller neighbor.\n\
    struct StrictNeighborAbsorptionPlan {\n    struct Block {\n        std::size_t\
    \ first, last, pivot; // original half-open [first,last)\n        std::size_t\
    \ target;            // index of this block in Q\n        bool left_first;\n \
    \   };\n    struct Step {\n        std::size_t eater_index; // index in the CURRENT\
    \ sequence, zero-based\n        std::size_t eater_id, eaten_id; // indices in\
    \ the ORIGINAL sequence\n        char direction; // 'L' or 'R' relative to the\
    \ eater\n    };\n    std::size_t count = 0; // N-M, forced for every witness\n\
    \    std::vector<Block> blocks; // only nonsingleton blocks, left to right\n\n\
    \    template<class Visit>\n    void for_each_step(Visit visit) const {\n    \
    \    for (const auto& b : blocks) {\n            auto index = b.target + (b.pivot\
    \ - b.first);\n            auto left = [&] {\n                for (auto victim\
    \ = b.pivot; victim > b.first;) {\n                    visit(Step{index, b.pivot,\
    \ --victim, 'L'});\n                    --index;\n                }\n        \
    \    };\n            auto right = [&] {\n                for (auto victim = b.pivot\
    \ + 1; victim < b.last; ++victim)\n                    visit(Step{index, b.pivot,\
    \ victim, 'R'});\n            };\n            if (b.left_first) { left(); right();\
    \ }\n            else { right(); left(); }\n        }\n    }\n};\n\nnamespace\
    \ strict_neighbor_absorption_detail {\ntemplate<class Seq>\nvoid validate(const\
    \ Seq& v) {\n    using T = std::remove_cvref_t<decltype(v[std::size_t{}])>;\n\
    \    static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>\n       \
    \           && std::numeric_limits<T>::digits <= 64,\n                  \"weights\
    \ must be integer values up to 64 bits (not bool)\");\n    for (std::size_t i\
    \ = 0; i < v.size(); ++i)\n        if (v[i] <= 0) throw std::invalid_argument(\"\
    weights must be positive\");\n}\ntemplate<class P, class Q, class Emit>\nbool\
    \ scan(const P& p, const Q& q, Emit emit) {\n    validate(p); validate(q);\n \
    \   if (q.size() > p.size()) return false;\n    std::size_t end = 0;\n    for\
    \ (std::size_t t = 0; t < q.size(); ++t) {\n        std::uint64_t remaining =\
    \ static_cast<std::uint64_t>(q[t]);\n        const auto first = end;\n       \
    \ auto pivot = first; // leftmost maximum in this block\n        while (remaining)\
    \ {\n            if (end == p.size()) return false;\n            const auto w\
    \ = static_cast<std::uint64_t>(p[end]);\n            if (w > remaining) return\
    \ false;\n            remaining -= w;\n            if (p[pivot] < p[end]) pivot\
    \ = end;\n            ++end;\n        }\n        if (end - first == 1) continue;\n\
    \        const bool left_first = pivot != first;\n        if (!left_first) {\n\
    \            // First maximum starts at the left boundary: choose the right\n\
    \            // endpoint of its plateau. All equal => no legal first operation.\n\
    \            while (pivot + 1 < end && p[pivot] == p[pivot + 1]) ++pivot;\n  \
    \          if (pivot + 1 == end) return false;\n        }\n        emit(StrictNeighborAbsorptionPlan::Block{first,\
    \ end, pivot, t, left_first});\n    }\n    return end == p.size();\n}\n} // namespace\
    \ strict_neighbor_absorption_detail\n\ntemplate<class P, class Q>\nstd::optional<std::size_t>\
    \ strict_neighbor_absorption_count(const P& p, const Q& q) {\n    if (!strict_neighbor_absorption_detail::scan(p,\
    \ q, [](const auto&){}))\n        return std::nullopt;\n    return p.size() -\
    \ q.size();\n}\ntemplate<class P, class Q>\nstd::optional<StrictNeighborAbsorptionPlan>\n\
    strict_neighbor_absorption_plan(const P& p, const Q& q) {\n    StrictNeighborAbsorptionPlan\
    \ h;\n    if (!strict_neighbor_absorption_detail::scan(p, q,\n            [&](const\
    \ auto& b){ h.blocks.push_back(b); }))\n        return std::nullopt;\n    h.count\
    \ = p.size() - q.size();\n    return h;\n}\n} // namespace eez::daily\n#line 2\
    \ \"tests/daily_strict_neighbor_absorption.cpp\"\n\n#include <algorithm>\n#include\
    \ <cassert>\n#line 6 \"tests/daily_strict_neighbor_absorption.cpp\"\n#include\
    \ <iostream>\n#line 8 \"tests/daily_strict_neighbor_absorption.cpp\"\n#include\
    \ <map>\n#include <numeric>\n#include <queue>\n#include <random>\n#line 13 \"\
    tests/daily_strict_neighbor_absorption.cpp\"\n\nnamespace {\nnamespace d = eez::daily;\n\
    using V = std::vector<int>;\nstd::size_t tested=0,witnesses=0,steps=0;\n\nstd::map<V,int>\
    \ oracle(const V& p) {\n    std::map<V,int> dist;\n    std::queue<V> todo;\n \
    \   todo.push(p);dist.emplace(p,0);\n    while (!todo.empty()) {\n        V v=todo.front();todo.pop();\n\
    \        const auto k=dist.at(v);\n        for(std::size_t i=0;i<v.size();++i)\
    \ {\n            for(int side: {-1,1}) {\n                const int victim=static_cast<int>(i)+side;\n\
    \                if(victim<0||static_cast<std::size_t>(victim)>=v.size())continue;\n\
    \                if(v[i]<=v[static_cast<std::size_t>(victim)])continue;\n    \
    \            V next=v;\n                next[i]+=next[static_cast<std::size_t>(victim)];\n\
    \                next.erase(next.begin()+victim);\n                if(dist.emplace(next,k+1).second)todo.push(std::move(next));\n\
    \            }\n        }\n    }\n    return dist;\n}\nstd::vector<V> compositions(int\
    \ total) {\n    std::vector<V> r;\n    for (unsigned mask=0; mask<(1U<<(total-1));\
    \ ++mask) {\n        V row(1,1);\n        for(int i=1;i<total;++i) {\n       \
    \     if(mask & (1U<<(i-1)))row.push_back(1);\n            else ++row.back();\n\
    \        }\n        r.push_back(std::move(row));\n    }\n    return r;\n}\nvoid\
    \ check(const V& p,const V& q,int expected) {\n    ++tested;\n    auto h=d::strict_neighbor_absorption_plan(p,q);\n\
    \    auto c=d::strict_neighbor_absorption_count(p,q);\n    assert(bool(h)==(expected>=0));\n\
    \    assert(bool(c)==bool(h));\n    if (!h)return;\n    assert(*c==h->count&&h->count==static_cast<std::size_t>(expected));\n\
    \    V vals=p;std::vector<std::size_t> ids(p.size());\n    std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::size_t used=0;\n    h->for_each_step([&](const auto& s) {\n        assert(s.eater_index<vals.size()&&s.eater_id==ids[s.eater_index]);\n\
    \        assert(s.direction=='L'||s.direction=='R');\n        assert(s.direction!='L'||s.eater_index>0);\n\
    \        const auto j=s.direction=='L'?s.eater_index-1:s.eater_index+1;\n    \
    \    assert(j<vals.size() && ids[j]==s.eaten_id && vals[s.eater_index]>vals[j]);\n\
    \        vals[s.eater_index]+=vals[j];\n        vals.erase(vals.begin()+static_cast<std::ptrdiff_t>(j));\n\
    \        ids.erase(ids.begin()+static_cast<std::ptrdiff_t>(j));\n        ++used;\n\
    \    });\n    assert(vals==q&&used==*c);\n    for(auto b:h->blocks)assert(ids[b.target]==b.pivot);\n\
    \    ++witnesses;steps+=used;\n}\nvoid check_large() {\n    // Independent evolving\
    \ index via prefix counts of all surviving original IDs.\n    using U=std::uint64_t;\n\
    \    const std::size_t n=200000;\n    std::vector<U> p(n,1);\n    for(std::size_t\
    \ i=5;i<n;i+=9)p[i]=2;\n    for(bool many : {false,true}) {\n        std::vector<U>\
    \ q;\n        for(std::size_t l=0;l<n;) {\n            auto r=many?std::min(n,l+9):n;\n\
    \            const auto w=std::accumulate(p.begin()+static_cast<std::ptrdiff_t>(l),p.begin()+static_cast<std::ptrdiff_t>(r),U{});\n\
    \            if(many&&r-l<9) {\n                q.insert(q.end(),p.begin()+static_cast<std::ptrdiff_t>(l),p.end());\n\
    \            } else q.push_back(w);\n            l=r;\n        }\n        auto\
    \ h=d::strict_neighbor_absorption_plan(p,q).value();\n        assert(h.count==n-q.size());\n\
    \        std::vector<std::size_t> bit(n+1),left(n),right(n);\n        std::vector<U>\
    \ w=p;\n        for(std::size_t i=0;i<n;++i) {\n            bit[i+1]=(i+1)&(~i);\n\
    \            left[i]=i?i-1:n;\n            right[i]=i+1;\n        }\n        h.for_each_step([&](const\
    \ auto& s) {\n            const auto e=s.eater_id, v=s.eaten_id;\n           \
    \ std::size_t rank=0;\n            for(auto j=e;j;j&=j-1)rank+=bit[j];\n     \
    \       assert(rank==s.eater_index);\n            assert((s.direction=='L'?left[e]:right[e])==v);\n\
    \            assert(w[v]>0&&w[v]<w[e]);\n            w[e]+=w[v];w[v]=0;\n    \
    \        if(left[v]!=n)right[left[v]]=right[v];\n            if(right[v]!=n)left[right[v]]=left[v];\n\
    \            for(auto j=v+1;j<=n;j+=j&(~j+1))--bit[j];\n        });\n        w.erase(std::remove(w.begin(),w.end(),U{}),w.end());\n\
    \        assert(q==w);\n    }\n}\n} // namespace\n\nint main() {\n    check({},\
    \ {}, 0);check({}, {1}, -1);check({1}, {}, -1);\n    // All three official CF733C\
    \ input fixtures (several output traces are valid).\n    check({1,2,2,2,1,2},{5,5},4);check({1,2,3,4,5},{15},4);\n\
    \    check({1,1,1,3,3},{2,1,6},-1);\n    for(int t=1;t<=11;++t) {\n        const\
    \ auto cs=compositions(t);\n        for(const auto& p:cs) {\n            auto\
    \ dist=oracle(p);\n            for(const auto& q:cs) {\n                const\
    \ auto it=dist.find(q);\n                check(p,q,it==dist.end()?-1:it->second);\n\
    \            }\n        }\n    }\n    std::mt19937 gen(6020);\n    for(int rep=0;rep<2500;++rep)\
    \ {\n        V p(1+gen()%9),q;\n        for(auto& w:p)w=1+static_cast<int>(gen()%7);\n\
    \        for(auto w:p) {\n            if(q.empty()||gen()%3==0)q.push_back(w);else\
    \ q.back()+=w;\n        }\n        if(gen()%2==0)++q[gen()%q.size()];\n      \
    \  auto dist=oracle(p);\n        const auto it=dist.find(q);\n        check(p,q,it==dist.end()?-1:it->second);\n\
    \    }\n    const auto max=std::numeric_limits<std::uint64_t>::max();\n    using\
    \ U=std::vector<std::uint64_t>;\n    assert(d::strict_neighbor_absorption_count(U{max,1,max-1},U{max,max})==1);\n\
    \    assert(!d::strict_neighbor_absorption_count(U{max-1,2},U{1}));\n    assert(!d::strict_neighbor_absorption_count(U{max-1,2},U{max}));\n\
    \    assert(d::strict_neighbor_absorption_count(U{max-1,1},U{max})==1);\n    assert(!d::strict_neighbor_absorption_count(U{max,max},U{max}));\n\
    \    assert(d::strict_neighbor_absorption_count(std::vector<short>{1,2},U{3})==1);\n\
    \    for(const auto& [p,q]:std::vector<std::pair<V,V>>{{{0},{1}},{{1},{-2}},{{},{1,0}},{{-1},{}}})\
    \ {\n        bool bad=false;\n        try { (void)d::strict_neighbor_absorption_plan(p,q);\
    \ }\n        catch(const std::invalid_argument&) { bad=true; }\n        assert(bad);\n\
    \    }\n    check_large();\n    std::cout<<tested<<\" small queries, \"<<witnesses<<\"\
    \ witnesses, \"<<steps<<\" replayed steps, 2 x N=200000\\n\";\n}\n"
  code: "#include \"../daily/algorithm/StrictNeighborAbsorption.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <map>\n#include <numeric>\n#include <queue>\n#include <random>\n\
    #include <vector>\n\nnamespace {\nnamespace d = eez::daily;\nusing V = std::vector<int>;\n\
    std::size_t tested=0,witnesses=0,steps=0;\n\nstd::map<V,int> oracle(const V& p)\
    \ {\n    std::map<V,int> dist;\n    std::queue<V> todo;\n    todo.push(p);dist.emplace(p,0);\n\
    \    while (!todo.empty()) {\n        V v=todo.front();todo.pop();\n        const\
    \ auto k=dist.at(v);\n        for(std::size_t i=0;i<v.size();++i) {\n        \
    \    for(int side: {-1,1}) {\n                const int victim=static_cast<int>(i)+side;\n\
    \                if(victim<0||static_cast<std::size_t>(victim)>=v.size())continue;\n\
    \                if(v[i]<=v[static_cast<std::size_t>(victim)])continue;\n    \
    \            V next=v;\n                next[i]+=next[static_cast<std::size_t>(victim)];\n\
    \                next.erase(next.begin()+victim);\n                if(dist.emplace(next,k+1).second)todo.push(std::move(next));\n\
    \            }\n        }\n    }\n    return dist;\n}\nstd::vector<V> compositions(int\
    \ total) {\n    std::vector<V> r;\n    for (unsigned mask=0; mask<(1U<<(total-1));\
    \ ++mask) {\n        V row(1,1);\n        for(int i=1;i<total;++i) {\n       \
    \     if(mask & (1U<<(i-1)))row.push_back(1);\n            else ++row.back();\n\
    \        }\n        r.push_back(std::move(row));\n    }\n    return r;\n}\nvoid\
    \ check(const V& p,const V& q,int expected) {\n    ++tested;\n    auto h=d::strict_neighbor_absorption_plan(p,q);\n\
    \    auto c=d::strict_neighbor_absorption_count(p,q);\n    assert(bool(h)==(expected>=0));\n\
    \    assert(bool(c)==bool(h));\n    if (!h)return;\n    assert(*c==h->count&&h->count==static_cast<std::size_t>(expected));\n\
    \    V vals=p;std::vector<std::size_t> ids(p.size());\n    std::iota(ids.begin(),ids.end(),std::size_t{0});\n\
    \    std::size_t used=0;\n    h->for_each_step([&](const auto& s) {\n        assert(s.eater_index<vals.size()&&s.eater_id==ids[s.eater_index]);\n\
    \        assert(s.direction=='L'||s.direction=='R');\n        assert(s.direction!='L'||s.eater_index>0);\n\
    \        const auto j=s.direction=='L'?s.eater_index-1:s.eater_index+1;\n    \
    \    assert(j<vals.size() && ids[j]==s.eaten_id && vals[s.eater_index]>vals[j]);\n\
    \        vals[s.eater_index]+=vals[j];\n        vals.erase(vals.begin()+static_cast<std::ptrdiff_t>(j));\n\
    \        ids.erase(ids.begin()+static_cast<std::ptrdiff_t>(j));\n        ++used;\n\
    \    });\n    assert(vals==q&&used==*c);\n    for(auto b:h->blocks)assert(ids[b.target]==b.pivot);\n\
    \    ++witnesses;steps+=used;\n}\nvoid check_large() {\n    // Independent evolving\
    \ index via prefix counts of all surviving original IDs.\n    using U=std::uint64_t;\n\
    \    const std::size_t n=200000;\n    std::vector<U> p(n,1);\n    for(std::size_t\
    \ i=5;i<n;i+=9)p[i]=2;\n    for(bool many : {false,true}) {\n        std::vector<U>\
    \ q;\n        for(std::size_t l=0;l<n;) {\n            auto r=many?std::min(n,l+9):n;\n\
    \            const auto w=std::accumulate(p.begin()+static_cast<std::ptrdiff_t>(l),p.begin()+static_cast<std::ptrdiff_t>(r),U{});\n\
    \            if(many&&r-l<9) {\n                q.insert(q.end(),p.begin()+static_cast<std::ptrdiff_t>(l),p.end());\n\
    \            } else q.push_back(w);\n            l=r;\n        }\n        auto\
    \ h=d::strict_neighbor_absorption_plan(p,q).value();\n        assert(h.count==n-q.size());\n\
    \        std::vector<std::size_t> bit(n+1),left(n),right(n);\n        std::vector<U>\
    \ w=p;\n        for(std::size_t i=0;i<n;++i) {\n            bit[i+1]=(i+1)&(~i);\n\
    \            left[i]=i?i-1:n;\n            right[i]=i+1;\n        }\n        h.for_each_step([&](const\
    \ auto& s) {\n            const auto e=s.eater_id, v=s.eaten_id;\n           \
    \ std::size_t rank=0;\n            for(auto j=e;j;j&=j-1)rank+=bit[j];\n     \
    \       assert(rank==s.eater_index);\n            assert((s.direction=='L'?left[e]:right[e])==v);\n\
    \            assert(w[v]>0&&w[v]<w[e]);\n            w[e]+=w[v];w[v]=0;\n    \
    \        if(left[v]!=n)right[left[v]]=right[v];\n            if(right[v]!=n)left[right[v]]=left[v];\n\
    \            for(auto j=v+1;j<=n;j+=j&(~j+1))--bit[j];\n        });\n        w.erase(std::remove(w.begin(),w.end(),U{}),w.end());\n\
    \        assert(q==w);\n    }\n}\n} // namespace\n\nint main() {\n    check({},\
    \ {}, 0);check({}, {1}, -1);check({1}, {}, -1);\n    // All three official CF733C\
    \ input fixtures (several output traces are valid).\n    check({1,2,2,2,1,2},{5,5},4);check({1,2,3,4,5},{15},4);\n\
    \    check({1,1,1,3,3},{2,1,6},-1);\n    for(int t=1;t<=11;++t) {\n        const\
    \ auto cs=compositions(t);\n        for(const auto& p:cs) {\n            auto\
    \ dist=oracle(p);\n            for(const auto& q:cs) {\n                const\
    \ auto it=dist.find(q);\n                check(p,q,it==dist.end()?-1:it->second);\n\
    \            }\n        }\n    }\n    std::mt19937 gen(6020);\n    for(int rep=0;rep<2500;++rep)\
    \ {\n        V p(1+gen()%9),q;\n        for(auto& w:p)w=1+static_cast<int>(gen()%7);\n\
    \        for(auto w:p) {\n            if(q.empty()||gen()%3==0)q.push_back(w);else\
    \ q.back()+=w;\n        }\n        if(gen()%2==0)++q[gen()%q.size()];\n      \
    \  auto dist=oracle(p);\n        const auto it=dist.find(q);\n        check(p,q,it==dist.end()?-1:it->second);\n\
    \    }\n    const auto max=std::numeric_limits<std::uint64_t>::max();\n    using\
    \ U=std::vector<std::uint64_t>;\n    assert(d::strict_neighbor_absorption_count(U{max,1,max-1},U{max,max})==1);\n\
    \    assert(!d::strict_neighbor_absorption_count(U{max-1,2},U{1}));\n    assert(!d::strict_neighbor_absorption_count(U{max-1,2},U{max}));\n\
    \    assert(d::strict_neighbor_absorption_count(U{max-1,1},U{max})==1);\n    assert(!d::strict_neighbor_absorption_count(U{max,max},U{max}));\n\
    \    assert(d::strict_neighbor_absorption_count(std::vector<short>{1,2},U{3})==1);\n\
    \    for(const auto& [p,q]:std::vector<std::pair<V,V>>{{{0},{1}},{{1},{-2}},{{},{1,0}},{{-1},{}}})\
    \ {\n        bool bad=false;\n        try { (void)d::strict_neighbor_absorption_plan(p,q);\
    \ }\n        catch(const std::invalid_argument&) { bad=true; }\n        assert(bad);\n\
    \    }\n    check_large();\n    std::cout<<tested<<\" small queries, \"<<witnesses<<\"\
    \ witnesses, \"<<steps<<\" replayed steps, 2 x N=200000\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StrictNeighborAbsorption.hpp
  isVerificationFile: false
  path: tests/daily_strict_neighbor_absorption.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:17:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_strict_neighbor_absorption.cpp
layout: document
redirect_from:
- /library/tests/daily_strict_neighbor_absorption.cpp
- /library/tests/daily_strict_neighbor_absorption.cpp.html
title: tests/daily_strict_neighbor_absorption.cpp
---
