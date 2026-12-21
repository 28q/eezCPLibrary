---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicWeightedQuantile.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u9806\u4F4D\u30FB\u4E2D\u592E\u5024\u3068\u7D76\
      \u5BFE\u504F\u5DEE\u306E\u52D5\u7684\u7BA1\u7406"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicWeightedQuantile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicWeightedQuantile.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <compare>\n#include\
    \ <cstdint>\n#include <limits>\n#include <memory>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <string>\n#include <utility>\n\nnamespace eez::daily {\n\
    \n// Arbitrary signed 64-bit keys, positive integer masses, exact L1 cost.\nclass\
    \ DynamicWeightedQuantile {\npublic:\n    using Key=std::int64_t;\n    using Weight=std::uint64_t;\n\
    \    struct Cost {\n        std::uint64_t hi=0,lo=0;\n        auto operator<=>(const\
    \ Cost&) const=default;\n        std::string decimal() const {\n            std::array<std::uint32_t,4>\
    \ words{std::uint32_t(lo),std::uint32_t(lo>>32),\n                           \
    \                  std::uint32_t(hi),std::uint32_t(hi>>32)};\n            std::string\
    \ out;\n            bool nonzero;\n            do {\n                std::uint64_t\
    \ carry=0;\n                nonzero=false;\n                for (auto i=words.size();i--;)\
    \ {\n                    const auto v=(carry<<32)|words[i];\n                \
    \    words[i]=static_cast<std::uint32_t>(v/10);\n                    carry=v%10;\n\
    \                    nonzero=nonzero || words[i]!=0;\n                }\n    \
    \            out.push_back(static_cast<char>('0'+carry));\n            } while\
    \ (nonzero);\n            std::reverse(out.begin(),out.end());\n            return\
    \ out;\n        }\n    };\nprivate:\n    using U=std::uint64_t;\n    static constexpr\
    \ U cap=std::numeric_limits<U>::max(),sign=U{1}<<63;\n    static U encode(Key\
    \ x) { return U(x)^sign; }\n    static Key decode(U x) {\n        return x<sign?std::numeric_limits<Key>::min()+static_cast<Key>(x):static_cast<Key>(x-sign);\n\
    \    }\n    static Cost plus(Cost a,Cost b) {\n        const auto lo=a.lo+b.lo;\n\
    \        return {a.hi+b.hi+(lo<a.lo),lo};\n    }\n    static Cost minus(Cost a,Cost\
    \ b) {\n        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};\n    }\n    static Cost\
    \ multiply(U a,U b) {\n        constexpr U mask=(U{1}<<32)-1;\n        const U\
    \ u=a&mask,v=a>>32,x=b&mask,y=b>>32;\n        const U p=u*x,q=u*y,r=v*x,s=v*y;\n\
    \        const U m=(p>>32)+(q&mask)+(r&mask);\n        return {s+(q>>32)+(r>>32)+(m>>32),(m<<32)|(p&mask)};\n\
    \    }\n    struct Summary {\n        Weight mass=0;\n        Cost area{};\n \
    \   };\n    static Summary merge(Summary a,Summary b) { return {a.mass+b.mass,plus(a.area,b.area)};\
    \ }\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n\
    \        U key,bit;\n        Summary info{};\n        Ptr left,right;\n      \
    \  Node(U k,Weight w):key(k),bit(0),info{w,multiply(k,w)} {}\n        Node(U b,Ptr\
    \ l,Ptr r):key(0),bit(b),left(std::move(l)),right(std::move(r)) { pull(); }\n\
    \        void pull() {\n            key=left->key;\n            info=merge(left->info,right->info);\n\
    \        }\n    };\n    Ptr root_;\n    static void write(Ptr& p,U key,Weight\
    \ w) {\n        if (!p) { if(w) p=std::make_unique<Node>(key,w); return; }\n \
    \       const auto diff=std::bit_floor(p->key^key);\n        if (diff>p->bit)\
    \ {\n            if (!w) return;\n            auto leaf=std::make_unique<Node>(key,w);\n\
    \            if (key&diff) p=std::make_unique<Node>(diff,std::move(p),std::move(leaf));\n\
    \            else p=std::make_unique<Node>(diff,std::move(leaf),std::move(p));\n\
    \        } else if (!p->bit) {\n            if (!w) p.reset();\n            else\
    \ p->info={w,multiply(key,w)};\n        } else {\n            write(key&p->bit?p->right:p->left,key,w);\n\
    \            if (!p->left || !p->right) {\n                auto child=std::move(p->left?p->left:p->right);\n\
    \                p=std::move(child);\n            } else p->pull();\n        }\n\
    \    }\n    Summary prefix(U key) const {\n        const auto* p=root_.get();\n\
    \        Summary out;\n        while (p) {\n            if (key<=p->key) break;\n\
    \            if (!p->bit || std::bit_floor(p->key^key)>p->bit) return merge(out,p->info);\n\
    \            if (key&p->bit) { out=merge(out,p->left->info); p=p->right.get();\
    \ }\n            else p=p->left.get();\n        }\n        return out;\n    }\n\
    public:\n    Weight total_weight() const { return root_?root_->info.mass:0; }\n\
    \    Weight weight(Key value) const {\n        auto key=encode(value);\n     \
    \   const auto* p=root_.get();\n        while (p) {\n            if (!p->bit)\
    \ return p->key==key?p->info.mass:0;\n            if (std::bit_floor(p->key^key)>p->bit)\
    \ return 0;\n            p=(key&p->bit)?p->right.get():p->left.get();\n      \
    \  }\n        return 0;\n    }\n    void set_weight(Key x,Weight w) {\n      \
    \  if (w>cap-(total_weight()-weight(x))) throw std::overflow_error(\"total quantile\
    \ weight\");\n        write(root_,encode(x),w);\n    }\n    void add_weight(Key\
    \ x,Weight w=1) {\n        if (w>cap-total_weight()) throw std::overflow_error(\"\
    total quantile weight\");\n        write(root_,encode(x),weight(x)+w);\n    }\n\
    \    bool erase_weight(Key x,Weight w=1) {\n        const auto old=weight(x);\n\
    \        if (old<w) return false;\n        write(root_,encode(x),old-w);\n   \
    \     return true;\n    }\n    Weight weight_below(Key x) const { return prefix(encode(x)).mass;\
    \ }\n    Weight weight_at_most(Key x) const { return weight_below(x)+weight(x);\
    \ }\n    std::optional<Key> kth(Weight k) const {\n        if (k>=total_weight())\
    \ return std::nullopt;\n        const auto* p=root_.get();\n        while(p->bit)\
    \ {\n            const auto w=p->left->info.mass;\n            if (k<w) p=p->left.get();\n\
    \            else { k-=w; p=p->right.get(); }\n        }\n        return decode(p->key);\n\
    \    }\n    std::optional<std::pair<Key,Key>> median_interval() const {\n    \
    \    const auto w=total_weight();\n        if (!w) return std::nullopt;\n    \
    \    return std::pair{*kth((w-1)/2),*kth(w/2)};\n    }\n    Cost absolute_cost(Key\
    \ x) const {\n        if (!root_) return {};\n        const auto key=encode(x);\n\
    \        const auto all=root_->info,before=prefix(key);\n        const auto left=minus(multiply(before.mass,key),before.area);\n\
    \        const auto right=minus(minus(all.area,before.area),multiply(all.mass-before.mass,key));\n\
    \        return plus(left,right);\n    }\n    Cost minimum_cost() const {\n  \
    \      const auto m=median_interval();\n        return m?absolute_cost(m->first):Cost{};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_dynamic_weighted_quantile.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_dynamic_weighted_quantile.cpp\"\n\
    #include <map>\n#line 7 \"tests/daily_dynamic_weighted_quantile.cpp\"\n#include\
    \ <random>\n#line 9 \"tests/daily_dynamic_weighted_quantile.cpp\"\n#include <vector>\n\
    \nusing D=eez::daily::DynamicWeightedQuantile;\nusing U=std::uint64_t;\nusing\
    \ S=std::int64_t;\nconstexpr U u_max=std::numeric_limits<U>::max();\nconstexpr\
    \ S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\nstd::mt19937_64\
    \ rng(149903);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\nD::Cost\
    \ add(D::Cost a,D::Cost b) {\n    D::Cost c{a.hi+b.hi,a.lo+b.lo};\n    c.hi+=c.lo<b.lo;\n\
    \    return c;\n}\nD::Cost slow_product(U size,U weight) {\n    D::Cost out{},cur{0,size};\n\
    \    while (weight) {\n        if (weight%2) out=add(out,cur);\n        cur=add(cur,cur);\n\
    \        weight/=2;\n    }\n    return out;\n}\nU position(S x) {\n    return\
    \ x<0?static_cast<U>(x-lo):static_cast<U>(x)+(U{1}<<63);\n}\nD::Cost brute_cost(const\
    \ std::map<S,U>& ref,S x) {\n    D::Cost sum;\n    for(auto [value,w]:ref) {\n\
    \        const auto a=position(value),b=position(x);\n        sum=add(sum,slow_product(a<b?b-a:a-b,w));\n\
    \    }\n    return sum;\n}\nstd::optional<S> select(const std::map<S,U>& a,U k)\
    \ {\n    for (const auto& [x,w]:a) {\n        if (k<w) return x;\n        k-=w;\n\
    \    }\n    return std::nullopt;\n}\nvoid trials() {\n    for(int t=0;t<400;++t)\
    \ {\n        D ds;\n        std::map<S,U> ref;\n        U total=0;\n        auto\
    \ key=[&]() -> S {\n            int x=pick(25);\n            if (x==0) return\
    \ lo;\n            if (x==1) return hi;\n            if (x<5) return static_cast<S>(rng());\n\
    \            return x-12;\n        };\n        for(int q=0;q<850;++q) {\n    \
    \        auto x=key();\n            U old=ref.contains(x)?ref.at(x):0;\n     \
    \       U w=q%21==0?u_max-rng()%50:q%9==0?U{1}<<pick(64):1+pick(200);\n      \
    \      const bool erase=q%3==0,set=q%3==1;\n            if(q%29==0) w=0;\n   \
    \         if (erase) {\n                const bool ok=w<=old;\n              \
    \  assert(ds.erase_weight(x,w)==ok);\n                if(ok) {\n             \
    \       if(w==old) ref.erase(x); else ref[x]-=w;\n                    total-=w;\n\
    \                }\n            } else {\n                const bool fits=set?w<=u_max-(total-old):w<=u_max-total;\n\
    \                bool success=true;\n                try {\n                 \
    \   if(set) ds.set_weight(x,w); else ds.add_weight(x,w);\n                } catch(const\
    \ std::overflow_error&) { success=false; }\n                assert(success==fits);\n\
    \                if(fits) {\n                    if (set) {\n                \
    \        if(w) ref[x]=w; else ref.erase(x);\n                        total=total-old+w;\n\
    \                    } else if (w) { ref[x]+=w; total+=w; }\n                }\n\
    \            }\n            U before=0,through=0;\n            const S value=key();\n\
    \            for(auto [k,v]:ref) { if(k<value) before+=v; if(k<=value) through+=v;\
    \ }\n            assert(ds.total_weight()==total && ds.weight_below(value)==before\
    \ && ds.weight_at_most(value)==through);\n            auto it=ref.find(x);\n \
    \           assert(ds.weight(x)==(it==ref.end()?0:it->second));\n            assert(ds.absolute_cost(value)==brute_cost(ref,value));\n\
    \            const auto k=total?rng()%total:0;\n            assert(ds.kth(k)==select(ref,k)\
    \ && ds.kth(total)==std::nullopt);\n            const auto median=ds.median_interval();\n\
    \            if(!total) assert(!median && ds.minimum_cost()==D::Cost{});\n   \
    \         else {\n                const auto a=*select(ref,(total-1)/2),b=*select(ref,total/2);\n\
    \                assert((median==std::pair{a,b}));\n                assert(ds.absolute_cost(a)==ds.absolute_cost(b)\
    \ && ds.minimum_cost()==brute_cost(ref,a));\n            }\n        }\n    }\n\
    }\nvoid edges() {\n    D d;\n    d.add_weight(lo,u_max);\n    auto value=d.absolute_cost(hi);\n\
    \    assert((value==D::Cost{u_max-1,1}));\n    assert(value.decimal()==\"340282366920938463426481119284349108225\"\
    );\n    assert(d.kth(u_max-1)==lo && !d.kth(u_max));\n    try { d.add_weight(hi);\
    \ assert(false); } catch(const std::overflow_error&) {}\n    assert(d.erase_weight(lo,u_max));\n\
    \    d.set_weight(lo,u_max/2);\n    d.set_weight(hi,u_max/2);\n    assert((d.median_interval()==std::pair{lo,hi}));\n\
    \    assert(d.absolute_cost(lo)==d.absolute_cost(0) && d.absolute_cost(hi)==d.minimum_cost());\n\
    \    assert(d.minimum_cost()==slow_product(u_max,u_max/2));\n    d.set_weight(lo,0);\n\
    \    assert(d.minimum_cost().decimal()==\"0\" && d.kth(0)==hi);\n\n    D stress;\n\
    \    for (S i=-120000;i<120000;++i) stress.add_weight(i,2);\n    assert((stress.median_interval()==std::pair<S,S>{-1,0}));\n\
    \    assert(stress.minimum_cost().lo==U{2}*120000*120000 && stress.minimum_cost().hi==0);\n\
    \    for (S i=-120000;i<0;++i) assert(stress.erase_weight(i,2));\n    assert((stress.median_interval()==std::pair<S,S>{59999,60000}));\n\
    }\nvoid published_samples() {\n    // ABC127 F: constant terms do not affect the\
    \ median.\n    D d;\n    d.add_weight(4);\n    assert(d.median_interval()->first==4\
    \ && static_cast<S>(d.minimum_cost().lo)+2==2);\n    d.add_weight(1);\n    assert(d.median_interval()->first==1\
    \ && static_cast<S>(d.minimum_cost().lo)+2-8==-3);\n    D e;\n    e.add_weight(-1000000000,3);\n\
    \    assert(e.median_interval()->first==-1000000000 && e.minimum_cost().lo+U{3000000000}==U{3000000000});\n\
    }\nint main(){ trials(); edges(); published_samples(); }\n"
  code: "#include \"../daily/data-structure/DynamicWeightedQuantile.hpp\"\n#include\
    \ <cassert>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <random>\n#include <utility>\n#include <vector>\n\nusing D=eez::daily::DynamicWeightedQuantile;\n\
    using U=std::uint64_t;\nusing S=std::int64_t;\nconstexpr U u_max=std::numeric_limits<U>::max();\n\
    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    std::mt19937_64 rng(149903);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\nD::Cost add(D::Cost a,D::Cost b) {\n    D::Cost c{a.hi+b.hi,a.lo+b.lo};\n\
    \    c.hi+=c.lo<b.lo;\n    return c;\n}\nD::Cost slow_product(U size,U weight)\
    \ {\n    D::Cost out{},cur{0,size};\n    while (weight) {\n        if (weight%2)\
    \ out=add(out,cur);\n        cur=add(cur,cur);\n        weight/=2;\n    }\n  \
    \  return out;\n}\nU position(S x) {\n    return x<0?static_cast<U>(x-lo):static_cast<U>(x)+(U{1}<<63);\n\
    }\nD::Cost brute_cost(const std::map<S,U>& ref,S x) {\n    D::Cost sum;\n    for(auto\
    \ [value,w]:ref) {\n        const auto a=position(value),b=position(x);\n    \
    \    sum=add(sum,slow_product(a<b?b-a:a-b,w));\n    }\n    return sum;\n}\nstd::optional<S>\
    \ select(const std::map<S,U>& a,U k) {\n    for (const auto& [x,w]:a) {\n    \
    \    if (k<w) return x;\n        k-=w;\n    }\n    return std::nullopt;\n}\nvoid\
    \ trials() {\n    for(int t=0;t<400;++t) {\n        D ds;\n        std::map<S,U>\
    \ ref;\n        U total=0;\n        auto key=[&]() -> S {\n            int x=pick(25);\n\
    \            if (x==0) return lo;\n            if (x==1) return hi;\n        \
    \    if (x<5) return static_cast<S>(rng());\n            return x-12;\n      \
    \  };\n        for(int q=0;q<850;++q) {\n            auto x=key();\n         \
    \   U old=ref.contains(x)?ref.at(x):0;\n            U w=q%21==0?u_max-rng()%50:q%9==0?U{1}<<pick(64):1+pick(200);\n\
    \            const bool erase=q%3==0,set=q%3==1;\n            if(q%29==0) w=0;\n\
    \            if (erase) {\n                const bool ok=w<=old;\n           \
    \     assert(ds.erase_weight(x,w)==ok);\n                if(ok) {\n          \
    \          if(w==old) ref.erase(x); else ref[x]-=w;\n                    total-=w;\n\
    \                }\n            } else {\n                const bool fits=set?w<=u_max-(total-old):w<=u_max-total;\n\
    \                bool success=true;\n                try {\n                 \
    \   if(set) ds.set_weight(x,w); else ds.add_weight(x,w);\n                } catch(const\
    \ std::overflow_error&) { success=false; }\n                assert(success==fits);\n\
    \                if(fits) {\n                    if (set) {\n                \
    \        if(w) ref[x]=w; else ref.erase(x);\n                        total=total-old+w;\n\
    \                    } else if (w) { ref[x]+=w; total+=w; }\n                }\n\
    \            }\n            U before=0,through=0;\n            const S value=key();\n\
    \            for(auto [k,v]:ref) { if(k<value) before+=v; if(k<=value) through+=v;\
    \ }\n            assert(ds.total_weight()==total && ds.weight_below(value)==before\
    \ && ds.weight_at_most(value)==through);\n            auto it=ref.find(x);\n \
    \           assert(ds.weight(x)==(it==ref.end()?0:it->second));\n            assert(ds.absolute_cost(value)==brute_cost(ref,value));\n\
    \            const auto k=total?rng()%total:0;\n            assert(ds.kth(k)==select(ref,k)\
    \ && ds.kth(total)==std::nullopt);\n            const auto median=ds.median_interval();\n\
    \            if(!total) assert(!median && ds.minimum_cost()==D::Cost{});\n   \
    \         else {\n                const auto a=*select(ref,(total-1)/2),b=*select(ref,total/2);\n\
    \                assert((median==std::pair{a,b}));\n                assert(ds.absolute_cost(a)==ds.absolute_cost(b)\
    \ && ds.minimum_cost()==brute_cost(ref,a));\n            }\n        }\n    }\n\
    }\nvoid edges() {\n    D d;\n    d.add_weight(lo,u_max);\n    auto value=d.absolute_cost(hi);\n\
    \    assert((value==D::Cost{u_max-1,1}));\n    assert(value.decimal()==\"340282366920938463426481119284349108225\"\
    );\n    assert(d.kth(u_max-1)==lo && !d.kth(u_max));\n    try { d.add_weight(hi);\
    \ assert(false); } catch(const std::overflow_error&) {}\n    assert(d.erase_weight(lo,u_max));\n\
    \    d.set_weight(lo,u_max/2);\n    d.set_weight(hi,u_max/2);\n    assert((d.median_interval()==std::pair{lo,hi}));\n\
    \    assert(d.absolute_cost(lo)==d.absolute_cost(0) && d.absolute_cost(hi)==d.minimum_cost());\n\
    \    assert(d.minimum_cost()==slow_product(u_max,u_max/2));\n    d.set_weight(lo,0);\n\
    \    assert(d.minimum_cost().decimal()==\"0\" && d.kth(0)==hi);\n\n    D stress;\n\
    \    for (S i=-120000;i<120000;++i) stress.add_weight(i,2);\n    assert((stress.median_interval()==std::pair<S,S>{-1,0}));\n\
    \    assert(stress.minimum_cost().lo==U{2}*120000*120000 && stress.minimum_cost().hi==0);\n\
    \    for (S i=-120000;i<0;++i) assert(stress.erase_weight(i,2));\n    assert((stress.median_interval()==std::pair<S,S>{59999,60000}));\n\
    }\nvoid published_samples() {\n    // ABC127 F: constant terms do not affect the\
    \ median.\n    D d;\n    d.add_weight(4);\n    assert(d.median_interval()->first==4\
    \ && static_cast<S>(d.minimum_cost().lo)+2==2);\n    d.add_weight(1);\n    assert(d.median_interval()->first==1\
    \ && static_cast<S>(d.minimum_cost().lo)+2-8==-3);\n    D e;\n    e.add_weight(-1000000000,3);\n\
    \    assert(e.median_interval()->first==-1000000000 && e.minimum_cost().lo+U{3000000000}==U{3000000000});\n\
    }\nint main(){ trials(); edges(); published_samples(); }\n"
  dependsOn:
  - daily/data-structure/DynamicWeightedQuantile.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_weighted_quantile.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_weighted_quantile.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_weighted_quantile.cpp
- /library/tests/daily_dynamic_weighted_quantile.cpp.html
title: tests/daily_dynamic_weighted_quantile.cpp
---
