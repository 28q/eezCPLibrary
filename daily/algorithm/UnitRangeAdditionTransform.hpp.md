---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/LengthCappedRangeIncrement.hpp
    title: "\u9577\u3055\u4E0A\u9650\u3064\u304D\u306E\u533A\u9593 +1 \u3067\u76EE\
      \u6A19\u5217\u306B\u3059\u308B\u6700\u5C0F\u624B\u6570"
  - icon: ':warning:'
    path: tests/daily_fixed_step_range_addition.cpp
    title: tests/daily_fixed_step_range_addition.cpp
  - icon: ':warning:'
    path: tests/daily_length_capped_range_increment.cpp
    title: tests/daily_length_capped_range_increment.cpp
  - icon: ':warning:'
    path: tests/daily_unit_range_addition_transform.cpp
    title: tests/daily_unit_range_addition_transform.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitRangeAdditionTransform.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnitRangeAdditionTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <string>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class UnitRangeAdditionMode { signed_unit, increment_only };\n\n//\
    \ Total = hi * 2^64 + lo. Individual batch multiplicities fit in uint64_t.\nstruct\
    \ UnitRangeAdditionCount {\n    std::uint64_t hi = 0, lo = 0;\n    bool operator==(const\
    \ UnitRangeAdditionCount&) const = default;\n\n    std::string decimal() const\
    \ {\n        if (!hi) return std::to_string(lo);\n        std::array<std::uint32_t,\
    \ 4> words{std::uint32_t(hi >> 32), std::uint32_t(hi),\n                     \
    \                      std::uint32_t(lo >> 32), std::uint32_t(lo)};\n        std::string\
    \ s;\n        bool more;\n        do {\n            more = false;\n          \
    \  std::uint64_t rem = 0;\n            for (auto& word : words) {\n          \
    \      const auto x = (rem << 32) | word;\n                word = std::uint32_t(x\
    \ / 10);\n                rem = x % 10;\n                more |= word != 0;\n\
    \            }\n            s.push_back(char('0' + rem));\n        } while (more);\n\
    \        std::reverse(s.begin(), s.end());\n        return s;\n    }\n};\n\nstruct\
    \ UnitRangeAdditionBatch {\n    std::size_t left, right;    // [left, right)\n\
    \    int delta;                 // +1 or -1\n    std::uint64_t repeat;      //\
    \ apply this unit operation repeat times\n};\n\nstruct UnitRangeAdditionPlan {\n\
    \    UnitRangeAdditionCount count;\n    std::vector<UnitRangeAdditionBatch> batches;\n\
    };\n\nnamespace unit_range_addition_detail {\ntemplate<bool Witness, bool Unit,\
    \ class P, class Q>\nstd::optional<UnitRangeAdditionPlan> solve(const P& p, const\
    \ Q& q, std::uint64_t magnitude,\n                                          int\
    \ allowed_sign) {\n    using A = std::remove_cvref_t<decltype(p[0])>;\n    using\
    \ B = std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B>\n                  && std::numeric_limits<A>::digits\
    \ <= 63 && std::numeric_limits<B>::digits <= 63);\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    if (p.size() != q.size()) return std::nullopt;\n\n    UnitRangeAdditionPlan\
    \ result;\n    std::vector<std::pair<std::size_t, std::uint64_t>> open;\n    int\
    \ sign = 0;\n    std::uint64_t height = 0;\n    auto boundary = [&](std::size_t\
    \ i, int next_sign, std::uint64_t next) {\n        const auto keep = sign == next_sign\
    \ ? std::min(height, next) : std::uint64_t{0};\n        if constexpr (Witness)\
    \ {\n            auto close = height - keep;\n            while (close) {\n  \
    \              auto& [left, remaining] = open.back();\n                const auto\
    \ take = std::min(close, remaining);\n                result.batches.push_back({left,\
    \ i, sign, take});\n                close -= take;\n                remaining\
    \ -= take;\n                if (!remaining) open.pop_back();\n            }\n\
    \        }\n        if (next > keep) {\n            const auto start = next -\
    \ keep;\n            result.count.lo += start;\n            result.count.hi +=\
    \ result.count.lo < start;\n            if constexpr (Witness) open.emplace_back(i,\
    \ start);\n        }\n        height = next;\n        sign = next_sign;\n    };\n\
    \n    for (std::size_t i = 0; i < p.size(); ++i) {\n        const std::int64_t\
    \ a = p[i], b = q[i];\n        const int s = (b > a) - (b < a);\n        if (allowed_sign\
    \ && s && s != allowed_sign) return std::nullopt;\n        // Subtract in unsigned\
    \ arithmetic only after choosing the larger signed value.\n        const auto\
    \ x = std::uint64_t(a), y = std::uint64_t(b);\n        auto d = s < 0 ? x - y\
    \ : y - x;\n        if constexpr (!Unit) {\n            if (!magnitude) { if (d)\
    \ return std::nullopt; }\n            else {\n                if (d % magnitude)\
    \ return std::nullopt;\n                d /= magnitude;\n            }\n     \
    \   }\n        boundary(i, s, d);\n    }\n    boundary(p.size(), 0, 0);\n    return\
    \ result;\n}\n}  // namespace unit_range_addition_detail\n\n// Minimum number\
    \ of +/-1 (or +1 only) operations on nonempty subarrays.\n// A length mismatch\
    \ or an unreachable goal returns nullopt. No witness allocated.\ntemplate<class\
    \ P, class Q>\nstd::optional<UnitRangeAdditionCount> unit_range_addition_count(\n\
    \        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit)\
    \ {\n    const auto plan = unit_range_addition_detail::solve<false,true>(p, q,\
    \ 1, mode == UnitRangeAdditionMode::increment_only ? 1 : 0);\n    if (!plan) return\
    \ std::nullopt;\n    return plan->count;\n}\n\n// Compressed optimum; no coordinate\
    \ is ever changed away from its target.\ntemplate<class P, class Q>\nstd::optional<UnitRangeAdditionPlan>\
    \ unit_range_addition_plan(\n        const P& p, const Q& q, UnitRangeAdditionMode\
    \ mode = UnitRangeAdditionMode::signed_unit) {\n    return unit_range_addition_detail::solve<true,true>(p,\
    \ q, 1, mode == UnitRangeAdditionMode::increment_only ? 1 : 0);\n}\n\n\n// Fixed\
    \ literal h (independent of array values), on any nonempty interval.\nenum class\
    \ FixedStepRangeAdditionMode { both_signs, literal_only };\n\n// Spell, for example,\
    \ negative(UINT64_MAX), without a signed integer of that width.\nstruct FixedRangeAdditionStep\
    \ {\n    std::uint64_t magnitude;\n    bool subtract=false;\n    static constexpr\
    \ FixedRangeAdditionStep negative(std::uint64_t magnitude) {return {magnitude,true};}\n\
    };\nstruct FixedStepRangeAdditionPlan {\n    std::size_t length;\n    std::uint64_t\
    \ magnitude; // |h|, including |INT64_MIN| and UINT64_MAX\n    UnitRangeAdditionCount\
    \ count;\n    std::vector<UnitRangeAdditionBatch> batches; // actual per-op change\
    \ = delta * magnitude\n\n    // Replay an unexpanded plan on signed <=64-bit initial\
    \ values. Genuine\n    // plans have one direction at each coordinate. Reject\
    \ non-normalized,\n    // malformed or out-of-range batches, including accidental\
    \ unsigned wrap.\n    template<class P>\n    std::optional<std::vector<std::int64_t>>\
    \ replay(const P& p) const {\n        using A=std::remove_cvref_t<decltype(p[0])>;\n\
    \        static_assert(std::signed_integral<A> && std::numeric_limits<A>::digits<=63);\n\
    \        using U=std::uint64_t;\n        constexpr U mx=std::numeric_limits<U>::max(),\
    \ mid=U{1}<<63;\n        if (p.size()!=length) return std::nullopt;\n        std::vector<std::int64_t>\
    \ out;out.reserve(length);\n        for(std::size_t i=0;i<length;++i)out.push_back(static_cast<std::int64_t>(p[i]));\n\
    \        if(batches.empty())return out;\n        // event[i][direction][start/end],\
    \ still in units of |h|\n        std::vector<std::array<std::array<U,2>,2>> event(length);\n\
    \        auto add=[](U& v,U w){ if(w>std::numeric_limits<U>::max()-v)return false;v+=w;return\
    \ true; };\n        for (auto [l,r,s,k]:batches) {\n            if(l>=r || r>length\
    \ || (s!=1 && s!=-1) || !magnitude || !k)return std::nullopt;\n            const\
    \ int side=s<0;\n            if(!add(event[l][side][0],k) || (r<length && !add(event[r][side][1],k)))\n\
    \                return std::nullopt;\n        }\n        U active[2]={};\n  \
    \      for(std::size_t i=0;i<length;++i){\n            for(int d=0;d<2;++d){\n\
    \                const auto [start,finish]=event[i][d];\n                if(finish>active[d])return\
    \ std::nullopt;\n                active[d]-=finish;\n                if(!add(active[d],start))return\
    \ std::nullopt;\n            }\n            if(active[0] && active[1])return std::nullopt;\n\
    \            const U units=active[0]?active[0]:active[1];\n            if(units\
    \ && magnitude>mx/units)return std::nullopt;\n            const U jump=units*magnitude;\n\
    \            // Translate all of signed64 to ordered unsigned ranks [0, UINT64_MAX].\n\
    \            U rank=static_cast<U>(out[i])^mid;\n            if(active[1]){if(jump>rank)return\
    \ std::nullopt;rank-=jump;}\n            else {if(jump>mx-rank)return std::nullopt;rank+=jump;}\n\
    \            out[i]=rank<mid ? std::numeric_limits<std::int64_t>::min()+std::int64_t(rank)\n\
    \                            : std::int64_t(rank-mid);\n        }\n        return\
    \ out;\n    }\n};\n\nnamespace unit_range_addition_detail {\ntemplate<class H>\n\
    concept LiteralStep = std::same_as<std::remove_cv_t<H>,FixedRangeAdditionStep>\
    \ ||\n    (std::integral<H> && !std::same_as<std::remove_cv_t<H>,bool> &&\n  \
    \   std::numeric_limits<H>::digits<=(std::signed_integral<H>?63:64));\ntemplate<LiteralStep\
    \ H>\nstd::pair<int,std::uint64_t> step(H h){\n    if constexpr(std::same_as<std::remove_cv_t<H>,FixedRangeAdditionStep>)\
    \ {\n        return {h.subtract?-1:1,h.magnitude};\n    } else {\n        const\
    \ auto u=static_cast<std::uint64_t>(h);\n        if constexpr(std::signed_integral<H>)if(h<0)return\
    \ {-1,std::uint64_t{0}-u};\n        return {1,u};\n    }\n}\ntemplate<bool Witness,class\
    \ P,class Q,LiteralStep H>\nstd::optional<UnitRangeAdditionPlan> fixed(const P&\
    \ p,const Q& q,H h,FixedStepRangeAdditionMode mode){\n    const auto [sign,mag]=step(h);\n\
    \    const int allowed=mode==FixedStepRangeAdditionMode::literal_only?sign:0;\n\
    \    return mag==1 ? solve<Witness,true>(p,q,1,allowed) : solve<Witness,false>(p,q,mag,allowed);\n\
    }\n} // namespace unit_range_addition_detail\n\ntemplate<class P,class Q,unit_range_addition_detail::LiteralStep\
    \ H>\nstd::optional<UnitRangeAdditionCount> fixed_step_range_addition_count(\n\
    \        const P& p,const Q& q,H h,FixedStepRangeAdditionMode mode=FixedStepRangeAdditionMode::both_signs)\
    \ {\n    const auto x=unit_range_addition_detail::fixed<false>(p,q,h,mode);\n\
    \    if(!x)return std::nullopt;\n    return x->count;\n}\ntemplate<class P,class\
    \ Q,unit_range_addition_detail::LiteralStep H>\nstd::optional<FixedStepRangeAdditionPlan>\
    \ fixed_step_range_addition_plan(\n        const P& p,const Q& q,H h,FixedStepRangeAdditionMode\
    \ mode=FixedStepRangeAdditionMode::both_signs) {\n    auto x=unit_range_addition_detail::fixed<true>(p,q,h,mode);\n\
    \    if(!x)return std::nullopt;\n    return FixedStepRangeAdditionPlan{p.size(),unit_range_addition_detail::step(h).second,\n\
    \                                      x->count,std::move(x->batches)};\n}\n\n\
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitRangeAdditionTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <string>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class UnitRangeAdditionMode { signed_unit, increment_only };\n\n//\
    \ Total = hi * 2^64 + lo. Individual batch multiplicities fit in uint64_t.\nstruct\
    \ UnitRangeAdditionCount {\n    std::uint64_t hi = 0, lo = 0;\n    bool operator==(const\
    \ UnitRangeAdditionCount&) const = default;\n\n    std::string decimal() const\
    \ {\n        if (!hi) return std::to_string(lo);\n        std::array<std::uint32_t,\
    \ 4> words{std::uint32_t(hi >> 32), std::uint32_t(hi),\n                     \
    \                      std::uint32_t(lo >> 32), std::uint32_t(lo)};\n        std::string\
    \ s;\n        bool more;\n        do {\n            more = false;\n          \
    \  std::uint64_t rem = 0;\n            for (auto& word : words) {\n          \
    \      const auto x = (rem << 32) | word;\n                word = std::uint32_t(x\
    \ / 10);\n                rem = x % 10;\n                more |= word != 0;\n\
    \            }\n            s.push_back(char('0' + rem));\n        } while (more);\n\
    \        std::reverse(s.begin(), s.end());\n        return s;\n    }\n};\n\nstruct\
    \ UnitRangeAdditionBatch {\n    std::size_t left, right;    // [left, right)\n\
    \    int delta;                 // +1 or -1\n    std::uint64_t repeat;      //\
    \ apply this unit operation repeat times\n};\n\nstruct UnitRangeAdditionPlan {\n\
    \    UnitRangeAdditionCount count;\n    std::vector<UnitRangeAdditionBatch> batches;\n\
    };\n\nnamespace unit_range_addition_detail {\ntemplate<bool Witness, bool Unit,\
    \ class P, class Q>\nstd::optional<UnitRangeAdditionPlan> solve(const P& p, const\
    \ Q& q, std::uint64_t magnitude,\n                                          int\
    \ allowed_sign) {\n    using A = std::remove_cvref_t<decltype(p[0])>;\n    using\
    \ B = std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B>\n                  && std::numeric_limits<A>::digits\
    \ <= 63 && std::numeric_limits<B>::digits <= 63);\n    static_assert(std::numeric_limits<std::size_t>::digits\
    \ <= 64);\n    if (p.size() != q.size()) return std::nullopt;\n\n    UnitRangeAdditionPlan\
    \ result;\n    std::vector<std::pair<std::size_t, std::uint64_t>> open;\n    int\
    \ sign = 0;\n    std::uint64_t height = 0;\n    auto boundary = [&](std::size_t\
    \ i, int next_sign, std::uint64_t next) {\n        const auto keep = sign == next_sign\
    \ ? std::min(height, next) : std::uint64_t{0};\n        if constexpr (Witness)\
    \ {\n            auto close = height - keep;\n            while (close) {\n  \
    \              auto& [left, remaining] = open.back();\n                const auto\
    \ take = std::min(close, remaining);\n                result.batches.push_back({left,\
    \ i, sign, take});\n                close -= take;\n                remaining\
    \ -= take;\n                if (!remaining) open.pop_back();\n            }\n\
    \        }\n        if (next > keep) {\n            const auto start = next -\
    \ keep;\n            result.count.lo += start;\n            result.count.hi +=\
    \ result.count.lo < start;\n            if constexpr (Witness) open.emplace_back(i,\
    \ start);\n        }\n        height = next;\n        sign = next_sign;\n    };\n\
    \n    for (std::size_t i = 0; i < p.size(); ++i) {\n        const std::int64_t\
    \ a = p[i], b = q[i];\n        const int s = (b > a) - (b < a);\n        if (allowed_sign\
    \ && s && s != allowed_sign) return std::nullopt;\n        // Subtract in unsigned\
    \ arithmetic only after choosing the larger signed value.\n        const auto\
    \ x = std::uint64_t(a), y = std::uint64_t(b);\n        auto d = s < 0 ? x - y\
    \ : y - x;\n        if constexpr (!Unit) {\n            if (!magnitude) { if (d)\
    \ return std::nullopt; }\n            else {\n                if (d % magnitude)\
    \ return std::nullopt;\n                d /= magnitude;\n            }\n     \
    \   }\n        boundary(i, s, d);\n    }\n    boundary(p.size(), 0, 0);\n    return\
    \ result;\n}\n}  // namespace unit_range_addition_detail\n\n// Minimum number\
    \ of +/-1 (or +1 only) operations on nonempty subarrays.\n// A length mismatch\
    \ or an unreachable goal returns nullopt. No witness allocated.\ntemplate<class\
    \ P, class Q>\nstd::optional<UnitRangeAdditionCount> unit_range_addition_count(\n\
    \        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit)\
    \ {\n    const auto plan = unit_range_addition_detail::solve<false,true>(p, q,\
    \ 1, mode == UnitRangeAdditionMode::increment_only ? 1 : 0);\n    if (!plan) return\
    \ std::nullopt;\n    return plan->count;\n}\n\n// Compressed optimum; no coordinate\
    \ is ever changed away from its target.\ntemplate<class P, class Q>\nstd::optional<UnitRangeAdditionPlan>\
    \ unit_range_addition_plan(\n        const P& p, const Q& q, UnitRangeAdditionMode\
    \ mode = UnitRangeAdditionMode::signed_unit) {\n    return unit_range_addition_detail::solve<true,true>(p,\
    \ q, 1, mode == UnitRangeAdditionMode::increment_only ? 1 : 0);\n}\n\n\n// Fixed\
    \ literal h (independent of array values), on any nonempty interval.\nenum class\
    \ FixedStepRangeAdditionMode { both_signs, literal_only };\n\n// Spell, for example,\
    \ negative(UINT64_MAX), without a signed integer of that width.\nstruct FixedRangeAdditionStep\
    \ {\n    std::uint64_t magnitude;\n    bool subtract=false;\n    static constexpr\
    \ FixedRangeAdditionStep negative(std::uint64_t magnitude) {return {magnitude,true};}\n\
    };\nstruct FixedStepRangeAdditionPlan {\n    std::size_t length;\n    std::uint64_t\
    \ magnitude; // |h|, including |INT64_MIN| and UINT64_MAX\n    UnitRangeAdditionCount\
    \ count;\n    std::vector<UnitRangeAdditionBatch> batches; // actual per-op change\
    \ = delta * magnitude\n\n    // Replay an unexpanded plan on signed <=64-bit initial\
    \ values. Genuine\n    // plans have one direction at each coordinate. Reject\
    \ non-normalized,\n    // malformed or out-of-range batches, including accidental\
    \ unsigned wrap.\n    template<class P>\n    std::optional<std::vector<std::int64_t>>\
    \ replay(const P& p) const {\n        using A=std::remove_cvref_t<decltype(p[0])>;\n\
    \        static_assert(std::signed_integral<A> && std::numeric_limits<A>::digits<=63);\n\
    \        using U=std::uint64_t;\n        constexpr U mx=std::numeric_limits<U>::max(),\
    \ mid=U{1}<<63;\n        if (p.size()!=length) return std::nullopt;\n        std::vector<std::int64_t>\
    \ out;out.reserve(length);\n        for(std::size_t i=0;i<length;++i)out.push_back(static_cast<std::int64_t>(p[i]));\n\
    \        if(batches.empty())return out;\n        // event[i][direction][start/end],\
    \ still in units of |h|\n        std::vector<std::array<std::array<U,2>,2>> event(length);\n\
    \        auto add=[](U& v,U w){ if(w>std::numeric_limits<U>::max()-v)return false;v+=w;return\
    \ true; };\n        for (auto [l,r,s,k]:batches) {\n            if(l>=r || r>length\
    \ || (s!=1 && s!=-1) || !magnitude || !k)return std::nullopt;\n            const\
    \ int side=s<0;\n            if(!add(event[l][side][0],k) || (r<length && !add(event[r][side][1],k)))\n\
    \                return std::nullopt;\n        }\n        U active[2]={};\n  \
    \      for(std::size_t i=0;i<length;++i){\n            for(int d=0;d<2;++d){\n\
    \                const auto [start,finish]=event[i][d];\n                if(finish>active[d])return\
    \ std::nullopt;\n                active[d]-=finish;\n                if(!add(active[d],start))return\
    \ std::nullopt;\n            }\n            if(active[0] && active[1])return std::nullopt;\n\
    \            const U units=active[0]?active[0]:active[1];\n            if(units\
    \ && magnitude>mx/units)return std::nullopt;\n            const U jump=units*magnitude;\n\
    \            // Translate all of signed64 to ordered unsigned ranks [0, UINT64_MAX].\n\
    \            U rank=static_cast<U>(out[i])^mid;\n            if(active[1]){if(jump>rank)return\
    \ std::nullopt;rank-=jump;}\n            else {if(jump>mx-rank)return std::nullopt;rank+=jump;}\n\
    \            out[i]=rank<mid ? std::numeric_limits<std::int64_t>::min()+std::int64_t(rank)\n\
    \                            : std::int64_t(rank-mid);\n        }\n        return\
    \ out;\n    }\n};\n\nnamespace unit_range_addition_detail {\ntemplate<class H>\n\
    concept LiteralStep = std::same_as<std::remove_cv_t<H>,FixedRangeAdditionStep>\
    \ ||\n    (std::integral<H> && !std::same_as<std::remove_cv_t<H>,bool> &&\n  \
    \   std::numeric_limits<H>::digits<=(std::signed_integral<H>?63:64));\ntemplate<LiteralStep\
    \ H>\nstd::pair<int,std::uint64_t> step(H h){\n    if constexpr(std::same_as<std::remove_cv_t<H>,FixedRangeAdditionStep>)\
    \ {\n        return {h.subtract?-1:1,h.magnitude};\n    } else {\n        const\
    \ auto u=static_cast<std::uint64_t>(h);\n        if constexpr(std::signed_integral<H>)if(h<0)return\
    \ {-1,std::uint64_t{0}-u};\n        return {1,u};\n    }\n}\ntemplate<bool Witness,class\
    \ P,class Q,LiteralStep H>\nstd::optional<UnitRangeAdditionPlan> fixed(const P&\
    \ p,const Q& q,H h,FixedStepRangeAdditionMode mode){\n    const auto [sign,mag]=step(h);\n\
    \    const int allowed=mode==FixedStepRangeAdditionMode::literal_only?sign:0;\n\
    \    return mag==1 ? solve<Witness,true>(p,q,1,allowed) : solve<Witness,false>(p,q,mag,allowed);\n\
    }\n} // namespace unit_range_addition_detail\n\ntemplate<class P,class Q,unit_range_addition_detail::LiteralStep\
    \ H>\nstd::optional<UnitRangeAdditionCount> fixed_step_range_addition_count(\n\
    \        const P& p,const Q& q,H h,FixedStepRangeAdditionMode mode=FixedStepRangeAdditionMode::both_signs)\
    \ {\n    const auto x=unit_range_addition_detail::fixed<false>(p,q,h,mode);\n\
    \    if(!x)return std::nullopt;\n    return x->count;\n}\ntemplate<class P,class\
    \ Q,unit_range_addition_detail::LiteralStep H>\nstd::optional<FixedStepRangeAdditionPlan>\
    \ fixed_step_range_addition_plan(\n        const P& p,const Q& q,H h,FixedStepRangeAdditionMode\
    \ mode=FixedStepRangeAdditionMode::both_signs) {\n    auto x=unit_range_addition_detail::fixed<true>(p,q,h,mode);\n\
    \    if(!x)return std::nullopt;\n    return FixedStepRangeAdditionPlan{p.size(),unit_range_addition_detail::step(h).second,\n\
    \                                      x->count,std::move(x->batches)};\n}\n\n\
    }  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnitRangeAdditionTransform.hpp
  requiredBy:
  - tests/daily_fixed_step_range_addition.cpp
  - tests/daily_unit_range_addition_transform.cpp
  - tests/daily_length_capped_range_increment.cpp
  - daily/algorithm/LengthCappedRangeIncrement.hpp
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitRangeAdditionTransform.hpp
layout: document
title: "\u533A\u9593\u3092\u4E00\u5B9A\u5024\u305A\u3064\u5897\u6E1B\u3057\u3066\u76EE\
  \u6A19\u5217\u306B\u5408\u308F\u305B\u308B"
