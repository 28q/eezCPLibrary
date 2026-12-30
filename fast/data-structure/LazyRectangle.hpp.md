---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/lazy_rectangle.cpp
    title: tests/lazy_rectangle.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/LazyRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/LazyRectangle.hpp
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
    \ (b.n) update(b,1,{xl,yl,xr,yr},f);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/LazyRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/LazyRectangle.hpp.html\n\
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
    \ (b.n) update(b,1,{xl,yl,xr,yr},f);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/LazyRectangle.hpp
  requiredBy:
  - tests/lazy_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
documentation_of: fast/data-structure/LazyRectangle.hpp
layout: document
title: "\u4E8C\u6B21\u5143\u70B9\u96C6\u5408\u306E\u9577\u65B9\u5F62\u4E00\u62EC\u66F4\
  \u65B0\u30FB\u9577\u65B9\u5F62\u96C6\u7D04"
---

点の追加・削除・値の変更に加え、指定長方形内の点への一括作用と
集約をオンラインで行う。将来の座標の事前登録は不要。
座標が同じ点も別IDで保持し、一括作用や集約ではそれぞれ1点として数える。

[OnlineRectangle](https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineRectangle.hpp.html) は座標をキーにした上書きと長方形集約を扱う。
こちらは重複座標を独立した点として扱い、長方形を指定した一括作用にも対応する。
点の更新と長方形集約だけなら、必要な計算量と座標の扱いを比べて選ぶ。

## API

`#include "fast/data-structure/LazyRectangle.hpp"`、
`eez::fast::LazyRectangle<Algebra, Coord = std::int64_t>`。
`Coord` は整数型。座標を足したり引いたりしないので、符号付き型の両端値も扱う。

- `LazyRectangle(const std::vector<Point>& points, Algebra ops)`:
  `Point{x,y,value}` をまとめて構築。初期IDは入力順の0始まり。
- `append(x,y,value)`: 点を追加し、新しいIDを返す。IDは再利用しない。
  追加より前の一括作用は新しい点にはかからない。
- `set(id,value)` / `erase(id)`: 点の値の上書き / 削除。
  生きている点なら `true`、削除済みなら `false`。削除済みの点は復活しない。
- `get(id)`: `std::optional<value_type>`。削除済みなら `nullopt`。
  3操作とも、発行されていないIDは `std::out_of_range`。
- `apply(xl,yl,xr,yr,f)`: 現在生きている点のうち
  `xl <= x <= xr` かつ `yl <= y <= yr` の点だけに作用をかける。
- `fold(xl,yl,xr,yr)`: 同じ**閉**長方形内の集約値。
  点がなければ単位元。下限が上限より大きい場合は空として扱う。
- `size() const`: 生きている点数。
  初期点と累計追加を合わせたID数の上限は `INT_MAX/2`。
  超過は `std::length_error`。削除してもID数と領域は減らない。

### Algebra

`value_type` と `action_type`、可換モノイドの `identity()` と
`combine(lhs,rhs)`、作用の `apply(tag,value,count)` と
`compose(newer,older)` を用意する。`count` は集約した**生存点数**。
`compose(newer,older)` は `older`、次に `newer` の順。
同じ作用を部分集合へかけて結合した結果と、結合後の集約値に
合計点数で作用させた結果が一致すること。空集合への作用は単位元を変えない。
タグの有無は内部で管理するので、タグの単位元関数は不要。

値・タグはコピー、移動、代入などを含め、使用中に例外を投げないこと。
整数演算はタグ合成・集約・作用の中間値も含めて利用者がオーバーフローを防ぐ。
追加の領域確保に失敗したときの強い例外保証はない。
`get` / `fold` も内部の遅延を解くため非 `const`。

