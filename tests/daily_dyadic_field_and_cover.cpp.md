---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/EvenModXorConvolution.hpp
    title: "2 \u306E\u51AA\u3092\u6CD5\u3068\u3059\u308B XOR \u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/math/BinaryExtensionField.hpp
    title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u6F14\u7B97\u3068\u4E8C\u6B21\u65B9\
      \u7A0B\u5F0F"
  - icon: ':warning:'
    path: daily/optimization/CoinSystemCanonicality.hpp
    title: "\u786C\u8CA8\u306E\u8CAA\u6B32\u6CD5\u304C\u6700\u9069\u304B\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/optimization/ExactCoverDLX.hpp
    title: "\u5B8C\u5168\u88AB\u8986\u306E\u5FA9\u5143\u3068\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/EvenModXorConvolution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/EvenModXorConvolution.hpp.html\n\
    #line 2 \"daily/convolution/WalshHadamard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
    \n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Unnormalised transform (its square is N times the\
    \ identity).\ntemplate<class T>\nvoid walsh_hadamard(std::vector<T>& a) {\n  \
    \  const auto n = a.size();\n    if (!n) return;\n    if (!std::has_single_bit(n))\
    \ throw std::invalid_argument(\"WHT size must be a power of two\");\n    for (std::size_t\
    \ k = 1; k < n; k <<= 1) {\n        for (std::size_t i = 0; i < n; i += 2 * k)\
    \ for (std::size_t j = 0; j < k; ++j) {\n            const T x = a[i + j], y =\
    \ a[i + k + j];\n            a[i + j] = x + y;\n            a[i + k + j] = x -\
    \ y;\n        }\n    }\n}\n\ntemplate<class T>\nvoid inverse_walsh_hadamard(std::vector<T>&\
    \ a) {\n    if (a.empty()) return;\n    walsh_hadamard(a);\n    const auto n =\
    \ static_cast<T>(a.size());\n    if constexpr (requires { n.inv(); }) {\n    \
    \    const auto scale = n.inv();\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) a[i] = a[i] * scale;\n    } else {\n        for (std::size_t i = 0; i <\
    \ a.size(); ++i) a[i] = a[i] / n;\n    }\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ xor_convolution(std::vector<T> a, std::vector<T> b) {\n    if (a.size() != b.size())\
    \ throw std::invalid_argument(\"XOR convolution size mismatch\");\n    if (a.empty())\
    \ return a;\n    walsh_hadamard(a);\n    walsh_hadamard(b);\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) a[i] = a[i] * b[i];\n    inverse_walsh_hadamard(a);\n\
    \    return a;\n}\n\n}  // namespace eez::daily\n#line 4 \"daily/convolution/EvenModXorConvolution.hpp\"\
    \n\n#line 6 \"daily/convolution/EvenModXorConvolution.hpp\"\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#line 11 \"daily/convolution/EvenModXorConvolution.hpp\"\
    \n\nnamespace eez::daily {\nnamespace even_xor_detail {\n// The low 128 bits suffice\
    \ for the transform, including its exact final division.\nstruct Wide {\n    using\
    \ U=std::uint64_t;\n    U lo=0,hi=0;\n    friend Wide operator+(Wide a,Wide b)\
    \ {\n        const auto lo=a.lo+b.lo;\n        return {lo,a.hi+b.hi+(lo<a.lo)};\n\
    \    }\n    friend Wide operator-(Wide a,Wide b) {\n        return {a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo)};\n\
    \    }\n    friend Wide operator*(Wide a,Wide b) {\n        constexpr auto mask=U{0xffffffff};\n\
    \        const auto ll=(a.lo&mask)*(b.lo&mask);\n        const auto lh=(a.lo&mask)*(b.lo>>32);\n\
    \        const auto hl=(a.lo>>32)*(b.lo&mask);\n        const auto mid=(ll>>32)+(lh&mask)+(hl&mask);\n\
    \        const auto carry=(a.lo>>32)*(b.lo>>32)+(lh>>32)+(hl>>32)+(mid>>32);\n\
    \        return {a.lo*b.lo,carry+a.lo*b.hi+a.hi*b.lo};\n    }\n};\n}  // namespace\
    \ even_xor_detail\n\n// XOR convolution modulo 2^bits for bits in [0,64]. bits=64\
    \ gives unsigned wrap.\ninline std::vector<std::uint64_t> xor_convolution_power_of_two(\n\
    \    std::span<const std::uint64_t> a,std::span<const std::uint64_t> b,unsigned\
    \ bits=64) {\n    using U=std::uint64_t;\n    using W=even_xor_detail::Wide;\n\
    \    static_assert(std::numeric_limits<std::size_t>::digits<=64);\n    if(bits>64\
    \ || a.size()!=b.size() || (!a.empty() && !std::has_single_bit(a.size())))\n \
    \       throw std::invalid_argument(\"invalid dyadic XOR convolution dimensions\"\
    );\n    std::vector<U> out(a.size());\n    if(a.empty() || bits==0) return out;\n\
    \    const auto shift=std::countr_zero(a.size());\n    const auto mask=bits==64?~U{0}:(U{1}<<bits)-1;\n\
    \    if(!shift) { out[0]=(a[0]*b[0])&mask; return out; }\n    if(bits+shift<=64)\
    \ {\n        std::vector<U> x(a.begin(),a.end()), y(b.begin(),b.end());\n    \
    \    walsh_hadamard(x);\n        walsh_hadamard(y);\n        for(std::size_t i=0;i<x.size();++i)\
    \ x[i]*=y[i];\n        walsh_hadamard(x);\n        for(std::size_t i=0;i<x.size();++i)\
    \ out[i]=(x[i]>>shift)&mask;\n        return out;\n    }\n    std::vector<W> x(a.size()),y(b.size());\n\
    \    for(std::size_t i=0;i<a.size();++i) { x[i].lo=a[i]&mask; y[i].lo=b[i]&mask;\
    \ }\n    walsh_hadamard(x);\n    walsh_hadamard(y);\n    for(std::size_t i=0;i<x.size();++i)\
    \ x[i]=x[i]*y[i];\n    walsh_hadamard(x);\n    for(std::size_t i=0;i<x.size();++i)\n\
    \        out[i]=((x[i].lo>>shift)|(x[i].hi<<(64-shift)))&mask;\n    return out;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/BinaryExtensionField.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html\n\
    #include <array>\n#line 6 \"daily/math/BinaryExtensionField.hpp\"\n#include <optional>\n\
    #line 8 \"daily/math/BinaryExtensionField.hpp\"\n\nnamespace eez::daily {\n\n\
    // Polynomial-basis GF(2^degree); the leading monomial of the modulus is implicit.\n\
    class BinaryExtensionField {\npublic:\n    using Word=std::uint64_t;\nprivate:\n\
    \    unsigned degree_;\n    Word lower_,mask_,top_;\n    std::array<Word,64> artin_basis_{},artin_witness_{};\n\
    \n    static Word rem(Word a,Word b) {\n        const auto db=std::bit_width(b);\n\
    \        for(auto da=std::bit_width(a);da>=db;da=std::bit_width(a))\n        \
    \    a^=b<<(da-db);\n        return a;\n    }\n    static Word gcd(Word a,Word\
    \ b) {\n        while(b) { const auto r=rem(a,b);a=b;b=r; }\n        return a;\n\
    \    }\n\n    Word modulus_remainder(Word b) const {\n        if(b==1) return\
    \ 0;\n        const auto lead=Word{1}<<(std::bit_width(b)-1);\n        Word x=1;\n\
    \        for(unsigned i=0;i<degree_;++i) {\n            x<<=1;\n            if(x&lead)\
    \ x^=b;\n        }\n        return x^rem(lower_,b);\n    }\n\n    Word times(Word\
    \ a,Word b) const {\n        Word c=0;\n        while(b) {\n            if(b&1)\
    \ c^=a;\n            b>>=1;\n            const bool reduce=(a&top_)!=0;\n    \
    \        a=(a<<1)&mask_;\n            if(reduce) a^=lower_;\n        }\n     \
    \   return c;\n    }\n\n    bool irreducible() const {\n        const Word x=degree_==1?lower_:2;\n\
    \        Word f=x;\n        for(unsigned i=1;i<=degree_;++i) {\n            f=times(f,f);\n\
    \            if(i<=degree_/2) {\n                const auto d=f^x;\n         \
    \       if(!d || gcd(d,modulus_remainder(d))!=1) return false;\n            }\n\
    \        }\n        return f==x;\n    }\n\n    void check(Word a) const {\n  \
    \      if(a&~mask_) throw std::invalid_argument(\"noncanonical binary field element\"\
    );\n    }\n\npublic:\n    BinaryExtensionField(unsigned degree,Word lower) : degree_(degree),lower_(lower)\
    \ {\n        if(!degree || degree>64) throw std::invalid_argument(\"invalid binary\
    \ field degree\");\n        mask_=degree==64?~Word{0}:(Word{1}<<degree)-1;\n \
    \       top_=Word{1}<<(degree-1);\n        if((lower&~mask_) || !irreducible())\
    \ throw std::invalid_argument(\"reducible binary field polynomial\");\n      \
    \  for(unsigned j=0;j<degree;++j) {\n            Word w=Word{1}<<j, z=times(w,w)^w;\n\
    \            while(z) {\n                const auto k=std::bit_width(z)-1;\n \
    \               if(!artin_basis_[k]) {\n                    artin_basis_[k]=z;\n\
    \                    artin_witness_[k]=w;\n                    break;\n      \
    \          }\n                z^=artin_basis_[k];\n                w^=artin_witness_[k];\n\
    \            }\n        }\n    }\n\n    unsigned degree() const { return degree_;\
    \ }\n    Word add(Word a,Word b) const { check(a);check(b);return a^b; }\n   \
    \ Word multiply(Word a,Word b) const { check(a);check(b);return times(a,b); }\n\
    \    Word power(Word a,Word e) const {\n        check(a);\n        Word r=1;\n\
    \        while(e) {\n            if(e&1) r=times(r,a);\n            e>>=1;\n \
    \           if(e) a=times(a,a);\n        }\n        return r;\n    }\n    Word\
    \ inverse(Word a) const {\n        check(a);\n        if(!a) throw std::domain_error(\"\
    zero has no field inverse\");\n        return power(a,mask_-1);\n    }\n    Word\
    \ trace(Word a) const {\n        check(a);\n        Word tr=a;\n        for(unsigned\
    \ i=1;i<degree_;++i) { a=times(a,a);tr^=a; }\n        return tr;\n    }\n    std::optional<Word>\
    \ solve_artin_schreier(Word a) const {\n        check(a);\n        Word x=0;\n\
    \        while(a) {\n            const auto j=std::bit_width(a)-1;\n         \
    \   if(!artin_basis_[j]) return std::nullopt;\n            a^=artin_basis_[j];\n\
    \            x^=artin_witness_[j];\n        }\n        return x;\n    }\n};\n\
    }  // namespace eez::daily\n#line 2 \"daily/optimization/CoinSystemCanonicality.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/CoinSystemCanonicality.hpp.html\n\
    #line 8 \"daily/optimization/CoinSystemCanonicality.hpp\"\n#include <utility>\n\
    #line 10 \"daily/optimization/CoinSystemCanonicality.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CoinGreedyCounterexample {\n    std::uint64_t amount;\n    std::vector<std::uint64_t>\
    \ greedy,better;\n};\n\n// Descending denominations ending in 1. Pearson's complete\
    \ candidate family.\ninline std::optional<CoinGreedyCounterexample> coin_greedy_counterexample(\n\
    \    std::span<const std::uint64_t> coins) {\n    using U=std::uint64_t;\n   \
    \ if(coins.empty() || coins.back()!=1 || coins.front()>(U{1}<<63))\n        throw\
    \ std::invalid_argument(\"invalid denomination range\");\n    for(std::size_t\
    \ i=1;i<coins.size();++i)\n        if(coins[i-1]<=coins[i]) throw std::invalid_argument(\"\
    denominations must strictly decrease\");\n    std::vector<U> g(coins.size()),w(coins.size());\n\
    \    const auto greedy=[&](U x,std::vector<U>& out) {\n        U count=0;\n  \
    \      for(std::size_t k=0;k<coins.size();++k) {\n            out[k]=x/coins[k];\
    \ x%=coins[k]; count+=out[k];\n        }\n        return count;\n    };\n    for(std::size_t\
    \ i=1;i<coins.size();++i) {\n        greedy(coins[i-1]-1,g);\n        U prefix_value=0,prefix_count=0;\n\
    \        for(std::size_t j=i;j<coins.size();++j) {\n            prefix_value+=g[j]*coins[j];\n\
    \            prefix_count+=g[j];\n            const auto v=prefix_value+coins[j];\n\
    \            if(greedy(v,w)>prefix_count+1) {\n                ++g[j];\n     \
    \           for(auto k=j+1;k<coins.size();++k) g[k]=0;\n                return\
    \ CoinGreedyCounterexample{v,std::move(w),std::move(g)};\n            }\n    \
    \    }\n    }\n    return std::nullopt;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/optimization/ExactCoverDLX.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/ExactCoverDLX.hpp.html\n\
    #line 9 \"daily/optimization/ExactCoverDLX.hpp\"\n\nnamespace eez::daily {\n\n\
    class ExactCoverDLX {\n    using I=std::size_t;\n    struct Link { I l,r,u,d,col,row;\
    \ };\n    std::vector<Link> link_;\n    std::vector<I> size_;\n\n    struct Search\
    \ {\n        std::vector<Link> a;\n        std::vector<I> size, path;\n\n    \
    \    void cover(I c) {\n            a[a[c].l].r=a[c].r; a[a[c].r].l=a[c].l;\n\
    \            for(I i=a[c].d;i!=c;i=a[i].d)\n                for(I j=a[i].r;j!=i;j=a[j].r)\
    \ {\n                    a[a[j].u].d=a[j].d; a[a[j].d].u=a[j].u;\n           \
    \         --size[a[j].col];\n                }\n        }\n\n        void uncover(I\
    \ c) {\n            for(I i=a[c].u;i!=c;i=a[i].u)\n                for(I j=a[i].l;j!=i;j=a[j].l)\
    \ {\n                    a[a[j].u].d=j; a[a[j].d].u=j;\n                    ++size[a[j].col];\n\
    \                }\n            a[a[c].l].r=c; a[a[c].r].l=c;\n        }\n\n \
    \       template<class Visit>\n        bool dfs(Visit& visit) {\n            if(!a[0].r)\
    \ return visit(std::span<const I>(path));\n            auto c=a[0].r;\n      \
    \      for(auto j=a[c].r;j;j=a[j].r) if(size[j]<size[c]) c=j;\n            if(!size[c])\
    \ return true;\n            cover(c);\n            for(I i=a[c].d;i!=c;i=a[i].d)\
    \ {\n                path.push_back(a[i].row);\n                for(I j=a[i].r;j!=i;j=a[j].r)\
    \ cover(a[j].col);\n                if(!dfs(visit)) return false;\n          \
    \      for(I j=a[i].l;j!=i;j=a[j].l) uncover(a[j].col);\n                path.pop_back();\n\
    \            }\n            uncover(c);\n            return true;\n        }\n\
    \    };\n\npublic:\n    // Columns [0,primary) must occur exactly once; others\
    \ at most once.\n    // Every input row must include a primary column.\n    ExactCoverDLX(I\
    \ columns,I primary,const std::vector<std::vector<I>>& rows) {\n        if(primary>columns\
    \ || columns==std::numeric_limits<I>::max())\n            throw std::invalid_argument(\"\
    invalid exact cover column count\");\n        size_.resize(columns+1);\n     \
    \   link_.reserve(columns+1);\n        for(I c=0;c<=columns;++c) {\n         \
    \   const auto l=c<=primary?(c?c-1:primary):c;\n            const auto r=c<primary?c+1:(c==primary?0:c);\n\
    \            link_.push_back({l,r,c,c,c,0});\n        }\n        std::vector<I>\
    \ prev(columns,std::numeric_limits<I>::max());\n        for(I i=0;i<rows.size();++i)\
    \ {\n            bool required=false;\n            const auto first=link_.size();\n\
    \            for(auto j:rows[i]) {\n                if(j>=columns || prev[j]==i)\
    \ throw std::invalid_argument(\"invalid exact cover row\");\n                prev[j]=i;\n\
    \                required|=j<primary;\n                const auto c=j+1,k=link_.size(),u=link_[c].u;\n\
    \                link_.push_back({k,k,u,c,c,i});\n                link_[u].d=k;\
    \ link_[c].u=k; ++size_[c];\n                if(k!=first) {\n                \
    \    const auto tail=link_[first].l;\n                    link_[tail].r=k; link_[first].l=k;\n\
    \                    link_[k].l=tail; link_[k].r=first;\n                }\n \
    \           }\n            if(!required) throw std::invalid_argument(\"exact cover\
    \ row without primary column\");\n        }\n    }\n\n    // Visit receives a\
    \ transient span of row IDs, returning false to stop enumeration.\n    template<class\
    \ Visit>\n    bool enumerate(Visit&& visit) const {\n        Search s{link_,size_,{}};\n\
    \        return s.dfs(visit);\n    }\n\n    std::optional<std::vector<I>> first_solution()\
    \ const {\n        std::optional<std::vector<I>> ans;\n        enumerate([&](std::span<const\
    \ I> ids){ ans.emplace(ids.begin(),ids.end()); return false; });\n        return\
    \ ans;\n    }\n};\n}  // namespace eez::daily\n#line 5 \"tests/daily_dyadic_field_and_cover.cpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <bitset>\n#line 11 \"tests/daily_dyadic_field_and_cover.cpp\"\
    \n#include <numeric>\n#include <random>\n#include <set>\n#line 17 \"tests/daily_dyadic_field_and_cover.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\n// Straight polynomial\
    \ long division for small independent arithmetic cases.\nU polyrem(U a,U b) {\n\
    \    for(unsigned i=62;i>0;--i) if((b>>i)!=0) {\n        for(unsigned j=63-i;j--\
    \ >0;) if((a>>(j+i))&1) a^=b<<j;\n        return a;\n    }\n    return b==1?0:a;\n\
    }\nU polytimes(U a,U b) {\n    U c=0;\n    for(unsigned i=0;i<16;++i) if((b>>i)&1)\
    \ c^=a<<i;\n    return c;\n}\nbool brute_irreducible(unsigned d,U p) {\n    for(unsigned\
    \ k=1;k<=d/2;++k)\n        for(U q=U{1}<<k;q<(U{1}<<(k+1));++q)\n            if(!polyrem(p,q))\
    \ return false;\n    return true;\n}\n\nint main() {\n    std::mt19937_64 rng(519185);\n\
    \    for(int t=0;t<500;++t) {\n        const std::size_t n=std::size_t{1}<<(rng()%8);\n\
    \        std::vector<U> a(n),b(n);\n        for(auto& x:a) x=rng();\n        for(auto&\
    \ x:b) x=rng();\n        std::vector<U> naive(n);\n        for(std::size_t i=0;i<n;++i)\
    \ for(std::size_t j=0;j<n;++j) naive[i^j]+=a[i]*b[j];\n        for(const unsigned\
    \ bits:{0,1,7,16,32,47,63,64}) {\n            auto want=naive;\n            const\
    \ auto mask=bits==64?~U{0}:(U{1}<<bits)-1;\n            for(auto& x:want) x&=mask;\n\
    \            assert(xor_convolution_power_of_two(a,b,bits)==want);\n        }\n\
    \    }\n    {\n        std::vector<U> a(1<<17,~U{0}),b(a.size(),~U{0});\n    \
    \    const auto out=xor_convolution_power_of_two(a,b);\n        assert(std::all_of(out.begin(),out.end(),[&](U\
    \ x){return x==a.size();}));\n    }\n\n    for(unsigned d=1;d<=9;++d) for(U lower=0;lower<(U{1}<<d);++lower)\
    \ {\n        const U p=(U{1}<<d)|lower;\n        const bool good=brute_irreducible(d,p);\n\
    \        bool accepted=false;\n        try {\n            const BinaryExtensionField\
    \ f(d,lower);\n            accepted=true;\n            std::vector<bool> image(U{1}<<d);\n\
    \            for(U x=0;x<image.size();++x) image[polyrem(polytimes(x,x),p)^x]=true;\n\
    \            for(U x=0;x<image.size();++x) {\n                const auto y=rng()%image.size();\n\
    \                assert(f.multiply(x,y)==polyrem(polytimes(x,y),p));\n       \
    \         if(x) assert(f.multiply(x,f.inverse(x))==1);\n                const\
    \ auto root=f.solve_artin_schreier(x);\n                assert(root.has_value()==image[x]);\n\
    \                assert(f.trace(x)==!image[x]);\n                if(root) assert((polyrem(polytimes(*root,*root),p)^*root)==x);\n\
    \            }\n        } catch(const std::invalid_argument&) {}\n        assert(accepted==good);\n\
    \    }\n    {\n        // Compare against direct carryless product followed by\
    \ polynomial long division.\n        const auto direct=[](U a,U b) {\n       \
    \     std::bitset<128> p;\n            for(unsigned i=0;i<64;++i) if((b>>i)&1)\
    \ p^=std::bitset<128>(a)<<i;\n            auto mod=std::bitset<128>(0x1b);\n \
    \           mod.set(64);\n            for(unsigned i=127;i>=64;--i) if(p[i]) p^=mod<<(i-64);\n\
    \            return p.to_ullong();\n        };\n        const BinaryExtensionField\
    \ f(64,0x1b);\n        for(int t=0;t<1500;++t) {\n            const U a=rng(),b=rng(),c=rng();\n\
    \            assert(f.multiply(a,b)==direct(a,b));\n            assert(f.multiply(a,b^c)==(f.multiply(a,b)^f.multiply(a,c)));\n\
    \            if(a) assert(f.multiply(a,f.inverse(a))==1);\n            const auto\
    \ y=f.multiply(a,a)^a;\n            const auto z=f.solve_artin_schreier(y);\n\
    \            assert(z && (*z==a || *z==(a^1)));\n        }\n    }\n\n    for(U\
    \ mask=0;mask<(U{1}<<13);++mask) {\n        std::vector<U> c;\n        for(U i=14;i>1;--i)\
    \ if((mask>>(i-2))&1) c.push_back(i);\n        c.push_back(1);\n        std::vector<U>\
    \ dp(2*c.front()+1,999);\n        dp[0]=0;\n        U first=0;\n        for(U\
    \ x=1;x<dp.size();++x) {\n            U count=0,y=x;\n            for(auto v:c)\
    \ {\n                if(v<=x) dp[x]=std::min(dp[x],dp[x-v]+1);\n             \
    \   count+=y/v;y%=v;\n            }\n            if(count>dp[x] && !first) first=x;\n\
    \        }\n        const auto ex=coin_greedy_counterexample(c);\n        assert(ex.has_value()==(first!=0));\n\
    \        if(ex) {\n            assert(std::inner_product(c.begin(),c.end(),ex->better.begin(),U{0})==ex->amount);\n\
    \            assert(std::inner_product(c.begin(),c.end(),ex->greedy.begin(),U{0})==ex->amount);\n\
    \            assert(std::accumulate(ex->better.begin(),ex->better.end(),U{0})<\n\
    \                   std::accumulate(ex->greedy.begin(),ex->greedy.end(),U{0}));\n\
    \        }\n    }\n    {\n        const std::vector<U> c{U{1}<<63,(U{1}<<63)-1,1};\n\
    \        const auto r=coin_greedy_counterexample(c);\n        assert(r && r->amount==~U{0}-1);\n\
    \    }\n\n    for(int it=0;it<2200;++it) {\n        const std::size_t cols=1+rng()%8,primary=1+rng()%cols;\n\
    \        std::vector<std::vector<std::size_t>> rows(rng()%13);\n        for(auto&\
    \ row:rows) {\n            bool p=false;\n            for(std::size_t j=0;j<cols;++j)\
    \ if(rng()%3==0) { row.push_back(j);p|=j<primary; }\n            if(!p) row.push_back(rng()%primary);\n\
    \        }\n        const ExactCoverDLX dlx(cols,primary,rows);\n        std::set<U>\
    \ got,want;\n        for(U id=0;id<(U{1}<<rows.size());++id) {\n            std::vector<unsigned>\
    \ seen(cols);\n            bool valid=true;\n            for(std::size_t r=0;r<rows.size();++r)\
    \ if((id>>r)&1)\n                for(auto c:rows[r]) if(++seen[c]>1) valid=false;\n\
    \            for(std::size_t c=0;c<primary;++c) if(!seen[c]) valid=false;\n  \
    \          if(valid) want.insert(id);\n        }\n        assert(dlx.enumerate([&](std::span<const\
    \ std::size_t> ids) {\n            U mask=0;\n            for(auto i:ids) mask|=U{1}<<i;\n\
    \            assert(got.insert(mask).second);\n            return true;\n    \
    \    }));\n        assert(got==want);\n        assert(dlx.first_solution().has_value()==!want.empty());\n\
    \        if(!want.empty()) assert(!dlx.enumerate([](auto){return false;}));\n\
    \    }\n    {\n        std::vector<std::vector<std::size_t>> squares;\n      \
    \  for(std::size_t i=0;i<8;++i)\n            for(std::size_t j=0;j<8;++j)\n  \
    \              squares.push_back({i,8+j,16+i+j,31+i+7-j});\n        const ExactCoverDLX\
    \ queens(46,16,squares);\n        unsigned count=0;\n        assert(queens.enumerate([&](std::span<const\
    \ std::size_t> ids) {\n            assert(ids.size()==8);\n            ++count;\n\
    \            return true;\n        }));\n        assert(count==92);\n    }\n \
    \   {\n        const ExactCoverDLX empty(2,0,{});\n        const auto r=empty.first_solution();\n\
    \        assert(r && r->empty());\n    }\n}\n"
  code: "#include \"../daily/convolution/EvenModXorConvolution.hpp\"\n#include \"\
    ../daily/math/BinaryExtensionField.hpp\"\n#include \"../daily/optimization/CoinSystemCanonicality.hpp\"\
    \n#include \"../daily/optimization/ExactCoverDLX.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <bitset>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <random>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    \n// Straight polynomial long division for small independent arithmetic cases.\n\
    U polyrem(U a,U b) {\n    for(unsigned i=62;i>0;--i) if((b>>i)!=0) {\n       \
    \ for(unsigned j=63-i;j-- >0;) if((a>>(j+i))&1) a^=b<<j;\n        return a;\n\
    \    }\n    return b==1?0:a;\n}\nU polytimes(U a,U b) {\n    U c=0;\n    for(unsigned\
    \ i=0;i<16;++i) if((b>>i)&1) c^=a<<i;\n    return c;\n}\nbool brute_irreducible(unsigned\
    \ d,U p) {\n    for(unsigned k=1;k<=d/2;++k)\n        for(U q=U{1}<<k;q<(U{1}<<(k+1));++q)\n\
    \            if(!polyrem(p,q)) return false;\n    return true;\n}\n\nint main()\
    \ {\n    std::mt19937_64 rng(519185);\n    for(int t=0;t<500;++t) {\n        const\
    \ std::size_t n=std::size_t{1}<<(rng()%8);\n        std::vector<U> a(n),b(n);\n\
    \        for(auto& x:a) x=rng();\n        for(auto& x:b) x=rng();\n        std::vector<U>\
    \ naive(n);\n        for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<n;++j)\
    \ naive[i^j]+=a[i]*b[j];\n        for(const unsigned bits:{0,1,7,16,32,47,63,64})\
    \ {\n            auto want=naive;\n            const auto mask=bits==64?~U{0}:(U{1}<<bits)-1;\n\
    \            for(auto& x:want) x&=mask;\n            assert(xor_convolution_power_of_two(a,b,bits)==want);\n\
    \        }\n    }\n    {\n        std::vector<U> a(1<<17,~U{0}),b(a.size(),~U{0});\n\
    \        const auto out=xor_convolution_power_of_two(a,b);\n        assert(std::all_of(out.begin(),out.end(),[&](U\
    \ x){return x==a.size();}));\n    }\n\n    for(unsigned d=1;d<=9;++d) for(U lower=0;lower<(U{1}<<d);++lower)\
    \ {\n        const U p=(U{1}<<d)|lower;\n        const bool good=brute_irreducible(d,p);\n\
    \        bool accepted=false;\n        try {\n            const BinaryExtensionField\
    \ f(d,lower);\n            accepted=true;\n            std::vector<bool> image(U{1}<<d);\n\
    \            for(U x=0;x<image.size();++x) image[polyrem(polytimes(x,x),p)^x]=true;\n\
    \            for(U x=0;x<image.size();++x) {\n                const auto y=rng()%image.size();\n\
    \                assert(f.multiply(x,y)==polyrem(polytimes(x,y),p));\n       \
    \         if(x) assert(f.multiply(x,f.inverse(x))==1);\n                const\
    \ auto root=f.solve_artin_schreier(x);\n                assert(root.has_value()==image[x]);\n\
    \                assert(f.trace(x)==!image[x]);\n                if(root) assert((polyrem(polytimes(*root,*root),p)^*root)==x);\n\
    \            }\n        } catch(const std::invalid_argument&) {}\n        assert(accepted==good);\n\
    \    }\n    {\n        // Compare against direct carryless product followed by\
    \ polynomial long division.\n        const auto direct=[](U a,U b) {\n       \
    \     std::bitset<128> p;\n            for(unsigned i=0;i<64;++i) if((b>>i)&1)\
    \ p^=std::bitset<128>(a)<<i;\n            auto mod=std::bitset<128>(0x1b);\n \
    \           mod.set(64);\n            for(unsigned i=127;i>=64;--i) if(p[i]) p^=mod<<(i-64);\n\
    \            return p.to_ullong();\n        };\n        const BinaryExtensionField\
    \ f(64,0x1b);\n        for(int t=0;t<1500;++t) {\n            const U a=rng(),b=rng(),c=rng();\n\
    \            assert(f.multiply(a,b)==direct(a,b));\n            assert(f.multiply(a,b^c)==(f.multiply(a,b)^f.multiply(a,c)));\n\
    \            if(a) assert(f.multiply(a,f.inverse(a))==1);\n            const auto\
    \ y=f.multiply(a,a)^a;\n            const auto z=f.solve_artin_schreier(y);\n\
    \            assert(z && (*z==a || *z==(a^1)));\n        }\n    }\n\n    for(U\
    \ mask=0;mask<(U{1}<<13);++mask) {\n        std::vector<U> c;\n        for(U i=14;i>1;--i)\
    \ if((mask>>(i-2))&1) c.push_back(i);\n        c.push_back(1);\n        std::vector<U>\
    \ dp(2*c.front()+1,999);\n        dp[0]=0;\n        U first=0;\n        for(U\
    \ x=1;x<dp.size();++x) {\n            U count=0,y=x;\n            for(auto v:c)\
    \ {\n                if(v<=x) dp[x]=std::min(dp[x],dp[x-v]+1);\n             \
    \   count+=y/v;y%=v;\n            }\n            if(count>dp[x] && !first) first=x;\n\
    \        }\n        const auto ex=coin_greedy_counterexample(c);\n        assert(ex.has_value()==(first!=0));\n\
    \        if(ex) {\n            assert(std::inner_product(c.begin(),c.end(),ex->better.begin(),U{0})==ex->amount);\n\
    \            assert(std::inner_product(c.begin(),c.end(),ex->greedy.begin(),U{0})==ex->amount);\n\
    \            assert(std::accumulate(ex->better.begin(),ex->better.end(),U{0})<\n\
    \                   std::accumulate(ex->greedy.begin(),ex->greedy.end(),U{0}));\n\
    \        }\n    }\n    {\n        const std::vector<U> c{U{1}<<63,(U{1}<<63)-1,1};\n\
    \        const auto r=coin_greedy_counterexample(c);\n        assert(r && r->amount==~U{0}-1);\n\
    \    }\n\n    for(int it=0;it<2200;++it) {\n        const std::size_t cols=1+rng()%8,primary=1+rng()%cols;\n\
    \        std::vector<std::vector<std::size_t>> rows(rng()%13);\n        for(auto&\
    \ row:rows) {\n            bool p=false;\n            for(std::size_t j=0;j<cols;++j)\
    \ if(rng()%3==0) { row.push_back(j);p|=j<primary; }\n            if(!p) row.push_back(rng()%primary);\n\
    \        }\n        const ExactCoverDLX dlx(cols,primary,rows);\n        std::set<U>\
    \ got,want;\n        for(U id=0;id<(U{1}<<rows.size());++id) {\n            std::vector<unsigned>\
    \ seen(cols);\n            bool valid=true;\n            for(std::size_t r=0;r<rows.size();++r)\
    \ if((id>>r)&1)\n                for(auto c:rows[r]) if(++seen[c]>1) valid=false;\n\
    \            for(std::size_t c=0;c<primary;++c) if(!seen[c]) valid=false;\n  \
    \          if(valid) want.insert(id);\n        }\n        assert(dlx.enumerate([&](std::span<const\
    \ std::size_t> ids) {\n            U mask=0;\n            for(auto i:ids) mask|=U{1}<<i;\n\
    \            assert(got.insert(mask).second);\n            return true;\n    \
    \    }));\n        assert(got==want);\n        assert(dlx.first_solution().has_value()==!want.empty());\n\
    \        if(!want.empty()) assert(!dlx.enumerate([](auto){return false;}));\n\
    \    }\n    {\n        std::vector<std::vector<std::size_t>> squares;\n      \
    \  for(std::size_t i=0;i<8;++i)\n            for(std::size_t j=0;j<8;++j)\n  \
    \              squares.push_back({i,8+j,16+i+j,31+i+7-j});\n        const ExactCoverDLX\
    \ queens(46,16,squares);\n        unsigned count=0;\n        assert(queens.enumerate([&](std::span<const\
    \ std::size_t> ids) {\n            assert(ids.size()==8);\n            ++count;\n\
    \            return true;\n        }));\n        assert(count==92);\n    }\n \
    \   {\n        const ExactCoverDLX empty(2,0,{});\n        const auto r=empty.first_solution();\n\
    \        assert(r && r->empty());\n    }\n}\n"
  dependsOn:
  - daily/convolution/EvenModXorConvolution.hpp
  - daily/convolution/WalshHadamard.hpp
  - daily/math/BinaryExtensionField.hpp
  - daily/optimization/CoinSystemCanonicality.hpp
  - daily/optimization/ExactCoverDLX.hpp
  isVerificationFile: false
  path: tests/daily_dyadic_field_and_cover.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dyadic_field_and_cover.cpp
layout: document
redirect_from:
- /library/tests/daily_dyadic_field_and_cover.cpp
- /library/tests/daily_dyadic_field_and_cover.cpp.html
title: tests/daily_dyadic_field_and_cover.cpp
---
