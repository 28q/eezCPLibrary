---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/SetPartitions.hpp
    title: "\u96C6\u5408\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\u30FB\
      \u5408\u6210\u3068\u96C6\u5408\u5206\u5272"
  - icon: ':heavy_check_mark:'
    path: fast/graph/HypergraphPotts.hpp
    title: "\u30CF\u30A4\u30D1\u30FC\u30B0\u30E9\u30D5\u306E\u91CD\u307F\u4ED8\u304D\
      \u5F69\u8272\u591A\u9805\u5F0F\uFF08Potts \u5206\u914D\u95A2\u6570\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/HypergraphPotts.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/HypergraphPotts.hpp.html\n\
    #line 2 \"fast/convolution/SetPartitions.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/SetPartitions.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::set_partitions\
    \ {\nnamespace detail {\nusing Size = std::size_t;\n\ntemplate<class T>\nint dimension(const\
    \ std::vector<T>& f) {\n    static_assert(!std::is_same_v<T,bool>);\n    if (!std::has_single_bit(f.size()))\n\
    \        throw std::invalid_argument(\"expected power-of-two table\");\n    return\
    \ int(std::bit_width(f.size()))-1;\n}\n\n// Subset convolution by one fixed highest-bit\
    \ slice, shared by the\n// different coefficient shifts at this level. Reversing\
    \ both input and\n// output (complementing masks) gives the transpose of the same\
    \ map.\ntemplate<class T>\nclass Layer {\n    int n_, stride_;\n    Size h_;\n\
    \    const T* slice_;\n    std::vector<unsigned char> rank_;\n    std::vector<T>\
    \ fixed_, work_;\n    static constexpr int direct = 6;\n\n    void lift(std::vector<T>&\
    \ a,const T* f,Size flip) {\n        std::fill(a.begin(),a.end(),T(0));\n    \
    \    for (Size s = 0; s < h_; ++s)\n            a[s*stride_+rank_[s]] = f[s^flip];\n\
    \        for (Size bit = 1; bit < h_; bit *= 2)\n            for (Size lo = 0;\
    \ lo < h_; lo += 2*bit)\n                for (Size s = lo; s < lo+bit; ++s) {\n\
    \                    auto* v = a.data()+s*stride_;\n                    auto*\
    \ u = v+bit*stride_;\n                    for (int i = 0; i <= rank_[s]; ++i)\
    \ u[i] += v[i];\n                }\n    }\n\npublic:\n    Layer(int n,const T*\
    \ slice): n_(n),stride_(n+1),h_(Size(1)<<n),slice_(slice) {\n        if (n_ <=\
    \ direct) return;\n        if (h_ > work_.max_size()/stride_) throw std::length_error(\"\
    rank table\");\n        rank_.resize(h_);\n        for (Size s = 0; s < h_; ++s)\
    \ rank_[s] = std::popcount(s);\n        fixed_.assign(h_*stride_,T(0));\n    \
    \    work_.assign(h_*stride_,T(0));\n        lift(fixed_,slice_,0);\n    }\n\n\
    \    // Add the product into out. src and out are disjoint h_-element ranges.\n\
    \    void accumulate(const T* src,T* out,bool transpose = false) {\n        Size\
    \ flip = transpose ? h_-1 : 0;\n        if (n_ <= direct) {\n            for (Size\
    \ s = 0; s < h_; ++s) {\n                Size t = s;\n                for (;;)\
    \ {\n                    out[s^flip] += slice_[s^t]*src[t^flip];\n           \
    \         if (!t) break;\n                    t = (t-1)&s;\n                }\n\
    \            }\n            return;\n        }\n        lift(work_,src,flip);\n\
    \        // At mask s only ranks >= |s| can contribute to the final\n        //\
    \ diagonal at a superset. Multiply high to low to reuse work_.\n        for (Size\
    \ s = 0; s < h_; ++s) {\n            int k = rank_[s];\n            const T* x\
    \ = fixed_.data()+s*stride_;\n            T* y = work_.data()+s*stride_;\n   \
    \         for (int r = std::min(2*k,n_); r >= k; --r) {\n                T sum(0);\n\
    \                for (int j = r-k; j <= k; ++j) sum += x[j]*y[r-j];\n        \
    \        y[r] = sum;\n            }\n        }\n        for (Size bit = 1; bit\
    \ < h_; bit *= 2)\n            for (Size lo = 0; lo < h_; lo += 2*bit)\n     \
    \           for (Size s = lo; s < lo+bit; ++s) {\n                    int k =\
    \ rank_[s];\n                    auto* v = work_.data()+s*stride_;\n         \
    \           auto* u = v+bit*stride_;\n                    for (int i = k+1; i\
    \ <= std::min(n_,2*k); ++i) u[i] -= v[i];\n                }\n        for (Size\
    \ s = 0; s < h_; ++s)\n            out[s^flip] += work_[s*stride_+rank_[s]];\n\
    \    }\n};\n\ntemplate<class T>\nstd::vector<T> forward(const std::vector<T>&\
    \ f,const std::vector<T>& c,int n) {\n    std::vector<std::vector<T>> rows;\n\
    \    for (const auto& x : c) rows.push_back({x});\n    for (int i = 0; i < n;\
    \ ++i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        // A new mask partitions uniquely by the block containing bit i.\n  \
    \      // Its remaining blocks use the next coefficient shift.\n        for (int\
    \ j = 0; j < n-i; ++j) {\n            rows[j].resize(2*h,T(0));\n            layer.accumulate(rows[j+1].data(),rows[j].data()+h);\n\
    \        }\n        rows.pop_back();\n    }\n    return std::move(rows[0]);\n\
    }\n\ntemplate<class T>\nstd::vector<T> backward(const std::vector<T>& f,const\
    \ std::vector<T>& w,int n) {\n    if (w.size() != f.size()) throw std::invalid_argument(\"\
    weight length\");\n    std::vector<std::vector<T>> rows{w};\n    for (int i =\
    \ n-1; i >= 0; --i) {\n        Size h = Size(1)<<i;\n        Layer<T> layer(i,f.data()+h);\n\
    \        std::vector<std::vector<T>> next(n-i+1,std::vector<T>(h,T(0)));\n   \
    \     for (int j = 0; j < n-i; ++j) {\n            for (Size s = 0; s < h; ++s)\
    \ next[j][s] += rows[j][s];\n            layer.accumulate(rows[j].data()+h,next[j+1].data(),true);\n\
    \        }\n        rows.swap(next);\n    }\n    std::vector<T> ans;\n    for\
    \ (const auto& a : rows) ans.push_back(a[0]);\n    return ans;\n}\n} // namespace\
    \ detail\n\n// For each mask S sum c[|partition|] * product f[block] over all\n\
    // unordered partitions of S. No factorial inverses, even in small characteristic.\n\
    template<class T>\nstd::vector<T> transform(const std::vector<T>& f,const std::vector<T>&\
    \ c) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0)) || detail::Size(n+1)\
    \ != c.size())\n        throw std::invalid_argument(\"block table or coefficients\"\
    );\n    return detail::forward(f,c,n);\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ project(const std::vector<T>& f,const std::vector<T>& w) {\n    int n = detail::dimension(f);\n\
    \    if (!(f[0] == T(0))) throw std::invalid_argument(\"empty block\");\n    return\
    \ detail::backward(f,w,n);\n}\n\ntemplate<class T>\nstd::vector<T> exp(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(0))) throw std::invalid_argument(\"\
    exp constant\");\n    std::vector<T> a(f.size(),T(0));\n    a[0] = T(1);\n   \
    \ for (int i = 0; i < n; ++i) {\n        auto h = detail::Size(1)<<i;\n      \
    \  detail::Layer<T>(i,f.data()+h).accumulate(a.data(),a.data()+h);\n    }\n  \
    \  return a;\n}\n\ntemplate<class T>\nstd::vector<T> log(const std::vector<T>&\
    \ f) {\n    int n = detail::dimension(f);\n    if (!(f[0] == T(1))) throw std::invalid_argument(\"\
    log constant\");\n    std::vector<T> c(n+1,T(0));\n    if (n) c[1] = T(1);\n \
    \   for (int k = 1; k < n; ++k) c[k+1] = T(-k)*c[k];\n    return detail::forward(f,c,n);\n\
    }\n\n// Ordinary polynomial coefficients in ascending order. The empty-set\n//\
    \ coefficient of the series f is unrestricted.\ntemplate<class T>\nstd::vector<T>\
    \ compose(const std::vector<T>& f,const std::vector<T>& coeff) {\n    int n =\
    \ detail::dimension(f);\n    std::vector<T> c(n+1,T(0));\n    for (auto p = coeff.rbegin();\
    \ p != coeff.rend(); ++p) {\n        for (int k = n; k > 0; --k) {\n         \
    \   c[k] = f[0]*c[k];\n            c[k] += T(k)*c[k-1];\n        }\n        c[0]\
    \ = f[0]*c[0];\n        c[0] += *p;\n    }\n    return detail::forward(f,c,n);\n\
    }\n\ntemplate<class T>\nstd::vector<T> power_projection(const std::vector<T>&\
    \ f,const std::vector<T>& w,int count) {\n    int n = detail::dimension(f);\n\
    \    if (count < 0 || f.size() != w.size()) throw std::invalid_argument(\"weight\
    \ length or count\");\n    if (!count) return {};\n    auto z = detail::backward(f,w,n);\n\
    \    std::vector<T> result;\n    result.reserve(count);\n    for (int i = 0; i\
    \ < count; ++i) {\n        result.push_back(z[0]);\n        // Transpose the derivative\
    \ recurrence of one Horner step.\n        for (int k = 0; k < n; ++k) {\n    \
    \        z[k] = f[0]*z[k];\n            z[k] += T(k+1)*z[k+1];\n        }\n  \
    \      z[n] = f[0]*z[n];\n    }\n    return result;\n}\n} // namespace eez::fast::set_partitions\n\
    #line 8 \"fast/graph/HypergraphPotts.hpp\"\n\nnamespace eez::fast {\n\n// A nonempty\
    \ hyperedge (mask,w) multiplies a coloring's weight by\n// 1+w when it is monochromatic,\
    \ and by 1 otherwise.\ntemplate<class T>\nclass HypergraphPotts {\n    using Mask\
    \ = std::size_t;\n    int n_;\n    std::vector<T> block_;\npublic:\n    explicit\
    \ HypergraphPotts(int n,const std::vector<std::pair<Mask,T>>& interactions)\n\
    \        : n_(n) {\n        if (n < 0) throw std::invalid_argument(\"negative\
    \ vertex count\");\n        if (n > 24) throw std::length_error(\"too many vertices\"\
    );\n        const Mask size = Mask(1)<<n;\n        for (const auto& e : interactions)\
    \ if (e.first == 0 || e.first >= size)\n            throw std::invalid_argument(\"\
    invalid hyperedge\");\n        block_.assign(size,T(1));\n        for (const auto&\
    \ [edge,w] : interactions) {\n            T multiplier(1);\n            multiplier\
    \ += w;\n            block_[edge] = block_[edge]*multiplier;\n        }\n    \
    \    // Multiplicative subset zeta: internal interactions of one class.\n    \
    \    for (Mask bit = 1; bit < size; bit *= 2)\n            for (Mask s = 0; s\
    \ < size; ++s) if (s&bit)\n                block_[s] = block_[s]*block_[s^bit];\n\
    \        block_[0] = T(0);\n    }\n\n    // Return ascending monomial coefficients\
    \ of the q-color partition\n    // function. Graph edges with w=-1 give the chromatic\
    \ polynomial.\n    std::vector<T> polynomial() const {\n        std::vector<T>\
    \ full(block_.size(),T(0));\n        full.back() = T(1);\n        const auto weight\
    \ = set_partitions::project(block_,full);\n        std::vector<T> ans(n_+1,T(0)),\
    \ falling(n_+1,T(0));\n        falling[0] = T(1);\n        for (int k = 0; k <=\
    \ n_; ++k) {\n            // Distinct colors on k unordered nonempty blocks: (q)_k.\n\
    \            for (int j = 0; j <= k; ++j) ans[j] += weight[k]*falling[j];\n  \
    \          if (k == n_) break;\n            for (int j = k+1; j > 0; --j) {\n\
    \                T c = falling[j-1];\n                c -= T(k)*falling[j];\n\
    \                falling[j] = c;\n            }\n            falling[0] = T(0);\n\
    \        }\n        return ans;\n    }\n\n    // Table[E] sums the weights of\
    \ colorings making E monochromatic.\n    // Empty and singleton queries are vacuously\
    \ true. Adding (E,w)\n    // to the original input changes the total to table[0]+w*table[E].\n\
    \    std::vector<T> monochromatic(T q) const {\n        if (!n_) return {T(1)};\n\
    \        std::vector<T> c;\n        T falling(1);\n        for (int k = 0; k <=\
    \ n_; ++k) {\n            falling = falling*q;\n            c.push_back(falling);\n\
    \            q -= T(1);\n        }\n        // Distinguish one block S. Each partition\
    \ of its complement with\n        // k blocks receives (q)_{k+1} colorings including\
    \ S.\n        const auto rest = set_partitions::transform(block_,c);\n       \
    \ const Mask size = block_.size();\n        std::vector<T> table(size,T(0));\n\
    \        for (Mask s = 1; s < size; ++s) table[s] = block_[s]*rest[size-1-s];\n\
    \        // A nonempty E lies in exactly one color class if monochromatic.\n \
    \       for (Mask bit = 1; bit < size; bit *= 2)\n            for (Mask s = 0;\
    \ s < size; ++s)\n                if (s && !(s&bit)) table[s] += table[s|bit];\n\
    \        table[0] = table[1];\n        return table;\n    }\n};\n} // namespace\
    \ eez::fast\n#line 3 \"tests/hypergraph_potts.cpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#include <random>\n\ntemplate<int Mod> struct R {\n    int x;\n \
    \   R(int v=0):x((v%Mod+Mod)%Mod){}\n    R& operator+=(R b){x=(x+b.x)%Mod;return\
    \ *this;}\n    R& operator-=(R b){x=(x-b.x+Mod)%Mod;return *this;}\n    friend\
    \ R operator*(R a,R b){return a.x*b.x;}\n    friend bool operator==(R,R)=default;\n\
    };\nusing Mask = std::size_t;\ntemplate<class T> static void test(int n,const\
    \ std::vector<std::pair<Mask,T>>& e,int q) {\n    eez::fast::HypergraphPotts<T>\
    \ p(n,e);\n    std::vector<T> exact(n+1);\n    for (unsigned s=0;s<(1u<<e.size());++s){\n\
    \        std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n \
    \       int c=n;T z(1);\n        for (unsigned k=0;k<e.size();++k) if(s>>k&1u){\n\
    \            auto [set,value]=e[k];z=z*value;\n            const int v=std::countr_zero(set);\n\
    \            for(auto b=set&(set-1);b;b&=b-1){\n                const int x=label[std::countr_zero(b)],y=label[v];\n\
    \                if(x==y)continue;\n                for(int& t:label)if(t==x)t=y;\n\
    \                --c;\n            }\n        }\n        exact[c]+=z;\n    }\n\
    \    assert(p.polynomial()==exact);\n    std::vector<T> mono(Mask(1)<<n);\n  \
    \  int count=1;for(int j=0;j<n;++j)count*=q;\n    for (int s=0;s<count;++s){\n\
    \        std::vector<Mask> g(q);int code=s;\n        for (int i=0;i<n;++i){g[code%q]|=Mask(1)<<i;code/=q;}\n\
    \        T x(1);\n        for(auto [set,w]:e)for(Mask b:g)if((set&b)==set){T z(1);z+=w;x=x*z;break;}\n\
    \        mono[0]+=x;\n        for(Mask b:g)for(Mask a=b;a;a=(a-1)&b)mono[a]+=x;\n\
    \    }\n    assert(p.monochromatic(T(q))==mono);\n    if(n && !e.empty()){\n \
    \       auto a=e;auto [mask,w]=e[0];a.emplace_back(mask,w);\n        auto d=eez::fast::HypergraphPotts<T>(n,a).monochromatic(T(q));\n\
    \        T old=mono[0];old+=w*mono[mask];\n        assert(d[0]==old);\n    }\n\
    }\ntemplate<int Mod> static void run(std::mt19937& rng) {\n    using T=R<Mod>;\n\
    \    for(int t=0;t<420;++t){\n        int n=int(rng()%8),m=n?int(rng()%11):0;\n\
    \        std::vector<std::pair<Mask,T>> e;\n        for(int i=0;i<m;++i)e.emplace_back(1+rng()%((1u<<n)-1),int(rng()%21)-10);\n\
    \        test(n,e,t%5);\n    }\n    test(0,std::vector<std::pair<Mask,T>>{},0);\n\
    \    test(1,std::vector<std::pair<Mask,T>>{{1,-1}},2);\n    test(3,std::vector<std::pair<Mask,T>>{{7,-1},{7,3},{2,-1}},3);\n\
    }\ntemplate<class E,class Check> static void rejects(Check f) {\n    try{f();}catch(const\
    \ E&){return;}assert(false);\n}\nint main(){\n    std::mt19937 r(33351);\n   \
    \ run<2>(r);run<12>(r);run<101>(r);\n    using F=eez::fast::HypergraphPotts<R<101>>;\n\
    \    rejects<std::invalid_argument>([]{F x(-1,{});});\n    rejects<std::length_error>([]{F\
    \ x(25,{});});\n    rejects<std::invalid_argument>([]{F x(3,{{0,1}});});\n   \
    \ rejects<std::invalid_argument>([]{F x(3,{{8,1}});});\n}\n"
  code: "#include \"../fast/graph/HypergraphPotts.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n\ntemplate<int Mod> struct\
    \ R {\n    int x;\n    R(int v=0):x((v%Mod+Mod)%Mod){}\n    R& operator+=(R b){x=(x+b.x)%Mod;return\
    \ *this;}\n    R& operator-=(R b){x=(x-b.x+Mod)%Mod;return *this;}\n    friend\
    \ R operator*(R a,R b){return a.x*b.x;}\n    friend bool operator==(R,R)=default;\n\
    };\nusing Mask = std::size_t;\ntemplate<class T> static void test(int n,const\
    \ std::vector<std::pair<Mask,T>>& e,int q) {\n    eez::fast::HypergraphPotts<T>\
    \ p(n,e);\n    std::vector<T> exact(n+1);\n    for (unsigned s=0;s<(1u<<e.size());++s){\n\
    \        std::vector<int> label(n);std::iota(label.begin(),label.end(),0);\n \
    \       int c=n;T z(1);\n        for (unsigned k=0;k<e.size();++k) if(s>>k&1u){\n\
    \            auto [set,value]=e[k];z=z*value;\n            const int v=std::countr_zero(set);\n\
    \            for(auto b=set&(set-1);b;b&=b-1){\n                const int x=label[std::countr_zero(b)],y=label[v];\n\
    \                if(x==y)continue;\n                for(int& t:label)if(t==x)t=y;\n\
    \                --c;\n            }\n        }\n        exact[c]+=z;\n    }\n\
    \    assert(p.polynomial()==exact);\n    std::vector<T> mono(Mask(1)<<n);\n  \
    \  int count=1;for(int j=0;j<n;++j)count*=q;\n    for (int s=0;s<count;++s){\n\
    \        std::vector<Mask> g(q);int code=s;\n        for (int i=0;i<n;++i){g[code%q]|=Mask(1)<<i;code/=q;}\n\
    \        T x(1);\n        for(auto [set,w]:e)for(Mask b:g)if((set&b)==set){T z(1);z+=w;x=x*z;break;}\n\
    \        mono[0]+=x;\n        for(Mask b:g)for(Mask a=b;a;a=(a-1)&b)mono[a]+=x;\n\
    \    }\n    assert(p.monochromatic(T(q))==mono);\n    if(n && !e.empty()){\n \
    \       auto a=e;auto [mask,w]=e[0];a.emplace_back(mask,w);\n        auto d=eez::fast::HypergraphPotts<T>(n,a).monochromatic(T(q));\n\
    \        T old=mono[0];old+=w*mono[mask];\n        assert(d[0]==old);\n    }\n\
    }\ntemplate<int Mod> static void run(std::mt19937& rng) {\n    using T=R<Mod>;\n\
    \    for(int t=0;t<420;++t){\n        int n=int(rng()%8),m=n?int(rng()%11):0;\n\
    \        std::vector<std::pair<Mask,T>> e;\n        for(int i=0;i<m;++i)e.emplace_back(1+rng()%((1u<<n)-1),int(rng()%21)-10);\n\
    \        test(n,e,t%5);\n    }\n    test(0,std::vector<std::pair<Mask,T>>{},0);\n\
    \    test(1,std::vector<std::pair<Mask,T>>{{1,-1}},2);\n    test(3,std::vector<std::pair<Mask,T>>{{7,-1},{7,3},{2,-1}},3);\n\
    }\ntemplate<class E,class Check> static void rejects(Check f) {\n    try{f();}catch(const\
    \ E&){return;}assert(false);\n}\nint main(){\n    std::mt19937 r(33351);\n   \
    \ run<2>(r);run<12>(r);run<101>(r);\n    using F=eez::fast::HypergraphPotts<R<101>>;\n\
    \    rejects<std::invalid_argument>([]{F x(-1,{});});\n    rejects<std::length_error>([]{F\
    \ x(25,{});});\n    rejects<std::invalid_argument>([]{F x(3,{{0,1}});});\n   \
    \ rejects<std::invalid_argument>([]{F x(3,{{8,1}});});\n}\n"
  dependsOn:
  - fast/graph/HypergraphPotts.hpp
  - fast/convolution/SetPartitions.hpp
  isVerificationFile: false
  path: tests/hypergraph_potts.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/hypergraph_potts.cpp
layout: document
redirect_from:
- /library/tests/hypergraph_potts.cpp
- /library/tests/hypergraph_potts.cpp.html
title: tests/hypergraph_potts.cpp
---
