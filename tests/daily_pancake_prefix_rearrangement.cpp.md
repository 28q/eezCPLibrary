---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/PancakePrefixRearrangement.hpp
    title: "\u63A5\u982D\u8F9E\u306E\u53CD\u8EE2\u3060\u3051\u3067 2 \u5217\u3092\u4E00\
      \u81F4\u3055\u305B\u308B\u624B\u9806"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DynamicSequenceFold.hpp
    title: "\u9577\u3055\u304C\u5909\u308F\u308B\u5217\u306E\u533A\u9593\u96C6\u7D04\
      \u30FB\u4F5C\u7528\u30FB\u53CD\u8EE2 (DynamicSequenceFold)"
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
    \ pancake_prefix_detail::path(target);\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/data-structure/DynamicSequenceFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html\n\
    \n#line 5 \"daily/data-structure/DynamicSequenceFold.hpp\"\n#include <cstdint>\n\
    #line 12 \"daily/data-structure/DynamicSequenceFold.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Implicit treap with ordered aggregates. Map(action,aggregate,length)\n\
    // distributes over concatenation; Compose(newer,older) is newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass DynamicSequenceFold\
    \ {\n    struct Node {\n        T value,forward,backward;\n        std::optional<Action>\
    \ lazy;\n        std::uint64_t priority;\n        int left=0,right=0,size=1;\n\
    \        bool flip=false;\n    };\n    T id;\n    [[no_unique_address]] Combine\
    \ combine;\n    [[no_unique_address]] Map map;\n    [[no_unique_address]] Compose\
    \ compose;\n    std::uint64_t state;\n    std::vector<Node> arena;\n    std::vector<int>\
    \ free;\n    int root=0;\n\n    std::uint64_t priority() {\n        std::uint64_t\
    \ x=(state+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    int make_node(const T& value) {\n        Node x{value,value,value,std::nullopt,priority()};\n\
    \        if(!free.empty()) {\n            const int i=free.back();\n         \
    \   free.pop_back();\n            arena[i]=std::move(x);\n            return i;\n\
    \        }\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sequence treap indices exhausted\");\n\
    \        int i=int(arena.size());\n        arena.push_back(std::move(x));\n  \
    \      return i;\n    }\n    void pull(int i) {\n        auto& x=arena[i];\n \
    \       const auto& a=arena[x.left];\n        const auto& b=arena[x.right];\n\
    \        x.size=1+a.size+b.size;\n        x.forward=combine(combine(a.forward,x.value),b.forward);\n\
    \        x.backward=combine(combine(b.backward,x.value),a.backward);\n    }\n\
    \    void flip(int i) {\n        if(!i) return;\n        auto& x=arena[i];\n \
    \       std::swap(x.left,x.right);\n        std::swap(x.forward,x.backward);\n\
    \        x.flip=!x.flip;\n    }\n    void mark(int i,const Action& a) {\n    \
    \    if(!i) return;\n        auto& x=arena[i];\n        x.value=map(a,x.value,1);\n\
    \        x.forward=map(a,x.forward,x.size);\n        x.backward=map(a,x.backward,x.size);\n\
    \        if(x.left || x.right) {\n            if(x.lazy) x.lazy=compose(a,*x.lazy);\n\
    \            else x.lazy=a;\n        }\n    }\n    void push(int i) {\n      \
    \  auto& x=arena[i];\n        if(x.flip) {\n            flip(x.left); flip(x.right);\n\
    \            x.flip=false;\n        }\n        if(x.lazy) {\n            mark(x.left,*x.lazy);\
    \ mark(x.right,*x.lazy);\n            x.lazy.reset();\n        }\n    }\n    std::pair<int,int>\
    \ split(int i,int k) {\n        if(k==0) return {0,i};\n        if(k==arena[i].size)\
    \ return {i,0};\n        push(i);\n        auto& x=arena[i];\n        const int\
    \ l=arena[x.left].size;\n        if(k<=l) {\n            auto [a,b]=split(x.left,k);\n\
    \            x.left=b; pull(i);\n            return {a,i};\n        }\n      \
    \  auto [a,b]=split(x.right,k-l-1);\n        x.right=a; pull(i);\n        return\
    \ {i,b};\n    }\n    int merge(int a,int b) {\n        if(!a || !b) return a?a:b;\n\
    \        if(arena[a].priority>arena[b].priority) {\n            push(a); arena[a].right=merge(arena[a].right,b);\
    \ pull(a);\n            return a;\n        }\n        push(b); arena[b].left=merge(a,arena[b].left);\
    \ pull(b);\n        return b;\n    }\n    void check(int l,int r) const {\n  \
    \      if(l<0 || l>r || r>size()) throw std::out_of_range(\"invalid sequence range\"\
    );\n    }\n\npublic:\n    DynamicSequenceFold(std::span<const T> initial,T identity,Combine\
    \ combine_op,\n                        Map mapping,Compose composition,std::uint64_t\
    \ seed=0xc3495ef6748fea33ULL)\n        : id(std::move(identity)),combine(std::move(combine_op)),map(std::move(mapping)),\n\
    \          compose(std::move(composition)),state(seed) {\n        if(initial.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"initial sequence too large\");\n      \
    \  arena.reserve(initial.size()+1);\n        arena.push_back({id,id,id,std::nullopt,0,0,0,0,false});\n\
    \        std::vector<int> stack;\n        for(const T& v:initial) {\n        \
    \    int i=make_node(v),last=0;\n            while(!stack.empty() && arena[stack.back()].priority<arena[i].priority)\
    \ {\n                last=stack.back(); stack.pop_back();\n            }\n   \
    \         arena[i].left=last;\n            if(!stack.empty()) arena[stack.back()].right=i;\n\
    \            stack.push_back(i);\n        }\n        if(stack.empty()) return;\n\
    \        root=stack.front();\n        stack.assign(1,root);\n        for(std::size_t\
    \ i=0;i<stack.size();++i) {\n            const auto& x=arena[stack[i]];\n    \
    \        if(x.left) stack.push_back(x.left);\n            if(x.right) stack.push_back(x.right);\n\
    \        }\n        for(auto tail=stack.rbegin();tail!=stack.rend();++tail) pull(*tail);\n\
    \    }\n\n    int size() const { return arena[root].size; }\n    std::size_t storage_nodes()\
    \ const { return arena.size()-1; }\n\n    void insert(int k,const T& value) {\n\
    \        check(k,k);\n        int node=make_node(value);\n        auto [a,b]=split(root,k);\n\
    \        root=merge(merge(a,node),b);\n    }\n    T erase(int k) {\n        if(k<0\
    \ || k>=size()) throw std::out_of_range(\"sequence index\");\n        auto [a,rest]=split(root,k);\n\
    \        auto [mid,b]=split(rest,1);\n        T value=arena[mid].value;\n    \
    \    free.push_back(mid);\n        root=merge(a,b);\n        return value;\n \
    \   }\n\n    void reverse(int l,int r) {\n        check(l,r);\n        if(l==r)\
    \ return;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        flip(mid);\n        root=merge(merge(a,mid),b);\n    }\n    void apply(int\
    \ l,int r,const Action& action) {\n        check(l,r);\n        if(l==r) return;\n\
    \        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        mark(mid,action);\n        root=merge(merge(a,mid),b);\n    }\n    T\
    \ fold(int l,int r,bool reversed=false) {\n        check(l,r);\n        if(l==r)\
    \ return id;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        T answer=reversed?arena[mid].backward:arena[mid].forward;\n        root=merge(merge(a,mid),b);\n\
    \        return answer;\n    }\n    // k is indexed in the sequence after removing\
    \ [l,r).\n    void move(int l,int r,int k) {\n        check(l,r);\n        if(k<0\
    \ || k>size()-(r-l)) throw std::out_of_range(\"sequence move destination\");\n\
    \        if(l==r || k==l) return;\n        auto [a,rest]=split(root,l);\n    \
    \    auto [mid,b]=split(rest,r-l);\n        auto [head,tail]=split(merge(a,b),k);\n\
    \        root=merge(merge(head,mid),tail);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 4 \"tests/daily_pancake_prefix_rearrangement.cpp\"\n#include <cassert>\n\
    #line 8 \"tests/daily_pancake_prefix_rearrangement.cpp\"\n#include <iostream>\n\
    #line 10 \"tests/daily_pancake_prefix_rearrangement.cpp\"\n#include <random>\n\
    #include <string>\n#line 14 \"tests/daily_pancake_prefix_rearrangement.cpp\"\n\
    \nusing namespace eez::daily;\nstatic std::size_t pairs_checked=0, forced=0;\n\
    static void pairs(int maxn,int base) {\n    for(int n=0,num=1;n<=maxn;++n,num*=base)\
    \ {\n        std::vector<std::string> words(num,std::string(n,'a')),sorted;\n\
    \        for(int i=0;i<num;++i) {\n            int t=i;\n            for(auto&\
    \ c:words[i]) {c=static_cast<char>('a'+t%base);t/=base;}\n        }\n        sorted=words;\n\
    \        for(auto& s:sorted) std::sort(s.begin(),s.end());\n        for(int i=0;i<num;++i)\
    \ for(int j=0;j<num;++j) {\n            auto plan=pancake_prefix_rearrangement(words[i],words[j]);\n\
    \            assert(bool(plan)==(sorted[i]==sorted[j])); ++pairs_checked;\n  \
    \          if(!plan) continue;\n            std::string cur=words[i];\n      \
    \      for(int k:*plan) {\n                assert(k>=2 && k<=n);\n           \
    \     std::reverse(cur.begin(),cur.begin()+k);\n            }\n            assert(cur==words[j]);\n\
    \            assert(plan->size()<=static_cast<std::size_t>(std::max(0,2*n-3)));\n\
    \        }\n    }\n}\nstatic void permutations() {\n    for(int n=0;n<=8;++n)\
    \ {\n        std::vector<int> p(n),id(n);std::iota(id.begin(),id.end(),0);p=id;\n\
    \        do {\n            auto a=pancake_prefix_detail::direct(p),b=pancake_prefix_detail::path(p);\n\
    \            assert(a==b);\n            auto cur=id;\n            for(int k:b)\
    \ std::reverse(cur.begin(),cur.begin()+k);\n            assert(cur==p);++forced;\n\
    \        } while(std::next_permutation(p.begin(),p.end()));\n    }\n}\nstatic\
    \ void large(){\n    const int n=200000;\n    std::vector<unsigned> p(n),q;\n\
    \    for(int i=0;i<n;++i) p[i]=static_cast<unsigned>(i)%12347;\n    q=p;std::mt19937\
    \ rng(0x4de11);std::shuffle(q.begin(),q.end(),rng);\n    auto plan=pancake_prefix_rearrangement(p,q);assert(plan\
    \ && plan->size()<=2u*n-3);\n    // Independent implicit-treap replay, no linear-time\
    \ reverse per operation.\n    auto combine=[](unsigned x,unsigned y){return x^y;};\n\
    \    auto map=[](int,unsigned x,int){return x;};\n    auto compose=[](int,int){return\
    \ 0;};\n    DynamicSequenceFold<unsigned,int,decltype(combine),decltype(map),decltype(compose)>\
    \ treap(p,0u,combine,map,compose);\n    for(int k:*plan){ assert(k>=2 && k<=n);\
    \ treap.reverse(0,k); }\n    for(int i=0;i<n;++i) assert(treap.fold(i,i+1)==q[i]);\n\
    \    std::reverse(p.begin(),p.end());\n    const auto before=p; std::reverse(p.begin(),p.end());\n\
    \    auto one=pancake_prefix_rearrangement(p,before);\n    assert(one && one->size()==1\
    \ && (*one)[0]==n);\n}\nint main() {\n    pairs(7,2);pairs(5,3);permutations();large();\n\
    \    assert((pancake_prefix_rearrangement(std::string(\"abcda\"),std::string(\"\
    adcba\")) ==\n            std::optional<std::vector<int>>{{5}}));\n    assert(!pancake_prefix_rearrangement(std::string(\"\
    a\"),std::string(\"ab\")));\n    auto bykey=[](const auto& a,const auto& b){return\
    \ a.first<b.first;};\n    std::vector<std::pair<int,char>> p{{1,'a'},{2,'b'}},q{{2,'x'},{1,'y'}};\n\
    \    const auto plan=pancake_prefix_rearrangement(p,q,bykey);\n    assert((plan\
    \ && *plan==std::vector<int>{2})); // payloads explicitly not compared.\n    std::cout<<pairs_checked<<\"\
    \ pairs, \"<<forced<<\" permutations, 200k-element replay\\n\";\n}\n"
  code: "#include \"../daily/algorithm/PancakePrefixRearrangement.hpp\"\n#include\
    \ \"../daily/data-structure/DynamicSequenceFold.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <iostream>\n#include <numeric>\n#include <random>\n#include <string>\n\
    #include <utility>\n#include <vector>\n\nusing namespace eez::daily;\nstatic std::size_t\
    \ pairs_checked=0, forced=0;\nstatic void pairs(int maxn,int base) {\n    for(int\
    \ n=0,num=1;n<=maxn;++n,num*=base) {\n        std::vector<std::string> words(num,std::string(n,'a')),sorted;\n\
    \        for(int i=0;i<num;++i) {\n            int t=i;\n            for(auto&\
    \ c:words[i]) {c=static_cast<char>('a'+t%base);t/=base;}\n        }\n        sorted=words;\n\
    \        for(auto& s:sorted) std::sort(s.begin(),s.end());\n        for(int i=0;i<num;++i)\
    \ for(int j=0;j<num;++j) {\n            auto plan=pancake_prefix_rearrangement(words[i],words[j]);\n\
    \            assert(bool(plan)==(sorted[i]==sorted[j])); ++pairs_checked;\n  \
    \          if(!plan) continue;\n            std::string cur=words[i];\n      \
    \      for(int k:*plan) {\n                assert(k>=2 && k<=n);\n           \
    \     std::reverse(cur.begin(),cur.begin()+k);\n            }\n            assert(cur==words[j]);\n\
    \            assert(plan->size()<=static_cast<std::size_t>(std::max(0,2*n-3)));\n\
    \        }\n    }\n}\nstatic void permutations() {\n    for(int n=0;n<=8;++n)\
    \ {\n        std::vector<int> p(n),id(n);std::iota(id.begin(),id.end(),0);p=id;\n\
    \        do {\n            auto a=pancake_prefix_detail::direct(p),b=pancake_prefix_detail::path(p);\n\
    \            assert(a==b);\n            auto cur=id;\n            for(int k:b)\
    \ std::reverse(cur.begin(),cur.begin()+k);\n            assert(cur==p);++forced;\n\
    \        } while(std::next_permutation(p.begin(),p.end()));\n    }\n}\nstatic\
    \ void large(){\n    const int n=200000;\n    std::vector<unsigned> p(n),q;\n\
    \    for(int i=0;i<n;++i) p[i]=static_cast<unsigned>(i)%12347;\n    q=p;std::mt19937\
    \ rng(0x4de11);std::shuffle(q.begin(),q.end(),rng);\n    auto plan=pancake_prefix_rearrangement(p,q);assert(plan\
    \ && plan->size()<=2u*n-3);\n    // Independent implicit-treap replay, no linear-time\
    \ reverse per operation.\n    auto combine=[](unsigned x,unsigned y){return x^y;};\n\
    \    auto map=[](int,unsigned x,int){return x;};\n    auto compose=[](int,int){return\
    \ 0;};\n    DynamicSequenceFold<unsigned,int,decltype(combine),decltype(map),decltype(compose)>\
    \ treap(p,0u,combine,map,compose);\n    for(int k:*plan){ assert(k>=2 && k<=n);\
    \ treap.reverse(0,k); }\n    for(int i=0;i<n;++i) assert(treap.fold(i,i+1)==q[i]);\n\
    \    std::reverse(p.begin(),p.end());\n    const auto before=p; std::reverse(p.begin(),p.end());\n\
    \    auto one=pancake_prefix_rearrangement(p,before);\n    assert(one && one->size()==1\
    \ && (*one)[0]==n);\n}\nint main() {\n    pairs(7,2);pairs(5,3);permutations();large();\n\
    \    assert((pancake_prefix_rearrangement(std::string(\"abcda\"),std::string(\"\
    adcba\")) ==\n            std::optional<std::vector<int>>{{5}}));\n    assert(!pancake_prefix_rearrangement(std::string(\"\
    a\"),std::string(\"ab\")));\n    auto bykey=[](const auto& a,const auto& b){return\
    \ a.first<b.first;};\n    std::vector<std::pair<int,char>> p{{1,'a'},{2,'b'}},q{{2,'x'},{1,'y'}};\n\
    \    const auto plan=pancake_prefix_rearrangement(p,q,bykey);\n    assert((plan\
    \ && *plan==std::vector<int>{2})); // payloads explicitly not compared.\n    std::cout<<pairs_checked<<\"\
    \ pairs, \"<<forced<<\" permutations, 200k-element replay\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/PancakePrefixRearrangement.hpp
  - daily/tree/LinkCutPathFold.hpp
  - daily/data-structure/DynamicSequenceFold.hpp
  isVerificationFile: false
  path: tests/daily_pancake_prefix_rearrangement.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_pancake_prefix_rearrangement.cpp
layout: document
redirect_from:
- /library/tests/daily_pancake_prefix_rearrangement.cpp
- /library/tests/daily_pancake_prefix_rearrangement.cpp.html
title: tests/daily_pancake_prefix_rearrangement.cpp
---
