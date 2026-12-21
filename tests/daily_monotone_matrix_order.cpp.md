---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MonotoneMatrixOrder.hpp
    title: "\u884C\u30FB\u5217\u5358\u8ABF\u884C\u5217\u306E\u9806\u4F4D\u3068\u7B2C\
      \ k \u8981\u7D20"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MonotoneMatrixOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneMatrixOrder.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Access, class Less = std::less<>>\nclass MonotoneMatrixOrder\
    \ {\n    using U = std::uint64_t;\npublic:\n    using Value = std::remove_cvref_t<std::invoke_result_t<const\
    \ Access&, std::size_t, std::size_t>>;\n    struct Cell {\n        std::size_t\
    \ row, column;\n    };\n    struct Rank {\n        U less, equal;\n        std::optional<Cell>\
    \ first_equal;\n    };\n    struct Selection {\n        Value value;\n       \
    \ Rank ranks;\n    };\n\n    MonotoneMatrixOrder(std::size_t rows, std::size_t\
    \ columns, Access access, Less less = {})\n        : access_(std::move(access)),\
    \ less_(std::move(less)),\n          h_(std::min(rows,columns)), w_(std::max(rows,columns)),\
    \ transpose_(rows > columns) {\n        if (h_ && w_ > std::numeric_limits<U>::max()\
    \ / h_)\n            throw std::length_error(\"MonotoneMatrixOrder size\");\n\
    \    }\n\n    U size() const { return static_cast<U>(h_) * w_; }\n\n    U count_less(const\
    \ Value& bound) const { return cut<false>(bound); }\n\n    U count_band(const\
    \ Value& low, const Value& high) const {\n        if (less_(high,low)) return\
    \ 0;\n        return cut<true>(high) - cut<false>(low);\n    }\n\n    Rank rank(const\
    \ Value& bound) const {\n        std::vector<std::size_t> lower(h_), upper(h_);\n\
    \        const auto a = cut<false>(bound,&lower), b = cut<true>(bound,&upper);\n\
    \        return summarize(a,b,lower,upper);\n    }\n\n    std::optional<Selection>\
    \ kth(U k) const {\n        if (k >= size()) return std::nullopt;\n        std::vector<std::size_t>\
    \ start(h_,0), stop(h_,w_), lower(h_), upper(h_);\n        struct Candidate {\
    \ Value value; U weight; };\n        std::vector<Candidate> pivots;\n        pivots.reserve(h_);\n\
    \        while (true) {\n            pivots.clear();\n            U active = 0;\n\
    \            for (std::size_t i = 0; i < h_; ++i) if (start[i] < stop[i]) {\n\
    \                const auto width = stop[i] - start[i];\n                pivots.push_back({get(i,start[i]+width/2),\
    \ static_cast<U>(width)});\n                active += width;\n            }\n\
    \            std::sort(pivots.begin(),pivots.end(),[&](const Candidate& a,const\
    \ Candidate& b) {\n                return less_(a.value,b.value);\n          \
    \  });\n            U cumulative = 0;\n            std::size_t p = 0;\n      \
    \      while ((cumulative += pivots[p].weight) <= active/2) ++p;\n           \
    \ const auto& pivot = pivots[p].value;\n\n            const U a = cut<false>(pivot,&lower),\
    \ b = cut<true>(pivot,&upper);\n            if (k < a) {\n                for\
    \ (std::size_t i = 0; i < h_; ++i) stop[i] = std::max(start[i],std::min(stop[i],lower[i]));\n\
    \            } else if (k >= b) {\n                for (std::size_t i = 0; i <\
    \ h_; ++i) start[i] = std::min(stop[i],std::max(start[i],upper[i]));\n       \
    \     } else {\n                auto ranks = summarize(a,b,lower,upper);\n   \
    \             // Equivalent values under Less need not be identical; return the\
    \ witness's value.\n                const auto witness = *ranks.first_equal;\n\
    \                return Selection{std::invoke(access_,witness.row,witness.column),ranks};\n\
    \            }\n        }\n    }\n\nprivate:\n    Access access_;\n    Less less_;\n\
    \    std::size_t h_, w_;\n    bool transpose_;\n\n    decltype(auto) get(std::size_t\
    \ i, std::size_t j) const {\n        return transpose_ ? std::invoke(access_,j,i)\
    \ : std::invoke(access_,i,j);\n    }\n\n    template<bool Inclusive>\n    U cut(const\
    \ Value& value, std::vector<std::size_t>* boundary = nullptr) const {\n      \
    \  if (!h_) return 0;\n        const auto before = [&](std::size_t i,std::size_t\
    \ j) {\n            if constexpr (Inclusive) return !less_(value,get(i,j));\n\
    \            else return less_(get(i,j),value);\n        };\n        U sum = 0;\n\
    \        std::size_t reach = w_;\n        const bool bisect = static_cast<std::size_t>(std::bit_width(w_))\
    \ <= w_/h_;\n        for (std::size_t i = 0; i < h_; ++i) {\n            if (bisect)\
    \ {\n                std::size_t lo = 0, hi = reach;\n                while (lo\
    \ < hi) {\n                    const auto m = lo+(hi-lo)/2;\n                \
    \    if (before(i,m)) lo = m+1;\n                    else hi = m;\n          \
    \      }\n                reach = lo;\n            } else {\n                while\
    \ (reach && !before(i,reach-1)) --reach;\n            }\n            if (boundary)\
    \ (*boundary)[i] = reach;\n            sum += reach;\n        }\n        return\
    \ sum;\n    }\n\n    Rank summarize(U a, U b, const std::vector<std::size_t>&\
    \ lower,\n                   const std::vector<std::size_t>& upper) const {\n\
    \        Rank answer{a,b-a,std::nullopt};\n        for (std::size_t i = 0; i <\
    \ h_; ++i) if (lower[i] < upper[i]) {\n            const Cell c = transpose_ ?\
    \ Cell{lower[i],i} : Cell{i,lower[i]};\n            if (!answer.first_equal ||\
    \ std::pair{c.row,c.column} <\n                std::pair{answer.first_equal->row,answer.first_equal->column})\
    \ answer.first_equal = c;\n        }\n        return answer;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 3 \"tests/daily_monotone_matrix_order.cpp\"\n#include\
    \ <array>\n#include <cassert>\n#line 9 \"tests/daily_monotone_matrix_order.cpp\"\
    \n#include <random>\n#line 12 \"tests/daily_monotone_matrix_order.cpp\"\n\nusing\
    \ eez::daily::MonotoneMatrixOrder;\nusing I = std::int64_t;\nusing U = std::uint64_t;\n\
    \ntemplate<class Matrix, class Less>\nvoid verify(const Matrix& a, const Less&\
    \ less, std::mt19937& gen, bool exhaustive) {\n    const auto h = a.size(), w\
    \ = a.front().size();\n    const MonotoneMatrixOrder ds(h,w,[&](std::size_t i,std::size_t\
    \ j) { return a[i][j]; },less);\n    std::vector<I> flat;\n    for (const auto&\
    \ row : a) flat.insert(flat.end(),row.begin(),row.end());\n    std::sort(flat.begin(),flat.end(),less);\n\
    \    assert(ds.size() == flat.size());\n    assert(!ds.kth(flat.size()));\n  \
    \  for (std::size_t t = 0; t < (exhaustive ? flat.size() : 13); ++t) {\n     \
    \   const auto k = exhaustive ? t : gen()%flat.size();\n        const auto selected\
    \ = ds.kth(k);\n        assert(selected && selected->value == flat[k]);\n    \
    \    const I bound = flat[k];\n        const auto lo = std::lower_bound(flat.begin(),flat.end(),bound,less);\n\
    \        const auto hi = std::upper_bound(flat.begin(),flat.end(),bound,less);\n\
    \        const auto rank = ds.rank(bound);\n        assert(rank.less == static_cast<U>(lo-flat.begin())\
    \ && rank.equal == static_cast<U>(hi-lo));\n        assert(ds.count_less(bound)\
    \ == rank.less && ds.count_band(bound,bound) == rank.equal);\n        assert(selected->ranks.less\
    \ == rank.less && selected->ranks.equal == rank.equal);\n        for (std::size_t\
    \ i = 0; i < h; ++i) {\n            auto f = std::find(a[i].begin(),a[i].end(),bound);\n\
    \            if (f == a[i].end()) continue;\n            const auto j = static_cast<std::size_t>(f-a[i].begin());\n\
    \            assert(rank.first_equal->row == i && rank.first_equal->column ==\
    \ j);\n            assert(selected->ranks.first_equal->row == i && selected->ranks.first_equal->column\
    \ == j);\n            break;\n        }\n        I low = static_cast<I>(gen()%300)-150,\
    \ high = static_cast<I>(gen()%300)-150;\n        if (less(high,low) && t%3) std::swap(low,high);\n\
    \        const auto expected = std::count_if(flat.begin(),flat.end(),[&](I x)\
    \ {\n            return !less(x,low) && !less(high,x);\n        });\n        assert(ds.count_band(low,high)\
    \ == static_cast<U>(expected));\n    }\n}\n\nint main() {\n    std::mt19937 gen(865688);\n\
    \    for (int code = 0; code < 19683; ++code) {\n        auto m = code;\n    \
    \    std::array<std::array<I,3>,3> a{};\n        for (auto& row : a) for (auto&\
    \ x : row) x = m%3, m /= 3;\n        bool valid = true;\n        for (unsigned\
    \ i = 0; i < 3; ++i) for (unsigned j = 0; j < 3; ++j)\n            valid &= (!i\
    \ || a[i-1][j] <= a[i][j]) && (!j || a[i][j-1] <= a[i][j]);\n        if (valid)\
    \ verify(a,std::less<>{},gen,true);\n    }\n    for (unsigned t = 0; t < 1500;\
    \ ++t) {\n        const auto h = 1u + gen()%25, w = 1u + gen()%31;\n        std::vector<std::vector<I>>\
    \ a(h,std::vector<I>(w));\n        for (std::size_t i = 0; i < h; ++i) for (std::size_t\
    \ j = 0; j < w; ++j) {\n            I x = -100;\n            if (i) x = std::max(x,a[i-1][j]);\n\
    \            if (j) x = std::max(x,a[i][j-1]);\n            a[i][j] = x + static_cast<I>(gen()%9);\n\
    \        }\n        if (t%2) {\n            for (auto& row : a) for (auto& x :\
    \ row) x = -x;\n            verify(a,std::greater<>{},gen,false);\n        } else\
    \ verify(a,std::less<>{},gen,false);\n    }\n\n    struct Key { unsigned group,\
    \ unrelated; };\n    const MonotoneMatrixOrder grouped(12,3,\n            [](auto\
    \ i,auto j) { return Key{static_cast<unsigned>(i/2+j),\n                static_cast<unsigned>(10*i+j)};\
    \ },\n            [](const Key& a,const Key& b) { return a.group < b.group; });\n\
    \    const auto result = grouped.kth(14);\n    assert(result->value.group == 3\
    \ && result->value.unrelated == 22);\n    assert(result->ranks.first_equal->row\
    \ == 2 && result->ranks.first_equal->column == 2);\n    assert(result->ranks.less\
    \ == 12 && result->ranks.equal == 6);\n\n    const MonotoneMatrixOrder empty(42,0,[](auto,auto)\
    \ { assert(false); return 1; });\n    assert(empty.size() == 0 && empty.count_band(0,1)\
    \ == 0 && !empty.kth(0));\n    assert(!empty.rank(1).first_equal);\n    const\
    \ auto width = std::numeric_limits<std::size_t>::max();\n    const MonotoneMatrixOrder\
    \ ultra_wide(1,width,[](auto,auto j) { return static_cast<U>(j); });\n    assert(ultra_wide.count_band(0,width)\
    \ == width);\n    assert(ultra_wide.kth(width-1)->value == width-1);\n    assert(ultra_wide.kth(0)->value\
    \ == 0);\n\n    if constexpr (sizeof(std::size_t) >= sizeof(U)) {\n        try\
    \ {\n            (void)MonotoneMatrixOrder(width,2,[](auto,auto) { return 0; });\n\
    \            assert(false);\n        } catch (const std::length_error&) {}\n \
    \       std::size_t calls = 0;\n        const std::size_t n = width/4;\n     \
    \   const MonotoneMatrixOrder ultra_tall(n,3,[&](auto i,auto j) {\n          \
    \  ++calls;\n            return static_cast<U>(i)*3+j;\n        });\n        const\
    \ auto middle = ultra_tall.size()/2;\n        const auto witness = ultra_tall.kth(middle);\n\
    \        assert(witness->value == middle && witness->ranks.less == middle);\n\
    \        assert(witness->ranks.first_equal->row == middle/3 && witness->ranks.first_equal->column\
    \ == middle%3);\n        assert(calls < 30000);\n    }\n}\n"
  code: "#include \"../daily/algorithm/MonotoneMatrixOrder.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <random>\n#include <stdexcept>\n\
    #include <vector>\n\nusing eez::daily::MonotoneMatrixOrder;\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\n\ntemplate<class Matrix, class Less>\nvoid verify(const\
    \ Matrix& a, const Less& less, std::mt19937& gen, bool exhaustive) {\n    const\
    \ auto h = a.size(), w = a.front().size();\n    const MonotoneMatrixOrder ds(h,w,[&](std::size_t\
    \ i,std::size_t j) { return a[i][j]; },less);\n    std::vector<I> flat;\n    for\
    \ (const auto& row : a) flat.insert(flat.end(),row.begin(),row.end());\n    std::sort(flat.begin(),flat.end(),less);\n\
    \    assert(ds.size() == flat.size());\n    assert(!ds.kth(flat.size()));\n  \
    \  for (std::size_t t = 0; t < (exhaustive ? flat.size() : 13); ++t) {\n     \
    \   const auto k = exhaustive ? t : gen()%flat.size();\n        const auto selected\
    \ = ds.kth(k);\n        assert(selected && selected->value == flat[k]);\n    \
    \    const I bound = flat[k];\n        const auto lo = std::lower_bound(flat.begin(),flat.end(),bound,less);\n\
    \        const auto hi = std::upper_bound(flat.begin(),flat.end(),bound,less);\n\
    \        const auto rank = ds.rank(bound);\n        assert(rank.less == static_cast<U>(lo-flat.begin())\
    \ && rank.equal == static_cast<U>(hi-lo));\n        assert(ds.count_less(bound)\
    \ == rank.less && ds.count_band(bound,bound) == rank.equal);\n        assert(selected->ranks.less\
    \ == rank.less && selected->ranks.equal == rank.equal);\n        for (std::size_t\
    \ i = 0; i < h; ++i) {\n            auto f = std::find(a[i].begin(),a[i].end(),bound);\n\
    \            if (f == a[i].end()) continue;\n            const auto j = static_cast<std::size_t>(f-a[i].begin());\n\
    \            assert(rank.first_equal->row == i && rank.first_equal->column ==\
    \ j);\n            assert(selected->ranks.first_equal->row == i && selected->ranks.first_equal->column\
    \ == j);\n            break;\n        }\n        I low = static_cast<I>(gen()%300)-150,\
    \ high = static_cast<I>(gen()%300)-150;\n        if (less(high,low) && t%3) std::swap(low,high);\n\
    \        const auto expected = std::count_if(flat.begin(),flat.end(),[&](I x)\
    \ {\n            return !less(x,low) && !less(high,x);\n        });\n        assert(ds.count_band(low,high)\
    \ == static_cast<U>(expected));\n    }\n}\n\nint main() {\n    std::mt19937 gen(865688);\n\
    \    for (int code = 0; code < 19683; ++code) {\n        auto m = code;\n    \
    \    std::array<std::array<I,3>,3> a{};\n        for (auto& row : a) for (auto&\
    \ x : row) x = m%3, m /= 3;\n        bool valid = true;\n        for (unsigned\
    \ i = 0; i < 3; ++i) for (unsigned j = 0; j < 3; ++j)\n            valid &= (!i\
    \ || a[i-1][j] <= a[i][j]) && (!j || a[i][j-1] <= a[i][j]);\n        if (valid)\
    \ verify(a,std::less<>{},gen,true);\n    }\n    for (unsigned t = 0; t < 1500;\
    \ ++t) {\n        const auto h = 1u + gen()%25, w = 1u + gen()%31;\n        std::vector<std::vector<I>>\
    \ a(h,std::vector<I>(w));\n        for (std::size_t i = 0; i < h; ++i) for (std::size_t\
    \ j = 0; j < w; ++j) {\n            I x = -100;\n            if (i) x = std::max(x,a[i-1][j]);\n\
    \            if (j) x = std::max(x,a[i][j-1]);\n            a[i][j] = x + static_cast<I>(gen()%9);\n\
    \        }\n        if (t%2) {\n            for (auto& row : a) for (auto& x :\
    \ row) x = -x;\n            verify(a,std::greater<>{},gen,false);\n        } else\
    \ verify(a,std::less<>{},gen,false);\n    }\n\n    struct Key { unsigned group,\
    \ unrelated; };\n    const MonotoneMatrixOrder grouped(12,3,\n            [](auto\
    \ i,auto j) { return Key{static_cast<unsigned>(i/2+j),\n                static_cast<unsigned>(10*i+j)};\
    \ },\n            [](const Key& a,const Key& b) { return a.group < b.group; });\n\
    \    const auto result = grouped.kth(14);\n    assert(result->value.group == 3\
    \ && result->value.unrelated == 22);\n    assert(result->ranks.first_equal->row\
    \ == 2 && result->ranks.first_equal->column == 2);\n    assert(result->ranks.less\
    \ == 12 && result->ranks.equal == 6);\n\n    const MonotoneMatrixOrder empty(42,0,[](auto,auto)\
    \ { assert(false); return 1; });\n    assert(empty.size() == 0 && empty.count_band(0,1)\
    \ == 0 && !empty.kth(0));\n    assert(!empty.rank(1).first_equal);\n    const\
    \ auto width = std::numeric_limits<std::size_t>::max();\n    const MonotoneMatrixOrder\
    \ ultra_wide(1,width,[](auto,auto j) { return static_cast<U>(j); });\n    assert(ultra_wide.count_band(0,width)\
    \ == width);\n    assert(ultra_wide.kth(width-1)->value == width-1);\n    assert(ultra_wide.kth(0)->value\
    \ == 0);\n\n    if constexpr (sizeof(std::size_t) >= sizeof(U)) {\n        try\
    \ {\n            (void)MonotoneMatrixOrder(width,2,[](auto,auto) { return 0; });\n\
    \            assert(false);\n        } catch (const std::length_error&) {}\n \
    \       std::size_t calls = 0;\n        const std::size_t n = width/4;\n     \
    \   const MonotoneMatrixOrder ultra_tall(n,3,[&](auto i,auto j) {\n          \
    \  ++calls;\n            return static_cast<U>(i)*3+j;\n        });\n        const\
    \ auto middle = ultra_tall.size()/2;\n        const auto witness = ultra_tall.kth(middle);\n\
    \        assert(witness->value == middle && witness->ranks.less == middle);\n\
    \        assert(witness->ranks.first_equal->row == middle/3 && witness->ranks.first_equal->column\
    \ == middle%3);\n        assert(calls < 30000);\n    }\n}\n"
  dependsOn:
  - daily/algorithm/MonotoneMatrixOrder.hpp
  isVerificationFile: false
  path: tests/daily_monotone_matrix_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_monotone_matrix_order.cpp
layout: document
redirect_from:
- /library/tests/daily_monotone_matrix_order.cpp
- /library/tests/daily_monotone_matrix_order.cpp.html
title: tests/daily_monotone_matrix_order.cpp
---
