---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/LazyRectangle.hpp
    title: "\u9577\u65B9\u5F62\u4E00\u62EC\u66F4\u65B0\u3064\u304D\u70B9\u96C6\u5408"
  - icon: ':heavy_check_mark:'
    path: fast/math/modint998.hpp
    title: modint998
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum\"\
    \n#line 2 \"fast/data-structure/LazyRectangle.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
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
    \ 1 \"fast/math/modint998.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\r\
    \n#ifndef EEZCP_MATH_MODINT998_HPP\r\n#define EEZCP_MATH_MODINT998_HPP\r\n\r\n\
    #line 6 \"fast/math/modint998.hpp\"\n#include <cassert>\r\n#line 8 \"fast/math/modint998.hpp\"\
    \n#include <iostream>\r\n#line 10 \"fast/math/modint998.hpp\"\n\r\nstruct modint998\
    \ {\r\n    using u32 = std::uint32_t;\r\n    using i32 = std::int32_t;\r\n   \
    \ using u64 = std::uint64_t;\r\n\r\n    static constexpr u32 MOD = 998244353u;\r\
    \n    static constexpr u32 MOD2 = MOD * 2;\r\n    static constexpr u32 primitive_root\
    \ = 3;\r\n    static constexpr int max_power_of_two = 23;\r\n\r\nprivate:\r\n\
    \    static constexpr u32 R = 3296722945u;\r\n    static constexpr u32 N2 = 932051910u;\r\
    \n\r\n    struct montgomery_tag {};\r\n\r\n    constexpr modint998(u32 x, montgomery_tag)\
    \ : a(x) {}\r\n\r\n    static constexpr u32 reduce(u64 x) {\r\n        return\
    \ static_cast<u32>(\r\n            (x + u64(static_cast<u32>(x) * u32(-R)) * MOD)\
    \ >> 32\r\n        );\r\n    }\r\n\r\npublic:\r\n    u32 a;\r\n\r\n    static_assert(MOD\
    \ < (u32(1) << 30));\r\n    static_assert((MOD & 1) != 0);\r\n    static_assert(R\
    \ * MOD == 1);\r\n\r\n    constexpr modint998() : a(0) {}\r\n\r\n    template\
    \ <class T, std::enable_if_t<std::is_integral_v<T> &&\r\n                    \
    \                    std::is_signed_v<T>, int> = 0>\r\n    constexpr modint998(T\
    \ x) : a(0) {\r\n        const std::int64_t y =\r\n            static_cast<std::int64_t>(x)\
    \ % std::int64_t(MOD) + MOD;\r\n        a = reduce(u64(y) * N2);\r\n    }\r\n\r\
    \n    template <class T, std::enable_if_t<std::is_integral_v<T> &&\r\n       \
    \                                 std::is_unsigned_v<T>, int> = 0>\r\n    constexpr\
    \ modint998(T x)\r\n        : a(reduce(((u64(x) % MOD) + MOD) * N2)) {}\r\n\r\n\
    \    static constexpr modint998 raw(u32 x) {\r\n        return modint998(reduce(u64(x)\
    \ * N2), montgomery_tag{});\r\n    }\r\n\r\n    static constexpr modint998 montgomery_raw(u32\
    \ x) {\r\n        return modint998(x, montgomery_tag{});\r\n    }\r\n\r\n    static\
    \ constexpr u32 mod() { return MOD; }\r\n    static constexpr u32 get_mod() {\
    \ return MOD; }\r\n\r\n    constexpr u32 val() const {\r\n        const u32 x\
    \ = reduce(a);\r\n        return x >= MOD ? x - MOD : x;\r\n    }\r\n\r\n    constexpr\
    \ u32 get() const { return val(); }\r\n\r\n    constexpr modint998& operator+=(const\
    \ modint998& rhs) {\r\n        a += rhs.a - MOD2;\r\n        if (i32(a) < 0) a\
    \ += MOD2;\r\n        return *this;\r\n    }\r\n\r\n    constexpr modint998& operator-=(const\
    \ modint998& rhs) {\r\n        a -= rhs.a;\r\n        if (i32(a) < 0) a += MOD2;\r\
    \n        return *this;\r\n    }\r\n\r\n    constexpr modint998& operator*=(const\
    \ modint998& rhs) {\r\n        a = reduce(u64(a) * rhs.a);\r\n        return *this;\r\
    \n    }\r\n\r\n    constexpr modint998& operator/=(const modint998& rhs) {\r\n\
    \        return *this *= rhs.inv();\r\n    }\r\n\r\n    constexpr modint998 operator+()\
    \ const { return *this; }\r\n    constexpr modint998 operator-() const { return\
    \ modint998() - *this; }\r\n\r\n    friend constexpr modint998 operator+(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs += rhs;\r\n    }\r\n\r\n    friend constexpr modint998 operator-(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs -= rhs;\r\n    }\r\n\r\n    friend constexpr modint998 operator*(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs *= rhs;\r\n    }\r\n\r\n    friend constexpr modint998 operator/(modint998\
    \ lhs,\r\n                                          const modint998& rhs) {\r\n\
    \        return lhs /= rhs;\r\n    }\r\n\r\n    friend constexpr bool operator==(const\
    \ modint998& lhs,\r\n                                     const modint998& rhs)\
    \ {\r\n        const u32 x = lhs.a >= MOD ? lhs.a - MOD : lhs.a;\r\n        const\
    \ u32 y = rhs.a >= MOD ? rhs.a - MOD : rhs.a;\r\n        return x == y;\r\n  \
    \  }\r\n\r\n    friend constexpr bool operator!=(const modint998& lhs,\r\n   \
    \                                  const modint998& rhs) {\r\n        return !(lhs\
    \ == rhs);\r\n    }\r\n\r\n    constexpr modint998& operator++() {\r\n       \
    \ return *this += raw(1);\r\n    }\r\n\r\n    constexpr modint998 operator++(int)\
    \ {\r\n        modint998 old = *this;\r\n        ++*this;\r\n        return old;\r\
    \n    }\r\n\r\n    constexpr modint998& operator--() {\r\n        return *this\
    \ -= raw(1);\r\n    }\r\n\r\n    constexpr modint998 operator--(int) {\r\n   \
    \     modint998 old = *this;\r\n        --*this;\r\n        return old;\r\n  \
    \  }\r\n\r\n    constexpr modint998 pow(u64 e) const {\r\n        if (e == 0)\
    \ return raw(1);\r\n        if (a == 0) return raw(0);\r\n    \r\n        if (e\
    \ >= MOD - 1) e %= MOD - 1;\r\n        if (e == 0) return raw(1);\r\n    \r\n\
    \        const u32 n = static_cast<u32>(e);\r\n    \r\n        if (n == 1) return\
    \ *this;\r\n    \r\n        const modint998 x = *this;\r\n        const modint998\
    \ p2 = x * x;\r\n    \r\n        if (n == 2) return p2;\r\n    \r\n        const\
    \ modint998 p3 = p2 * x;\r\n    \r\n        if (n == 3) return p3;\r\n    \r\n\
    \        const modint998 p4 = p2 * p2;\r\n        const modint998 p5 = p4 * x;\r\
    \n        const modint998 p6 = p3 * p3;\r\n        const modint998 p7 = p4 * p3;\r\
    \n    \r\n        const modint998 t[8] = {\r\n            raw(1), x, p2, p3, p4,\
    \ p5, p6, p7\r\n        };\r\n    \r\n        const unsigned s = ((std::bit_width(n)\
    \ - 1) / 3) * 3;\r\n        modint998 r = t[(n >> s) & 7];\r\n    \r\n       \
    \ auto step = [&](unsigned k) constexpr {\r\n            r *= r;\r\n         \
    \   r *= r;\r\n            r *= r;\r\n            const u32 d = (n >> k) & 7;\r\
    \n            if (d) r *= t[d];\r\n        };\r\n        switch (s) {\r\n    \
    \        case 27: step(24); [[fallthrough]];\r\n            case 24: step(21);\
    \ [[fallthrough]];\r\n            case 21: step(18); [[fallthrough]];\r\n    \
    \        case 18: step(15); [[fallthrough]];\r\n            case 15: step(12);\
    \ [[fallthrough]];\r\n            case 12: step(9);  [[fallthrough]];\r\n    \
    \        case 9:  step(6);  [[fallthrough]];\r\n            case 6:  step(3);\
    \  [[fallthrough]];\r\n            case 3:  step(0);  [[fallthrough]];\r\n   \
    \         default: break;\r\n        }\r\n        return r;\r\n    }\r\n\r\n \
    \   constexpr modint998 inv() const {\r\n        assert(val() != 0);\r\n\r\n \
    \       const modint998 x = *this;\r\n        const modint998 a2 = x * x;\r\n\
    \        const modint998 a4 = a2 * a2;\r\n        const modint998 a5 = a4 * x;\r\
    \n        const modint998 a9 = a5 * a4;\r\n        const modint998 a18 = a9 *\
    \ a9;\r\n        const modint998 a36 = a18 * a18;\r\n        const modint998 a72\
    \ = a36 * a36;\r\n        const modint998 a144 = a72 * a72;\r\n        const modint998\
    \ a288 = a144 * a144;\r\n        const modint998 a293 = a288 * a5;\r\n       \
    \ const modint998 a586 = a293 * a293;\r\n        const modint998 a879 = a586 *\
    \ a293;\r\n        const modint998 a1023 = a879 * a144;\r\n\r\n        modint998\
    \ r = a1023 * a879;  // x^1902\r\n\r\n        // x^(1902 * 2^9) = x^973824\r\n\
    \        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n\
    \        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n\
    \        r *= r;\r\n\r\n        r *= a1023;  // x^974847\r\n\r\n        // x^(974847\
    \ * 2^10) = x^998243328\r\n        r *= r;\r\n        r *= r;\r\n        r *=\
    \ r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n        r *=\
    \ r;\r\n        r *= r;\r\n        r *= r;\r\n        r *= r;\r\n\r\n        return\
    \ r * a1023;  // x^(MOD - 2)\r\n    }\r\n\r\n    constexpr modint998 inverse()\
    \ const { return inv(); }\r\n\r\n    friend std::ostream& operator<<(std::ostream&\
    \ os, const modint998& x) {\r\n        return os << x.val();\r\n    }\r\n\r\n\
    \    friend std::istream& operator>>(std::istream& is, modint998& x) {\r\n   \
    \     std::int64_t value;\r\n        is >> value;\r\n        x = modint998(value);\r\
    \n        return is;\r\n    }\r\n};\r\n\r\nstatic_assert(sizeof(modint998) ==\
    \ 4);\r\nstatic_assert(std::is_trivially_copyable_v<modint998>);\r\n\r\nusing\
    \ mint998 = modint998;\r\n\r\n#endif  // EEZCP_MATH_MODINT998_HPP\r\n#line 4 \"\
    verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp\"\
    \nstruct Affine{\n using value_type=modint998;using action_type=std::pair<modint998,modint998>;\n\
    \ modint998 identity()const{return 0;}\n modint998 combine(modint998 a,modint998\
    \ b)const{return a+b;}\n modint998 apply(action_type f,modint998 a,int n)const{return\
    \ f.first*a+f.second*n;}\n action_type compose(action_type newer,action_type older)const{return\
    \ {newer.first*older.first,newer.first*older.second+newer.second};}\n};\nint main(){\n\
    \ std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n int n,q;if(!(std::cin>>n>>q))return\
    \ 0;\n using D=eez::fast::LazyRectangle<Affine,int>;\n std::vector<D::Point> a;for(int\
    \ i=0;i<n;i++){int x,y,w;std::cin>>x>>y>>w;a.push_back({x,y,w});}\n D d(a,Affine{});\n\
    \ while(q--){\n   int t;std::cin>>t;\n   if(t==0){int x,y,w;std::cin>>x>>y>>w;d.append(x,y,w);}\n\
    \   if(t==1){int x,w;std::cin>>x>>w;d.set(x,w);}\n   if(t==2){int x,y,z,w;std::cin>>x>>y>>z>>w;std::cout<<d.fold(x,y,z-1,w-1).val()<<'\\\
    n';}\n   if(t==3){int x,y,z,w,a,b;std::cin>>x>>y>>z>>w>>a>>b;d.apply(x,y,z-1,w-1,{a,b});}\n\
    \ }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_point_set_rectangle_affine_rectangle_sum\"\
    \n#include \"../../fast/data-structure/LazyRectangle.hpp\"\n#include \"../../fast/math/modint998.hpp\"\
    \n#include <iostream>\n#include <utility>\n#include <vector>\nstruct Affine{\n\
    \ using value_type=modint998;using action_type=std::pair<modint998,modint998>;\n\
    \ modint998 identity()const{return 0;}\n modint998 combine(modint998 a,modint998\
    \ b)const{return a+b;}\n modint998 apply(action_type f,modint998 a,int n)const{return\
    \ f.first*a+f.second*n;}\n action_type compose(action_type newer,action_type older)const{return\
    \ {newer.first*older.first,newer.first*older.second+newer.second};}\n};\nint main(){\n\
    \ std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n int n,q;if(!(std::cin>>n>>q))return\
    \ 0;\n using D=eez::fast::LazyRectangle<Affine,int>;\n std::vector<D::Point> a;for(int\
    \ i=0;i<n;i++){int x,y,w;std::cin>>x>>y>>w;a.push_back({x,y,w});}\n D d(a,Affine{});\n\
    \ while(q--){\n   int t;std::cin>>t;\n   if(t==0){int x,y,w;std::cin>>x>>y>>w;d.append(x,y,w);}\n\
    \   if(t==1){int x,w;std::cin>>x>>w;d.set(x,w);}\n   if(t==2){int x,y,z,w;std::cin>>x>>y>>z>>w;std::cout<<d.fold(x,y,z-1,w-1).val()<<'\\\
    n';}\n   if(t==3){int x,y,z,w,a,b;std::cin>>x>>y>>z>>w>>a>>b;d.apply(x,y,z-1,w-1,{a,b});}\n\
    \ }\n}\n"
  dependsOn:
  - fast/data-structure/LazyRectangle.hpp
  - fast/math/modint998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-16 00:58:19+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-dynamic-point-set-rectangle-affine-rectangle-sum.test.cpp
---
