---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/MultiplicativePartitionIndex.hpp
    title: "\u4E57\u6CD5\u5206\u5272\u306E\u500B\u6570\u30FB\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/MultiplicativePartitionIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativePartitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass MultiplicativePartitionIndex\
    \ {\n    using U=std::uint64_t;\n    static constexpr U max=std::numeric_limits<U>::max();\n\
    \    struct Direct {};\n\npublic:\n    struct Count { U value; bool truncated;\
    \ }; // value=min(actual,cap); truncated iff actual>cap.\n\nprivate:\n    U n_=1,cap_;\n\
    \    std::size_t state_limit_;\n    std::vector<U> divisors_{1};\n    std::map<std::pair<U,U>,Count>\
    \ memo_;\n\n    static std::vector<U> trial(U n,U max_trial) {\n        if (!n)\
    \ throw std::invalid_argument(\"zero has no finite multiplicative partitions\"\
    );\n        std::vector<U> primes;\n        for (U d=2;d<=n/d;d+=(d==2?1:2)) {\n\
    \            if (d>max_trial) throw std::length_error(\"multiplicative trial division\
    \ budget\");\n            while (n%d==0) { primes.push_back(d);n/=d; }\n     \
    \   }\n        if (n>1) primes.push_back(n);\n        return primes;\n    }\n\n\
    \    MultiplicativePartitionIndex(std::vector<U> factors,U cap,std::size_t states,Direct):\n\
    \        cap_(cap),state_limit_(states) {\n        if (!cap_) throw std::invalid_argument(\"\
    multiplicative count cap must be positive\");\n        for (const auto p:factors)\
    \ {\n            if (p<2) throw std::invalid_argument(\"invalid multiplicative\
    \ prime factor\");\n            if (n_>max/p) throw std::overflow_error(\"factor\
    \ product exceeds uint64\");\n            n_*=p;\n        }\n        std::sort(factors.begin(),factors.end());\n\
    \        for (std::size_t i=0;i<factors.size();) {\n            const auto p=factors[i];\n\
    \            const auto old=divisors_.size();\n            U power=1;\n      \
    \      do {\n                power*=p;\n                for (std::size_t k=0;k<old;++k)\
    \ divisors_.push_back(divisors_[k]*power);\n                ++i;\n           \
    \ } while (i<factors.size()&&factors[i]==p);\n        }\n        std::sort(divisors_.begin(),divisors_.end());\n\
    \    }\n\n    Count count_from(U rest,U least) {\n        if (rest==1) return\
    \ {1,false};\n        const auto state=std::pair{rest,least};\n        if (const\
    \ auto it=memo_.find(state);it!=memo_.end()) return it->second;\n        if (memo_.size()>=state_limit_)\
    \ throw std::length_error(\"multiplicative partition state budget\");\n      \
    \  Count total{1,false}; // Last factor can be rest itself (least<=rest).\n  \
    \      for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \             it!=divisors_.end()&&*it<=rest / (*it);++it) {\n            const\
    \ auto d=*it;\n            if (rest%d) continue;\n            const auto next=count_from(rest/d,d);\n\
    \            if (next.truncated||next.value>cap_-total.value) { total={cap_,true};break;\
    \ }\n            total.value+=next.value;\n        }\n        if (memo_.size()>=state_limit_)\
    \ throw std::length_error(\"multiplicative partition state budget\");\n      \
    \  memo_.emplace(state,total);\n        return total;\n    }\n\npublic:\n    explicit\
    \ MultiplicativePartitionIndex(U n,U cap=max,std::size_t max_states=250000,\n\
    \                                          U max_trial=1000000):\n        MultiplicativePartitionIndex(trial(n,max_trial),cap,max_states,Direct{})\
    \ {}\n\n    // Each supplied factor must be prime. Repeated factors encode multiplicity.\n\
    \    static MultiplicativePartitionIndex from_prime_factors(\n            std::span<const\
    \ U> primes,U cap=max,std::size_t max_states=250000) {\n        return MultiplicativePartitionIndex({primes.begin(),primes.end()},cap,max_states,Direct{});\n\
    \    }\n\n    U number() const noexcept { return n_; }\n    Count count() { return\
    \ count_from(n_,2); }\n\n    std::optional<std::vector<U>> kth(U rank) {\n   \
    \     if (rank>=cap_||rank>=count().value) return std::nullopt;\n        std::vector<U>\
    \ parts;\n        U rest=n_,least=2;\n        while (rest>1) {\n            U\
    \ selected=rest;\n            for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \                 it!=divisors_.end()&&*it<=rest / (*it);++it) {\n           \
    \     const auto d=*it;\n                if (rest%d) continue;\n             \
    \   const auto ways=count_from(rest/d,d).value;\n                if (rank<ways)\
    \ { selected=d;break; }\n                rank-=ways;\n            }\n        \
    \    parts.push_back(selected);\n            rest/=selected;\n            least=selected;\n\
    \        }\n        return parts;\n    }\n\n    std::optional<U> rank_of(std::span<const\
    \ U> parts) {\n        U rank=0,rest=n_,least=2;\n        for (const auto f:parts)\
    \ {\n            if (f<least||f>rest||rest%f) return std::nullopt;\n         \
    \   for (auto it=std::lower_bound(divisors_.begin(),divisors_.end(),least);\n\
    \                 it!=divisors_.end()&&*it<f&&*it<=rest / (*it);++it) {\n    \
    \            const auto d=*it;\n                if (rest%d) continue;\n      \
    \          const auto ways=count_from(rest/d,d).value;\n                if (ways>=cap_-rank)\
    \ return std::nullopt;\n                rank+=ways;\n            }\n         \
    \   rest/=f;\n            least=f;\n        }\n        return rest==1?std::optional<U>{rank}:std::nullopt;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_multiplicative_partition_index.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 6 \"tests/daily_multiplicative_partition_index.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing V=std::vector<U>;\n\
    \nstatic void literal(U n,U least,V& a,std::vector<V>& result) {\n    if (n==1)\
    \ { result.push_back(a);return; }\n    for (U f=least;f<=n;++f) if (n%f==0) {\n\
    \        a.push_back(f);\n        literal(n/f,f,a,result);\n        a.pop_back();\n\
    \    }\n}\n\nint main() {\n    for (U n=1;n<=2400;++n) {\n        std::vector<V>\
    \ all;\n        V empty;\n        literal(n,2,empty,all);\n        MultiplicativePartitionIndex\
    \ index(n),small(n,5);\n        assert(index.number()==n&&index.count().value==all.size()&&!index.count().truncated);\n\
    \        assert(small.count().value==std::min<std::size_t>(5,all.size()));\n \
    \       assert(small.count().truncated==(all.size()>5));\n        for (std::size_t\
    \ j=0;j<all.size();++j) {\n            assert(index.kth(j)==all[j]&&index.rank_of(all[j])==j);\n\
    \            if (j<5) assert(small.kth(j)==all[j]&&small.rank_of(all[j])==j);\n\
    \            else assert(!small.kth(j)&&!small.rank_of(all[j]));\n        }\n\
    \        assert(!index.kth(all.size())&&!index.rank_of(V{1,n}));\n        assert(!index.rank_of(V{n,2}));\n\
    \    }\n    // If all prime factors are distinct, each set partition makes a single\
    \ product multiset.\n    const V primes{2,3,5,7,11,13,17,19,23};\n    auto squarefree=MultiplicativePartitionIndex::from_prime_factors(primes);\n\
    \    std::array<std::array<U,10>,10> stirling{};\n    stirling[0][0]=1;\n    for\
    \ (unsigned n=1;n<=9;++n)\n        for (unsigned j=1;j<=n;++j) stirling[n][j]=stirling[n-1][j-1]+j*stirling[n-1][j];\n\
    \    U bell=0;\n    for (const auto s:stirling[9]) bell+=s;\n    assert(squarefree.count().value==bell&&!squarefree.count().truncated);\n\
    \    for (U k:{U{0},U{500},bell-1}) assert(squarefree.rank_of(*squarefree.kth(k))==k);\n\
    \    // Powers of two reduce to additive partitions of the exponent.\n    auto\
    \ power=MultiplicativePartitionIndex::from_prime_factors(V(63,2));\n    std::array<U,64>\
    \ counts{};\n    counts[0]=1;\n    for (unsigned part=1;part<=63;++part)\n   \
    \     for (unsigned sum=part;sum<=63;++sum) counts[sum]+=counts[sum-part];\n \
    \   assert(power.number()==(U{1}<<63)&&power.count().value==counts[63]&&!power.count().truncated);\n\
    \    assert(power.kth(0)==V(63,2)&&power.kth(counts[63]-1)==V{U{1}<<63});\n  \
    \  const U large_prime=18446744073709551557ULL;\n    auto prime=MultiplicativePartitionIndex::from_prime_factors(V{large_prime});\n\
    \    assert(prime.count().value==1&&prime.kth(0)==V{large_prime});\n    try {\
    \ (void)MultiplicativePartitionIndex::from_prime_factors(V{2,large_prime});assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    try { (void)MultiplicativePartitionIndex(large_prime,100,100,11);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)MultiplicativePartitionIndex(48,100,1).count();assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)MultiplicativePartitionIndex(0);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/math/MultiplicativePartitionIndex.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing V=std::vector<U>;\n\nstatic void literal(U n,U least,V&\
    \ a,std::vector<V>& result) {\n    if (n==1) { result.push_back(a);return; }\n\
    \    for (U f=least;f<=n;++f) if (n%f==0) {\n        a.push_back(f);\n       \
    \ literal(n/f,f,a,result);\n        a.pop_back();\n    }\n}\n\nint main() {\n\
    \    for (U n=1;n<=2400;++n) {\n        std::vector<V> all;\n        V empty;\n\
    \        literal(n,2,empty,all);\n        MultiplicativePartitionIndex index(n),small(n,5);\n\
    \        assert(index.number()==n&&index.count().value==all.size()&&!index.count().truncated);\n\
    \        assert(small.count().value==std::min<std::size_t>(5,all.size()));\n \
    \       assert(small.count().truncated==(all.size()>5));\n        for (std::size_t\
    \ j=0;j<all.size();++j) {\n            assert(index.kth(j)==all[j]&&index.rank_of(all[j])==j);\n\
    \            if (j<5) assert(small.kth(j)==all[j]&&small.rank_of(all[j])==j);\n\
    \            else assert(!small.kth(j)&&!small.rank_of(all[j]));\n        }\n\
    \        assert(!index.kth(all.size())&&!index.rank_of(V{1,n}));\n        assert(!index.rank_of(V{n,2}));\n\
    \    }\n    // If all prime factors are distinct, each set partition makes a single\
    \ product multiset.\n    const V primes{2,3,5,7,11,13,17,19,23};\n    auto squarefree=MultiplicativePartitionIndex::from_prime_factors(primes);\n\
    \    std::array<std::array<U,10>,10> stirling{};\n    stirling[0][0]=1;\n    for\
    \ (unsigned n=1;n<=9;++n)\n        for (unsigned j=1;j<=n;++j) stirling[n][j]=stirling[n-1][j-1]+j*stirling[n-1][j];\n\
    \    U bell=0;\n    for (const auto s:stirling[9]) bell+=s;\n    assert(squarefree.count().value==bell&&!squarefree.count().truncated);\n\
    \    for (U k:{U{0},U{500},bell-1}) assert(squarefree.rank_of(*squarefree.kth(k))==k);\n\
    \    // Powers of two reduce to additive partitions of the exponent.\n    auto\
    \ power=MultiplicativePartitionIndex::from_prime_factors(V(63,2));\n    std::array<U,64>\
    \ counts{};\n    counts[0]=1;\n    for (unsigned part=1;part<=63;++part)\n   \
    \     for (unsigned sum=part;sum<=63;++sum) counts[sum]+=counts[sum-part];\n \
    \   assert(power.number()==(U{1}<<63)&&power.count().value==counts[63]&&!power.count().truncated);\n\
    \    assert(power.kth(0)==V(63,2)&&power.kth(counts[63]-1)==V{U{1}<<63});\n  \
    \  const U large_prime=18446744073709551557ULL;\n    auto prime=MultiplicativePartitionIndex::from_prime_factors(V{large_prime});\n\
    \    assert(prime.count().value==1&&prime.kth(0)==V{large_prime});\n    try {\
    \ (void)MultiplicativePartitionIndex::from_prime_factors(V{2,large_prime});assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    try { (void)MultiplicativePartitionIndex(large_prime,100,100,11);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)MultiplicativePartitionIndex(48,100,1).count();assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)MultiplicativePartitionIndex(0);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/math/MultiplicativePartitionIndex.hpp
  isVerificationFile: false
  path: tests/daily_multiplicative_partition_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_multiplicative_partition_index.cpp
layout: document
redirect_from:
- /library/tests/daily_multiplicative_partition_index.cpp
- /library/tests/daily_multiplicative_partition_index.cpp.html
title: tests/daily_multiplicative_partition_index.cpp
---