```cpp
#include "fast/data-structure/LazyRectangle.hpp"
#include <cassert>
#include <cstdint>

struct Sum {
    using value_type = std::int64_t;
    struct action_type { value_type a,b; };
    value_type identity() const { return 0; }
    value_type combine(value_type a,value_type b) const { return a+b; }
    value_type apply(action_type f,value_type sum,int n) const { return f.a*sum+f.b*n; }
    action_type compose(action_type f,action_type g) const { return {f.a*g.a,f.a*g.b+f.b}; }
};
int main() {
    using D = eez::fast::LazyRectangle<Sum>;
    D d({ {2,3,7}, {2,3,5}, {8,9,4} },Sum{});
    d.apply(2,3,2,3,{2,1});
    int id = d.append(2,3,6); // 直前の作用はかからない。
    assert(d.fold(2,3,2,3) == 32);
    assert(d.erase(0) && d.get(id) == 6 && d.fold(2,3,2,3) == 17);
}
```

## 仕組みと計算量

完全二分木の形に KD 木を作り、深さごとに `x`、`y` を交互に使って分割する。
最下段以外のレベルは埋まり、葉の深さの差は高々1。
各ノードに境界箱・生存点数・集約値・遅延作用を持つ。
箱が長方形に含まれる部分は一括処理し、交わらない部分は無視する。
削除済みの点の葉は残るが、単位元かつ生存点数0であり作用しない。

分割は座標を第一キー、IDを第二キーとする。ある軸の境界に関し、
その軸で分割するレベルでは、境界をまたぐ子は高々一つ。
同じ座標が両方の子に入っても境界上の点は閉区間に両方とも含まれるか、
同じ側に除かれるため、この性質は変わらない。
直交する軸の分割では高々二つに増え、二段で高々二倍なので、
長方形の4境界がまたぐ箱の総数は1つの完全木で `O(sqrt(n))`。

初期ブロックは固定。追加ブロックだけを二進カウンタの桁のようにまとめ、
桁上がりで同サイズの木を集めて再構築する。
再構築前に古い遅延を旧葉に押し下げるので、新しい点だけは古い作用を受けない。
各追加ブロックのサイズは相異なる2のべきで、
平方根の和は等比級数になる。

- 初期点数 `n` の構築は選択分割の平均で `O(n log n)`。
- 初期点＋累計追加数を `N` として、領域 `O(N)`。
  長方形の照会・作用 `O(sqrt(N))`、IDによる取得・更新・削除 `O(log N)`。
- 追加は選択分割の平均で償却 `O(log² N)`。
  1回で `k` 枠を再構築したときは平均 `O(k log k)`、ID表の
  再確保は別途線形になり得る。初期ブロックは桁上がりの対象外。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、各3シードの中央値。
符号付き64ビットの総和に `a*x+b`（`a=−1,0,1`）を作用させた。
混合操作は追加・削除・点更新・取得を各およそ10%、長方形作用・集約を各30%。
重複座標・削除済み枠を許し、全域・直線・ランダム長方形を混ぜた。
4点の行のみ挿入・削除せず、代わりに長方形集約を実行。

| 初期点数 / 操作数 | この実装 | 全点走査 |
| --- | ---: | ---: |
| 4 / 100,000、固定点 | 4.25 ms | 2.61 ms |
| 256 / 15,000 | 20.0 ms | 45.1 ms |
| 10,000 / 12,000 | 52.6 ms | 489 ms |
| 100,000 / 100,000 | 1.93 s（約27.9 MiB） | 未計測 |

小〜中規模の全操作は全点走査と一致。大規模は構築約30.1 msで、
各シードの32点を独立に追跡した（全長方形を再計算したわけではない）。
初期10万点に65,535点を追加した後、遅延作用を残してもう1点追加すると、
追加ブロックの65,536枠をまとめ直す1操作だけで中央値13.9 msだった。
少数点の全点走査や、単発で遅延を抑えたい場面に常に勝るわけではない。

追加点の座標が最初から分かる場合の比較も行った。同じ10万初期点・10万操作で、
値型を「総和と活性点数」に揃え、追加枠も非活性として初期 KD 木に事前登録し、
追加の代わりにIDによる活性化を行う。全出力一致で、中央値はオンライン追加
2.71 s、事前登録2.14 s（構築約31 ms、約30 ms）。
将来の座標が使えるなら、この測定では再構築を避ける方が速い。

Library Checker の `dynamic_point_set_rectangle_affine_rectangle_sum` の
公式生成25ケースをローカルで照合した（半開長方形を閉長方形に変換）。
削除や整数座標の端点は独立テストで確認した。オンライン提出は行っていない。
