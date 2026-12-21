---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/WeightedReservoir.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u975E\u5FA9\u5143\u30EA\u30B6\u30FC\u30D0\u30B5\
      \u30F3\u30D7\u30EA\u30F3\u30B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/WeightedReservoir.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/WeightedReservoir.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Mergeable exponential-race sample without replacement. IDs must be globally\
    \ unique.\nclass WeightedReservoir {\n    using R=long double;\n    using Id=std::uint64_t;\n\
    \    struct Entry {\n        R key;\n        Id id;\n        bool operator<(const\
    \ Entry& other) const noexcept {\n            return key<other.key||(key==other.key&&id<other.id);\n\
    \        }\n    };\n\n    std::size_t capacity_;\n    std::vector<Entry> heap_;\n\
    \n    static void check_weight(R weight) {\n        if (!std::isfinite(weight)||!(weight>=0))\n\
    \            throw std::invalid_argument(\"invalid reservoir weight\");\n    }\n\
    \n    bool keep(Entry e) {\n        if (!capacity_) return false;\n        if\
    \ (heap_.size()==capacity_) {\n            if (!(e<heap_.front())) return false;\n\
    \            std::pop_heap(heap_.begin(),heap_.end());\n            heap_.back()=e;\n\
    \        } else heap_.push_back(e);\n        std::push_heap(heap_.begin(),heap_.end());\n\
    \        return true;\n    }\n\n    bool positive_item(Id id,R weight,R unit)\
    \ {\n        return keep({std::log(-std::log(unit))-std::log(weight),id});\n \
    \   }\n\npublic:\n    explicit WeightedReservoir(std::size_t k):capacity_(k) {}\n\
    \    std::size_t capacity() const noexcept { return capacity_; }\n    std::size_t\
    \ size() const noexcept { return heap_.size(); }\n\n    // Each item uses one\
    \ independent open-unit uniform variate.\n    bool consider(Id id,R weight,R unit)\
    \ {\n        check_weight(weight);\n        if (!(unit>0&&unit<1)) throw std::invalid_argument(\"\
    reservoir unit must lie in (0,1)\");\n        return weight&&capacity_?positive_item(id,weight,unit):false;\n\
    \    }\n\n    template<class URBG>\n    bool sample(Id id,R weight,URBG& engine)\
    \ {\n        check_weight(weight);\n        if (!weight||!capacity_) return false;\n\
    \        // 52-bit uniform ticket converted to the midpoint of a cell, not an\
    \ endpoint.\n        const auto ticket=std::uniform_int_distribution<Id>(0,(Id{1}<<52)-1)(engine);\n\
    \        const R unit=std::ldexp(static_cast<R>(ticket)+0.5L,-52);\n        return\
    \ positive_item(id,weight,unit);\n    }\n\n    void merge(const WeightedReservoir&\
    \ other) {\n        if (this==&other||capacity_!=other.capacity_)\n          \
    \  throw std::invalid_argument(\"reservoir merge needs disjoint equal-capacity\
    \ populations\");\n        for (const auto e:other.heap_) keep(e);\n    }\n\n\
    \    std::vector<Id> ordered_ids() const {\n        auto entries=heap_;\n    \
    \    std::sort(entries.begin(),entries.end());\n        std::vector<Id> ids;\n\
    \        ids.reserve(entries.size());\n        for (const auto e:entries) ids.push_back(e.id);\n\
    \        return ids;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_weighted_reservoir.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <limits>\n#line 6 \"tests/daily_weighted_reservoir.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing R=long double;\n\
    \nint main() {\n    std::mt19937_64 rng(9698358);\n    for (unsigned z=0;z<3500;++z)\
    \ {\n        const unsigned k=rng()%47,n=rng()%96;\n        WeightedReservoir\
    \ single(k),left(k),right(k),third(k);\n        std::vector<std::pair<R,U>> priorities;\n\
    \        for (U i=0;i<n;++i) {\n            const R w=rng()%120;\n           \
    \ const R unit=(1+rng()%99999)/100000.L;\n            single.consider(i,w,unit);\n\
    \            (i%3==0?left:i%3==1?right:third).consider(i,w,unit);\n          \
    \  if (w) priorities.emplace_back(-std::log(unit)/w,i);\n        }\n        std::sort(priorities.begin(),priorities.end());\n\
    \        std::vector<U> oracle;\n        for (unsigned j=0;j<k&&j<priorities.size();++j)\
    \ oracle.push_back(priorities[j].second);\n        left.merge(right);\n      \
    \  left.merge(third);\n        assert(left.size()==oracle.size()&&left.ordered_ids()==oracle&&single.ordered_ids()==oracle);\n\
    \    }\n    WeightedReservoir tiny(2);\n    const R largest=std::numeric_limits<R>::max(),smallest=std::numeric_limits<R>::denorm_min();\n\
    \    tiny.consider(7,smallest,0.25L);\n    tiny.consider(8,largest,0.25L);\n \
    \   tiny.consider(9,1,0.25L);\n    assert((tiny.ordered_ids()==std::vector<U>{8,9}));\n\
    \    WeightedReservoir ties(3),part(3);\n    ties.consider(5,8,0.5L);ties.consider(3,8,0.5L);ties.consider(4,8,0.5L);\n\
    \    part.consider(0,8,0.5L);part.consider(7,8,0.5L);\n    ties.merge(part);\n\
    \    assert((ties.ordered_ids()==std::vector<U>{0,3,4}));\n    try { ties.merge(ties);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { ties.merge(WeightedReservoir(4));assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { ties.consider(11,3,1);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { ties.sample(11,-1,rng);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n\n    // Successive-draw probability\
    \ for ordered i,j is w_i/W * w_j/(W-w_i).\n    std::array<std::array<unsigned,3>,3>\
    \ counts{};\n    const std::array<R,3> w{1,3,6};\n    constexpr int trials=160000;\n\
    \    for (int z=0;z<trials;++z) {\n        WeightedReservoir sample(2);\n    \
    \    for (U i=0;i<w.size();++i) sample.sample(i,w[i],rng);\n        const auto\
    \ ids=sample.ordered_ids();\n        assert(ids.size()==2&&ids[0]!=ids[1]);\n\
    \        ++counts[ids[0]][ids[1]];\n    }\n    for (unsigned i=0;i<3;++i) for\
    \ (unsigned j=0;j<3;++j) if (i!=j) {\n        const auto expected=w[i]*w[j]/(10*(10-w[i]));\n\
    \        assert(std::abs(static_cast<R>(counts[i][j])/trials-expected)<0.007L);\n\
    \    }\n}\n"
  code: "#include \"../daily/math/WeightedReservoir.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing R=long double;\n\nint main() {\n    std::mt19937_64\
    \ rng(9698358);\n    for (unsigned z=0;z<3500;++z) {\n        const unsigned k=rng()%47,n=rng()%96;\n\
    \        WeightedReservoir single(k),left(k),right(k),third(k);\n        std::vector<std::pair<R,U>>\
    \ priorities;\n        for (U i=0;i<n;++i) {\n            const R w=rng()%120;\n\
    \            const R unit=(1+rng()%99999)/100000.L;\n            single.consider(i,w,unit);\n\
    \            (i%3==0?left:i%3==1?right:third).consider(i,w,unit);\n          \
    \  if (w) priorities.emplace_back(-std::log(unit)/w,i);\n        }\n        std::sort(priorities.begin(),priorities.end());\n\
    \        std::vector<U> oracle;\n        for (unsigned j=0;j<k&&j<priorities.size();++j)\
    \ oracle.push_back(priorities[j].second);\n        left.merge(right);\n      \
    \  left.merge(third);\n        assert(left.size()==oracle.size()&&left.ordered_ids()==oracle&&single.ordered_ids()==oracle);\n\
    \    }\n    WeightedReservoir tiny(2);\n    const R largest=std::numeric_limits<R>::max(),smallest=std::numeric_limits<R>::denorm_min();\n\
    \    tiny.consider(7,smallest,0.25L);\n    tiny.consider(8,largest,0.25L);\n \
    \   tiny.consider(9,1,0.25L);\n    assert((tiny.ordered_ids()==std::vector<U>{8,9}));\n\
    \    WeightedReservoir ties(3),part(3);\n    ties.consider(5,8,0.5L);ties.consider(3,8,0.5L);ties.consider(4,8,0.5L);\n\
    \    part.consider(0,8,0.5L);part.consider(7,8,0.5L);\n    ties.merge(part);\n\
    \    assert((ties.ordered_ids()==std::vector<U>{0,3,4}));\n    try { ties.merge(ties);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { ties.merge(WeightedReservoir(4));assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { ties.consider(11,3,1);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { ties.sample(11,-1,rng);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n\n    // Successive-draw probability\
    \ for ordered i,j is w_i/W * w_j/(W-w_i).\n    std::array<std::array<unsigned,3>,3>\
    \ counts{};\n    const std::array<R,3> w{1,3,6};\n    constexpr int trials=160000;\n\
    \    for (int z=0;z<trials;++z) {\n        WeightedReservoir sample(2);\n    \
    \    for (U i=0;i<w.size();++i) sample.sample(i,w[i],rng);\n        const auto\
    \ ids=sample.ordered_ids();\n        assert(ids.size()==2&&ids[0]!=ids[1]);\n\
    \        ++counts[ids[0]][ids[1]];\n    }\n    for (unsigned i=0;i<3;++i) for\
    \ (unsigned j=0;j<3;++j) if (i!=j) {\n        const auto expected=w[i]*w[j]/(10*(10-w[i]));\n\
    \        assert(std::abs(static_cast<R>(counts[i][j])/trials-expected)<0.007L);\n\
    \    }\n}\n"
  dependsOn:
  - daily/math/WeightedReservoir.hpp
  isVerificationFile: false
  path: tests/daily_weighted_reservoir.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_reservoir.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_reservoir.cpp
- /library/tests/daily_weighted_reservoir.cpp.html
title: tests/daily_weighted_reservoir.cpp
---