---

整数列 $P,Q$ が与えられる。一回の操作で、空でない半開区間 $[l,r)$ のすべての要素に $+1$ または $-1$ を加える。$P$ を $Q$ にする最小操作回数と、その回数を達成する区間列を求める。$+1$ だけ許す場合も扱う。固定した整数 $h$ だけを加える版と、各手で $+h,-h$ を選ぶ版も同じヘッダにある。

例えば $(0,0,0)$ を $(2,1,-1)$ にするには、$[0,2)$ に $+1$、$[0,1)$ に $+1$、$[2,3)$ に $-1$ の計 $3$ 回が必要。同じ変換を $+1$ だけで行うことはできない。

## API

名前空間は `eez::daily`。入力は `size()` と添字で参照できる、64 ビット以下の符号付き整数列（`vector<int>` など）。添字の型は 64 ビット以下の `size_t`。

| 関数 | 返り値 | 時間 | 補助空間 |
|---|---|---|---|
| `unit_range_addition_count(p, q, mode)` | 最小回数。操作列は作らない | $O(N)$ | $O(1)$ |
| `unit_range_addition_plan(p, q, mode)` | 最小回数と圧縮した操作列 | $O(N)$ | $O(N)$ |

- `mode` は省略すると `UnitRangeAdditionMode::signed_unit`（両符号）。`increment_only` は加算だけを許す。$-1$ だけの最小回数は、$P,Q$ を入れ替えて `increment_only` で求められる。
- 長さが異なる場合、または `increment_only` で $P_i>Q_i$ となる位置がある場合は `std::nullopt`。等しい空列同士なら $0$ 回。
- 回数 `UnitRangeAdditionCount` は `hi` と `lo` の 64 ビット 2 語。値は $2^{64}\,\mathrm{hi}+\mathrm{lo}$。表示は `decimal()`、64 ビットに収まることが既知なら `lo` を使う。
- `plan->batches` の各要素は `{left, right, delta, repeat}`。半開区間に単位操作 `delta` を `repeat` 回行う。区間数は高々 $N$、同一操作の繰り返しを展開しない。返された操作の途中でも、各座標は初期値と目標値の間から出ない。

