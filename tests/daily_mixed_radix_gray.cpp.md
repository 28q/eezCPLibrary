---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/MixedRadixGrayCode.hpp
    title: "\u6DF7\u5408\u57FA\u6570\u306E Gray \u9806\u5217\u6319\u30FB\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/MixedRadixGrayCode.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MixedRadixGrayCode.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass MixedRadixGrayCode {\n  \
    \  using U=std::uint64_t;\n    static constexpr U max=std::numeric_limits<U>::max();\n\
    \    std::vector<U> radices_;\n    std::vector<std::optional<U>> prefix_;\n\n\
    public:\n    struct Step { std::size_t index; U before,after; };\n\n    class\
    \ Cursor {\n        struct Axis { std::size_t index; U last; bool up; };\n   \
    \     std::vector<U> digits_;\n        std::vector<Axis> axes_;\n        std::vector<std::size_t>\
    \ focus_;\n\n        explicit Cursor(std::span<const U> radices):digits_(radices.size())\
    \ {\n            for (std::size_t i=0;i<radices.size();++i)\n                if\
    \ (radices[i]>1) axes_.push_back({i,radices[i]-1,true});\n            focus_.resize(axes_.size()+1);\n\
    \            std::iota(focus_.begin(),focus_.end(),std::size_t{0});\n        }\n\
    \        friend class MixedRadixGrayCode;\n\n    public:\n        const auto&\
    \ digits() const noexcept { return digits_; }\n\n        // The current all-zero\
    \ tuple is available before the first call to next().\n        std::optional<Step>\
    \ next() {\n            const auto j=focus_.front();\n            if (j==axes_.size())\
    \ return std::nullopt;\n            focus_.front()=0;\n            auto& axis=axes_[j];\n\
    \            auto& cell=digits_[axis.index];\n            const U old=cell;\n\
    \            if (axis.up) ++cell;\n            else --cell;\n            if (!cell||cell==axis.last)\
    \ {\n                axis.up=!axis.up;\n                focus_[j]=focus_[j+1];\n\
    \                focus_[j+1]=j+1;\n            }\n            return Step{axis.index,old,cell};\n\
    \        }\n    };\n\n    explicit MixedRadixGrayCode(std::vector<U> radices):radices_(std::move(radices))\
    \ {\n        prefix_.reserve(radices_.size()+1);\n        prefix_.push_back(1);\n\
    \        for (const auto r:radices_) {\n            if (!r) throw std::invalid_argument(\"\
    mixed radix must be positive\");\n            const auto p=prefix_.back();\n \
    \           if (p&&*p<=max/r) prefix_.push_back(*p*r);\n            else prefix_.push_back(std::nullopt);\n\
    \        }\n    }\n\n    const auto& radices() const noexcept { return radices_;\
    \ }\n    std::optional<U> size() const noexcept { return prefix_.back(); }\n \
    \   Cursor cursor() const { return Cursor(radices_); }\n\n    // Coordinate zero\
    \ is the fastest axis in the reflected order.\n    std::optional<std::vector<U>>\
    \ kth(U k) const {\n        if (size()&&k>=*size()) return std::nullopt;\n   \
    \     std::vector<U> digits(radices_.size());\n        for (std::size_t i=digits.size();i-->0;)\
    \ {\n            if (!prefix_[i]) continue; // This axis is still in its first\
    \ block.\n            const U stride=*prefix_[i];\n            const U digit=k/stride,position=k%stride;\n\
    \            digits[i]=digit;\n            k=digit%2?stride-1-position:position;\n\
    \        }\n        return digits;\n    }\n\n    // Empty if the tuple is invalid\
    \ or its rank is not representable in uint64_t.\n    std::optional<U> rank_of(std::span<const\
    \ U> digits) const {\n        if (digits.size()!=radices_.size()) return std::nullopt;\n\
    \        U rank=0;\n        for (std::size_t i=0;i<digits.size();++i) {\n    \
    \        const auto digit=digits[i];\n            if (digit>=radices_[i]) return\
    \ std::nullopt;\n            if (!digit) continue;\n            if (!prefix_[i])\
    \ return std::nullopt;\n            const U stride=*prefix_[i];\n            const\
    \ U position=digit%2?stride-1-rank:rank;\n            if (digit>(max-position)/stride)\
    \ return std::nullopt;\n            rank=digit*stride+position;\n        }\n \
    \       return rank;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_mixed_radix_gray.cpp\"\
    \n#include <cassert>\n#line 4 \"tests/daily_mixed_radix_gray.cpp\"\n#include <random>\n\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing V=std::vector<U>;\n\
    \nstatic std::vector<V> reflected(const V& radices) {\n    std::vector<V> result(1);\n\
    \    for (const auto r:radices) {\n        const auto lower=std::move(result);\n\
    \        result.clear();\n        for (U d=0;d<r;++d)\n            for (std::size_t\
    \ i=0;i<lower.size();++i) {\n                auto x=lower[d%2?lower.size()-1-i:i];\n\
    \                x.push_back(d);\n                result.push_back(std::move(x));\n\
    \            }\n    }\n    return result;\n}\n\nint main() {\n    std::mt19937\
    \ rng(996178);\n    U count=0;\n    for (unsigned trial=0;trial<2500;++trial)\
    \ {\n        V radices(rng()%7);\n        for (auto& x:radices) x=1+rng()%5;\n\
    \        const MixedRadixGrayCode plan(radices);\n        const auto oracle=reflected(radices);\n\
    \        assert(plan.size()==oracle.size());\n        auto cursor=plan.cursor();\n\
    \        for (U i=0;i<oracle.size();++i) {\n            ++count;\n           \
    \ assert(cursor.digits()==oracle[i]);\n            assert(plan.kth(i)==oracle[i]&&plan.rank_of(oracle[i])==i);\n\
    \            const auto next=cursor.next();\n            if (i+1==oracle.size())\
    \ assert(!next);\n            else {\n                assert(next&&next->before==oracle[i][next->index]&&next->after==oracle[i+1][next->index]);\n\
    \                assert(next->before+1==next->after||next->after+1==next->before);\n\
    \                for (std::size_t j=0;j<radices.size();++j)\n                \
    \    if (j!=next->index) assert(oracle[i][j]==oracle[i+1][j]);\n            }\n\
    \        }\n        assert(!cursor.next()&&!plan.kth(oracle.size()));\n    }\n\
    \    assert(count>300000);\n    const auto max=std::numeric_limits<U>::max();\n\
    \    const MixedRadixGrayCode exact({U{1}<<63,2});\n    assert(!exact.size()&&exact.kth(max)==V({0,1})&&exact.rank_of(V{0,1})==max);\n\
    \    const MixedRadixGrayCode wide({max,max,max,2,3});\n    assert(!wide.size()&&wide.kth(max)==V({max-1,1,0,0,0}));\n\
    \    assert(wide.rank_of(V{max-1,1,0,0,0})==max);\n    assert(!wide.rank_of(V{0,0,1,0,0}));\n\
    \    assert(!wide.rank_of(V{max,0,0,0,0}));\n    std::mt19937_64 wide_rng(8267154);\n\
    \    for (int z=0;z<5000;++z) {\n        V radices;\n        for (int i=0;i<8;++i)\
    \ radices.push_back(wide_rng()|1);\n        const MixedRadixGrayCode plan(radices);\n\
    \        const auto k=wide_rng();\n        const auto tuple=plan.kth(k);\n   \
    \     assert(tuple&&plan.rank_of(*tuple)==k);\n    }\n    const MixedRadixGrayCode\
    \ singleton({1,1,1});\n    auto cursor=singleton.cursor();\n    assert(cursor.digits()==V(3)&&!cursor.next()&&!cursor.next());\n\
    \    try { (void)MixedRadixGrayCode({1,0});assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/math/MixedRadixGrayCode.hpp\"\n#include <cassert>\n#include\
    \ <limits>\n#include <random>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using V=std::vector<U>;\n\nstatic std::vector<V> reflected(const V& radices) {\n\
    \    std::vector<V> result(1);\n    for (const auto r:radices) {\n        const\
    \ auto lower=std::move(result);\n        result.clear();\n        for (U d=0;d<r;++d)\n\
    \            for (std::size_t i=0;i<lower.size();++i) {\n                auto\
    \ x=lower[d%2?lower.size()-1-i:i];\n                x.push_back(d);\n        \
    \        result.push_back(std::move(x));\n            }\n    }\n    return result;\n\
    }\n\nint main() {\n    std::mt19937 rng(996178);\n    U count=0;\n    for (unsigned\
    \ trial=0;trial<2500;++trial) {\n        V radices(rng()%7);\n        for (auto&\
    \ x:radices) x=1+rng()%5;\n        const MixedRadixGrayCode plan(radices);\n \
    \       const auto oracle=reflected(radices);\n        assert(plan.size()==oracle.size());\n\
    \        auto cursor=plan.cursor();\n        for (U i=0;i<oracle.size();++i) {\n\
    \            ++count;\n            assert(cursor.digits()==oracle[i]);\n     \
    \       assert(plan.kth(i)==oracle[i]&&plan.rank_of(oracle[i])==i);\n        \
    \    const auto next=cursor.next();\n            if (i+1==oracle.size()) assert(!next);\n\
    \            else {\n                assert(next&&next->before==oracle[i][next->index]&&next->after==oracle[i+1][next->index]);\n\
    \                assert(next->before+1==next->after||next->after+1==next->before);\n\
    \                for (std::size_t j=0;j<radices.size();++j)\n                \
    \    if (j!=next->index) assert(oracle[i][j]==oracle[i+1][j]);\n            }\n\
    \        }\n        assert(!cursor.next()&&!plan.kth(oracle.size()));\n    }\n\
    \    assert(count>300000);\n    const auto max=std::numeric_limits<U>::max();\n\
    \    const MixedRadixGrayCode exact({U{1}<<63,2});\n    assert(!exact.size()&&exact.kth(max)==V({0,1})&&exact.rank_of(V{0,1})==max);\n\
    \    const MixedRadixGrayCode wide({max,max,max,2,3});\n    assert(!wide.size()&&wide.kth(max)==V({max-1,1,0,0,0}));\n\
    \    assert(wide.rank_of(V{max-1,1,0,0,0})==max);\n    assert(!wide.rank_of(V{0,0,1,0,0}));\n\
    \    assert(!wide.rank_of(V{max,0,0,0,0}));\n    std::mt19937_64 wide_rng(8267154);\n\
    \    for (int z=0;z<5000;++z) {\n        V radices;\n        for (int i=0;i<8;++i)\
    \ radices.push_back(wide_rng()|1);\n        const MixedRadixGrayCode plan(radices);\n\
    \        const auto k=wide_rng();\n        const auto tuple=plan.kth(k);\n   \
    \     assert(tuple&&plan.rank_of(*tuple)==k);\n    }\n    const MixedRadixGrayCode\
    \ singleton({1,1,1});\n    auto cursor=singleton.cursor();\n    assert(cursor.digits()==V(3)&&!cursor.next()&&!cursor.next());\n\
    \    try { (void)MixedRadixGrayCode({1,0});assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/math/MixedRadixGrayCode.hpp
  isVerificationFile: false
  path: tests/daily_mixed_radix_gray.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_mixed_radix_gray.cpp
layout: document
redirect_from:
- /library/tests/daily_mixed_radix_gray.cpp
- /library/tests/daily_mixed_radix_gray.cpp.html
title: tests/daily_mixed_radix_gray.cpp
---
