---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/LazyRectangle.hpp
    title: "\u4E8C\u6B21\u5143\u70B9\u96C6\u5408\u306E\u9577\u65B9\u5F62\u4E00\u62EC\
      \u66F4\u65B0\u30FB\u9577\u65B9\u5F62\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/LazyRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/LazyRectangle.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Online insertion,\
    \ permanent IDs, closed rectangles. Algebra supplies a\n// commutative monoid\
    \ with a size-aware action. compose(newer,older) applies\n// older first; applying\
    \ a tag to the empty set has no effect.\ntemplate<class Algebra,class Coord =\
    \ std::int64_t>\nclass LazyRectangle {\n    static_assert(std::is_integral_v<Coord>);\n\
    public:\n    using value_type = typename Algebra::value_type;\n    using action_type\
    \ = typename Algebra::action_type;\n    struct Point { Coord x,y; value_type value;\
    \ };\nprivate:\n    using T = value_type;\n    using F = action_type;\n    struct\
    \ Box {\n        Coord xl,yl,xr,yr;\n        bool outside(const Box& b) const\
    \ {\n            return xr < b.xl || yr < b.yl || xl > b.xr || yl > b.yr;\n  \
    \      }\n        bool covers(const Box& b) const {\n            return xl <=\
    \ b.xl && yl <= b.yl && xr >= b.xr && yr >= b.yr;\n        }\n    };\n    struct\
    \ Node { Box bounds; T sum; int live; };\n    struct Seed { Point pt; int id,live;\
    \ };\n    struct Position { int block, slot; };\n    struct Block {\n        int\
    \ n = 0;\n        std::vector<Node> tree;\n        std::vector<std::optional<F>>\
    \ lazy;\n        std::vector<int> ids;\n        Block() = default;\n        Block(int\
    \ len,const T& e) : n(len), tree(2*n,Node{Box{},e,0}), lazy(n), ids(n) {}\n  \
    \  };\n    static constexpr int limit = std::numeric_limits<int>::max()/2;\n \
    \   Algebra ops_;\n    int live_ = 0;\n    std::vector<Position> pos_;\n    std::vector<Block>\
    \ blocks_; // first block = initial points; rest = binary counter\n\n    void\
    \ pull(Block& b,int p) {\n        auto& v = b.tree[p];\n        const auto& a\
    \ = b.tree[2*p];\n        const auto& c = b.tree[2*p+1];\n        v.sum = ops_.combine(a.sum,c.sum);\n\
    \        v.live = a.live+c.live;\n    }\n    void cover(Block& b,int p,const F&\
    \ f) {\n        auto& v = b.tree[p];\n        if (!v.live) return;\n        v.sum\
    \ = ops_.apply(f,v.sum,v.live);\n        if (p < b.n) {\n            auto& z =\
    \ b.lazy[p];\n            if (z) z = ops_.compose(f,*z);\n            else z =\
    \ f;\n        }\n    }\n    void push(Block& b,int p) {\n        auto& f = b.lazy[p];\n\
    \        if (f) {\n            cover(b,2*p,*f);\n            cover(b,2*p+1,*f);\n\
    \            f.reset();\n        }\n    }\n    // A complete binary tree has contiguous\
    \ leaf slots [n,2n); x and y\n    // splits alternate. Ordering by ID breaks ties\
    \ without splitting a\n    // coordinate threshold into more than one partial\
    \ child on that axis.\n    void build(Block& b,int idx,int p,Seed* data,int len,bool\
    \ y) {\n        auto& v = b.tree[p];\n        if (len == 1) {\n            const\
    \ auto& [pt,id,live] = *data;\n            v = {{pt.x,pt.y,pt.x,pt.y},pt.value,live};\n\
    \            pos_[id] = {idx,p};\n            b.ids[p-b.n] = id;\n           \
    \ return;\n        }\n        int k = int(std::bit_floor(unsigned(len)));\n  \
    \      int h = k/2+std::min(k/2,len-k);\n        std::nth_element(data,data+h,data+len,[y](const\
    \ Seed& a,const Seed& c) {\n            Coord i = y ? a.pt.y : a.pt.x, j = y ?\
    \ c.pt.y : c.pt.x;\n            return i != j ? i < j : a.id < c.id;\n       \
    \ });\n        build(b,idx,2*p,data,h,!y);\n        build(b,idx,2*p+1,data+h,len-h,!y);\n\
    \        const auto& a = b.tree[2*p].bounds;\n        const auto& c = b.tree[2*p+1].bounds;\n\
    \        v.bounds = {std::min(a.xl,c.xl),std::min(a.yl,c.yl),\n              \
    \      std::max(a.xr,c.xr),std::max(a.yr,c.yr)};\n        pull(b,p);\n    }\n\
    \    Position expose(int id) {\n        if (id < 0 || id >= int(pos_.size()))\
    \ throw std::out_of_range(\"point ID\");\n        auto [idx,p] = pos_[id];\n \
    \       for (int i = int(std::bit_width(unsigned(p)))-1; i > 0; --i)\n       \
    \     push(blocks_[idx],p>>i);\n        return {idx,p};\n    }\n    bool replace(int\
    \ id,const T* value) {\n        auto [idx,p] = expose(id);\n        auto& b =\
    \ blocks_[idx];\n        auto& v = b.tree[p];\n        if (!v.live) return false;\n\
    \        if (value) v.sum = *value;\n        else {\n            v.live = 0;\n\
    \            v.sum = ops_.identity();\n            --live_;\n        }\n     \
    \   while ((p /= 2) != 0) pull(b,p);\n        return true;\n    }\n    T query(Block&\
    \ b,int p,const Box& box) {\n        const auto& v = b.tree[p];\n        if (!v.live\
    \ || box.outside(v.bounds)) return ops_.identity();\n        if (box.covers(v.bounds))\
    \ return v.sum;\n        push(b,p);\n        return ops_.combine(query(b,2*p,box),query(b,2*p+1,box));\n\
    \    }\n    void update(Block& b,int p,const Box& box,const F& f) {\n        const\
    \ auto& v = b.tree[p];\n        if (!v.live || box.outside(v.bounds)) return;\n\
    \        if (box.covers(v.bounds)) return cover(b,p,f);\n        push(b,p);\n\
    \        update(b,2*p,box,f);\n        update(b,2*p+1,box,f);\n        pull(b,p);\n\
    \    }\n\npublic:\n    LazyRectangle(const std::vector<Point>& points,Algebra\
    \ ops) : ops_(std::move(ops)) {\n        if (points.size() > std::size_t(limit))\
    \ throw std::length_error(\"too many points\");\n        live_ = int(points.size());\n\
    \        pos_.resize(live_);\n        blocks_.emplace_back(live_,ops_.identity());\n\
    \        if (!live_) return;\n        std::vector<Seed> data;\n        data.reserve(live_);\n\
    \        for (int i = 0; i < live_; ++i) data.push_back({points[i],i,1});\n  \
    \      build(blocks_[0],0,1,data.data(),live_,false);\n    }\n    int size() const\
    \ { return live_; }\n\n    int append(Coord x,Coord y,const T& value) {\n    \
    \    int id = int(pos_.size());\n        if (id == limit) throw std::length_error(\"\
    too many points\");\n        int idx = 1, len = 1;\n        while (idx < int(blocks_.size())\
    \ && blocks_[idx].n) {\n            len += blocks_[idx].n;\n            ++idx;\n\
    \        }\n        if (idx == int(blocks_.size())) blocks_.emplace_back();\n\
    \        Block fresh(len,ops_.identity());\n        std::vector<Seed> data;\n\
    \        data.reserve(len);\n        data.push_back({{x,y,value},id,1});\n   \
    \     pos_.push_back({idx,0});\n        for (int i = 1; i < idx; ++i) {\n    \
    \        auto& b = blocks_[i];\n            // Fully materialize old tags before\
    \ introducing the new point.\n            for (int p = 1; p < b.n; ++p) push(b,p);\n\
    \            for (int p = b.n; p < 2*b.n; ++p) {\n                auto& v = b.tree[p];\n\
    \                data.push_back({{v.bounds.xl,v.bounds.yl,v.sum},b.ids[p-b.n],v.live});\n\
    \            }\n            b = Block{};\n        }\n        build(fresh,idx,1,data.data(),len,false);\n\
    \        blocks_[idx] = std::move(fresh);\n        ++live_;\n        return id;\n\
    \    }\n    bool erase(int id) { return replace(id,nullptr); }\n    bool set(int\
    \ id,const T& value) { return replace(id,&value); }\n    std::optional<T> get(int\
    \ id) {\n        auto [idx,p] = expose(id);\n        const auto& v = blocks_[idx].tree[p];\n\
    \        if (!v.live) return std::nullopt;\n        return v.sum;\n    }\n   \
    \ T fold(Coord xl,Coord yl,Coord xr,Coord yr) {\n        T ans = ops_.identity();\n\
    \        if (xl <= xr && yl <= yr)\n            for (auto& b : blocks_) if (b.n)\n\
    \                ans = ops_.combine(ans,query(b,1,{xl,yl,xr,yr}));\n        return\
    \ ans;\n    }\n    void apply(Coord xl,Coord yl,Coord xr,Coord yr,const F& f)\
    \ {\n        if (xl <= xr && yl <= yr)\n            for (auto& b : blocks_) if\
    \ (b.n) update(b,1,{xl,yl,xr,yr},f);\n    }\n};\n} // namespace eez::fast\n#line\
    \ 2 \"tests/lazy_rectangle.cpp\"\n#include <cassert>\n#line 4 \"tests/lazy_rectangle.cpp\"\
    \n#include <random>\n\nusing S = std::int64_t;\nstruct Sum {\n    using value_type\
    \ = S;\n    struct action_type { S a,b; };\n    S identity() const { return 0;\
    \ }\n    S combine(S a,S b) const { return a+b; }\n    S apply(action_type f,S\
    \ sum,int n) const { return f.a*sum+f.b*n; }\n    action_type compose(action_type\
    \ f,action_type g) const { return {f.a*g.a,f.a*g.b+f.b}; }\n};\nusing D = eez::fast::LazyRectangle<Sum>;\n\
    \nint main() {\n    std::mt19937 rng(81878);\n    for (int it = 0; it < 360; ++it)\
    \ {\n        const auto gen = [&]{return S(rng()%13)-6;};\n        const int n\
    \ = int(rng()%35);\n        std::vector<D::Point> p;\n        for (int i = 0;\
    \ i < n; ++i) p.push_back({gen(),gen(),gen()});\n        std::vector<bool> live(n,true);\n\
    \        D d(p,Sum{});\n        for (int q = 0; q < 320; ++q) {\n            unsigned\
    \ k = rng()%7;\n            if (p.empty() && k < 4) k = 0;\n            if (!k)\
    \ {\n                int id = int(p.size());\n                p.push_back({gen(),gen(),gen()});\n\
    \                live.push_back(true);\n                assert(d.append(p.back().x,p.back().y,p.back().value)\
    \ == id);\n            } else if (k < 4) {\n                unsigned id = rng()%p.size();\n\
    \                bool was = live[id];\n                if (k == 1) {\n       \
    \             assert(d.erase(int(id)) == was);\n                    live[id] =\
    \ false;\n                } else if (k == 2) {\n                    S x = gen();\n\
    \                    assert(d.set(int(id),x) == was);\n                    if\
    \ (was) p[id].value = x;\n                } else if (was) assert(d.get(int(id))\
    \ == p[id].value);\n                else assert(!d.get(int(id)));\n          \
    \  } else {\n                S xl = gen(),yl = gen(),xr = gen(),yr = gen();\n\
    \                if (q%5 != 0) {\n                    if (xl > xr) std::swap(xl,xr);\n\
    \                    if (yl > yr) std::swap(yl,yr);\n                }\n     \
    \           if (q%7 == 0) { xl = yl = -100; xr = yr = 100; }\n               \
    \ Sum::action_type f{S(rng()%3)-1,gen()};\n                S z = 0;\n        \
    \        if (k == 4) d.apply(xl,yl,xr,yr,f);\n                for (std::size_t\
    \ i = 0; i < p.size(); ++i) if (live[i]) {\n                    auto& g = p[i];\n\
    \                    if (xl <= g.x && g.x <= xr && yl <= g.y && g.y <= yr) {\n\
    \                        if (k == 4) g.value = f.a*g.value+f.b;\n            \
    \            else z += g.value;\n                    }\n                }\n  \
    \              if (k > 4) assert(d.fold(xl,yl,xr,yr) == z);\n            }\n \
    \           assert(d.size() == std::count(live.begin(),live.end(),true));\n  \
    \      }\n    }\n    {\n        constexpr S lo = std::numeric_limits<S>::min(),\
    \ hi = std::numeric_limits<S>::max();\n        D d({{lo,hi,1},{lo,hi,2},{hi,lo,3}},Sum{});\n\
    \        d.apply(lo,lo,hi,hi,{2,3});\n        d.apply(lo,lo,hi,hi,{3,2});\n  \
    \      assert(d.fold(lo,hi,lo,hi) == 40);\n        assert(d.erase(0) && !d.erase(0)\
    \ && !d.set(0,8) && !d.get(0));\n        for (int i = 0; i < 4095; ++i) assert(d.append(lo,hi,1)\
    \ == i+3);\n        d.apply(lo,lo,hi,hi,{-1,4});\n        const int id = d.append(lo,hi,100);\n\
    \        assert(d.get(id) == 100 && d.get(id-1) == 3);\n        assert(d.get(1)\
    \ == -19 && d.get(2) == -25 && !d.get(0));\n        assert(d.fold(lo,hi,lo,hi)\
    \ == 4095*3+100-19);\n        bool invalid = false;\n        try { (void)d.get(id+1);\
    \ } catch (const std::out_of_range&) { invalid = true; }\n        assert(invalid);\n\
    \    }\n    D empty({},Sum{});\n    empty.apply(0,0,0,0,{2,4});\n    assert(empty.fold(0,0,0,0)\
    \ == 0 && empty.size() == 0);\n    assert(empty.append(0,0,17) == 0 && empty.get(0)\
    \ == 17);\n}\n"
  code: "#include \"../fast/data-structure/LazyRectangle.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n\nusing S = std::int64_t;\nstruct Sum {\n\
    \    using value_type = S;\n    struct action_type { S a,b; };\n    S identity()\
    \ const { return 0; }\n    S combine(S a,S b) const { return a+b; }\n    S apply(action_type\
    \ f,S sum,int n) const { return f.a*sum+f.b*n; }\n    action_type compose(action_type\
    \ f,action_type g) const { return {f.a*g.a,f.a*g.b+f.b}; }\n};\nusing D = eez::fast::LazyRectangle<Sum>;\n\
    \nint main() {\n    std::mt19937 rng(81878);\n    for (int it = 0; it < 360; ++it)\
    \ {\n        const auto gen = [&]{return S(rng()%13)-6;};\n        const int n\
    \ = int(rng()%35);\n        std::vector<D::Point> p;\n        for (int i = 0;\
    \ i < n; ++i) p.push_back({gen(),gen(),gen()});\n        std::vector<bool> live(n,true);\n\
    \        D d(p,Sum{});\n        for (int q = 0; q < 320; ++q) {\n            unsigned\
    \ k = rng()%7;\n            if (p.empty() && k < 4) k = 0;\n            if (!k)\
    \ {\n                int id = int(p.size());\n                p.push_back({gen(),gen(),gen()});\n\
    \                live.push_back(true);\n                assert(d.append(p.back().x,p.back().y,p.back().value)\
    \ == id);\n            } else if (k < 4) {\n                unsigned id = rng()%p.size();\n\
    \                bool was = live[id];\n                if (k == 1) {\n       \
    \             assert(d.erase(int(id)) == was);\n                    live[id] =\
    \ false;\n                } else if (k == 2) {\n                    S x = gen();\n\
    \                    assert(d.set(int(id),x) == was);\n                    if\
    \ (was) p[id].value = x;\n                } else if (was) assert(d.get(int(id))\
    \ == p[id].value);\n                else assert(!d.get(int(id)));\n          \
    \  } else {\n                S xl = gen(),yl = gen(),xr = gen(),yr = gen();\n\
    \                if (q%5 != 0) {\n                    if (xl > xr) std::swap(xl,xr);\n\
    \                    if (yl > yr) std::swap(yl,yr);\n                }\n     \
    \           if (q%7 == 0) { xl = yl = -100; xr = yr = 100; }\n               \
    \ Sum::action_type f{S(rng()%3)-1,gen()};\n                S z = 0;\n        \
    \        if (k == 4) d.apply(xl,yl,xr,yr,f);\n                for (std::size_t\
    \ i = 0; i < p.size(); ++i) if (live[i]) {\n                    auto& g = p[i];\n\
    \                    if (xl <= g.x && g.x <= xr && yl <= g.y && g.y <= yr) {\n\
    \                        if (k == 4) g.value = f.a*g.value+f.b;\n            \
    \            else z += g.value;\n                    }\n                }\n  \
    \              if (k > 4) assert(d.fold(xl,yl,xr,yr) == z);\n            }\n \
    \           assert(d.size() == std::count(live.begin(),live.end(),true));\n  \
    \      }\n    }\n    {\n        constexpr S lo = std::numeric_limits<S>::min(),\
    \ hi = std::numeric_limits<S>::max();\n        D d({{lo,hi,1},{lo,hi,2},{hi,lo,3}},Sum{});\n\
    \        d.apply(lo,lo,hi,hi,{2,3});\n        d.apply(lo,lo,hi,hi,{3,2});\n  \
    \      assert(d.fold(lo,hi,lo,hi) == 40);\n        assert(d.erase(0) && !d.erase(0)\
    \ && !d.set(0,8) && !d.get(0));\n        for (int i = 0; i < 4095; ++i) assert(d.append(lo,hi,1)\
    \ == i+3);\n        d.apply(lo,lo,hi,hi,{-1,4});\n        const int id = d.append(lo,hi,100);\n\
    \        assert(d.get(id) == 100 && d.get(id-1) == 3);\n        assert(d.get(1)\
    \ == -19 && d.get(2) == -25 && !d.get(0));\n        assert(d.fold(lo,hi,lo,hi)\
    \ == 4095*3+100-19);\n        bool invalid = false;\n        try { (void)d.get(id+1);\
    \ } catch (const std::out_of_range&) { invalid = true; }\n        assert(invalid);\n\
    \    }\n    D empty({},Sum{});\n    empty.apply(0,0,0,0,{2,4});\n    assert(empty.fold(0,0,0,0)\
    \ == 0 && empty.size() == 0);\n    assert(empty.append(0,0,17) == 0 && empty.get(0)\
    \ == 17);\n}\n"
  dependsOn:
  - fast/data-structure/LazyRectangle.hpp
  isVerificationFile: false
  path: tests/lazy_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/lazy_rectangle.cpp
layout: document
redirect_from:
- /library/tests/lazy_rectangle.cpp
- /library/tests/lazy_rectangle.cpp.html
title: tests/lazy_rectangle.cpp
---
