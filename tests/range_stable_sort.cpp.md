---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/RangeStableSort.hpp
    title: "\u533A\u9593\u306E\u5B89\u5B9A\u30BD\u30FC\u30C8\u3068\u9806\u5E8F\u4ED8\
      \u304D\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/RangeStableSort.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/RangeStableSort.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Sort any\
    \ subrange stably by signed key and fold in current sequence order.\n// No coordinate\
    \ registration, commutativity or idempotence is needed.\ntemplate<class Monoid>\n\
    class RangeStableSort {\npublic:\n    using Value = typename Monoid::value_type;\n\
    \    using Key = std::int64_t;\n    using Item = std::pair<Key,Value>;\n\nprivate:\n\
    \    struct Cell {\n        Value value, sum;\n        int left = -1, right =\
    \ -1, height = 1, count = 1;\n    };\n    struct Node {\n        Key key;    \
    \         // representative key of this prefix\n        int bit, child[2];   //\
    \ at bit=-1, child[0] is an equal-key AVL\n        int count;\n        Value sum[2];\
    \        // both key directions; neither reverses ties\n    };\n    struct Block\
    \ { int root; bool desc; };\n    using Blocks = std::map<int,Block>;\n\n    Monoid\
    \ op_;\n    std::vector<Cell> cells_;\n    std::vector<Node> nodes_;\n    std::vector<int>\
    \ free_;\n    Blocks blocks_;\n    int base_ = 1;\n    std::vector<Value> tree_;\n\
    \n    Value join(const Value& a,const Value& b) const { return op_.combine(a,b);\
    \ }\n    void check(int l,int r) const {\n        if (l < 0 || l > r || r > size())\
    \ throw std::out_of_range(\"interval\");\n    }\n    void index(int i) const {\n\
    \        if (i < 0 || i >= size()) throw std::out_of_range(\"position\");\n  \
    \  }\n\n    // Equal keys keep a sequence, not a single accumulated value: a\n\
    \    // subsequent operation can cut through the middle of a tie.\n    int height(int\
    \ x) const { return x < 0 ? 0 : cells_[x].height; }\n    int count(int x) const\
    \ { return x < 0 ? 0 : cells_[x].count; }\n    void pull(int x) {\n        auto&\
    \ a = cells_[x];\n        a.height = 1+std::max(height(a.left),height(a.right));\n\
    \        a.count = 1+count(a.left)+count(a.right);\n        a.sum = a.value;\n\
    \        if (a.left >= 0) a.sum = join(cells_[a.left].sum,a.sum);\n        if\
    \ (a.right >= 0) a.sum = join(a.sum,cells_[a.right].sum);\n    }\n    int right_rot(int\
    \ x) {\n        int y = cells_[x].left;\n        cells_[x].left = cells_[y].right;\n\
    \        cells_[y].right = x;\n        pull(x);\n        pull(y);\n        return\
    \ y;\n    }\n    int left_rot(int x) {\n        int y = cells_[x].right;\n   \
    \     cells_[x].right = cells_[y].left;\n        cells_[y].left = x;\n       \
    \ pull(x);\n        pull(y);\n        return y;\n    }\n    int balance(int x)\
    \ {\n        auto& a = cells_[x];\n        if (height(a.left) > height(a.right)+1)\
    \ {\n            auto& b = cells_[a.left];\n            if (height(b.left) < height(b.right))\
    \ a.left = left_rot(a.left);\n            return right_rot(x);\n        }\n  \
    \      if (height(a.right) > height(a.left)+1) {\n            auto& b = cells_[a.right];\n\
    \            if (height(b.right) < height(b.left)) a.right = right_rot(a.right);\n\
    \            return left_rot(x);\n        }\n        pull(x);\n        return\
    \ x;\n    }\n    int glue(int x,int p,int y) {\n        if (height(x) > height(y)+1)\
    \ {\n            cells_[x].right = glue(cells_[x].right,p,y);\n            return\
    \ balance(x);\n        }\n        if (height(y) > height(x)+1) {\n           \
    \ cells_[y].left = glue(x,p,cells_[y].left);\n            return balance(y);\n\
    \        }\n        cells_[p].left = x;\n        cells_[p].right = y;\n      \
    \  pull(p);\n        return p;\n    }\n    std::pair<int,int> divide(int x,int\
    \ k) {\n        if (!k) return {-1,x};\n        if (k == count(x)) return {x,-1};\n\
    \        int a = cells_[x].left, b = cells_[x].right;\n        if (k <= count(a))\
    \ {\n            auto [l,r] = divide(a,k);\n            return {l,glue(r,x,b)};\n\
    \        }\n        auto [l,r] = divide(b,k-count(a)-1);\n        return {glue(a,x,l),r};\n\
    \    }\n    int concat(int a,int b) {\n        auto [rest,p] = divide(a,count(a)-1);\n\
    \        return glue(rest,p,b);\n    }\n    Value tied(int x,int l,int r) const\
    \ {\n        const auto& a = cells_[x];\n        if (l == 0 && r == a.count) return\
    \ a.sum;\n        int m = count(a.left);\n        if (r <= m) return tied(a.left,l,r);\n\
    \        if (l > m) return tied(a.right,l-m-1,r-m-1);\n        Value z = a.value;\n\
    \        if (l < m) z = join(tied(a.left,l,m),z);\n        if (r > m+1) z = join(z,tied(a.right,0,r-m-1));\n\
    \        return z;\n    }\n\n    static std::uint64_t tag(Key k) { return std::uint64_t(k)^(std::uint64_t(1)<<63);\
    \ }\n    static int side(Key k,int bit) { return int((tag(k)>>bit)&1); }\n   \
    \ int create(Node a) {\n        if (free_.empty()) {\n            int id = int(nodes_.size());\n\
    \            nodes_.push_back(std::move(a));\n            return id;\n       \
    \ }\n        int id = free_.back();\n        free_.pop_back();\n        nodes_[id]\
    \ = std::move(a);\n        return id;\n    }\n    int leaf(Key k,int x) {\n  \
    \      const auto& a = cells_[x];\n        return create({k,-1,{x,-1},a.count,{a.sum,a.sum}});\n\
    \    }\n    int update(int x) {\n        auto& a = nodes_[x];\n        if (a.bit\
    \ < 0) {\n            const auto& b = cells_[a.child[0]];\n            a.count\
    \ = b.count;\n            a.sum[0] = a.sum[1] = b.sum;\n        } else {\n   \
    \         const auto& l = nodes_[a.child[0]];\n            const auto& r = nodes_[a.child[1]];\n\
    \            a.key = l.key;\n            a.count = l.count+r.count;\n        \
    \    a.sum[0] = join(l.sum[0],r.sum[0]);\n            a.sum[1] = join(r.sum[1],l.sum[1]);\n\
    \        }\n        return x;\n    }\n    // Destructive Patricia union. All equal\
    \ keys of a must precede b's.\n    int meld(int a,int b) {\n        int i = nodes_[a].bit,\
    \ j = nodes_[b].bit;\n        Key x = nodes_[a].key, y = nodes_[b].key;\n    \
    \    int bit = int(std::bit_width(tag(x)^tag(y)))-1;\n        if (bit > std::max(i,j))\
    \ {\n            if (side(x,bit)) std::swap(a,b);\n            auto e = op_.identity();\n\
    \            return update(create({nodes_[a].key,bit,{a,b},0,{e,e}}));\n     \
    \   }\n        if (i > j) {\n            int d = side(y,i);\n            nodes_[a].child[d]\
    \ = meld(nodes_[a].child[d],b);\n            return update(a);\n        }\n  \
    \      if (j > i) {\n            int d = side(x,j);\n            nodes_[b].child[d]\
    \ = meld(a,nodes_[b].child[d]);\n            return update(b);\n        }\n  \
    \      if (i < 0) {\n            nodes_[a].child[0] = concat(nodes_[a].child[0],nodes_[b].child[0]);\n\
    \        } else {\n            for (int d = 0; d < 2; ++d)\n                nodes_[a].child[d]\
    \ = meld(nodes_[a].child[d],nodes_[b].child[d]);\n        }\n        free_.push_back(b);\n\
    \        return update(a);\n    }\n    // Cut off exactly k elements, with 0 <\
    \ k < count.\n    std::pair<int,int> split(int x,int k,bool desc) {\n        if\
    \ (nodes_[x].bit < 0) {\n            auto [l,r] = divide(nodes_[x].child[0],k);\n\
    \            nodes_[x].child[0] = l;\n            return {update(x),leaf(nodes_[x].key,r)};\n\
    \        }\n        int a = nodes_[x].child[desc], b = nodes_[x].child[!desc];\n\
    \        int m = nodes_[a].count;\n        if (k == m) {\n            free_.push_back(x);\n\
    \            return {a,b};\n        }\n        if (k < m) {\n            auto\
    \ [l,r] = split(a,k,desc);\n            nodes_[x].child[desc] = r;\n         \
    \   return {l,update(x)};\n        }\n        auto [l,r] = split(b,k-m,desc);\n\
    \        nodes_[x].child[!desc] = l;\n        return {update(x),r};\n    }\n\n\
    \    Value slice(int x,bool desc,int l,int r) const {\n        const auto& a =\
    \ nodes_[x];\n        if (l == 0 && r == a.count) return a.sum[desc];\n      \
    \  if (a.bit < 0) return tied(a.child[0],l,r);\n        int i = a.child[desc],\
    \ j = a.child[!desc], m = nodes_[i].count;\n        if (r <= m) return slice(i,desc,l,r);\n\
    \        if (l >= m) return slice(j,desc,l-m,r-m);\n        return join(slice(i,desc,l,m),slice(j,desc,0,r-m));\n\
    \    }\n\n    // Only the first position of each sorted block carries its aggregate.\n\
    \    void assign(int pos,const Value& z) {\n        int i = pos+base_;\n     \
    \   tree_[i] = z;\n        while ((i >>= 1)) tree_[i] = join(tree_[2*i],tree_[2*i+1]);\n\
    \    }\n    Value between(int l,int r) const {\n        Value a = op_.identity(),\
    \ b = op_.identity();\n        for (l += base_, r += base_; l < r; l /= 2, r /=\
    \ 2) {\n            if (l&1) a = join(a,tree_[l++]);\n            if (r&1) b =\
    \ join(tree_[--r],b);\n        }\n        return join(a,b);\n    }\n    typename\
    \ Blocks::iterator cut(int pos) {\n        if (pos == size()) return blocks_.end();\n\
    \        auto it = std::prev(blocks_.upper_bound(pos));\n        if (it->first\
    \ == pos) return it;\n        auto& block = it->second;\n        auto [a,b] =\
    \ split(block.root,pos-it->first,block.desc);\n        block.root = a;\n     \
    \   assign(it->first,nodes_[a].sum[block.desc]);\n        assign(pos,nodes_[b].sum[block.desc]);\n\
    \        return blocks_.emplace_hint(std::next(it),pos,Block{b,block.desc});\n\
    \    }\n\npublic:\n    explicit RangeStableSort(const std::vector<Item>& values,Monoid\
    \ op): op_(std::move(op)) {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()/4))\n\
    \            throw std::length_error(\"too many items\");\n        int n = int(values.size());\n\
    \        while (base_ < n) base_ *= 2;\n        tree_.assign(2*base_,op_.identity());\n\
    \        cells_.reserve(n);\n        nodes_.reserve(2*n);\n        for (int i\
    \ = 0; i < n; ++i) {\n            const auto& [key,v] = values[i];\n         \
    \   cells_.push_back({v,v});\n            int root = leaf(key,i);\n          \
    \  blocks_.emplace_hint(blocks_.end(),i,Block{root,false});\n            tree_[i+base_]\
    \ = v;\n        }\n        for (int i = base_-1; i > 0; --i) tree_[i] = join(tree_[2*i],tree_[2*i+1]);\n\
    \    }\n    int size() const { return int(cells_.size()); }\n    void set(int\
    \ i,Key key,Value value) {\n        index(i);\n        auto it = cut(i);\n   \
    \     cut(i+1);\n        auto& root = nodes_[it->second.root];\n        root.key\
    \ = key;\n        auto& cell = cells_[root.child[0]];\n        cell.sum = cell.value\
    \ = std::move(value);\n        root.sum[0] = root.sum[1] = cell.sum;\n       \
    \ assign(i,cell.sum);\n    }\n    Item get(int i) const {\n        index(i);\n\
    \        auto it = std::prev(blocks_.upper_bound(i));\n        int k = i-it->first,\
    \ x = it->second.root;\n        bool d = it->second.desc;\n        while (nodes_[x].bit\
    \ >= 0) {\n            int y = nodes_[x].child[d];\n            if (k < nodes_[y].count)\
    \ x = y;\n            else {\n                k -= nodes_[y].count;\n        \
    \        x = nodes_[x].child[!d];\n            }\n        }\n        return {nodes_[x].key,tied(nodes_[x].child[0],k,k+1)};\n\
    \    }\n    void sort(int l,int r,bool descending = false) {\n        check(l,r);\n\
    \        if (r-l < 2) return;\n        auto it = cut(l);\n        auto end = cut(r);\n\
    \        auto& a = it->second;\n        for (auto p = std::next(it); p != end;)\
    \ {\n            a.root = meld(a.root,p->second.root);\n            assign(p->first,op_.identity());\n\
    \            p = blocks_.erase(p);\n        }\n        a.desc = descending;\n\
    \        assign(l,nodes_[a.root].sum[a.desc]);\n    }\n    Value fold(int l,int\
    \ r) const {\n        check(l,r);\n        if (l == r) return op_.identity();\n\
    \        auto a = std::prev(blocks_.upper_bound(l));\n        auto b = std::prev(blocks_.upper_bound(r-1));\n\
    \        int x = a->second.root, y = b->second.root;\n        const int k = l-a->first,\
    \ h = r-b->first;\n        if (a == b) return slice(x,a->second.desc,k,h);\n \
    \       auto first = slice(x,a->second.desc,k,nodes_[x].count);\n        auto\
    \ last = slice(y,b->second.desc,0,h);\n        return join(join(first,between(a->first+1,b->first)),last);\n\
    \    }\n};\n} // namespace eez::fast\n#line 2 \"tests/range_stable_sort.cpp\"\n\
    #include <cassert>\n#line 4 \"tests/range_stable_sort.cpp\"\n#include <random>\n\
    \nstruct Ops {\n    struct value_type { std::uint64_t a,b; bool operator==(const\
    \ value_type&) const = default; };\n    value_type identity() const { return {1,0};\
    \ }\n    value_type combine(value_type x,value_type y) const { return {x.a*y.a,y.a*x.b+y.b};\
    \ }\n};\nusing F = eez::fast::RangeStableSort<Ops>;\nusing Item = F::Item;\nstatic\
    \ void verify(const F& f,const std::vector<Item>& a,int l,int r){\n    auto z=Ops{}.identity();\n\
    \    for(int i=l;i<r;++i)z=Ops{}.combine(z,a[i].second);\n    assert(f.fold(l,r)==z);\n\
    }\nint main(){\n    std::mt19937_64 gen(38421);\n    for(int t=0;t<500;++t){\n\
    \        int n=int(gen()%80);\n        auto item=[&]()->Item {\n            F::Key\
    \ key=int(gen()%13)-6;\n            if(t%3==1)key=std::bit_cast<F::Key>(gen());\n\
    \            if(t%3==2 && gen()%2)key=std::numeric_limits<F::Key>::min();\n  \
    \          return {key,{gen(),gen()}};\n        };\n        std::vector<Item>\
    \ a;\n        for(int i=0;i<n;++i)a.push_back(item());\n        F f(a,Ops{});\n\
    \        for(int q=0;q<330;++q){\n            int l=int(gen()%(n+1)),r=int(gen()%(n+1));if(l>r)std::swap(l,r);\n\
    \            if(n && q%5==0){\n                int i=int(gen()%n);a[i]=item();f.set(i,a[i].first,a[i].second);\n\
    \            }else if(q%3!=0){\n                bool desc=bool(gen()%2);\n   \
    \             f.sort(l,r,desc);\n                std::stable_sort(a.begin()+l,a.begin()+r,[&](const\
    \ Item& x,const Item& y){\n                    return desc?x.first>y.first:x.first<y.first;\n\
    \                });\n            }\n            verify(f,a,l,r);\n          \
    \  if(n){int i=int(gen()%n);assert(f.get(i)==a[i]);}\n            if(q%32==0)for(int\
    \ i=0;i<n;++i)assert(f.get(i)==a[i]);\n        }\n    }\n    const int n=100000;\n\
    \    std::vector<Item> a;\n    for(int i=0;i<n;++i)a.push_back({i%2,{2,std::uint64_t(i)}});\n\
    \    F f(a,Ops{});\n    f.sort(0,n,true);\n    for(int i=0;i<n/2;++i){assert(f.get(i)==a[2*i+1]);assert(f.get(i+n/2)==a[2*i]);}\n\
    \    for(int i=0;i<1000;++i)f.sort(0,n,i%2!=0);\n    for(int i=0;i<n/2;++i)assert(f.get(i)==a[2*i+1]);\n\
    \    try{f.sort(-1,1);assert(false);}catch(const std::out_of_range&){}\n    try{(void)f.get(n);assert(false);}catch(const\
    \ std::out_of_range&){}\n    try{f.set(n,1,{3,2});assert(false);}catch(const std::out_of_range&){}\n\
    }\n"
  code: "#include \"../fast/data-structure/RangeStableSort.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n\nstruct Ops {\n    struct value_type {\
    \ std::uint64_t a,b; bool operator==(const value_type&) const = default; };\n\
    \    value_type identity() const { return {1,0}; }\n    value_type combine(value_type\
    \ x,value_type y) const { return {x.a*y.a,y.a*x.b+y.b}; }\n};\nusing F = eez::fast::RangeStableSort<Ops>;\n\
    using Item = F::Item;\nstatic void verify(const F& f,const std::vector<Item>&\
    \ a,int l,int r){\n    auto z=Ops{}.identity();\n    for(int i=l;i<r;++i)z=Ops{}.combine(z,a[i].second);\n\
    \    assert(f.fold(l,r)==z);\n}\nint main(){\n    std::mt19937_64 gen(38421);\n\
    \    for(int t=0;t<500;++t){\n        int n=int(gen()%80);\n        auto item=[&]()->Item\
    \ {\n            F::Key key=int(gen()%13)-6;\n            if(t%3==1)key=std::bit_cast<F::Key>(gen());\n\
    \            if(t%3==2 && gen()%2)key=std::numeric_limits<F::Key>::min();\n  \
    \          return {key,{gen(),gen()}};\n        };\n        std::vector<Item>\
    \ a;\n        for(int i=0;i<n;++i)a.push_back(item());\n        F f(a,Ops{});\n\
    \        for(int q=0;q<330;++q){\n            int l=int(gen()%(n+1)),r=int(gen()%(n+1));if(l>r)std::swap(l,r);\n\
    \            if(n && q%5==0){\n                int i=int(gen()%n);a[i]=item();f.set(i,a[i].first,a[i].second);\n\
    \            }else if(q%3!=0){\n                bool desc=bool(gen()%2);\n   \
    \             f.sort(l,r,desc);\n                std::stable_sort(a.begin()+l,a.begin()+r,[&](const\
    \ Item& x,const Item& y){\n                    return desc?x.first>y.first:x.first<y.first;\n\
    \                });\n            }\n            verify(f,a,l,r);\n          \
    \  if(n){int i=int(gen()%n);assert(f.get(i)==a[i]);}\n            if(q%32==0)for(int\
    \ i=0;i<n;++i)assert(f.get(i)==a[i]);\n        }\n    }\n    const int n=100000;\n\
    \    std::vector<Item> a;\n    for(int i=0;i<n;++i)a.push_back({i%2,{2,std::uint64_t(i)}});\n\
    \    F f(a,Ops{});\n    f.sort(0,n,true);\n    for(int i=0;i<n/2;++i){assert(f.get(i)==a[2*i+1]);assert(f.get(i+n/2)==a[2*i]);}\n\
    \    for(int i=0;i<1000;++i)f.sort(0,n,i%2!=0);\n    for(int i=0;i<n/2;++i)assert(f.get(i)==a[2*i+1]);\n\
    \    try{f.sort(-1,1);assert(false);}catch(const std::out_of_range&){}\n    try{(void)f.get(n);assert(false);}catch(const\
    \ std::out_of_range&){}\n    try{f.set(n,1,{3,2});assert(false);}catch(const std::out_of_range&){}\n\
    }\n"
  dependsOn:
  - fast/data-structure/RangeStableSort.hpp
  isVerificationFile: false
  path: tests/range_stable_sort.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/range_stable_sort.cpp
layout: document
redirect_from:
- /library/tests/range_stable_sort.cpp
- /library/tests/range_stable_sort.cpp.html
title: tests/range_stable_sort.cpp
---
