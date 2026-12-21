---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DynamicSequenceFold.hpp
    title: "\u9577\u3055\u304C\u5909\u308F\u308B\u5217\u306E\u533A\u9593\u96C6\u7D04\
      \u30FB\u4F5C\u7528\u30FB\u53CD\u8EE2 (DynamicSequenceFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum
    links:
    - https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum\"\
    \n#line 2 \"daily/data-structure/DynamicSequenceFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Implicit treap with ordered aggregates. Map(action,aggregate,length)\n\
    // distributes over concatenation; Compose(newer,older) is newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass DynamicSequenceFold\
    \ {\n    struct Node {\n        T value,forward,backward;\n        std::optional<Action>\
    \ lazy;\n        std::uint64_t priority;\n        int left=0,right=0,size=1;\n\
    \        bool flip=false;\n    };\n    T id;\n    [[no_unique_address]] Combine\
    \ combine;\n    [[no_unique_address]] Map map;\n    [[no_unique_address]] Compose\
    \ compose;\n    std::uint64_t state;\n    std::vector<Node> arena;\n    std::vector<int>\
    \ free;\n    int root=0;\n\n    std::uint64_t priority() {\n        std::uint64_t\
    \ x=(state+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    int make_node(const T& value) {\n        Node x{value,value,value,std::nullopt,priority()};\n\
    \        if(!free.empty()) {\n            const int i=free.back();\n         \
    \   free.pop_back();\n            arena[i]=std::move(x);\n            return i;\n\
    \        }\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sequence treap indices exhausted\");\n\
    \        int i=int(arena.size());\n        arena.push_back(std::move(x));\n  \
    \      return i;\n    }\n    void pull(int i) {\n        auto& x=arena[i];\n \
    \       const auto& a=arena[x.left];\n        const auto& b=arena[x.right];\n\
    \        x.size=1+a.size+b.size;\n        x.forward=combine(combine(a.forward,x.value),b.forward);\n\
    \        x.backward=combine(combine(b.backward,x.value),a.backward);\n    }\n\
    \    void flip(int i) {\n        if(!i) return;\n        auto& x=arena[i];\n \
    \       std::swap(x.left,x.right);\n        std::swap(x.forward,x.backward);\n\
    \        x.flip=!x.flip;\n    }\n    void mark(int i,const Action& a) {\n    \
    \    if(!i) return;\n        auto& x=arena[i];\n        x.value=map(a,x.value,1);\n\
    \        x.forward=map(a,x.forward,x.size);\n        x.backward=map(a,x.backward,x.size);\n\
    \        if(x.left || x.right) {\n            if(x.lazy) x.lazy=compose(a,*x.lazy);\n\
    \            else x.lazy=a;\n        }\n    }\n    void push(int i) {\n      \
    \  auto& x=arena[i];\n        if(x.flip) {\n            flip(x.left); flip(x.right);\n\
    \            x.flip=false;\n        }\n        if(x.lazy) {\n            mark(x.left,*x.lazy);\
    \ mark(x.right,*x.lazy);\n            x.lazy.reset();\n        }\n    }\n    std::pair<int,int>\
    \ split(int i,int k) {\n        if(k==0) return {0,i};\n        if(k==arena[i].size)\
    \ return {i,0};\n        push(i);\n        auto& x=arena[i];\n        const int\
    \ l=arena[x.left].size;\n        if(k<=l) {\n            auto [a,b]=split(x.left,k);\n\
    \            x.left=b; pull(i);\n            return {a,i};\n        }\n      \
    \  auto [a,b]=split(x.right,k-l-1);\n        x.right=a; pull(i);\n        return\
    \ {i,b};\n    }\n    int merge(int a,int b) {\n        if(!a || !b) return a?a:b;\n\
    \        if(arena[a].priority>arena[b].priority) {\n            push(a); arena[a].right=merge(arena[a].right,b);\
    \ pull(a);\n            return a;\n        }\n        push(b); arena[b].left=merge(a,arena[b].left);\
    \ pull(b);\n        return b;\n    }\n    void check(int l,int r) const {\n  \
    \      if(l<0 || l>r || r>size()) throw std::out_of_range(\"invalid sequence range\"\
    );\n    }\n\npublic:\n    DynamicSequenceFold(std::span<const T> initial,T identity,Combine\
    \ combine_op,\n                        Map mapping,Compose composition,std::uint64_t\
    \ seed=0xc3495ef6748fea33ULL)\n        : id(std::move(identity)),combine(std::move(combine_op)),map(std::move(mapping)),\n\
    \          compose(std::move(composition)),state(seed) {\n        if(initial.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"initial sequence too large\");\n      \
    \  arena.reserve(initial.size()+1);\n        arena.push_back({id,id,id,std::nullopt,0,0,0,0,false});\n\
    \        std::vector<int> stack;\n        for(const T& v:initial) {\n        \
    \    int i=make_node(v),last=0;\n            while(!stack.empty() && arena[stack.back()].priority<arena[i].priority)\
    \ {\n                last=stack.back(); stack.pop_back();\n            }\n   \
    \         arena[i].left=last;\n            if(!stack.empty()) arena[stack.back()].right=i;\n\
    \            stack.push_back(i);\n        }\n        if(stack.empty()) return;\n\
    \        root=stack.front();\n        stack.assign(1,root);\n        for(std::size_t\
    \ i=0;i<stack.size();++i) {\n            const auto& x=arena[stack[i]];\n    \
    \        if(x.left) stack.push_back(x.left);\n            if(x.right) stack.push_back(x.right);\n\
    \        }\n        for(auto tail=stack.rbegin();tail!=stack.rend();++tail) pull(*tail);\n\
    \    }\n\n    int size() const { return arena[root].size; }\n    std::size_t storage_nodes()\
    \ const { return arena.size()-1; }\n\n    void insert(int k,const T& value) {\n\
    \        check(k,k);\n        int node=make_node(value);\n        auto [a,b]=split(root,k);\n\
    \        root=merge(merge(a,node),b);\n    }\n    T erase(int k) {\n        if(k<0\
    \ || k>=size()) throw std::out_of_range(\"sequence index\");\n        auto [a,rest]=split(root,k);\n\
    \        auto [mid,b]=split(rest,1);\n        T value=arena[mid].value;\n    \
    \    free.push_back(mid);\n        root=merge(a,b);\n        return value;\n \
    \   }\n\n    void reverse(int l,int r) {\n        check(l,r);\n        if(l==r)\
    \ return;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        flip(mid);\n        root=merge(merge(a,mid),b);\n    }\n    void apply(int\
    \ l,int r,const Action& action) {\n        check(l,r);\n        if(l==r) return;\n\
    \        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        mark(mid,action);\n        root=merge(merge(a,mid),b);\n    }\n    T\
    \ fold(int l,int r,bool reversed=false) {\n        check(l,r);\n        if(l==r)\
    \ return id;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        T answer=reversed?arena[mid].backward:arena[mid].forward;\n        root=merge(merge(a,mid),b);\n\
    \        return answer;\n    }\n    // k is indexed in the sequence after removing\
    \ [l,r).\n    void move(int l,int r,int k) {\n        check(l,r);\n        if(k<0\
    \ || k>size()-(r-l)) throw std::out_of_range(\"sequence move destination\");\n\
    \        if(l==r || k==l) return;\n        auto [a,rest]=split(root,l);\n    \
    \    auto [mid,b]=split(rest,r-l);\n        auto [head,tail]=split(merge(a,b),k);\n\
    \        root=merge(merge(head,mid),tail);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp\"\
    \n\n#include <iostream>\n\nusing Mint=eez::daily::ntt998::mint;\nstruct Affine\
    \ { Mint scale,shift; };\nstatic Mint add(Mint a,Mint b) {return a+b;}\nstatic\
    \ Mint map(Affine a,Mint value,int len) {return a.scale*value+a.shift*Mint(len);}\n\
    static Affine compose(Affine a,Affine b) {\n    return {a.scale*b.scale,a.scale*b.shift+a.shift};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<Mint> initial(n);\n\
    \    for(auto& a:initial) {\n        int x;\n        std::cin>>x;\n        a=Mint(x);\n\
    \    }\n    eez::daily::DynamicSequenceFold<Mint,Affine,decltype(&add),decltype(&map),decltype(&compose)>\n\
    \        seq(initial,Mint{},add,map,compose);\n    while(q--) {\n        int type,l,r;\n\
    \        std::cin>>type>>l;\n        if(type==1) { seq.erase(l); continue; }\n\
    \        std::cin>>r;\n        if(type==0) seq.insert(l,Mint(r));\n        else\
    \ if(type==2) seq.reverse(l,r);\n        else if(type==3) {\n            int b,c;\n\
    \            std::cin>>b>>c;\n            seq.apply(l,r,{Mint(b),Mint(c)});\n\
    \        } else std::cout<<seq.fold(l,r).val()<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum\"\
    \n#include \"../../daily/data-structure/DynamicSequenceFold.hpp\"\n#include \"\
    ../../daily/convolution/ntt998.hpp\"\n\n#include <iostream>\n\nusing Mint=eez::daily::ntt998::mint;\n\
    struct Affine { Mint scale,shift; };\nstatic Mint add(Mint a,Mint b) {return a+b;}\n\
    static Mint map(Affine a,Mint value,int len) {return a.scale*value+a.shift*Mint(len);}\n\
    static Affine compose(Affine a,Affine b) {\n    return {a.scale*b.scale,a.scale*b.shift+a.shift};\n\
    }\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<Mint> initial(n);\n\
    \    for(auto& a:initial) {\n        int x;\n        std::cin>>x;\n        a=Mint(x);\n\
    \    }\n    eez::daily::DynamicSequenceFold<Mint,Affine,decltype(&add),decltype(&map),decltype(&compose)>\n\
    \        seq(initial,Mint{},add,map,compose);\n    while(q--) {\n        int type,l,r;\n\
    \        std::cin>>type>>l;\n        if(type==1) { seq.erase(l); continue; }\n\
    \        std::cin>>r;\n        if(type==0) seq.insert(l,Mint(r));\n        else\
    \ if(type==2) seq.reverse(l,r);\n        else if(type==3) {\n            int b,c;\n\
    \            std::cin>>b>>c;\n            seq.apply(l,r,{Mint(b),Mint(c)});\n\
    \        } else std::cout<<seq.fold(l,r).val()<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/DynamicSequenceFold.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
---