## 固定の刻み $h$ を使う場合

`fixed_step_range_addition_count(p,q,h,mode)` は最小回数、`fixed_step_range_addition_plan(p,q,h,mode)` は最小回数と圧縮した区間列を返す。どちらも不可能なら `nullopt`。既存の単位版と同じ最適分解を使うため、回数は $O(N)$ 時間・$O(1)$ 領域、手順は $O(N)$ 時間・領域。

- 既定の `FixedStepRangeAdditionMode::both_signs` では毎回 $+h$ または $-h$ を選ぶ。`literal_only` は**入力した $h$ そのもの**だけ。例えば $h=-3$ なら減算しかできない。
- $h=0$ では最初から一致する場合だけ可能で、最小は 0 回。$h$ は 64 ビット以下の符号付き／符号なし整数で指定する。負の絶対値が符号付き 64 ビットを超える場合は `FixedRangeAdditionStep::negative(magnitude)` を使う（例：`negative(UINT64_MAX)`）。
- 返った `plan.count` は二語の最小回数。`plan.magnitude` は非負の $\lvert h\rvert$。`plan.batches` の各 `{left,right,delta,repeat}` は $[left,right)$ に **$\mathrm{delta}\,\lvert h\rvert$ を repeat 回**加える。$h<0$ の場合も delta は実際の増減の向きで、$h$ の符号を二度掛けない。
- `plan.replay(p)` は有効な圧縮手順を $O(N+B)$ 時間・$O(N)$ 領域で適用し、`optional<vector<int64_t>>` を返す（$B$ はバッチ数）。入力長が異なる場合や結果が整数型の範囲外なら `nullopt`。1 回ずつ展開したり自分で符号付きの積を計算したりする必要はない。

