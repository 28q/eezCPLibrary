---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: fast/convolution/BoundedMonotoneMinPlus.hpp
    title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_one_width.cpp
    title: tests/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneOneWidth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneOneWidth.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneOneWidth.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneOneWidth.hpp.html\n\
    \n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 7 \"fast/convolution/detail/BoundedMonotoneOneWidth.hpp\"\
    \n#include <cassert>\n#line 10 \"fast/convolution/detail/BoundedMonotoneOneWidth.hpp\"\
    \n\nnamespace eez::fast::bounded_monotone_min_plus_detail::one_width {\n\nusing\
    \ U64=std::uint64_t;\n\nstruct Work {\n    U64 direct=0, packed=0;\n    U64 direct_stripes=0,packed_stripes=0,visited_stripes=0;\n\
    };\nenum class Strategy { adaptive, direct, packed };\n\n// Integer residual convolution;\
    \ input maxima sums must fit T. A later\n// integration stage chooses the common\
    \ affine profile; this internal helper\n// requires the bounded-width operand\
    \ to have finite entries everywhere.\ntemplate<class T>\nstd::vector<T> product(const\
    \ std::vector<T>& x,const std::vector<T>& y,\n                       Work* stat=nullptr,Strategy\
    \ strategy=Strategy::adaptive,\n                       U64 max_width=96,U64 cap_direct=96'000'000,U64\
    \ cap_packed=128'000'000){\n    if(x.empty()||y.empty())return {};\n    auto [xl,xh]=std::minmax_element(x.begin(),x.end());\n\
    \    auto [yl,yh]=std::minmax_element(y.begin(),y.end());\n    T wx=*xh-*xl,wy=*yh-*yl;\n\
    \    if(wy<wx||(wy==wx&&y.size()<x.size()))\n        return product(y,x,stat,strategy,max_width,cap_direct,cap_packed);\n\
    \    if(wx>max_width||wx>8192)return {};\n    const int n=int(x.size()),m=int(y.size()),len=n+(m-1);\n\
    \    if(wx==0){\n        std::vector<T> out(len);\n        std::vector<int> queue(m);\n\
    \        int head=0,tail=0;\n        for(int k=0;k<len;++k){\n            if(k<m){\n\
    \                while(head<tail&&y[queue[tail-1]]>=y[k])--tail;\n           \
    \     queue[tail++]=k;\n            }\n            if(queue[head]<=k-n)++head;\n\
    \            assert(head<tail);\n            out[k]=T(x[0]+y[queue[head]]);\n\
    \        }\n        return out;\n    }\n\n    namespace ntt=eez::daily::ntt998;\n\
    \    const T width=wx;\n    std::vector<T> out(len,~T(0));\n    std::vector<int>\
    \ eligible;\n    Work measured;\n    struct Level {\n        int from=0,to=0;\n\
    \        T id{},hi{},lo{};\n    };\n    const auto process=[&](int chunk,int blen,int\
    \ d){\n        const int count=d?blen-1:n;\n        if(!count)return true;\n \
    \       const auto a=[&](int i){return x[d?n-1-i:i];};\n        const auto b=[&](int\
    \ j){return y[d?chunk+blen-1-j:chunk+j];};\n        const auto write=[&](int k,T\
    \ z){\n            const int p=d?chunk+n+(blen-2-k):chunk+k;\n            out[p]=std::min(out[p],z);\n\
    \        };\n        Level prev;\n        T origin=b(0),min_pref=origin;\n   \
    \     Level cur{0,0,T(0),origin,origin};\n        const auto stripe=[&](const\
    \ Level& level){\n            ++measured.visited_stripes;\n            const int\
    \ s=(prev.to==level.from&&prev.to&&level.id-prev.id==1)?prev.from:level.from;\n\
    \            const int bend=std::min(blen,level.to);\n            assert(0<=s&&s<bend&&0<level.to-s&&level.to-s<=n);\n\
    \            const T low_allowed=level.lo,hi_allowed=T(level.hi+width);\n    \
    \        eligible.clear();\n            T vlo=~T(0),vhi=0;\n            U64 brute_work=0;\n\
    \            for(int j=s;j<bend;++j){\n                const T v=b(j);\n     \
    \           if(low_allowed<=v&&v<=hi_allowed){\n                    eligible.push_back(j);\n\
    \                    vlo=std::min(vlo,v);vhi=std::max(vhi,v);\n              \
    \      brute_work+=U64(level.to-std::max(level.from,j));\n                }\n\
    \            }\n            assert(!eligible.empty());\n            const int\
    \ first=eligible.front(),last=eligible.back();\n            // No contributing\
    \ pair in this output interval uses an A index\n            // outside [first_a,last_a).\
    \ This also avoids retaining four\n            // whole prefix-min/max arrays\
    \ for the forward/reverse passes.\n            const int first_a=std::max(0,level.from-last),last_a=level.to-first;\n\
    \            assert(first_a<last_a&&last_a<=level.to-s);\n            T alo=a(first_a),ahi=alo;\n\
    \            for(int i=first_a+1;i<last_a;++i){\n                const T z=a(i);\n\
    \                alo=std::min(alo,z);ahi=std::max(ahi,z);\n            }\n   \
    \         const U64 aw=U64(ahi-alo),bw=U64(vhi-vlo),stride=aw+bw+1;\n        \
    \    const U64 la=U64(last_a-first_a-1)*stride+aw+1,lb=U64(last-first)*stride+bw+1;\n\
    \            const U64 pack=la+lb-1;\n            const U64 pad=pack<=ntt::max_size?std::bit_ceil(pack):0;\n\
    \            const U64 pack_work=pad?pad*std::max(1,int(std::bit_width(pad))-1):0;\n\
    \            const bool direct_ok=brute_work<=cap_direct-measured.direct;\n  \
    \          const bool packed_ok=pack_work&&pack_work<=cap_packed-measured.packed;\n\
    \            const bool use_direct=strategy==Strategy::direct ||\n           \
    \     (strategy==Strategy::adaptive&&direct_ok&&(!packed_ok||brute_work<=3*pack_work));\n\
    \            if(use_direct){\n                if(!direct_ok)return false;\n  \
    \              measured.direct+=brute_work;++measured.direct_stripes;\n      \
    \          for(int j:eligible){\n                    const T z=b(j);\n       \
    \             for(int k=std::max(level.from,j);k<level.to;++k)write(k,T(z+a(k-j)));\n\
    \                }\n            }else{\n                if(!packed_ok)return false;\n\
    \                measured.packed+=pack_work;++measured.packed_stripes;\n     \
    \           std::vector<ntt::mint> aa(la),bb(lb);\n                for(int i=first_a;i<last_a;++i)aa[U64(i-first_a)*stride+U64(a(i)-alo)]=1;\n\
    \                for(int j:eligible)bb[U64(j-first)*stride+U64(b(j)-vlo)]=1;\n\
    \                const auto v=ntt::convolution(aa,bb);\n                for(int\
    \ k=level.from;k<level.to;++k){\n                    const U64 p=U64(k-first-first_a)*stride;\n\
    \                    if(p>=v.size())return false;\n                    U64 off=0,lim=std::min<U64>(stride,v.size()-p);\n\
    \                    while(off<lim&&!v[p+off].val())++off;\n                 \
    \   if(off==lim)return false; // Refuse an inconsistent stripe rather than using\
    \ a candidate.\n                    write(k,T(alo+vlo+T(off)));\n            \
    \    }\n            }\n            return true;\n        };\n        for(int k=1;k<count;++k){\n\
    \            if(k<blen)min_pref=std::min(min_pref,b(k));\n            const T\
    \ id=(origin-min_pref)/width;\n            if(id!=cur.id){\n                cur.to=k;\n\
    \                if(!stripe(cur))return false;\n                prev=cur;cur={k,0,id,min_pref,min_pref};\n\
    \            }else cur.lo=min_pref;\n        }\n        cur.to=count;\n      \
    \  return stripe(cur);\n    };\n    for(int start=0;start<m;){\n        const\
    \ int blen=std::min(n,m-start);\n        if(!process(start,blen,0)||!process(start,blen,1)){\n\
    \            if(stat)*stat=measured;\n            return {};\n        }\n    \
    \    start+=blen;\n    }\n    if(stat)*stat=measured;\n    return out;\n}\n\n\
    } // namespace eez::fast::bounded_monotone_min_plus_detail::one_width\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneOneWidth.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneOneWidth.hpp.html\n\
    \n#include \"../../../daily/convolution/ntt998.hpp\"\n#include <algorithm>\n#include\
    \ <bit>\n#include <cassert>\n#include <cstdint>\n#include <vector>\n\nnamespace\
    \ eez::fast::bounded_monotone_min_plus_detail::one_width {\n\nusing U64=std::uint64_t;\n\
    \nstruct Work {\n    U64 direct=0, packed=0;\n    U64 direct_stripes=0,packed_stripes=0,visited_stripes=0;\n\
    };\nenum class Strategy { adaptive, direct, packed };\n\n// Integer residual convolution;\
    \ input maxima sums must fit T. A later\n// integration stage chooses the common\
    \ affine profile; this internal helper\n// requires the bounded-width operand\
    \ to have finite entries everywhere.\ntemplate<class T>\nstd::vector<T> product(const\
    \ std::vector<T>& x,const std::vector<T>& y,\n                       Work* stat=nullptr,Strategy\
    \ strategy=Strategy::adaptive,\n                       U64 max_width=96,U64 cap_direct=96'000'000,U64\
    \ cap_packed=128'000'000){\n    if(x.empty()||y.empty())return {};\n    auto [xl,xh]=std::minmax_element(x.begin(),x.end());\n\
    \    auto [yl,yh]=std::minmax_element(y.begin(),y.end());\n    T wx=*xh-*xl,wy=*yh-*yl;\n\
    \    if(wy<wx||(wy==wx&&y.size()<x.size()))\n        return product(y,x,stat,strategy,max_width,cap_direct,cap_packed);\n\
    \    if(wx>max_width||wx>8192)return {};\n    const int n=int(x.size()),m=int(y.size()),len=n+(m-1);\n\
    \    if(wx==0){\n        std::vector<T> out(len);\n        std::vector<int> queue(m);\n\
    \        int head=0,tail=0;\n        for(int k=0;k<len;++k){\n            if(k<m){\n\
    \                while(head<tail&&y[queue[tail-1]]>=y[k])--tail;\n           \
    \     queue[tail++]=k;\n            }\n            if(queue[head]<=k-n)++head;\n\
    \            assert(head<tail);\n            out[k]=T(x[0]+y[queue[head]]);\n\
    \        }\n        return out;\n    }\n\n    namespace ntt=eez::daily::ntt998;\n\
    \    const T width=wx;\n    std::vector<T> out(len,~T(0));\n    std::vector<int>\
    \ eligible;\n    Work measured;\n    struct Level {\n        int from=0,to=0;\n\
    \        T id{},hi{},lo{};\n    };\n    const auto process=[&](int chunk,int blen,int\
    \ d){\n        const int count=d?blen-1:n;\n        if(!count)return true;\n \
    \       const auto a=[&](int i){return x[d?n-1-i:i];};\n        const auto b=[&](int\
    \ j){return y[d?chunk+blen-1-j:chunk+j];};\n        const auto write=[&](int k,T\
    \ z){\n            const int p=d?chunk+n+(blen-2-k):chunk+k;\n            out[p]=std::min(out[p],z);\n\
    \        };\n        Level prev;\n        T origin=b(0),min_pref=origin;\n   \
    \     Level cur{0,0,T(0),origin,origin};\n        const auto stripe=[&](const\
    \ Level& level){\n            ++measured.visited_stripes;\n            const int\
    \ s=(prev.to==level.from&&prev.to&&level.id-prev.id==1)?prev.from:level.from;\n\
    \            const int bend=std::min(blen,level.to);\n            assert(0<=s&&s<bend&&0<level.to-s&&level.to-s<=n);\n\
    \            const T low_allowed=level.lo,hi_allowed=T(level.hi+width);\n    \
    \        eligible.clear();\n            T vlo=~T(0),vhi=0;\n            U64 brute_work=0;\n\
    \            for(int j=s;j<bend;++j){\n                const T v=b(j);\n     \
    \           if(low_allowed<=v&&v<=hi_allowed){\n                    eligible.push_back(j);\n\
    \                    vlo=std::min(vlo,v);vhi=std::max(vhi,v);\n              \
    \      brute_work+=U64(level.to-std::max(level.from,j));\n                }\n\
    \            }\n            assert(!eligible.empty());\n            const int\
    \ first=eligible.front(),last=eligible.back();\n            // No contributing\
    \ pair in this output interval uses an A index\n            // outside [first_a,last_a).\
    \ This also avoids retaining four\n            // whole prefix-min/max arrays\
    \ for the forward/reverse passes.\n            const int first_a=std::max(0,level.from-last),last_a=level.to-first;\n\
    \            assert(first_a<last_a&&last_a<=level.to-s);\n            T alo=a(first_a),ahi=alo;\n\
    \            for(int i=first_a+1;i<last_a;++i){\n                const T z=a(i);\n\
    \                alo=std::min(alo,z);ahi=std::max(ahi,z);\n            }\n   \
    \         const U64 aw=U64(ahi-alo),bw=U64(vhi-vlo),stride=aw+bw+1;\n        \
    \    const U64 la=U64(last_a-first_a-1)*stride+aw+1,lb=U64(last-first)*stride+bw+1;\n\
    \            const U64 pack=la+lb-1;\n            const U64 pad=pack<=ntt::max_size?std::bit_ceil(pack):0;\n\
    \            const U64 pack_work=pad?pad*std::max(1,int(std::bit_width(pad))-1):0;\n\
    \            const bool direct_ok=brute_work<=cap_direct-measured.direct;\n  \
    \          const bool packed_ok=pack_work&&pack_work<=cap_packed-measured.packed;\n\
    \            const bool use_direct=strategy==Strategy::direct ||\n           \
    \     (strategy==Strategy::adaptive&&direct_ok&&(!packed_ok||brute_work<=3*pack_work));\n\
    \            if(use_direct){\n                if(!direct_ok)return false;\n  \
    \              measured.direct+=brute_work;++measured.direct_stripes;\n      \
    \          for(int j:eligible){\n                    const T z=b(j);\n       \
    \             for(int k=std::max(level.from,j);k<level.to;++k)write(k,T(z+a(k-j)));\n\
    \                }\n            }else{\n                if(!packed_ok)return false;\n\
    \                measured.packed+=pack_work;++measured.packed_stripes;\n     \
    \           std::vector<ntt::mint> aa(la),bb(lb);\n                for(int i=first_a;i<last_a;++i)aa[U64(i-first_a)*stride+U64(a(i)-alo)]=1;\n\
    \                for(int j:eligible)bb[U64(j-first)*stride+U64(b(j)-vlo)]=1;\n\
    \                const auto v=ntt::convolution(aa,bb);\n                for(int\
    \ k=level.from;k<level.to;++k){\n                    const U64 p=U64(k-first-first_a)*stride;\n\
    \                    if(p>=v.size())return false;\n                    U64 off=0,lim=std::min<U64>(stride,v.size()-p);\n\
    \                    while(off<lim&&!v[p+off].val())++off;\n                 \
    \   if(off==lim)return false; // Refuse an inconsistent stripe rather than using\
    \ a candidate.\n                    write(k,T(alo+vlo+T(off)));\n            \
    \    }\n            }\n            return true;\n        };\n        for(int k=1;k<count;++k){\n\
    \            if(k<blen)min_pref=std::min(min_pref,b(k));\n            const T\
    \ id=(origin-min_pref)/width;\n            if(id!=cur.id){\n                cur.to=k;\n\
    \                if(!stripe(cur))return false;\n                prev=cur;cur={k,0,id,min_pref,min_pref};\n\
    \            }else cur.lo=min_pref;\n        }\n        cur.to=count;\n      \
    \  return stripe(cur);\n    };\n    for(int start=0;start<m;){\n        const\
    \ int blen=std::min(n,m-start);\n        if(!process(start,blen,0)||!process(start,blen,1)){\n\
    \            if(stat)*stat=measured;\n            return {};\n        }\n    \
    \    start+=blen;\n    }\n    if(stat)*stat=measured;\n    return out;\n}\n\n\
    } // namespace eez::fast::bounded_monotone_min_plus_detail::one_width\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneOneWidth.hpp
  requiredBy:
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  - benchmarks/bounded_monotone_periods.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_one_width.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_packed_search.cpp
  timestamp: '2026-12-23 03:44:35+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneOneWidth.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneOneWidth.hpp
- /library/fast/convolution/detail/BoundedMonotoneOneWidth.hpp.html
title: fast/convolution/detail/BoundedMonotoneOneWidth.hpp
---
