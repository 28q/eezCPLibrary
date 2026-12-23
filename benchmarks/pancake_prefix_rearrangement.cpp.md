---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/PancakePrefixRearrangement.hpp
    title: "\u63A5\u982D\u8F9E\u306E\u53CD\u8EE2\u3060\u3051\u3067 2 \u5217\u3092\u4E00\
      \u81F4\u3055\u305B\u308B\u624B\u9806"
  - icon: ':warning:'
    path: daily/tree/LinkCutPathFold.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u304C\u3067\u304D\u308B\u68EE\
      \u306E\u30D1\u30B9\u96C6\u7D04 (LinkCutPathFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PancakePrefixRearrangement.hpp.html\n\
    #line 2 \"daily/tree/LinkCutPathFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The represented graph is an undirected forest.\
    \ Op combines the left word\n// with the right word and is associative with the\
    \ supplied identity.\ntemplate<class T,class Op>\nclass LinkCutPathFold {\n  \
    \  struct Node {\n        T value,forward,backward;\n        int child[2]{},parent\
    \ = 0,size = 1;\n        bool reversed = false;\n    };\n    Op op;\n    std::vector<Node>\
    \ node;\n    std::vector<int> stack;\n\n    int id(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= node.size()-1)\n            throw std::out_of_range(\"\
    link-cut vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        auto&\
    \ v = node[x];\n        const auto& l = node[v.child[0]];\n        const auto&\
    \ r = node[v.child[1]];\n        v.size = 1+l.size+r.size;\n        v.forward\
    \ = op(op(l.forward,v.value),r.forward);\n        v.backward = op(op(r.backward,v.value),l.backward);\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n\
    \        std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\
    \n#include <functional>\n#line 8 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\
    \n#include <map>\n#include <numeric>\n#line 13 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\
    \n\nnamespace eez::daily {\nnamespace pancake_prefix_detail {\n// 'target' is\
    \ a permutation of original occurrence IDs; length fits in int.\ninline std::vector<int>\
    \ direct(const std::vector<int>& target) {\n    const int n = static_cast<int>(target.size());\n\
    \    std::vector<int> cur(n), ops;\n    std::iota(cur.begin(),cur.end(),0);\n\
    \    for (int m = n; m > 1; --m) {\n        const int x = target[m - 1];\n   \
    \     if (cur[m - 1] == x) continue;\n        const auto pos = std::find(cur.begin(),cur.begin()\
    \ + m,x);\n        if (pos != cur.begin()) {\n            ops.push_back(static_cast<int>(pos\
    \ - cur.begin()) + 1);\n            std::reverse(cur.begin(),pos + 1);\n     \
    \   }\n        ops.push_back(m);\n        std::reverse(cur.begin(),cur.begin()\
    \ + m);\n    }\n    return ops;\n}\n\ninline std::vector<int> path(const std::vector<int>&\
    \ target) {\n    const int n = static_cast<int>(target.size());\n    if (n < 2)\
    \ return {};\n    // The monoid values are unused; path_size / kth_on_path carry\
    \ the geometry.\n    auto nothing = [](unsigned char, unsigned char) { return\
    \ static_cast<unsigned char>(0); };\n    LinkCutPathFold<unsigned char,decltype(nothing)>\
    \ tree(std::vector<unsigned char>(n),0,nothing);\n    for (int i = 1; i < n; ++i)\
    \ tree.link(i-1,i);\n    int head = 0, tail = n-1;\n    std::vector<int> ops;\n\
    \    for (int m=n; m>1; --m) {\n        const int x = target[m-1];\n        if\
    \ (x == tail) { tail = *tree.kth_on_path(tail,head,1); continue; }\n        if\
    \ (x == head) {\n            const int next = *tree.kth_on_path(head,tail,1);\n\
    \            ops.push_back(m); head = tail; tail = next;\n            continue;\n\
    \        }\n        // U x V  -->  x rev(U) V  -->  rev(V) U x.\n        const\
    \ int left = *tree.kth_on_path(x,head,1);\n        const int right = *tree.kth_on_path(x,tail,1);\n\
    \        ops.push_back(*tree.path_size(head,x));\n        ops.push_back(m);\n\
    \        tree.cut(x,right); tree.link(head,right);\n        head = tail; tail\
    \ = left; // x is no longer on the active path.\n    }\n    return ops;\n}\n}\
    \ // namespace pancake_prefix_detail\n\n// Each returned k reverses [0,k). Equal\
    \ values under comp are interchangeable.\n// This is a constructive bound, not\
    \ a minimum-distance algorithm.\ntemplate<class Seq, class Compare = std::less<>>\n\
    std::optional<std::vector<int>> pancake_prefix_rearrangement(\n        const Seq&\
    \ p, const Seq& q, Compare comp = {}) {\n    if (p.size() != q.size()) return\
    \ std::nullopt;\n    std::size_t m = p.size();\n    auto equal = [&](const auto&\
    \ x,const auto& y) { return !comp(x,y) && !comp(y,x); };\n    while (m && equal(p[m-1],q[m-1]))\
    \ --m;\n    if (!m) return std::vector<int>{};\n    if (m > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"pancake prefix length exceeds int\");\n   \
    \ // If one prefix flip suffices, the first and last mismatches must be mirrors.\n\
    \    std::size_t a=0;\n    while (equal(p[a],q[a])) ++a; // m-1 is known to differ.\n\
    \    if (a <= p.size()-m && a <= static_cast<std::size_t>(std::numeric_limits<int>::max())-m)\
    \ {\n        const auto k=a+m;\n        bool reversed=true;\n        for (std::size_t\
    \ i=0;i<k && reversed;++i) reversed=equal(p[k-1-i],q[i]);\n        if (reversed)\
    \ return std::vector<int>{static_cast<int>(k)};\n    }\n    std::map<typename\
    \ Seq::value_type,std::vector<int>,Compare> occurrence(comp);\n    for (int i=static_cast<int>(m);\
    \ i-- > 0;) occurrence[p[i]].push_back(i);\n    std::vector<int> target;\n   \
    \ target.reserve(m);\n    for (std::size_t i=0;i<m;++i) {\n        auto it = occurrence.find(q[i]);\n\
    \        if (it == occurrence.end() || it->second.empty()) return std::nullopt;\n\
    \        target.push_back(it->second.back()); it->second.pop_back();\n    }\n\
    \    if (m <= 4096) return pancake_prefix_detail::direct(target);\n    return\
    \ pancake_prefix_detail::path(target);\n}\n} // namespace eez::daily\n#line 3\
    \ \"benchmarks/pancake_prefix_rearrangement.cpp\"\n#include <array>\n#include\
    \ <chrono>\n#include <iostream>\n#line 7 \"benchmarks/pancake_prefix_rearrangement.cpp\"\
    \n#include <random>\n#line 9 \"benchmarks/pancake_prefix_rearrangement.cpp\"\n\
    \nint main() {\n    using namespace eez::daily::pancake_prefix_detail;\n    using\
    \ Clock = std::chrono::steady_clock;\n    std::cout << \"n direct_ms path_ms flips\\\
    n\";\n    for (int n : {512,2048,4096,8192,16384,32768,65536,200000}) {\n    \
    \    std::array<double,3> naive{}, tree{};\n        std::size_t flips = 0;\n \
    \       for (int rep=0; rep<3; ++rep) {\n            std::mt19937 rng(20261224+n+rep);\n\
    \            std::vector<int> target(n); std::iota(target.begin(),target.end(),0);\n\
    \            std::shuffle(target.begin(),target.end(),rng);\n            std::vector<int>\
    \ a,b;\n            auto time = [&](auto f) {\n                const auto t =\
    \ Clock::now(); f();\n                return std::chrono::duration<double,std::milli>(Clock::now()-t).count();\n\
    \            };\n            auto A = [&]{ if(n<=65536) naive[rep]=time([&]{a=direct(target);});\
    \ };\n            auto B = [&]{ tree[rep]=time([&]{b=path(target);}); };\n   \
    \         if(rep%2) {B(); A();} else {A(); B();}\n            if(n<=65536 && a!=b)\
    \ return 1;\n            flips=b.size();\n        }\n        std::sort(tree.begin(),tree.end());\
    \ std::sort(naive.begin(),naive.end());\n        std::cout<<n<<\" \";\n      \
    \  if(n<=65536) std::cout<<naive[1]; else std::cout<<\"-\";\n        std::cout<<\"\
    \ \"<<tree[1]<<\" \"<<flips<<\"\\n\";\n    }\n}\n"
  code: "#include \"../daily/algorithm/PancakePrefixRearrangement.hpp\"\n#include\
    \ <algorithm>\n#include <array>\n#include <chrono>\n#include <iostream>\n#include\
    \ <numeric>\n#include <random>\n#include <vector>\n\nint main() {\n    using namespace\
    \ eez::daily::pancake_prefix_detail;\n    using Clock = std::chrono::steady_clock;\n\
    \    std::cout << \"n direct_ms path_ms flips\\n\";\n    for (int n : {512,2048,4096,8192,16384,32768,65536,200000})\
    \ {\n        std::array<double,3> naive{}, tree{};\n        std::size_t flips\
    \ = 0;\n        for (int rep=0; rep<3; ++rep) {\n            std::mt19937 rng(20261224+n+rep);\n\
    \            std::vector<int> target(n); std::iota(target.begin(),target.end(),0);\n\
    \            std::shuffle(target.begin(),target.end(),rng);\n            std::vector<int>\
    \ a,b;\n            auto time = [&](auto f) {\n                const auto t =\
    \ Clock::now(); f();\n                return std::chrono::duration<double,std::milli>(Clock::now()-t).count();\n\
    \            };\n            auto A = [&]{ if(n<=65536) naive[rep]=time([&]{a=direct(target);});\
    \ };\n            auto B = [&]{ tree[rep]=time([&]{b=path(target);}); };\n   \
    \         if(rep%2) {B(); A();} else {A(); B();}\n            if(n<=65536 && a!=b)\
    \ return 1;\n            flips=b.size();\n        }\n        std::sort(tree.begin(),tree.end());\
    \ std::sort(naive.begin(),naive.end());\n        std::cout<<n<<\" \";\n      \
    \  if(n<=65536) std::cout<<naive[1]; else std::cout<<\"-\";\n        std::cout<<\"\
    \ \"<<tree[1]<<\" \"<<flips<<\"\\n\";\n    }\n}\n"
  dependsOn:
  - daily/algorithm/PancakePrefixRearrangement.hpp
  - daily/tree/LinkCutPathFold.hpp
  isVerificationFile: false
  path: benchmarks/pancake_prefix_rearrangement.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/pancake_prefix_rearrangement.cpp
layout: document
redirect_from:
- /library/benchmarks/pancake_prefix_rearrangement.cpp
- /library/benchmarks/pancake_prefix_rearrangement.cpp.html
title: benchmarks/pancake_prefix_rearrangement.cpp
---
