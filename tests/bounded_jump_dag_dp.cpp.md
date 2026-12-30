---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/BoundedJumpDAGDP.hpp
    title: "\u6709\u754C\u8FBA\u9577 DAG \u306E\u52D5\u7684\u7D4C\u8DEF\u96C6\u7D04\
      \uFF08\u6700\u77ED\u8DEF\u30FB\u6700\u9577\u8DEF\u30FB\u7D4C\u8DEF\u6570\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/BoundedJumpDAGDP.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/BoundedJumpDAGDP.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n// The multiplication order is prefix\
    \ value \u2297 edge weight. Addition is\n// commutative, multiplication need not\
    \ be. Zero must annihilate products.\ntemplate<class Semiring>\nclass BoundedJumpDAGDP\
    \ {\npublic:\n    using value_type = typename Semiring::value_type;\n\nprivate:\n\
    \    using T = value_type;\n    static_assert(!std::is_same_v<T, bool>, \"use\
    \ an integer or wrapper for Boolean values\");\n    using Size = std::size_t;\n\
    \    int n_, w_, block_;\n    Size dim_, area_ = 0, base_ = 0;\n    Semiring op_;\n\
    \    T zero_, one_;\n    std::vector<T> edges_, seeds_, tree_;\n\n    void vertex(int\
    \ v) const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"vertex index\"\
    );\n    }\n\n    Size edge_index(int u, int v) const {\n        vertex(u);\n \
    \       vertex(v);\n        if (u >= v || v - u > w_) throw std::out_of_range(\"\
    edge outside forward jump bound\");\n        return Size(v) * w_ + w_ - (v - u);\n\
    \    }\n\n    T* mat(Size i) { return tree_.data() + i * area_; }\n    const T*\
    \ mat(Size i) const { return tree_.data() + i * area_; }\n\n    void accumulate(T&\
    \ out, const T& x, const T& y) const {\n        if (!(x == zero_) && !(y == zero_))\
    \ out = op_.add(out, op_.mul(x, y));\n    }\n\n    // Multiply one row by the\
    \ sparse transition at v, in place.\n    void step(T* row, int v) const {\n  \
    \      T value = zero_;\n        const T* edge = edges_.data() + Size(v) * w_;\n\
    \        for (int j = 0; j < w_; ++j) accumulate(value, row[j], edge[j]);\n  \
    \      accumulate(value, row[w_], seeds_[v]);\n        for (int j = 1; j < w_;\
    \ ++j) row[j-1] = std::move(row[j]);\n        row[w_-1] = std::move(value);\n\
    \    }\n\n    void rebuild(Size blk) {\n        T* a = mat(base_ + blk);\n   \
    \     std::fill_n(a, area_, zero_);\n        for (Size i = 0; i < dim_; ++i) a[i\
    \ * dim_ + i] = one_;\n        if (blk > Size((n_ - 1) / block_)) return;\n  \
    \      const Size first = blk * block_, last = first + std::min(Size(n_) - first,\
    \ Size(block_));\n        for (Size v = first; v < last; ++v)\n            for\
    \ (Size i = 0; i < dim_; ++i) step(a + i * dim_, static_cast<int>(v));\n    }\n\
    \n    void pull(Size i) {\n        T* a = mat(i);\n        const T* l = mat(2*i);\n\
    \        const T* r = mat(2*i+1);\n        std::fill_n(a, area_, zero_);\n   \
    \     for (Size x = 0; x < dim_; ++x)\n            for (Size k = 0; k < dim_;\
    \ ++k) if (!(l[x*dim_+k] == zero_))\n                for (Size y = 0; y < dim_;\
    \ ++y)\n                    accumulate(a[x*dim_+y], l[x*dim_+k], r[k*dim_+y]);\n\
    \    }\n\n    void refresh(int lo, int hi) {\n        Size l = Size(lo / block_),\
    \ r = Size(hi / block_);\n        for (Size i = l; i <= r; ++i) rebuild(i);\n\
    \        for (l = (l + base_) / 2, r = (r + base_) / 2; l; l /= 2, r /= 2)\n \
    \           for (Size i = l; i <= r; ++i) pull(i);\n    }\n\n    void apply(std::vector<T>&\
    \ row, std::vector<T>& scratch, Size i) const {\n        std::fill(scratch.begin(),\
    \ scratch.end(), zero_);\n        const T* a = mat(i);\n        for (Size x =\
    \ 0; x < dim_; ++x) if (!(row[x] == zero_))\n            for (Size y = 0; y <\
    \ dim_; ++y) accumulate(scratch[y], row[x], a[x*dim_+y]);\n        row.swap(scratch);\n\
    \    }\n\n    T interval(std::vector<T>& row, int lo, int hi) const {\n      \
    \  while (lo < hi && lo % block_) step(row.data(), lo++);\n        const int end_block\
    \ = hi / block_;\n        std::array<Size, std::numeric_limits<Size>::digits>\
    \ right;\n        Size count = 0;\n        std::vector<T> scratch(dim_, zero_);\n\
    \        for (Size l = base_ + lo / block_, r = base_ + end_block; l < r; l /=\
    \ 2, r /= 2) {\n            if (l & 1) apply(row, scratch, l++);\n           \
    \ if (r & 1) right[count++] = --r;\n        }\n        while (count) apply(row,\
    \ scratch, right[--count]);\n        lo = std::max(lo, end_block * block_);\n\
    \        while (lo < hi) step(row.data(), lo++);\n        return row[w_-1];\n\
    \    }\n\n    int clear_out_weights(int u) {\n        const int last = u + std::min(w_,\
    \ n_ - 1 - u);\n        for (int v = u + 1; v <= last; ++v)\n            edges_[Size(v)\
    \ * w_ + w_ - (v - u)] = zero_;\n        return last;\n    }\n\npublic:\n    BoundedJumpDAGDP(int\
    \ n, int max_jump, Semiring op, int block_width = 32)\n        : BoundedJumpDAGDP(n,\
    \ max_jump, {}, {}, std::move(op), block_width) {}\n\n    // Incoming row v lists\
    \ the weights from v-W, ..., v-1, flattened row-major.\n    // Entries with negative\
    \ source are ignored. Empty arrays mean all zeros.\n    BoundedJumpDAGDP(int n,\
    \ int max_jump, std::vector<T> incoming, std::vector<T> seeds,\n             \
    \        Semiring op, int block_width = 32)\n        : n_(n), w_(max_jump), block_(block_width),\
    \ dim_(0), op_(std::move(op)),\n          zero_(op_.zero()), one_(op_.one()) {\n\
    \        if (n < 0 || w_ <= 0 || block_ <= 0) throw std::invalid_argument(\"invalid\
    \ DAG dimensions\");\n        if (Size(n_) > edges_.max_size() / Size(w_)) throw\
    \ std::length_error(\"DAG too large\");\n        const Size edges = Size(n_) *\
    \ w_;\n        if ((!incoming.empty() && incoming.size() != edges) ||\n      \
    \      (!seeds.empty() && seeds.size() != Size(n_)))\n            throw std::invalid_argument(\"\
    invalid bulk array size\");\n        if (!n_) return;\n\n        dim_ = Size(w_)\
    \ + 1;\n        const Size blocks = 1 + (n_ - 1) / block_;\n        base_ = std::bit_ceil(blocks);\n\
    \        const Size cap = tree_.max_size();\n        if (dim_ > cap / dim_ ||\
    \ base_ > cap / 2 || dim_ * dim_ > cap / (2 * base_))\n            throw std::length_error(\"\
    transition tree too large\");\n        area_ = dim_ * dim_;\n        if (incoming.empty())\
    \ incoming.assign(edges, zero_);\n        for (int v = 0; v < std::min(n_, w_);\
    \ ++v)\n            std::fill_n(incoming.data() + Size(v)*w_, w_ - v, zero_);\n\
    \        if (seeds.empty()) seeds.assign(n_, zero_);\n        edges_ = std::move(incoming);\n\
    \        seeds_ = std::move(seeds);\n\n        tree_.assign(2 * base_ * area_,\
    \ zero_);\n        for (Size i = 0; i < base_; ++i) rebuild(i);\n        for (Size\
    \ i = base_; --i > 0;) pull(i);\n    }\n\n    void set_edge(int u, int v, T value)\
    \ {\n        edges_[edge_index(u, v)] = std::move(value);\n        refresh(v,\
    \ v);\n    }\n\n    void erase_edge(int u, int v) { set_edge(u, v, zero_); }\n\
    \n    void set_seed(int v, T value) {\n        vertex(v);\n        seeds_[v] =\
    \ std::move(value);\n        refresh(v, v);\n    }\n\n    void clear_in(int v)\
    \ {\n        vertex(v);\n        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);\n\
    \        refresh(v, v);\n    }\n\n    void clear_out(int u) {\n        vertex(u);\n\
    \        const int last = clear_out_weights(u);\n        if (u < last) refresh(u\
    \ + 1, last);\n    }\n\n    void clear_incident(int v) {\n        vertex(v);\n\
    \        std::fill_n(edges_.data() + Size(v)*w_, w_, zero_);\n        refresh(v,\
    \ clear_out_weights(v));\n    }\n\n    T dp(int v) const {\n        vertex(v);\n\
    \        std::vector<T> row(dim_, zero_);\n        row[w_] = one_;\n        return\
    \ interval(row, 0, v + 1);\n    }\n\n    T path(int u, int v) const {\n      \
    \  vertex(u);\n        vertex(v);\n        if (u >= v) return u == v ? one_ :\
    \ zero_;\n        std::vector<T> row(dim_, zero_);\n        row[w_-1] = one_;\n\
    \        return interval(row, u + 1, v + 1);\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/bounded_jump_dag_dp.cpp\"\n#include <cassert>\n#include <map>\n\
    #include <random>\n\nusing eez::fast::BoundedJumpDAGDP;\n\nstruct Cost { // non-default-constructible\
    \ scalar\n    long long w;\n    explicit Cost(long long w) : w(w) {}\n    friend\
    \ bool operator==(const Cost&, const Cost&) = default;\n};\ntemplate<bool Min>\n\
    struct Tropical {\n    using value_type = Cost;\n    Cost zero() const { return\
    \ Cost(Min ? 999999999 : -999999999); }\n    Cost one() const { return Cost(0);\
    \ }\n    Cost add(Cost a, Cost b) const { return Cost(Min ? std::min(a.w,b.w)\
    \ : std::max(a.w,b.w)); }\n    Cost mul(Cost a, Cost b) const { return a == zero()\
    \ || b == zero() ? zero() : Cost(a.w+b.w); }\n    Cost value(int i) const { return\
    \ Cost(i); }\n};\nstruct Mod {\n    using value_type = int;\n    int mod;\n  \
    \  int zero() const { return 0; }\n    int one() const { return 1; }\n    int\
    \ add(int a,int b) const { return (a+b)%mod; }\n    int mul(int a,int b) const\
    \ { return (a*b)%mod; }\n    int value(int i) const { return (i%mod+mod)%mod;\
    \ }\n};\n\ntemplate<class S>\nvoid oracle(S op) {\n    using T = typename S::value_type;\n\
    \    std::mt19937 rng(78235);\n    for (int t=0; t<750; ++t) {\n        const\
    \ int n=1+rng()%22, w=1+rng()%29, b=1+rng()%37;\n        std::vector<T> initial(n*w,op.zero()),\
    \ seed(n,op.zero());\n        std::map<std::pair<int,int>,T> edges;\n        for\
    \ (int u=0; u<n; ++u) {\n            if (rng()%2) seed[u]=op.value(int(rng()%69)-34);\n\
    \            for (int v=u+1; v<n && v-u<=w; ++v) if (rng()%3) {\n            \
    \    const T x=op.value(int(rng()%71)-35);\n                edges.emplace(std::pair{u,v},x);\n\
    \                initial[v*w+w-(v-u)]=x;\n            }\n        }\n        BoundedJumpDAGDP\
    \ p(n,w,initial,seed,op,b);\n        auto expected=[&](int u,int target,bool seeded)\
    \ {\n            if (u>target) return op.zero();\n            std::vector<T> f=seeded\
    \ ? seed : std::vector<T>(n,op.zero());\n            if (!seeded) f[u]=op.one();\n\
    \            for (auto [edge,weight]:edges) {\n                auto [v,z]=edge;\n\
    \                f[z]=op.add(f[z],op.mul(f[v],weight));\n            }\n     \
    \       return f[target];\n        };\n        for (int q=0; q<100; ++q) {\n \
    \           const int v=rng()%n, u=rng()%n, choice=rng()%7;\n            if (choice==0)\
    \ {\n                p.clear_in(v);\n                std::erase_if(edges,[&](const\
    \ auto& e) {return e.first.second==v;});\n            } else if (choice==1) {\n\
    \                p.clear_out(v);\n                std::erase_if(edges,[&](const\
    \ auto& e) {return e.first.first==v;});\n            } else if (choice==2) {\n\
    \                p.clear_incident(v);\n                std::erase_if(edges,[&](const\
    \ auto& e) {return e.first.first==v || e.first.second==v;});\n            } else\
    \ if (choice==3 || choice==4) {\n                seed[v]=choice==3 ? op.zero()\
    \ : op.value(int(rng()%43)-21);\n                p.set_seed(v,seed[v]);\n    \
    \        } else if (u<v && v-u<=w) {\n                if (choice==5) {\n     \
    \               const T x=op.value(int(rng()%61)-30);\n                    p.set_edge(u,v,x);\n\
    \                    edges.insert_or_assign(std::pair{u,v},x);\n             \
    \   } else {\n                    p.erase_edge(u,v);\n                    edges.erase({u,v});\n\
    \                }\n            }\n            assert(p.dp(v)==expected(0,v,true));\n\
    \            assert(p.path(u,v)==expected(u,v,false));\n            assert(p.path(v,v)==op.one());\n\
    \        }\n    }\n}\n\n// Boolean 2x2 matrices encode binary relations; multiplication\
    \ need not commute.\nstruct Rel {\n    using value_type = unsigned char;\n   \
    \ static value_type zero() {return 0;}\n    static value_type one() {return 9;}\n\
    \    static value_type add(value_type a,value_type b) {return a|b;}\n    static\
    \ value_type mul(value_type a,value_type b) {\n        value_type c=0;\n     \
    \   for(int i=0;i<2;++i) for(int k=0;k<2;++k) if((a>>(2*i+k))&1)\n           \
    \ for(int j=0;j<2;++j) if((b>>(2*k+j))&1) c|=1<<(2*i+j);\n        return c;\n\
    \    }\n};\n\nint main() {\n    oracle(Tropical<false>{});\n    oracle(Tropical<true>{});\n\
    \    oracle(Mod{97});\n    for(int b:{1,2,5,32}) {\n        BoundedJumpDAGDP p(10,2,Rel{},b);\n\
    \        p.set_edge(1,3,2);\n        p.set_edge(3,5,4);\n        p.set_edge(5,7,Rel::one());\n\
    \        p.set_edge(7,9,Rel::one());\n        p.set_seed(1,Rel::one());\n    \
    \    assert(p.dp(9)==1 && p.path(1,9)==1);\n        p.set_seed(5,8);\n       \
    \ assert(p.dp(9)==9 && p.path(1,9)==1);\n        p.clear_incident(5);\n      \
    \  assert(p.dp(9)==0 && p.dp(5)==8 && p.path(1,9)==0);\n    }\n\n    auto fail=[](auto\
    \ fn) {\n        try { fn(); } catch(const std::logic_error&) {return;}\n    \
    \    assert(false);\n    };\n    BoundedJumpDAGDP empty(0,10,Mod{97});\n    fail([&]\
    \ { empty.dp(0); });\n    fail([] { BoundedJumpDAGDP bad(-1,2,Mod{97}); });\n\
    \    fail([] { BoundedJumpDAGDP bad(1,0,Mod{97}); });\n    fail([] { BoundedJumpDAGDP\
    \ bad(1,2,Mod{97},0); });\n    fail([] { BoundedJumpDAGDP bad(2,2,std::vector<int>(2),{},Mod{97});\
    \ });\n    fail([] { BoundedJumpDAGDP bad(2,2,{},std::vector<int>(1),Mod{97});\
    \ });\n    fail([] { BoundedJumpDAGDP bad(1,std::numeric_limits<int>::max(),Mod{97});\
    \ });\n    BoundedJumpDAGDP sparse(6,2,Mod{97},3);\n    fail([&] { sparse.set_edge(1,1,1);\
    \ });\n    fail([&] { sparse.set_edge(2,1,1); });\n    fail([&] { sparse.set_edge(0,3,1);\
    \ });\n    fail([&] { sparse.clear_out(-1); });\n    fail([&] { sparse.path(4,6);\
    \ });\n    BoundedJumpDAGDP padded(2,7,std::vector<int>(14,1),{1,0},Mod{97},1);\n\
    \    assert(padded.dp(1)==1 && padded.path(0,1)==1 && padded.path(1,0)==0);\n\
    }\n"
  code: "#include \"../fast/dp/BoundedJumpDAGDP.hpp\"\n#include <cassert>\n#include\
    \ <map>\n#include <random>\n\nusing eez::fast::BoundedJumpDAGDP;\n\nstruct Cost\
    \ { // non-default-constructible scalar\n    long long w;\n    explicit Cost(long\
    \ long w) : w(w) {}\n    friend bool operator==(const Cost&, const Cost&) = default;\n\
    };\ntemplate<bool Min>\nstruct Tropical {\n    using value_type = Cost;\n    Cost\
    \ zero() const { return Cost(Min ? 999999999 : -999999999); }\n    Cost one()\
    \ const { return Cost(0); }\n    Cost add(Cost a, Cost b) const { return Cost(Min\
    \ ? std::min(a.w,b.w) : std::max(a.w,b.w)); }\n    Cost mul(Cost a, Cost b) const\
    \ { return a == zero() || b == zero() ? zero() : Cost(a.w+b.w); }\n    Cost value(int\
    \ i) const { return Cost(i); }\n};\nstruct Mod {\n    using value_type = int;\n\
    \    int mod;\n    int zero() const { return 0; }\n    int one() const { return\
    \ 1; }\n    int add(int a,int b) const { return (a+b)%mod; }\n    int mul(int\
    \ a,int b) const { return (a*b)%mod; }\n    int value(int i) const { return (i%mod+mod)%mod;\
    \ }\n};\n\ntemplate<class S>\nvoid oracle(S op) {\n    using T = typename S::value_type;\n\
    \    std::mt19937 rng(78235);\n    for (int t=0; t<750; ++t) {\n        const\
    \ int n=1+rng()%22, w=1+rng()%29, b=1+rng()%37;\n        std::vector<T> initial(n*w,op.zero()),\
    \ seed(n,op.zero());\n        std::map<std::pair<int,int>,T> edges;\n        for\
    \ (int u=0; u<n; ++u) {\n            if (rng()%2) seed[u]=op.value(int(rng()%69)-34);\n\
    \            for (int v=u+1; v<n && v-u<=w; ++v) if (rng()%3) {\n            \
    \    const T x=op.value(int(rng()%71)-35);\n                edges.emplace(std::pair{u,v},x);\n\
    \                initial[v*w+w-(v-u)]=x;\n            }\n        }\n        BoundedJumpDAGDP\
    \ p(n,w,initial,seed,op,b);\n        auto expected=[&](int u,int target,bool seeded)\
    \ {\n            if (u>target) return op.zero();\n            std::vector<T> f=seeded\
    \ ? seed : std::vector<T>(n,op.zero());\n            if (!seeded) f[u]=op.one();\n\
    \            for (auto [edge,weight]:edges) {\n                auto [v,z]=edge;\n\
    \                f[z]=op.add(f[z],op.mul(f[v],weight));\n            }\n     \
    \       return f[target];\n        };\n        for (int q=0; q<100; ++q) {\n \
    \           const int v=rng()%n, u=rng()%n, choice=rng()%7;\n            if (choice==0)\
    \ {\n                p.clear_in(v);\n                std::erase_if(edges,[&](const\
    \ auto& e) {return e.first.second==v;});\n            } else if (choice==1) {\n\
    \                p.clear_out(v);\n                std::erase_if(edges,[&](const\
    \ auto& e) {return e.first.first==v;});\n            } else if (choice==2) {\n\
    \                p.clear_incident(v);\n                std::erase_if(edges,[&](const\
    \ auto& e) {return e.first.first==v || e.first.second==v;});\n            } else\
    \ if (choice==3 || choice==4) {\n                seed[v]=choice==3 ? op.zero()\
    \ : op.value(int(rng()%43)-21);\n                p.set_seed(v,seed[v]);\n    \
    \        } else if (u<v && v-u<=w) {\n                if (choice==5) {\n     \
    \               const T x=op.value(int(rng()%61)-30);\n                    p.set_edge(u,v,x);\n\
    \                    edges.insert_or_assign(std::pair{u,v},x);\n             \
    \   } else {\n                    p.erase_edge(u,v);\n                    edges.erase({u,v});\n\
    \                }\n            }\n            assert(p.dp(v)==expected(0,v,true));\n\
    \            assert(p.path(u,v)==expected(u,v,false));\n            assert(p.path(v,v)==op.one());\n\
    \        }\n    }\n}\n\n// Boolean 2x2 matrices encode binary relations; multiplication\
    \ need not commute.\nstruct Rel {\n    using value_type = unsigned char;\n   \
    \ static value_type zero() {return 0;}\n    static value_type one() {return 9;}\n\
    \    static value_type add(value_type a,value_type b) {return a|b;}\n    static\
    \ value_type mul(value_type a,value_type b) {\n        value_type c=0;\n     \
    \   for(int i=0;i<2;++i) for(int k=0;k<2;++k) if((a>>(2*i+k))&1)\n           \
    \ for(int j=0;j<2;++j) if((b>>(2*k+j))&1) c|=1<<(2*i+j);\n        return c;\n\
    \    }\n};\n\nint main() {\n    oracle(Tropical<false>{});\n    oracle(Tropical<true>{});\n\
    \    oracle(Mod{97});\n    for(int b:{1,2,5,32}) {\n        BoundedJumpDAGDP p(10,2,Rel{},b);\n\
    \        p.set_edge(1,3,2);\n        p.set_edge(3,5,4);\n        p.set_edge(5,7,Rel::one());\n\
    \        p.set_edge(7,9,Rel::one());\n        p.set_seed(1,Rel::one());\n    \
    \    assert(p.dp(9)==1 && p.path(1,9)==1);\n        p.set_seed(5,8);\n       \
    \ assert(p.dp(9)==9 && p.path(1,9)==1);\n        p.clear_incident(5);\n      \
    \  assert(p.dp(9)==0 && p.dp(5)==8 && p.path(1,9)==0);\n    }\n\n    auto fail=[](auto\
    \ fn) {\n        try { fn(); } catch(const std::logic_error&) {return;}\n    \
    \    assert(false);\n    };\n    BoundedJumpDAGDP empty(0,10,Mod{97});\n    fail([&]\
    \ { empty.dp(0); });\n    fail([] { BoundedJumpDAGDP bad(-1,2,Mod{97}); });\n\
    \    fail([] { BoundedJumpDAGDP bad(1,0,Mod{97}); });\n    fail([] { BoundedJumpDAGDP\
    \ bad(1,2,Mod{97},0); });\n    fail([] { BoundedJumpDAGDP bad(2,2,std::vector<int>(2),{},Mod{97});\
    \ });\n    fail([] { BoundedJumpDAGDP bad(2,2,{},std::vector<int>(1),Mod{97});\
    \ });\n    fail([] { BoundedJumpDAGDP bad(1,std::numeric_limits<int>::max(),Mod{97});\
    \ });\n    BoundedJumpDAGDP sparse(6,2,Mod{97},3);\n    fail([&] { sparse.set_edge(1,1,1);\
    \ });\n    fail([&] { sparse.set_edge(2,1,1); });\n    fail([&] { sparse.set_edge(0,3,1);\
    \ });\n    fail([&] { sparse.clear_out(-1); });\n    fail([&] { sparse.path(4,6);\
    \ });\n    BoundedJumpDAGDP padded(2,7,std::vector<int>(14,1),{1,0},Mod{97},1);\n\
    \    assert(padded.dp(1)==1 && padded.path(0,1)==1 && padded.path(1,0)==0);\n\
    }\n"
  dependsOn:
  - fast/dp/BoundedJumpDAGDP.hpp
  isVerificationFile: false
  path: tests/bounded_jump_dag_dp.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_jump_dag_dp.cpp
layout: document
redirect_from:
- /library/tests/bounded_jump_dag_dp.cpp
- /library/tests/bounded_jump_dag_dp.cpp.html
title: tests/bounded_jump_dag_dp.cpp
---
