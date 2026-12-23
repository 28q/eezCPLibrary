---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentTripleRotation.hpp
    title: "\u9023\u7D9A 3 \u8981\u7D20\u306E\u53F3\u56DE\u8EE2\u3060\u3051\u3067\u5217\
      \u3092\u4E00\u81F4\u3055\u305B\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #line 14 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// In this phase, bring the token currently at \"from\" to \"to\" (from\
    \ > to).\n// The (from-to)/2 starts are from-2, from-4, ...; for odd distance\
    \ append to twice.\nstruct AdjacentTriplePhase { int from, to; };\nstruct AdjacentTripleRotationPlan\
    \ {\n    std::uint64_t operation_count = 0;  // count of THIS witness, not generally\
    \ minimum\n    std::vector<AdjacentTriplePhase> phases;\n\n    template<class\
    \ Visit>\n    void for_each_move(Visit visit) const {\n        for (auto [from,to]\
    \ : phases) {\n            while (from - to >= 2) { from -= 2; visit(from); }\n\
    \            if (from != to) { visit(to); visit(to); }\n        }\n    }\n};\n\
    \nnamespace adjacent_triple_detail {\n// Assign distinct source-position tokens\
    \ to target positions. If the stable\n// assignment is odd, two equal-valued tokens\
    \ can swap destinations at no cost.\ntemplate<class Seq>\nstd::optional<std::vector<int>>\
    \ assignment(const Seq& p, const Seq& q) {\n    if (p.size() != q.size()) return\
    \ std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"AdjacentTripleRotation: length exceeds INT32_MAX\"\
    );\n    const auto n = static_cast<int>(p.size());\n    struct Occurrences { std::vector<int>\
    \ ids; std::size_t used = 0; };\n    std::map<typename Seq::value_type,Occurrences>\
    \ source;\n    for (int i = 0; i < n; ++i) source[p[std::size_t(i)]].ids.push_back(i);\n\
    \    std::vector<int> target(n);\n    int first = n, last = -1;\n    for (int\
    \ i = 0; i < n; ++i) {\n        auto it = source.find(q[std::size_t(i)]);\n  \
    \      if (it == source.end() || it->second.used == it->second.ids.size()) return\
    \ std::nullopt;\n        auto& occ = it->second;\n        target[i] = occ.ids[occ.used++];\n\
    \        if (target[i] != i) { first = std::min(first, i); last = i; }\n    }\n\
    \    std::vector<bool> seen(n);\n    bool odd = false;\n    for (int i = 0; i\
    \ < n; ++i) if (!seen[i]) {\n        for (int j = target[i]; j != i; j = target[j])\
    \ {\n            seen[j] = true;\n            odd = !odd;\n        }\n       \
    \ seen[i] = true;\n    }\n    if (odd) {\n        // Prefer a pair near the changed\
    \ block instead of disturbing a long\n        // matching prefix just because\
    \ that value also occurs near index 0.\n        int twin1 = -1, twin2 = -1;\n\
    \        std::pair<int,int> best{n,n};\n        for (const auto& entry : source)\
    \ {\n            const auto& ids = entry.second.ids;\n            for (std::size_t\
    \ j = 1; j < ids.size(); ++j) {\n                const int a = ids[j-1], b = ids[j];\n\
    \                const std::pair score{std::max(last, b) - std::min(first, a),\
    \ b-a};\n                if (score < best) { best = score; twin1 = a; twin2 =\
    \ b; }\n            }\n        }\n        if (twin1 < 0) return std::nullopt;\n\
    \        std::iter_swap(std::find(target.begin(), target.end(), twin1),\n    \
    \                   std::find(target.begin(), target.end(), twin2));\n    }\n\
    \    return target;\n}\n}  // namespace adjacent_triple_detail\n\ntemplate<class\
    \ Seq>\nbool adjacent_triple_rotation_reachable(const Seq& p, const Seq& q) {\n\
    \    return adjacent_triple_detail::assignment(p, q).has_value();\n}\n\n// Each\
    \ emitted i means one RIGHT rotation: (a[i],a[i+1],a[i+2]) -> (c,a,b).\n// The\
    \ compressed plan has O(N) phases even when its witness has Theta(N^2) moves.\n\
    template<class Seq>\nstd::optional<AdjacentTripleRotationPlan> adjacent_triple_rotation_plan(const\
    \ Seq& p, const Seq& q) {\n    auto target = adjacent_triple_detail::assignment(p,\
    \ q);\n    if (!target) return std::nullopt;\n    const auto n = static_cast<int>(target->size());\n\
    \    AdjacentTripleRotationPlan result;\n    std::vector<int> slot(n);\n    std::iota(slot.begin(),\
    \ slot.end(), 0);\n    auto token = slot;\n    FenwickTree<int> active(std::vector<int>(std::size_t(n),\
    \ 1));\n    for (int i = 0; i < n - 2; ++i) {\n        const int pos = slot[(*target)[i]];\n\
    \        const int d = active.prefix_sum(pos);\n        if (d) {\n           \
    \ result.phases.push_back({i + d, i});\n            result.operation_count +=\
    \ std::uint64_t(d / 2) + 2U * (d % 2);\n        }\n        active.add(pos, -1);\n\
    \        if (d % 2) {\n            // The last two right rotations send [a, target,\
    \ b] to [target, b, a].\n            // Removing target from the active order\
    \ therefore swaps its first two survivors.\n            auto a = active.lower_bound(1),\
    \ b = active.lower_bound(2);\n            std::swap(slot[token[a]], slot[token[b]]);\n\
    \            std::swap(token[a], token[b]);\n        }\n    }\n    // The two\
    \ untouched positions agree because all our moves preserve parity.\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_adjacent_triple_rotation.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <iostream>\n#line 8 \"tests/daily_adjacent_triple_rotation.cpp\"\
    \n#include <queue>\n#include <random>\n#include <string>\n#line 12 \"tests/daily_adjacent_triple_rotation.cpp\"\
    \nusing namespace eez::daily;\nusing Row=std::vector<int>;\n\nstd::map<Row,int>\
    \ bfs(const Row& p) {\n    std::map<Row,int> d{{p,0}};\n    std::queue<Row> pending;\n\
    \    pending.push(p);\n    while(!pending.empty()){\n        Row a=pending.front();\
    \ pending.pop();\n        const int next = d[a] + 1;\n        for(std::size_t\
    \ i=0;i+2<a.size();++i){\n            Row b=a;\n            std::rotate(b.begin()+i,b.begin()+i+2,b.begin()+i+3);\
    \  // RIGHT ONLY\n            if(d.emplace(b,next).second) pending.push(b);\n\
    \        }\n    }\n    return d;\n}\nvoid check(const Row& p,const Row& q,int\
    \ d){\n    const auto r=adjacent_triple_rotation_plan(p,q);\n    assert(bool(r)==(d>=0)\
    \ && adjacent_triple_rotation_reachable(p,q)==bool(r));\n    if(!r)return;\n \
    \   assert(r->operation_count>=std::uint64_t(d) && r->phases.size()<=p.size());\n\
    \    Row a=p;\n    std::uint64_t moves=0;\n    r->for_each_move([&](int i){\n\
    \        assert(0<=i && i+2 < (int)a.size());\n        std::rotate(a.begin()+i,a.begin()+i+2,a.begin()+i+3);\n\
    \        ++moves;\n    });\n    assert(moves==r->operation_count && a==q);\n}\n\
    int main(){\n    std::size_t cases=0;\n    for(int n=0;n<=5;++n){\n        std::vector<Row>\
    \ words(1);\n        for(int i=0;i<n;++i){\n            std::vector<Row> next;\n\
    \            for(const auto& a:words)for(int x=0;x<3;++x){\n                auto\
    \ b=a;b.push_back(x);next.push_back(std::move(b));\n            }\n          \
    \  words=std::move(next);\n        }\n        for(const auto& p:words){\n    \
    \        auto dist=bfs(p);\n            for(const auto& q:words){\n          \
    \      auto it=dist.find(q);check(p,q,it==dist.end()?-1:it->second);\n       \
    \         ++cases;\n            }\n        }\n    }\n    Row id(7); std::iota(id.begin(),id.end(),0);\n\
    \    auto d=bfs(id);\n    Row q=id;\n    do{\n        auto it=d.find(q);\n   \
    \     check(id,q,it==d.end()?-1:it->second);\n        ++cases;\n    }while(std::next_permutation(q.begin(),q.end()));\n\
    \    auto l=adjacent_triple_rotation_plan(std::string(\"abc\"),std::string(\"\
    bca\"));\n    auto r=adjacent_triple_rotation_plan(std::string(\"abc\"),std::string(\"\
    cab\"));\n    assert(l && r && l->operation_count==2 && r->operation_count==1);\n\
    \    assert(!adjacent_triple_rotation_plan(Row{},Row{1}));\n    assert(!adjacent_triple_rotation_plan(std::string(\"\
    ab\"),std::string(\"ba\")));\n    check({0,1,0},{0,0,1},1);\n    bool found_gap=false;\n\
    \    for(const auto& [wanted,shortest]:d) {\n        auto plan=adjacent_triple_rotation_plan(id,wanted);\n\
    \        if(plan && plan->operation_count>std::uint64_t(shortest)){\n        \
    \    std::cout<<\"nonminimum example \";for(auto x:wanted)std::cout<<x;\n    \
    \        std::cout<<\": witness \"<<plan->operation_count<<\" vs optimum \"<<shortest<<\"\
    \\n\";\n            found_gap=true;break;\n        }\n    }\n    assert(found_gap);\n\
    \    constexpr int n=200000,k=n/2;\n    Row p(n);std::iota(p.begin(),p.end(),0);\n\
    \    q=p;std::rotate(q.begin(),q.begin()+k,q.end());\n    auto big=adjacent_triple_rotation_plan(p,q);\n\
    \    assert(big && big->operation_count==5000000000ULL && big->phases.size()==k);\n\
    \    for(int i=0;i<k;++i)assert(big->phases[i].from==i+k&&big->phases[i].to==i);\n\
    \    // Many equal values, odd stable assignment, but parity can be repaired.\n\
    \    std::fill(p.begin(),p.end(),0); p.back()=1;q=p;std::swap(q[n-1],q[n-2]);\n\
    \    auto dup=adjacent_triple_rotation_plan(p,q);\n    assert(dup && dup->operation_count<=10);\n\
    \    dup->for_each_move([&](int i){std::rotate(p.begin()+i,p.begin()+i+2,p.begin()+i+3);});\n\
    \    assert(p==q);\n    std::cout<<cases<<\" directed BFS pairs checked; large\
    \ 5 billion move plan not expanded\\n\";\n}\n"
  code: "#include \"../daily/algorithm/AdjacentTripleRotation.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <iostream>\n#include <map>\n#include\
    \ <numeric>\n#include <queue>\n#include <random>\n#include <string>\n#include\
    \ <vector>\nusing namespace eez::daily;\nusing Row=std::vector<int>;\n\nstd::map<Row,int>\
    \ bfs(const Row& p) {\n    std::map<Row,int> d{{p,0}};\n    std::queue<Row> pending;\n\
    \    pending.push(p);\n    while(!pending.empty()){\n        Row a=pending.front();\
    \ pending.pop();\n        const int next = d[a] + 1;\n        for(std::size_t\
    \ i=0;i+2<a.size();++i){\n            Row b=a;\n            std::rotate(b.begin()+i,b.begin()+i+2,b.begin()+i+3);\
    \  // RIGHT ONLY\n            if(d.emplace(b,next).second) pending.push(b);\n\
    \        }\n    }\n    return d;\n}\nvoid check(const Row& p,const Row& q,int\
    \ d){\n    const auto r=adjacent_triple_rotation_plan(p,q);\n    assert(bool(r)==(d>=0)\
    \ && adjacent_triple_rotation_reachable(p,q)==bool(r));\n    if(!r)return;\n \
    \   assert(r->operation_count>=std::uint64_t(d) && r->phases.size()<=p.size());\n\
    \    Row a=p;\n    std::uint64_t moves=0;\n    r->for_each_move([&](int i){\n\
    \        assert(0<=i && i+2 < (int)a.size());\n        std::rotate(a.begin()+i,a.begin()+i+2,a.begin()+i+3);\n\
    \        ++moves;\n    });\n    assert(moves==r->operation_count && a==q);\n}\n\
    int main(){\n    std::size_t cases=0;\n    for(int n=0;n<=5;++n){\n        std::vector<Row>\
    \ words(1);\n        for(int i=0;i<n;++i){\n            std::vector<Row> next;\n\
    \            for(const auto& a:words)for(int x=0;x<3;++x){\n                auto\
    \ b=a;b.push_back(x);next.push_back(std::move(b));\n            }\n          \
    \  words=std::move(next);\n        }\n        for(const auto& p:words){\n    \
    \        auto dist=bfs(p);\n            for(const auto& q:words){\n          \
    \      auto it=dist.find(q);check(p,q,it==dist.end()?-1:it->second);\n       \
    \         ++cases;\n            }\n        }\n    }\n    Row id(7); std::iota(id.begin(),id.end(),0);\n\
    \    auto d=bfs(id);\n    Row q=id;\n    do{\n        auto it=d.find(q);\n   \
    \     check(id,q,it==d.end()?-1:it->second);\n        ++cases;\n    }while(std::next_permutation(q.begin(),q.end()));\n\
    \    auto l=adjacent_triple_rotation_plan(std::string(\"abc\"),std::string(\"\
    bca\"));\n    auto r=adjacent_triple_rotation_plan(std::string(\"abc\"),std::string(\"\
    cab\"));\n    assert(l && r && l->operation_count==2 && r->operation_count==1);\n\
    \    assert(!adjacent_triple_rotation_plan(Row{},Row{1}));\n    assert(!adjacent_triple_rotation_plan(std::string(\"\
    ab\"),std::string(\"ba\")));\n    check({0,1,0},{0,0,1},1);\n    bool found_gap=false;\n\
    \    for(const auto& [wanted,shortest]:d) {\n        auto plan=adjacent_triple_rotation_plan(id,wanted);\n\
    \        if(plan && plan->operation_count>std::uint64_t(shortest)){\n        \
    \    std::cout<<\"nonminimum example \";for(auto x:wanted)std::cout<<x;\n    \
    \        std::cout<<\": witness \"<<plan->operation_count<<\" vs optimum \"<<shortest<<\"\
    \\n\";\n            found_gap=true;break;\n        }\n    }\n    assert(found_gap);\n\
    \    constexpr int n=200000,k=n/2;\n    Row p(n);std::iota(p.begin(),p.end(),0);\n\
    \    q=p;std::rotate(q.begin(),q.begin()+k,q.end());\n    auto big=adjacent_triple_rotation_plan(p,q);\n\
    \    assert(big && big->operation_count==5000000000ULL && big->phases.size()==k);\n\
    \    for(int i=0;i<k;++i)assert(big->phases[i].from==i+k&&big->phases[i].to==i);\n\
    \    // Many equal values, odd stable assignment, but parity can be repaired.\n\
    \    std::fill(p.begin(),p.end(),0); p.back()=1;q=p;std::swap(q[n-1],q[n-2]);\n\
    \    auto dup=adjacent_triple_rotation_plan(p,q);\n    assert(dup && dup->operation_count<=10);\n\
    \    dup->for_each_move([&](int i){std::rotate(p.begin()+i,p.begin()+i+2,p.begin()+i+3);});\n\
    \    assert(p==q);\n    std::cout<<cases<<\" directed BFS pairs checked; large\
    \ 5 billion move plan not expanded\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/AdjacentTripleRotation.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_adjacent_triple_rotation.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_adjacent_triple_rotation.cpp
layout: document
redirect_from:
- /library/tests/daily_adjacent_triple_rotation.cpp
- /library/tests/daily_adjacent_triple_rotation.cpp.html
title: tests/daily_adjacent_triple_rotation.cpp
---