**必要十分条件**：$h\ne0$ のとき各 $D_i=Q_i-P_i$ が $\lvert h\rvert$ の倍数であり、片方向版なら $D_i$ が $h$ と逆符号でないこと。十分性は各位置の単独操作から従う。区間操作の最小化では $D_i/\lvert h\rvert$ を単位版の高さと読み替える。1 回の操作が正規化後の 1 回と対応するので、最小回数も保存される。実装は符号を先に比較してから絶対差を符号なし整数で求める。$P_i$ が最小値で $Q_i$ が最大値でも、差を符号付き型で直接引かない。

~~~cpp
#include "daily/algorithm/UnitRangeAdditionTransform.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace eez::daily;
    std::vector<int> p{0, 0, 0}, q{2, 1, -1};
    auto plan = unit_range_addition_plan(p, q);
    assert(plan && plan->count.decimal() == "3");
    for (auto [l, r, delta, times] : plan->batches)
        std::cout << l << " " << r << " " << delta << " " << times << "\n";
    std::vector<int> zero(3);
    assert(!unit_range_addition_count(zero, q, UnitRangeAdditionMode::increment_only));

    std::vector<std::int64_t> a{7,1,10}, b{1,-2,10};
    auto fixed = fixed_step_range_addition_plan(a,b,-3,FixedStepRangeAdditionMode::literal_only);
    assert(fixed && fixed->count.decimal() == "2" && fixed->replay(a) == b);
    assert(!fixed_step_range_addition_count(a,b,4)); // -6,-3,0 は 4 で割り切れない。
}
~~~

## なぜ最小か

差 $D_i=Q_i-P_i$ の両端に $D_{-1}=D_N=0$ を置く。一回の区間操作は、隣接差 $D_i-D_{i-1}$ のうち二つだけを $1$ ずつ逆向きに変える。したがって必要回数は少なくとも

$$
\frac12\sum_{i=0}^N |D_i-D_{i-1}|
$$

である。逆に、差の正・負を分け、それぞれの高さを単位区間の重なりとして左から構成する。同符号の隣り合う高さでは小さい方の層を引き継ぎ、不足分だけ新しい区間を開く。符号が反転すれば開いていた区間をすべて閉じてから次を開く。開始と終了の総数は上式の和に一致し、各区間に両端が一つずつあるので、ちょうど下界の回数で足りる。

高さの同じ層はまとめてスタックに積む。閉じるたびに開始グループを使い切るか、その境界で最後の一部だけを閉じる。後者は新たに開く位置と重ならないので、出力するグループは高々 $N$ 個。

## 検証

小さい整数列では、値域を制限しない幅優先探索で最短距離を独立に求め、回数と圧縮操作の再生結果を照合する。64 ビット符号付き整数の両端、総回数が 64 ビットを超える入力、長さ 20 万の入れ子区間でも確認する。
