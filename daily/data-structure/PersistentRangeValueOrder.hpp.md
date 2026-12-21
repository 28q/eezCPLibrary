---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_persistent_range_value_order.cpp
    title: tests/daily_persistent_range_value_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeValueOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRangeValueOrder.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentRangeValueOrder.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeValueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentRangeValueOrder {\n    using I = std::uint32_t;\n\
    public:\n    using Key = std::int64_t;\n    class Version {\n        friend PersistentRangeValueOrder;\n\
    \        const PersistentRangeValueOrder* owner_ = nullptr;\n        I root_ =\
    \ 0;\n        Version(const PersistentRangeValueOrder* owner,I root) : owner_(owner),root_(root)\
    \ {}\n    public:\n        Version() = default;\n        friend bool operator==(const\
    \ Version&,const Version&) = default;\n    };\n    struct Hit {\n        Key value;\n\
    \        std::size_t first;\n        friend bool operator==(const Hit&,const Hit&)\
    \ = default;\n    };\n\nprivate:\n    struct Pos { I left=0,right=0,count=0; };\n\
    \    struct Value { I left=0,right=0,positions=0; };\n    struct Record { I key,position;\
    \ };\n    std::size_t n_;\n    std::vector<Key> keys_;\n    std::vector<Pos> pos_{Pos{},Pos{}};\
    \ // 0 = empty, 1 = whole segment is occupied\n    std::vector<Value> val_{Value{}};\n\
    \    I initial_=0;\n\n    template<class Node>\n    static I save(std::vector<Node>&\
    \ arena,Node node) {\n        if (arena.size() >= std::numeric_limits<I>::max())\n\
    \            throw std::length_error(\"persistent order arena\");\n        const\
    \ auto i = I(arena.size());\n        arena.push_back(node);\n        return i;\n\
    \    }\n    I pcount(I v,std::size_t l,std::size_t r) const {\n        return\
    \ v == 1 ? I(r-l) : pos_[v].count;\n    }\n    I combine_pos(I x,I y,std::size_t\
    \ l,std::size_t m,std::size_t r) {\n        if (x == y && x < 2) return x;\n \
    \       return save(pos_,{x,y,I(pcount(x,l,m)+pcount(y,m,r))});\n    }\n    I\
    \ build_pos(std::span<const Record> a,std::size_t l,std::size_t r) {\n       \
    \ if (a.empty()) return 0;\n        if (a.size() == r-l) return 1;\n        const\
    \ auto m = l+(r-l)/2;\n        const auto it = std::partition_point(a.begin(),a.end(),[&](Record\
    \ x) { return x.position < m; });\n        const auto s = std::size_t(it-a.begin());\n\
    \        const auto x = build_pos(a.first(s),l,m),y = build_pos(a.subspan(s),m,r);\n\
    \        return combine_pos(x,y,l,m,r);\n    }\n    I build(std::span<Record>\
    \ a,std::span<Record> scratch,std::size_t l,std::size_t r) {\n        if (a.empty())\
    \ return 0;\n        const auto p = build_pos(a,0,n_);\n        if (r-l == 1)\
    \ return save(val_,{0,0,p});\n        const auto m = l+(r-l)/2;\n        std::size_t\
    \ s = 0;\n        for (auto x : a) s += x.key < m;\n        std::size_t i = 0,j\
    \ = s;\n        for (auto x : a) scratch[x.key < m ? i++ : j++] = x;\n       \
    \ std::copy(scratch.begin(),scratch.end(),a.begin());\n        const auto x =\
    \ build(a.first(s),scratch.first(s),l,m);\n        const auto y = build(a.subspan(s),scratch.subspan(s),m,r);\n\
    \        return save(val_,{x,y,p});\n    }\n    I set_pos(I v,std::size_t l,std::size_t\
    \ r,std::size_t i,bool on) {\n        if (v < 2 && (v == 1) == on) return v;\n\
    \        if (r-l == 1) return on ? 1 : 0;\n        auto x = v < 2 ? v : pos_[v].left;\n\
    \        auto y = v < 2 ? v : pos_[v].right;\n        const auto m = l+(r-l)/2;\n\
    \        if (i < m) x = set_pos(x,l,m,i,on);\n        else y = set_pos(y,m,r,i,on);\n\
    \        return combine_pos(x,y,l,m,r);\n    }\n    I write(I v,std::size_t l,std::size_t\
    \ r,I k,std::size_t i,bool on) {\n        auto node = val_[v];\n        node.positions\
    \ = set_pos(node.positions,0,n_,i,on);\n        if (!node.positions) return 0;\n\
    \        if (r-l != 1) {\n            const auto m = l+(r-l)/2;\n            if\
    \ (k < m) node.left = write(node.left,l,m,k,i,on);\n            else node.right\
    \ = write(node.right,m,r,k,i,on);\n        }\n        return save(val_,node);\n\
    \    }\n    I replace(I v,std::size_t l,std::size_t r,I before,I after,std::size_t\
    \ i) {\n        auto node = val_[v];\n        const auto m = l+(r-l)/2;\n    \
    \    if (before < m && after < m) node.left = replace(node.left,l,m,before,after,i);\n\
    \        else if (before >= m && after >= m) node.right = replace(node.right,m,r,before,after,i);\n\
    \        else if (before < m) {\n            node.left = write(node.left,l,m,before,i,false);\n\
    \            node.right = write(node.right,m,r,after,i,true);\n        } else\
    \ {\n            node.left = write(node.left,l,m,after,i,true);\n            node.right\
    \ = write(node.right,m,r,before,i,false);\n        }\n        // The position\
    \ still belongs to this common ancestor, so its position root is unchanged.\n\
    \        return save(val_,node);\n    }\n    std::size_t query_pos(I v,std::size_t\
    \ l,std::size_t r,std::size_t x,std::size_t y) const {\n        if (!v || y <=\
    \ l || r <= x) return 0;\n        if (v == 1) return std::min(r,y)-std::max(l,x);\n\
    \        if (x <= l && r <= y) return pos_[v].count;\n        const auto m = l+(r-l)/2;\n\
    \        return query_pos(pos_[v].left,l,m,x,y)+query_pos(pos_[v].right,m,r,x,y);\n\
    \    }\n    std::size_t first_pos(I v,std::size_t l,std::size_t r,std::size_t\
    \ x,std::size_t y) const {\n        if (!v || y <= l || r <= x) return n_;\n \
    \       if (v == 1) return std::max(l,x);\n        const auto m = l+(r-l)/2;\n\
    \        const auto a = first_pos(pos_[v].left,l,m,x,y);\n        return a ==\
    \ n_ ? first_pos(pos_[v].right,m,r,x,y) : a;\n    }\n    std::size_t below(I p,std::size_t\
    \ x,std::size_t y,std::size_t bound) const {\n        if (bound == keys_.size())\
    \ return y-x;\n        std::size_t ans = 0,l = 0,r = keys_.size();\n        while\
    \ (p && bound > l) {\n            if (bound >= r) return ans+query_pos(val_[p].positions,0,n_,x,y);\n\
    \            const auto m = l+(r-l)/2;\n            if (bound <= m) { p = val_[p].left;\
    \ r = m; }\n            else {\n                ans += query_pos(val_[val_[p].left].positions,0,n_,x,y);\n\
    \                p = val_[p].right;\n                l = m;\n            }\n \
    \       }\n        return ans;\n    }\n    std::pair<I,I> select(I p,std::size_t\
    \ x,std::size_t y,std::size_t k) const {\n        std::size_t l = 0,r = keys_.size();\n\
    \        while (r-l > 1) {\n            const auto m = l+(r-l)/2;\n          \
    \  const auto left = val_[p].left;\n            const auto n = query_pos(val_[left].positions,0,n_,x,y);\n\
    \            if (k < n) { p = left; r = m; }\n            else { k -= n; p = val_[p].right;\
    \ l = m; }\n        }\n        return {I(l),val_[p].positions};\n    }\n    void\
    \ check(Version v,std::size_t x,std::size_t y) const {\n        if (v.owner_ !=\
    \ this) throw std::invalid_argument(\"foreign persistent order version\");\n \
    \       if (x > y || y > n_) throw std::out_of_range(\"persistent order range\"\
    );\n    }\n    std::size_t id(Key x) const {\n        return std::size_t(std::lower_bound(keys_.begin(),keys_.end(),x)-keys_.begin());\n\
    \    }\n\npublic:\n    explicit PersistentRangeValueOrder(std::span<const Key>\
    \ a,std::span<const Key> allowed = {})\n        : n_(a.size()) {\n        if (n_\
    \ > std::numeric_limits<I>::max()) throw std::length_error(\"persistent order\
    \ array\");\n        keys_.assign(a.begin(),a.end());\n        keys_.insert(keys_.end(),allowed.begin(),allowed.end());\n\
    \        std::sort(keys_.begin(),keys_.end());\n        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());\n\
    \        if (keys_.size() > std::numeric_limits<I>::max()) throw std::length_error(\"\
    persistent order keys\");\n        std::vector<Record> data;\n        data.reserve(n_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) data.push_back({I(id(a[i])),I(i)});\n\
    \        std::vector<Record> scratch(n_);\n        initial_ = build(data,scratch,0,keys_.size());\n\
    \    }\n    PersistentRangeValueOrder(const PersistentRangeValueOrder&) = delete;\n\
    \    PersistentRangeValueOrder& operator=(const PersistentRangeValueOrder&) =\
    \ delete;\n\n    std::size_t size() const { return n_; }\n    std::size_t nodes()\
    \ const { return pos_.size()+val_.size()-3; }\n    Version initial() const { return\
    \ Version(this,initial_); }\n    Key get(Version v,std::size_t i) const {\n  \
    \      if (i >= n_) throw std::out_of_range(\"persistent order position\");\n\
    \        check(v,i,i+1);\n        return keys_[select(v.root_,i,i+1,0).first];\n\
    \    }\n    Version set(Version v,std::size_t i,Key x) {\n        if (i >= n_)\
    \ throw std::out_of_range(\"persistent order position\");\n        check(v,i,i+1);\n\
    \        const auto k = id(x);\n        if (k == keys_.size() || keys_[k] != x)\
    \ throw std::invalid_argument(\"unregistered persistent order key\");\n      \
    \  const auto old = select(v.root_,i,i+1,0).first;\n        return old == k ?\
    \ v : Version(this,replace(v.root_,0,keys_.size(),old,I(k),i));\n    }\n    std::size_t\
    \ count_less(Version v,std::size_t l,std::size_t r,Key x) const {\n        check(v,l,r);\n\
    \        return l == r ? 0 : below(v.root_,l,r,id(x));\n    }\n    std::size_t\
    \ count_band(Version v,std::size_t l,std::size_t r,Key lo,Key hi) const {\n  \
    \      check(v,l,r);\n        if (l == r || lo > hi) return 0;\n        const\
    \ auto y = std::size_t(std::upper_bound(keys_.begin(),keys_.end(),hi)-keys_.begin());\n\
    \        return below(v.root_,l,r,y)-below(v.root_,l,r,id(lo));\n    }\n    //\
    \ The witness is the earliest occurrence of the selected value in [l,r).\n   \
    \ std::optional<Hit> kth(Version v,std::size_t l,std::size_t r,std::size_t k)\
    \ const {\n        check(v,l,r);\n        if (k >= r-l) return std::nullopt;\n\
    \        const auto [id,p] = select(v.root_,l,r,k);\n        return Hit{keys_[id],first_pos(p,0,n_,l,r)};\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRangeValueOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeValueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentRangeValueOrder {\n    using I = std::uint32_t;\n\
    public:\n    using Key = std::int64_t;\n    class Version {\n        friend PersistentRangeValueOrder;\n\
    \        const PersistentRangeValueOrder* owner_ = nullptr;\n        I root_ =\
    \ 0;\n        Version(const PersistentRangeValueOrder* owner,I root) : owner_(owner),root_(root)\
    \ {}\n    public:\n        Version() = default;\n        friend bool operator==(const\
    \ Version&,const Version&) = default;\n    };\n    struct Hit {\n        Key value;\n\
    \        std::size_t first;\n        friend bool operator==(const Hit&,const Hit&)\
    \ = default;\n    };\n\nprivate:\n    struct Pos { I left=0,right=0,count=0; };\n\
    \    struct Value { I left=0,right=0,positions=0; };\n    struct Record { I key,position;\
    \ };\n    std::size_t n_;\n    std::vector<Key> keys_;\n    std::vector<Pos> pos_{Pos{},Pos{}};\
    \ // 0 = empty, 1 = whole segment is occupied\n    std::vector<Value> val_{Value{}};\n\
    \    I initial_=0;\n\n    template<class Node>\n    static I save(std::vector<Node>&\
    \ arena,Node node) {\n        if (arena.size() >= std::numeric_limits<I>::max())\n\
    \            throw std::length_error(\"persistent order arena\");\n        const\
    \ auto i = I(arena.size());\n        arena.push_back(node);\n        return i;\n\
    \    }\n    I pcount(I v,std::size_t l,std::size_t r) const {\n        return\
    \ v == 1 ? I(r-l) : pos_[v].count;\n    }\n    I combine_pos(I x,I y,std::size_t\
    \ l,std::size_t m,std::size_t r) {\n        if (x == y && x < 2) return x;\n \
    \       return save(pos_,{x,y,I(pcount(x,l,m)+pcount(y,m,r))});\n    }\n    I\
    \ build_pos(std::span<const Record> a,std::size_t l,std::size_t r) {\n       \
    \ if (a.empty()) return 0;\n        if (a.size() == r-l) return 1;\n        const\
    \ auto m = l+(r-l)/2;\n        const auto it = std::partition_point(a.begin(),a.end(),[&](Record\
    \ x) { return x.position < m; });\n        const auto s = std::size_t(it-a.begin());\n\
    \        const auto x = build_pos(a.first(s),l,m),y = build_pos(a.subspan(s),m,r);\n\
    \        return combine_pos(x,y,l,m,r);\n    }\n    I build(std::span<Record>\
    \ a,std::span<Record> scratch,std::size_t l,std::size_t r) {\n        if (a.empty())\
    \ return 0;\n        const auto p = build_pos(a,0,n_);\n        if (r-l == 1)\
    \ return save(val_,{0,0,p});\n        const auto m = l+(r-l)/2;\n        std::size_t\
    \ s = 0;\n        for (auto x : a) s += x.key < m;\n        std::size_t i = 0,j\
    \ = s;\n        for (auto x : a) scratch[x.key < m ? i++ : j++] = x;\n       \
    \ std::copy(scratch.begin(),scratch.end(),a.begin());\n        const auto x =\
    \ build(a.first(s),scratch.first(s),l,m);\n        const auto y = build(a.subspan(s),scratch.subspan(s),m,r);\n\
    \        return save(val_,{x,y,p});\n    }\n    I set_pos(I v,std::size_t l,std::size_t\
    \ r,std::size_t i,bool on) {\n        if (v < 2 && (v == 1) == on) return v;\n\
    \        if (r-l == 1) return on ? 1 : 0;\n        auto x = v < 2 ? v : pos_[v].left;\n\
    \        auto y = v < 2 ? v : pos_[v].right;\n        const auto m = l+(r-l)/2;\n\
    \        if (i < m) x = set_pos(x,l,m,i,on);\n        else y = set_pos(y,m,r,i,on);\n\
    \        return combine_pos(x,y,l,m,r);\n    }\n    I write(I v,std::size_t l,std::size_t\
    \ r,I k,std::size_t i,bool on) {\n        auto node = val_[v];\n        node.positions\
    \ = set_pos(node.positions,0,n_,i,on);\n        if (!node.positions) return 0;\n\
    \        if (r-l != 1) {\n            const auto m = l+(r-l)/2;\n            if\
    \ (k < m) node.left = write(node.left,l,m,k,i,on);\n            else node.right\
    \ = write(node.right,m,r,k,i,on);\n        }\n        return save(val_,node);\n\
    \    }\n    I replace(I v,std::size_t l,std::size_t r,I before,I after,std::size_t\
    \ i) {\n        auto node = val_[v];\n        const auto m = l+(r-l)/2;\n    \
    \    if (before < m && after < m) node.left = replace(node.left,l,m,before,after,i);\n\
    \        else if (before >= m && after >= m) node.right = replace(node.right,m,r,before,after,i);\n\
    \        else if (before < m) {\n            node.left = write(node.left,l,m,before,i,false);\n\
    \            node.right = write(node.right,m,r,after,i,true);\n        } else\
    \ {\n            node.left = write(node.left,l,m,after,i,true);\n            node.right\
    \ = write(node.right,m,r,before,i,false);\n        }\n        // The position\
    \ still belongs to this common ancestor, so its position root is unchanged.\n\
    \        return save(val_,node);\n    }\n    std::size_t query_pos(I v,std::size_t\
    \ l,std::size_t r,std::size_t x,std::size_t y) const {\n        if (!v || y <=\
    \ l || r <= x) return 0;\n        if (v == 1) return std::min(r,y)-std::max(l,x);\n\
    \        if (x <= l && r <= y) return pos_[v].count;\n        const auto m = l+(r-l)/2;\n\
    \        return query_pos(pos_[v].left,l,m,x,y)+query_pos(pos_[v].right,m,r,x,y);\n\
    \    }\n    std::size_t first_pos(I v,std::size_t l,std::size_t r,std::size_t\
    \ x,std::size_t y) const {\n        if (!v || y <= l || r <= x) return n_;\n \
    \       if (v == 1) return std::max(l,x);\n        const auto m = l+(r-l)/2;\n\
    \        const auto a = first_pos(pos_[v].left,l,m,x,y);\n        return a ==\
    \ n_ ? first_pos(pos_[v].right,m,r,x,y) : a;\n    }\n    std::size_t below(I p,std::size_t\
    \ x,std::size_t y,std::size_t bound) const {\n        if (bound == keys_.size())\
    \ return y-x;\n        std::size_t ans = 0,l = 0,r = keys_.size();\n        while\
    \ (p && bound > l) {\n            if (bound >= r) return ans+query_pos(val_[p].positions,0,n_,x,y);\n\
    \            const auto m = l+(r-l)/2;\n            if (bound <= m) { p = val_[p].left;\
    \ r = m; }\n            else {\n                ans += query_pos(val_[val_[p].left].positions,0,n_,x,y);\n\
    \                p = val_[p].right;\n                l = m;\n            }\n \
    \       }\n        return ans;\n    }\n    std::pair<I,I> select(I p,std::size_t\
    \ x,std::size_t y,std::size_t k) const {\n        std::size_t l = 0,r = keys_.size();\n\
    \        while (r-l > 1) {\n            const auto m = l+(r-l)/2;\n          \
    \  const auto left = val_[p].left;\n            const auto n = query_pos(val_[left].positions,0,n_,x,y);\n\
    \            if (k < n) { p = left; r = m; }\n            else { k -= n; p = val_[p].right;\
    \ l = m; }\n        }\n        return {I(l),val_[p].positions};\n    }\n    void\
    \ check(Version v,std::size_t x,std::size_t y) const {\n        if (v.owner_ !=\
    \ this) throw std::invalid_argument(\"foreign persistent order version\");\n \
    \       if (x > y || y > n_) throw std::out_of_range(\"persistent order range\"\
    );\n    }\n    std::size_t id(Key x) const {\n        return std::size_t(std::lower_bound(keys_.begin(),keys_.end(),x)-keys_.begin());\n\
    \    }\n\npublic:\n    explicit PersistentRangeValueOrder(std::span<const Key>\
    \ a,std::span<const Key> allowed = {})\n        : n_(a.size()) {\n        if (n_\
    \ > std::numeric_limits<I>::max()) throw std::length_error(\"persistent order\
    \ array\");\n        keys_.assign(a.begin(),a.end());\n        keys_.insert(keys_.end(),allowed.begin(),allowed.end());\n\
    \        std::sort(keys_.begin(),keys_.end());\n        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());\n\
    \        if (keys_.size() > std::numeric_limits<I>::max()) throw std::length_error(\"\
    persistent order keys\");\n        std::vector<Record> data;\n        data.reserve(n_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) data.push_back({I(id(a[i])),I(i)});\n\
    \        std::vector<Record> scratch(n_);\n        initial_ = build(data,scratch,0,keys_.size());\n\
    \    }\n    PersistentRangeValueOrder(const PersistentRangeValueOrder&) = delete;\n\
    \    PersistentRangeValueOrder& operator=(const PersistentRangeValueOrder&) =\
    \ delete;\n\n    std::size_t size() const { return n_; }\n    std::size_t nodes()\
    \ const { return pos_.size()+val_.size()-3; }\n    Version initial() const { return\
    \ Version(this,initial_); }\n    Key get(Version v,std::size_t i) const {\n  \
    \      if (i >= n_) throw std::out_of_range(\"persistent order position\");\n\
    \        check(v,i,i+1);\n        return keys_[select(v.root_,i,i+1,0).first];\n\
    \    }\n    Version set(Version v,std::size_t i,Key x) {\n        if (i >= n_)\
    \ throw std::out_of_range(\"persistent order position\");\n        check(v,i,i+1);\n\
    \        const auto k = id(x);\n        if (k == keys_.size() || keys_[k] != x)\
    \ throw std::invalid_argument(\"unregistered persistent order key\");\n      \
    \  const auto old = select(v.root_,i,i+1,0).first;\n        return old == k ?\
    \ v : Version(this,replace(v.root_,0,keys_.size(),old,I(k),i));\n    }\n    std::size_t\
    \ count_less(Version v,std::size_t l,std::size_t r,Key x) const {\n        check(v,l,r);\n\
    \        return l == r ? 0 : below(v.root_,l,r,id(x));\n    }\n    std::size_t\
    \ count_band(Version v,std::size_t l,std::size_t r,Key lo,Key hi) const {\n  \
    \      check(v,l,r);\n        if (l == r || lo > hi) return 0;\n        const\
    \ auto y = std::size_t(std::upper_bound(keys_.begin(),keys_.end(),hi)-keys_.begin());\n\
    \        return below(v.root_,l,r,y)-below(v.root_,l,r,id(lo));\n    }\n    //\
    \ The witness is the earliest occurrence of the selected value in [l,r).\n   \
    \ std::optional<Hit> kth(Version v,std::size_t l,std::size_t r,std::size_t k)\
    \ const {\n        check(v,l,r);\n        if (k >= r-l) return std::nullopt;\n\
    \        const auto [id,p] = select(v.root_,l,r,k);\n        return Hit{keys_[id],first_pos(p,0,n_,l,r)};\n\
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentRangeValueOrder.hpp
  requiredBy:
  - tests/daily_persistent_range_value_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/PersistentRangeValueOrder.hpp
layout: document
title: "\u6C38\u7D9A\u914D\u5217\u306E\u533A\u9593\u9806\u4F4D\u30FB\u5024\u57DF\u5185\
  \u500B\u6570"
---

整数列が与えられる。過去の任意の版から一点を置換して、新しい版を作る。
各版について、区間 $[l,r)$ の値を昇順に並べた第 $k$ 要素と、指定値域に入る要素数を求める。

複数の更新系列に分岐してもよく、更新前の版は引き続き照会できる。

## API

- `PersistentRangeValueOrder(values,allowed)`：初期列と、代入で使う値の集合を指定する。初期値は自動登録される。値を代入できる位置に制約はない。
- `initial()`：初期版。 `size()`：配列長。 `nodes()`：保存中の節点数。
- `set(v,i,x)`：版 $v$ の位置 $i$ に値 $x$ を代入する。元の版を変えず新しい版を返す。
- `get(v,i)`：指定版・位置の値。
- `count_less(v,l,r,x)`：指定版の半開区間内で $x$ 未満の要素数。
- `count_band(v,l,r,lo,hi)`：閉値域 $[lo,hi]$ に入る要素数。値域が逆なら $0$。
- `kth(v,l,r,k)`：昇順の $0$ 始まり第 $k$ 値と、区間内でその値が最初に出現する元の添字 `{value,first}`。該当要素がなければ `nullopt`。

順位と個数は重複を含む。
値は符号付き64ビット。配列長・登録値の種類数はそれぞれ $2^{32}-1$ 以下。
未登録値の代入と、別の管理器またはデフォルト構築の版は `std::invalid_argument`。範囲外の添字・区間は `std::out_of_range`。空区間でも版は検査する。
管理器を破棄するとその版は使用できない。管理器はコピー・移動不可。旧版に使った節点は管理器が存続する間は保持する。同じ値への代入では同じ版を返し、節点を追加しない。

## 計算量

長さを $N$、登録値の数を $K$、重複を含む登録入力と初期値の個数を $P$、
$L_N=1+\log(N+1)$、$L_K=1+\log(K+1)$ とする。

- 初期構築：$O(P\log(P+1)+NL_NL_K)$。 $N=P=0$ なら定数時間。
- 点置換：償却 $O(L_NL_K)$（節点配列の拡張を含む）。一点取得・区間順位・値域照会：$O(L_NL_K)$。空区間の照会は定数時間。
- 一点置換で追加する節点：$O(L_NL_K)$。

二重の永続木を持つため、最悪領域は $U$ 回の点置換後に $O(P+(N+U)L_NL_K)$。座標圧縮の配列は重複削除後も確保済み容量を縮めないため、保持領域にも $P$ を含める。 $N=P=U=0$ なら定数領域。
値が静的で版が不要なら、通常は `WaveletMatrix` の方が適する。

値域木の各節点に、その値域に含まれる値が現在存在する位置を記録した永続ビット集合を持つ。
区間順位は、左の値域で区間内に何位置が有効かを数えながら木を下る。
位置集合が空または全て有効な部分木は一つの共通 ID で表す。

[Library Checker: Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) は、初期版の順位照会だけを使う場合に対応する。
