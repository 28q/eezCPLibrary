---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicSubsetSumMex.hpp
    title: "\u52D5\u7684\u306A\u6B63\u6574\u6570\u591A\u91CD\u96C6\u5408\u306E\u90E8\
      \u5206\u548C MEX"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicSubsetSumMex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubsetSumMex.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Multiset of positive items:\
    \ first unachievable subset sum, dynamically.\nclass DynamicSubsetSumMex {\npublic:\n\
    \    using UInt=std::uint64_t;\n    struct Frontier {\n        std::optional<UInt>\
    \ mex;\n        std::optional<UInt> blocking_key;\n        bool operator==(const\
    \ Frontier&) const=default;\n    };\nprivate:\n    static constexpr UInt cap=std::numeric_limits<UInt>::max();\n\
    \    struct Summary {\n        UInt need=0,sum=0;\n        bool overflow=false;\n\
    \    };\n    static Summary combine(Summary a,Summary b) {\n        // A saturated\
    \ sum already meets every possible uint64 requirement.\n        const auto need=std::max(a.need,b.need-std::min(a.sum,b.need));\n\
    \        const bool over=a.overflow || b.overflow || b.sum>cap-a.sum;\n      \
    \  return {need,over?cap:a.sum+b.sum,over};\n    }\n    struct Node;\n    using\
    \ Ptr=std::unique_ptr<Node>;\n    struct Node {\n        UInt key,bit,count;\n\
    \        Summary info{};\n        std::size_t distinct=1;\n        Ptr left,right;\n\
    \        Node(UInt k,UInt n):key(k),bit(0),count(n) { pull(); }\n        Node(UInt\
    \ b,Ptr l,Ptr r):key(0),bit(b),count(0),left(std::move(l)),right(std::move(r))\
    \ { pull(); }\n        void pull() {\n            if (!bit) {\n              \
    \  const bool over=count>cap/key;\n                info={key,over?cap:count*key,over};\n\
    \            } else {\n                key=left->key;\n                distinct=left->distinct+right->distinct;\n\
    \                info=combine(left->info,right->info);\n            }\n      \
    \  }\n    };\n    Ptr root_;\n\n    static void write(Ptr& p,UInt key,UInt count)\
    \ {\n        if (!p) {\n            if (count) p=std::make_unique<Node>(key,count);\n\
    \            return;\n        }\n        const auto bit=std::bit_floor(p->key^key);\n\
    \        if (bit>p->bit) {\n            if (!count) return;\n            auto\
    \ leaf=std::make_unique<Node>(key,count);\n            if (key&bit) p=std::make_unique<Node>(bit,std::move(p),std::move(leaf));\n\
    \            else p=std::make_unique<Node>(bit,std::move(leaf),std::move(p));\n\
    \        } else if (!p->bit) {\n            if (!count) p.reset();\n         \
    \   else { p->count=count; p->pull(); }\n        } else {\n            write((key&p->bit)?p->right:p->left,key,count);\n\
    \            if (!p->left || !p->right) {\n                auto child=std::move(p->left?p->left:p->right);\n\
    \                p=std::move(child);\n            } else p->pull();\n        }\n\
    \    }\n    static void walk(const Ptr& p,Frontier& out) {\n        if (!p ||\
    \ !out.mex || out.blocking_key) return;\n        const auto m=*out.mex;\n    \
    \    if (m>=p->info.need) {\n            if (p->info.overflow || p->info.sum>cap-m)\
    \ out.mex.reset();\n            else out.mex=m+p->info.sum;\n        } else if\
    \ (!p->bit) out.blocking_key=p->key;\n        else { walk(p->left,out); walk(p->right,out);\
    \ }\n    }\n    static void check(UInt key) {\n        if (!key) throw std::invalid_argument(\"\
    subset sum mex requires positive items\");\n    }\npublic:\n    std::size_t distinct()\
    \ const { return root_?root_->distinct:0; }\n    UInt count(UInt key) const {\n\
    \        const auto* p=root_.get();\n        while(p) {\n            if (!p->bit)\
    \ return p->key==key?p->count:0;\n            if (std::bit_floor(p->key^key)>p->bit)\
    \ return 0;\n            p=(key&p->bit)?p->right.get():p->left.get();\n      \
    \  }\n        return 0;\n    }\n    void set_count(UInt key,UInt amount) { check(key);\
    \ write(root_,key,amount); }\n    void insert(UInt key,UInt amount=1) {\n    \
    \    check(key);\n        const auto old=count(key);\n        if (amount>cap-old)\
    \ throw std::overflow_error(\"subset sum multiplicity\");\n        write(root_,key,old+amount);\n\
    \    }\n    bool erase(UInt key,UInt amount=1) {\n        check(key);\n      \
    \  const auto old=count(key);\n        if (old<amount) return false;\n       \
    \ write(root_,key,old-amount);\n        return true;\n    }\n    // An input seed\
    \ s is the guaranteed initial sum set [0,s).\n    // Overflowing the uint64 domain\
    \ yields an empty mex, never a wrapped one.\n    Frontier frontier(UInt seed=1)\
    \ const {\n        if (!seed) throw std::invalid_argument(\"subset sum mex seed\"\
    );\n        Frontier out{seed,std::nullopt};\n        walk(root_,out);\n     \
    \   return out;\n    }\n    std::optional<UInt> mex(UInt seed=1) const { return\
    \ frontier(seed).mex; }\n    UInt minimum_seed() const { return root_?root_->info.need:1;\
    \ }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_dynamic_subset_sum_mex.cpp\"\
    \n#include <array>\n#include <bitset>\n#include <cassert>\n#line 9 \"tests/daily_dynamic_subset_sum_mex.cpp\"\
    \n#include <random>\n#line 11 \"tests/daily_dynamic_subset_sum_mex.cpp\"\n\nusing\
    \ eez::daily::DynamicSubsetSumMex;\nusing U=std::uint64_t;\nstd::mt19937_64 rng(282937);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\n\nvoid small() {\n    for(int\
    \ t=0;t<340;++t) {\n        DynamicSubsetSumMex ds;\n        std::array<int,22>\
    \ count{};\n        for(int q=0;q<800;++q) {\n            int key=1+pick(21),n=pick(5);\n\
    \            if (q%4==0) {\n                ds.set_count(key,n); count[key]=n;\n\
    \            } else if (q%4==1) {\n                const bool ok=count[key]>=n;\n\
    \                assert(ds.erase(key,n)==ok);\n                if(ok) count[key]-=n;\n\
    \            } else if (q%4==2) {\n                n=std::min(n,20-count[key]);\n\
    \                ds.insert(key,n); count[key]+=n;\n            } else {\n    \
    \            const U original=1+pick(34);\n                U seed=original,need=1,total=0,distinct=0;\n\
    \                for(int k=1;k<=21;++k) if(count[k]) {\n                    ++distinct;\n\
    \                    if(U(k)>total) need=std::max(need,U(k)-total);\n        \
    \            total+=k*count[k];\n                }\n                assert(ds.minimum_seed()==need\
    \ && ds.distinct()==distinct);\n                std::bitset<8192> sums;\n    \
    \            assert(total+seed<sums.size());\n                for(U x=0;x<seed;++x)\
    \ sums.set(x);\n                for(int k=1;k<=21;++k) {\n                   \
    \ assert(ds.count(k)==U(count[k]));\n                    for(int j=0;j<count[k];++j)\
    \ sums|=sums<<k;\n                }\n                U answer=1;\n           \
    \     while(sums[answer]) ++answer;\n                assert(ds.mex(seed)==answer);\n\
    \                std::optional<U> block;\n                for(int k=1;k<=21;++k)\
    \ if (count[k]) {\n                    if(U(k)>seed) { block=k; break; }\n   \
    \                 seed+=k*count[k];\n                }\n                // The\
    \ independent subset DP checks the exact mex; the\n                // direct sorted\
    \ walk checks the optional blocking key.\n                assert(seed==answer\
    \ && ds.frontier(original).blocking_key==block);\n            }\n        }\n \
    \   }\n}\nvoid all_small() {\n    DynamicSubsetSumMex ds;\n    for(unsigned mask=0;mask<(1u<<12);++mask)\
    \ {\n        std::bitset<128> dp(1);\n        for(int b=0;b<12;++b) {\n      \
    \      int k=1+b/2;\n            if (b%2==0) ds.set_count(k,0);\n            if\
    \ ((mask>>b)&1) { ds.insert(k); dp|=dp<<k; }\n        }\n        U i=1;\n    \
    \    while(dp[i]) ++i;\n        assert(ds.mex()==i);\n    }\n}\nvoid wide() {\n\
    \    constexpr auto m=std::numeric_limits<U>::max();\n    DynamicSubsetSumMex\
    \ ds;\n    for(int i=0;i<63;++i) ds.insert(U{1}<<i);\n    assert(ds.mex()==U{1}<<63\
    \ && ds.minimum_seed()==1);\n    ds.insert(U{1}<<63);\n    assert(!ds.mex());\n\
    \    assert(ds.erase(1) && ds.mex()==1 && ds.frontier().blocking_key==2 && ds.minimum_seed()==2);\n\
    \    assert(!ds.mex(2));\n    assert(ds.erase(U{1}<<63));\n    assert(ds.mex(2)==U{1}<<63);\n\
    \    DynamicSubsetSumMex large;\n    large.set_count(1,m-1);\n    assert(large.mex()==m\
    \ && !large.frontier().blocking_key);\n    large.insert(m,m);\n    assert(!large.mex()\
    \ && large.minimum_seed()==1);\n    large.set_count(1,0);\n    assert(large.mex()==1\
    \ && large.frontier().blocking_key==m && !large.mex(m));\n    large.set_count(1,m);\n\
    \    try { large.insert(1); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    assert(large.count(1)==m);\n    assert(large.erase(1,m) && !large.erase(1));\n\
    \    try { large.insert(0); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    try { (void)large.mex(0); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    DynamicSubsetSumMex stress;\n    for(U i=1;i<=200000;++i) stress.insert(i);\n\
    \    assert(stress.mex()==U{200000}*200001/2+1);\n    for(U i=2;i<=200000;i+=2)\
    \ assert(stress.erase(i));\n    assert(stress.mex()==2 && stress.distinct()==100000);\n\
    }\nint main(){ small(); all_small(); wide(); }\n"
  code: "#include \"../daily/data-structure/DynamicSubsetSumMex.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bitset>\n#include <cassert>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <stdexcept>\n\
    \nusing eez::daily::DynamicSubsetSumMex;\nusing U=std::uint64_t;\nstd::mt19937_64\
    \ rng(282937);\nint pick(int n) { return static_cast<int>(rng()%n); }\n\nvoid\
    \ small() {\n    for(int t=0;t<340;++t) {\n        DynamicSubsetSumMex ds;\n \
    \       std::array<int,22> count{};\n        for(int q=0;q<800;++q) {\n      \
    \      int key=1+pick(21),n=pick(5);\n            if (q%4==0) {\n            \
    \    ds.set_count(key,n); count[key]=n;\n            } else if (q%4==1) {\n  \
    \              const bool ok=count[key]>=n;\n                assert(ds.erase(key,n)==ok);\n\
    \                if(ok) count[key]-=n;\n            } else if (q%4==2) {\n   \
    \             n=std::min(n,20-count[key]);\n                ds.insert(key,n);\
    \ count[key]+=n;\n            } else {\n                const U original=1+pick(34);\n\
    \                U seed=original,need=1,total=0,distinct=0;\n                for(int\
    \ k=1;k<=21;++k) if(count[k]) {\n                    ++distinct;\n           \
    \         if(U(k)>total) need=std::max(need,U(k)-total);\n                   \
    \ total+=k*count[k];\n                }\n                assert(ds.minimum_seed()==need\
    \ && ds.distinct()==distinct);\n                std::bitset<8192> sums;\n    \
    \            assert(total+seed<sums.size());\n                for(U x=0;x<seed;++x)\
    \ sums.set(x);\n                for(int k=1;k<=21;++k) {\n                   \
    \ assert(ds.count(k)==U(count[k]));\n                    for(int j=0;j<count[k];++j)\
    \ sums|=sums<<k;\n                }\n                U answer=1;\n           \
    \     while(sums[answer]) ++answer;\n                assert(ds.mex(seed)==answer);\n\
    \                std::optional<U> block;\n                for(int k=1;k<=21;++k)\
    \ if (count[k]) {\n                    if(U(k)>seed) { block=k; break; }\n   \
    \                 seed+=k*count[k];\n                }\n                // The\
    \ independent subset DP checks the exact mex; the\n                // direct sorted\
    \ walk checks the optional blocking key.\n                assert(seed==answer\
    \ && ds.frontier(original).blocking_key==block);\n            }\n        }\n \
    \   }\n}\nvoid all_small() {\n    DynamicSubsetSumMex ds;\n    for(unsigned mask=0;mask<(1u<<12);++mask)\
    \ {\n        std::bitset<128> dp(1);\n        for(int b=0;b<12;++b) {\n      \
    \      int k=1+b/2;\n            if (b%2==0) ds.set_count(k,0);\n            if\
    \ ((mask>>b)&1) { ds.insert(k); dp|=dp<<k; }\n        }\n        U i=1;\n    \
    \    while(dp[i]) ++i;\n        assert(ds.mex()==i);\n    }\n}\nvoid wide() {\n\
    \    constexpr auto m=std::numeric_limits<U>::max();\n    DynamicSubsetSumMex\
    \ ds;\n    for(int i=0;i<63;++i) ds.insert(U{1}<<i);\n    assert(ds.mex()==U{1}<<63\
    \ && ds.minimum_seed()==1);\n    ds.insert(U{1}<<63);\n    assert(!ds.mex());\n\
    \    assert(ds.erase(1) && ds.mex()==1 && ds.frontier().blocking_key==2 && ds.minimum_seed()==2);\n\
    \    assert(!ds.mex(2));\n    assert(ds.erase(U{1}<<63));\n    assert(ds.mex(2)==U{1}<<63);\n\
    \    DynamicSubsetSumMex large;\n    large.set_count(1,m-1);\n    assert(large.mex()==m\
    \ && !large.frontier().blocking_key);\n    large.insert(m,m);\n    assert(!large.mex()\
    \ && large.minimum_seed()==1);\n    large.set_count(1,0);\n    assert(large.mex()==1\
    \ && large.frontier().blocking_key==m && !large.mex(m));\n    large.set_count(1,m);\n\
    \    try { large.insert(1); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    assert(large.count(1)==m);\n    assert(large.erase(1,m) && !large.erase(1));\n\
    \    try { large.insert(0); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    try { (void)large.mex(0); assert(false); } catch (const std::invalid_argument&)\
    \ {}\n    DynamicSubsetSumMex stress;\n    for(U i=1;i<=200000;++i) stress.insert(i);\n\
    \    assert(stress.mex()==U{200000}*200001/2+1);\n    for(U i=2;i<=200000;i+=2)\
    \ assert(stress.erase(i));\n    assert(stress.mex()==2 && stress.distinct()==100000);\n\
    }\nint main(){ small(); all_small(); wide(); }\n"
  dependsOn:
  - daily/data-structure/DynamicSubsetSumMex.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_subset_sum_mex.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_subset_sum_mex.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_subset_sum_mex.cpp
- /library/tests/daily_dynamic_subset_sum_mex.cpp.html
title: tests/daily_dynamic_subset_sum_mex.cpp
---
