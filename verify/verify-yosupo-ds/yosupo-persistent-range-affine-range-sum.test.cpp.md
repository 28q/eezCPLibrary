---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/PersistentRangeFold.hpp
    title: "\u533A\u9593\u4F5C\u7528\u30FB\u5C65\u6B74\u9593\u30B3\u30D4\u30FC\u30FB\
      \u9806\u5E8F\u4ED8\u304D\u96C6\u7D04 (PersistentRangeFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/persistent_range_affine_range_sum
    links:
    - https://judge.yosupo.jp/problem/persistent_range_affine_range_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/persistent_range_affine_range_sum\"\
    \n#line 2 \"daily/data-structure/PersistentRangeFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeFold.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Fixed-size persistent lazy segment tree. Apply(action,value,length)\
    \ acts\n// on an aggregate; Compose(newer,older) represents newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass PersistentRangeFold\
    \ {\npublic:\n    using Version=std::size_t;\n\nprivate:\n    using Tag=std::optional<Action>;\n\
    \    struct Node { T value; Tag tag; int left,right; };\n    int n;\n    T id;\n\
    \    [[no_unique_address]] Combine combine;\n    [[no_unique_address]] Map map;\n\
    \    [[no_unique_address]] Compose compose;\n    std::vector<Node> arena;\n  \
    \  std::vector<int> roots;\n\n    static int checked_size(std::size_t size) {\n\
    \        if(size>std::size_t(std::numeric_limits<int>::max()/2))\n           \
    \ throw std::length_error(\"persistent range too large\");\n        return int(size);\n\
    \    }\n    int save(Node node) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"persistent node index overflow\");\n  \
    \      int i=int(arena.size());\n        arena.push_back(std::move(node));\n \
    \       return i;\n    }\n    Version version(int root) {\n        roots.push_back(root);\n\
    \        return roots.size()-1;\n    }\n    void check_range(int l,int r) const\
    \ {\n        if(l<0 || l>r || r>n) throw std::out_of_range(\"invalid persistent\
    \ range\");\n    }\n    Tag joined(const Tag& newer,const Tag& older) const {\n\
    \        if(newer && older) return compose(*newer,*older);\n        return newer?newer:older;\n\
    \    }\n    int pull(int a,int b) {\n        return save({combine(arena[a].value,arena[b].value),std::nullopt,a,b});\n\
    \    }\n    int build(std::span<const T> initial,int l,int r) {\n        if(r-l==1)\
    \ return save({initial[l],std::nullopt,-1,-1});\n        int m=l+(r-l)/2;\n  \
    \      int a=build(initial,l,m),b=build(initial,m,r);\n        return pull(a,b);\n\
    \    }\n    // A stored aggregate includes its own tag, but not the external carry.\n\
    \    int materialize(int i,int len,const Tag& carry) {\n        if(!carry) return\
    \ i;\n        Node x=arena[i];\n        x.value=map(*carry,x.value,len);\n   \
    \     if(len>1) x.tag=joined(carry,x.tag);\n        return save(std::move(x));\n\
    \    }\n    int update(int i,int l,int r,int ql,int qr,const Tag& action,const\
    \ Tag& carry) {\n        if(qr<=l || r<=ql) return materialize(i,r-l,carry);\n\
    \        if(ql<=l && r<=qr) return materialize(i,r-l,joined(action,carry));\n\
    \        const auto c=joined(carry,arena[i].tag);\n        const int a=arena[i].left,b=arena[i].right,m=l+(r-l)/2;\n\
    \        int x=update(a,l,m,ql,qr,action,c),y=update(b,m,r,ql,qr,action,c);\n\
    \        return pull(x,y);\n    }\n    int copy_range(int dst,int src,int l,int\
    \ r,int ql,int qr,const Tag& to,const Tag& from) {\n        if(qr<=l || r<=ql)\
    \ return materialize(dst,r-l,to);\n        if(ql<=l && r<=qr) return materialize(src,r-l,from);\n\
    \        const auto dc=joined(to,arena[dst].tag),sc=joined(from,arena[src].tag);\n\
    \        const int dl=arena[dst].left,dr=arena[dst].right;\n        const int\
    \ sl=arena[src].left,sr=arena[src].right,m=l+(r-l)/2;\n        int x=copy_range(dl,sl,l,m,ql,qr,dc,sc);\n\
    \        int y=copy_range(dr,sr,m,r,ql,qr,dc,sc);\n        return pull(x,y);\n\
    \    }\n    T read(int i,int l,int r,int ql,int qr,const Tag& carry) const {\n\
    \        if(qr<=l || r<=ql) return id;\n        const Node& x=arena[i]; // read\
    \ never grows the arena\n        if(ql<=l && r<=qr) return carry?map(*carry,x.value,r-l):x.value;\n\
    \        const auto c=joined(carry,x.tag);\n        int m=l+(r-l)/2;\n       \
    \ return combine(read(x.left,l,m,ql,qr,c),read(x.right,m,r,ql,qr,c));\n    }\n\
    \npublic:\n    PersistentRangeFold(std::span<const T> initial,T identity,\n  \
    \                      Combine combine_op,Map mapping,Compose composition)\n \
    \       : n(checked_size(initial.size())),id(std::move(identity)),\n         \
    \ combine(std::move(combine_op)),map(std::move(mapping)),compose(std::move(composition))\
    \ {\n        if(n) arena.reserve(2*std::size_t(n)-1);\n        roots.push_back(n?build(initial,0,n):-1);\n\
    \    }\n    static constexpr Version initial_version() { return 0; }\n    int\
    \ size() const { return n; }\n    std::size_t storage_nodes() const { return arena.size();\
    \ }\n\n    Version apply(Version base,int l,int r,const Action& action) {\n  \
    \      check_range(l,r);\n        const int v=roots.at(base);\n        return\
    \ version(l==r?v:update(v,0,n,l,r,Tag(action),std::nullopt));\n    }\n    Version\
    \ splice(Version dst,Version src,int l,int r) {\n        check_range(l,r);\n \
    \       const int d=roots.at(dst),s=roots.at(src);\n        return version(l==r\
    \ || d==s?d:copy_range(d,s,0,n,l,r,std::nullopt,std::nullopt));\n    }\n    T\
    \ fold(Version v,int l,int r) const {\n        check_range(l,r);\n        const\
    \ int root=roots.at(v);\n        return l==r?id:read(root,0,n,l,r,std::nullopt);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <concepts>\n#line 7 \"daily/convolution/ntt998.hpp\"\
    \n#include <cstdint>\n#line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998\
    \ {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp\"\
    \n\n#include <iostream>\n\nusing Mint=eez::daily::ntt998::mint;\nstruct Affine\
    \ { Mint scale,offset; };\nstatic Mint sum(Mint a,Mint b) { return a+b; }\nstatic\
    \ Mint map(Affine a,Mint x,int len) { return a.scale*x+a.offset*Mint(len); }\n\
    static Affine compose(Affine a,Affine b) {\n    return {a.scale*b.scale,a.scale*b.offset+a.offset};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<Mint> initial(n);\n\
    \    for(auto& x:initial) {\n        int a;\n        std::cin>>a;\n        x=Mint(a);\n\
    \    }\n    eez::daily::PersistentRangeFold<Mint,Affine,decltype(&sum),decltype(&map),decltype(&compose)>\n\
    \        tree(initial,Mint{},sum,map,compose);\n    std::vector<std::size_t> versions(q+1);\n\
    \    for(int i=1;i<=q;++i) {\n        int type,k,l,r;\n        std::cin>>type>>k;\n\
    \        if(type==0) {\n            int b,c;\n            std::cin>>l>>r>>b>>c;\n\
    \            versions[i]=tree.apply(versions[k+1],l,r,{Mint(b),Mint(c)});\n  \
    \      } else if(type==1) {\n            int s;\n            std::cin>>s>>l>>r;\n\
    \            versions[i]=tree.splice(versions[k+1],versions[s+1],l,r);\n     \
    \   } else {\n            std::cin>>l>>r;\n            std::cout<<tree.fold(versions[k+1],l,r).val()<<'\\\
    n';\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/persistent_range_affine_range_sum\"\
    \n#include \"../../daily/data-structure/PersistentRangeFold.hpp\"\n#include \"\
    ../../daily/convolution/ntt998.hpp\"\n\n#include <iostream>\n\nusing Mint=eez::daily::ntt998::mint;\n\
    struct Affine { Mint scale,offset; };\nstatic Mint sum(Mint a,Mint b) { return\
    \ a+b; }\nstatic Mint map(Affine a,Mint x,int len) { return a.scale*x+a.offset*Mint(len);\
    \ }\nstatic Affine compose(Affine a,Affine b) {\n    return {a.scale*b.scale,a.scale*b.offset+a.offset};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<Mint> initial(n);\n\
    \    for(auto& x:initial) {\n        int a;\n        std::cin>>a;\n        x=Mint(a);\n\
    \    }\n    eez::daily::PersistentRangeFold<Mint,Affine,decltype(&sum),decltype(&map),decltype(&compose)>\n\
    \        tree(initial,Mint{},sum,map,compose);\n    std::vector<std::size_t> versions(q+1);\n\
    \    for(int i=1;i<=q;++i) {\n        int type,k,l,r;\n        std::cin>>type>>k;\n\
    \        if(type==0) {\n            int b,c;\n            std::cin>>l>>r>>b>>c;\n\
    \            versions[i]=tree.apply(versions[k+1],l,r,{Mint(b),Mint(c)});\n  \
    \      } else if(type==1) {\n            int s;\n            std::cin>>s>>l>>r;\n\
    \            versions[i]=tree.splice(versions[k+1],versions[s+1],l,r);\n     \
    \   } else {\n            std::cin>>l>>r;\n            std::cout<<tree.fold(versions[k+1],l,r).val()<<'\\\
    n';\n        }\n    }\n}\n"
  dependsOn:
  - daily/data-structure/PersistentRangeFold.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
---
