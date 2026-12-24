---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/UnitRangeAdditionTransform.hpp
    title: "\u533A\u9593\u3092\u4E00\u5B9A\u5024\u305A\u3064\u5897\u6E1B\u3057\u3066\
      \u76EE\u6A19\u5217\u306B\u5408\u308F\u305B\u308B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_length_capped_range_increment.cpp
    title: tests/daily_length_capped_range_increment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCappedRangeIncrement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCappedRangeIncrement.hpp
  bundledCode: "#line 2 \"daily/algorithm/LengthCappedRangeIncrement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCappedRangeIncrement.hpp.html\n\
    #line 2 \"daily/algorithm/UnitRangeAdditionTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html\n\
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
    }  // namespace eez::daily\n#line 8 \"daily/algorithm/LengthCappedRangeIncrement.hpp\"\
    \n#include <deque>\n#line 11 \"daily/algorithm/LengthCappedRangeIncrement.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#line 14 \"daily/algorithm/LengthCappedRangeIncrement.hpp\"\
    \n\nnamespace eez::daily {\nnamespace capped_increment_detail {\nusing Z=std::size_t;\n\
    using U=std::uint64_t;\nstruct Open { Z left, deadline; U active; };\n\ninline\
    \ void validate(std::span<const Z> b, Z n) {\n    if (b.size()!=n) throw std::invalid_argument(\"\
    range increment: one right endpoint per start\");\n    for (Z i=0;i<n;++i)\n \
    \       if (b[i]<i || b[i]>n || (i && b[i]<b[i-1]))\n            throw std::invalid_argument(\"\
    range increment: nondecreasing exclusive right bounds required\");\n}\n\ntemplate<bool\
    \ witness, class P, class Q, class End>\nstd::optional<UnitRangeAdditionPlan>\
    \ solve(const P& p,const Q& q,End end) {\n    using A=std::remove_cvref_t<decltype(p[0])>;\n\
    \    using B=std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B> &&\n                  std::numeric_limits<A>::digits<=63\
    \ && std::numeric_limits<B>::digits<=63);\n    static_assert(std::numeric_limits<Z>::digits<=64);\n\
    \    if (p.size()!=q.size()) return std::nullopt;\n    const Z n=p.size();\n \
    \   std::deque<Open> pending;\n    UnitRangeAdditionPlan result;\n    U live=0;\n\
    \    auto close=[&](Z right,U num) {\n        auto& g=pending.front();\n     \
    \   if constexpr (witness) result.batches.push_back({g.left,right,1,num});\n \
    \       g.active-=num; live-=num;\n        if (!g.active) pending.pop_front();\n\
    \    };\n    for (Z i=0;i<n;++i) {\n        const std::int64_t a=p[i],b=q[i];\n\
    \        if (a>b) return std::nullopt;\n        const U demand=static_cast<U>(b)-static_cast<U>(a);\n\
    \        while (!pending.empty() && pending.front().deadline<=i) close(i,pending.front().active);\n\
    \        while (live>demand) close(i,std::min(live-demand,pending.front().active));\n\
    \        if (live<demand) {\n            const Z deadline=end(i);\n          \
    \  if (deadline==i) return std::nullopt; // no interval can cover this point\n\
    \            const U need=demand-live;\n            pending.push_back({i,deadline,need});\n\
    \            result.count.lo+=need;\n            result.count.hi+=result.count.lo<need;\n\
    \            live=demand;\n        }\n    }\n    if constexpr (witness) while\
    \ (!pending.empty()) close(n,pending.front().active);\n    return result;\n}\n\
    } // namespace capped_increment_detail\n\n// Increment all entries on [l,r), 1\
    \ <= r-l <= k, by exactly +1 (never -1).\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionCount>\
    \ length_capped_range_increment_count(\n        const P& p,const Q& q,std::size_t\
    \ k) {\n    const std::size_t n=p.size();\n    if (k>=n) return unit_range_addition_count(p,q,UnitRangeAdditionMode::increment_only);\n\
    \    auto r=capped_increment_detail::solve<false>(p,q,[=](std::size_t i){return\
    \ i+std::min(k,n-i);});\n    if (!r) return std::nullopt;\n    return r->count;\n\
    }\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionPlan> length_capped_range_increment_plan(\n\
    \        const P& p,const Q& q,std::size_t k) {\n    const std::size_t n=p.size();\n\
    \    if (k>=n) return unit_range_addition_plan(p,q,UnitRangeAdditionMode::increment_only);\n\
    \    return capped_increment_detail::solve<true>(p,q,[=](std::size_t i){return\
    \ i+std::min(k,n-i);});\n}\n\n// Variant: an interval beginning at l may end at\
    \ any l < r <= max_right[l].\n// max_right must be nondecreasing, i <= max_right[i]\
    \ <= n; i itself forbids that start.\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionCount>\
    \ right_capped_range_increment_count(\n        const P& p,const Q& q,std::span<const\
    \ std::size_t> max_right) {\n    if (p.size()!=q.size()) return std::nullopt;\n\
    \    capped_increment_detail::validate(max_right,p.size());\n    auto r=capped_increment_detail::solve<false>(p,q,[&](std::size_t\
    \ i){return max_right[i];});\n    if (!r) return std::nullopt;\n    return r->count;\n\
    }\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionPlan> right_capped_range_increment_plan(\n\
    \        const P& p,const Q& q,std::span<const std::size_t> max_right) {\n   \
    \ if (p.size()!=q.size()) return std::nullopt;\n    capped_increment_detail::validate(max_right,p.size());\n\
    \    return capped_increment_detail::solve<true>(p,q,[&](std::size_t i){return\
    \ max_right[i];});\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthCappedRangeIncrement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthCappedRangeIncrement.hpp.html\n\
    #include \"UnitRangeAdditionTransform.hpp\"\n#include <algorithm>\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <deque>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <type_traits>\n\
    \nnamespace eez::daily {\nnamespace capped_increment_detail {\nusing Z=std::size_t;\n\
    using U=std::uint64_t;\nstruct Open { Z left, deadline; U active; };\n\ninline\
    \ void validate(std::span<const Z> b, Z n) {\n    if (b.size()!=n) throw std::invalid_argument(\"\
    range increment: one right endpoint per start\");\n    for (Z i=0;i<n;++i)\n \
    \       if (b[i]<i || b[i]>n || (i && b[i]<b[i-1]))\n            throw std::invalid_argument(\"\
    range increment: nondecreasing exclusive right bounds required\");\n}\n\ntemplate<bool\
    \ witness, class P, class Q, class End>\nstd::optional<UnitRangeAdditionPlan>\
    \ solve(const P& p,const Q& q,End end) {\n    using A=std::remove_cvref_t<decltype(p[0])>;\n\
    \    using B=std::remove_cvref_t<decltype(q[0])>;\n    static_assert(std::signed_integral<A>\
    \ && std::signed_integral<B> &&\n                  std::numeric_limits<A>::digits<=63\
    \ && std::numeric_limits<B>::digits<=63);\n    static_assert(std::numeric_limits<Z>::digits<=64);\n\
    \    if (p.size()!=q.size()) return std::nullopt;\n    const Z n=p.size();\n \
    \   std::deque<Open> pending;\n    UnitRangeAdditionPlan result;\n    U live=0;\n\
    \    auto close=[&](Z right,U num) {\n        auto& g=pending.front();\n     \
    \   if constexpr (witness) result.batches.push_back({g.left,right,1,num});\n \
    \       g.active-=num; live-=num;\n        if (!g.active) pending.pop_front();\n\
    \    };\n    for (Z i=0;i<n;++i) {\n        const std::int64_t a=p[i],b=q[i];\n\
    \        if (a>b) return std::nullopt;\n        const U demand=static_cast<U>(b)-static_cast<U>(a);\n\
    \        while (!pending.empty() && pending.front().deadline<=i) close(i,pending.front().active);\n\
    \        while (live>demand) close(i,std::min(live-demand,pending.front().active));\n\
    \        if (live<demand) {\n            const Z deadline=end(i);\n          \
    \  if (deadline==i) return std::nullopt; // no interval can cover this point\n\
    \            const U need=demand-live;\n            pending.push_back({i,deadline,need});\n\
    \            result.count.lo+=need;\n            result.count.hi+=result.count.lo<need;\n\
    \            live=demand;\n        }\n    }\n    if constexpr (witness) while\
    \ (!pending.empty()) close(n,pending.front().active);\n    return result;\n}\n\
    } // namespace capped_increment_detail\n\n// Increment all entries on [l,r), 1\
    \ <= r-l <= k, by exactly +1 (never -1).\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionCount>\
    \ length_capped_range_increment_count(\n        const P& p,const Q& q,std::size_t\
    \ k) {\n    const std::size_t n=p.size();\n    if (k>=n) return unit_range_addition_count(p,q,UnitRangeAdditionMode::increment_only);\n\
    \    auto r=capped_increment_detail::solve<false>(p,q,[=](std::size_t i){return\
    \ i+std::min(k,n-i);});\n    if (!r) return std::nullopt;\n    return r->count;\n\
    }\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionPlan> length_capped_range_increment_plan(\n\
    \        const P& p,const Q& q,std::size_t k) {\n    const std::size_t n=p.size();\n\
    \    if (k>=n) return unit_range_addition_plan(p,q,UnitRangeAdditionMode::increment_only);\n\
    \    return capped_increment_detail::solve<true>(p,q,[=](std::size_t i){return\
    \ i+std::min(k,n-i);});\n}\n\n// Variant: an interval beginning at l may end at\
    \ any l < r <= max_right[l].\n// max_right must be nondecreasing, i <= max_right[i]\
    \ <= n; i itself forbids that start.\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionCount>\
    \ right_capped_range_increment_count(\n        const P& p,const Q& q,std::span<const\
    \ std::size_t> max_right) {\n    if (p.size()!=q.size()) return std::nullopt;\n\
    \    capped_increment_detail::validate(max_right,p.size());\n    auto r=capped_increment_detail::solve<false>(p,q,[&](std::size_t\
    \ i){return max_right[i];});\n    if (!r) return std::nullopt;\n    return r->count;\n\
    }\ntemplate<class P,class Q>\nstd::optional<UnitRangeAdditionPlan> right_capped_range_increment_plan(\n\
    \        const P& p,const Q& q,std::span<const std::size_t> max_right) {\n   \
    \ if (p.size()!=q.size()) return std::nullopt;\n    capped_increment_detail::validate(max_right,p.size());\n\
    \    return capped_increment_detail::solve<true>(p,q,[&](std::size_t i){return\
    \ max_right[i];});\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/UnitRangeAdditionTransform.hpp
  isVerificationFile: false
  path: daily/algorithm/LengthCappedRangeIncrement.hpp
  requiredBy:
  - tests/daily_length_capped_range_increment.cpp
  timestamp: '2026-12-25 01:56:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LengthCappedRangeIncrement.hpp
layout: document
title: "\u9577\u3055\u4E0A\u9650\u3064\u304D\u306E\u533A\u9593 +1 \u3067\u76EE\u6A19\
  \u5217\u306B\u3059\u308B\u6700\u5C0F\u624B\u6570"
---

整数列 $P,Q$ と非負整数 $K$ が与えられる。1 手で、**長さが 1 以上 $K$ 以下**の区間内の全要素に $1$ を加える。$P$ を $Q$ にする最小手数と、それを達成する区間列を求める。区間の長さが「ちょうど $K$」に固定された問題でも、加減算の両方を使う問題でもない。

例えば $K=3$ で $[0,0,0,0]$ から $[1,2,1,1]$ にするには、半開区間 $[0,2)$ と $[1,4)$ の **2 手**。位置 2 で必要数が減ったとき、先に始めた区間を残してしまうと、位置 3 でもう 1 手必要になる。

## API

名前空間は `eez::daily`。$P,Q$ は `size()` と添字アクセスを持つ符号付き 64 bit 以下の整数列。異なる符号付き整数型どうしでもよい。端点はすべて 0 始まりの半開区間。

| 関数 | 結果 |
|---|---|
| `length_capped_range_increment_count(p,q,k)` | 最小手数。到達不能なら `nullopt` |
| `length_capped_range_increment_plan(p,q,k)` | 最小手数と、圧縮した操作列。到達不能なら `nullopt` |
| `right_capped_range_increment_count(p,q,max_right)` / `…_plan(p,q,max_right)` | 開始位置 $l$ ごとの最遠右端 $b_l$ を指定。$l<r\le b_l$ の任意の区間 $[l,r)$ を使える |

手数は [上限のない区間加算](UnitRangeAdditionTransform.hpp.html) と同じ `UnitRangeAdditionCount`。64 bit 2 語に収め、`decimal()` で十進表示できる。手順の `count` はその最小手数、`batches` の各要素 `{left,right,delta,repeat}` はその区間に $+1$ を `repeat` 回加えるという意味で、`delta` は必ず $+1$。各 `repeat` は `uint64_t` に収まる。元の $P$ も $Q$ も変更しない。

**可否。** 長さが違うか、ある $i$ で $P_i>Q_i$ なら不可能。$K>0$ なら他の条件はなく、$K=0$ では初めから等しい場合のみ可能。空列同士は 0 手。

**位置ごとの上限。** `std::span<const std::size_t>` で $N$ 個の値を渡す（`vector<size_t>` も可）。$i\le b_i\le N$ かつ $b_i$ が非減少であること。同じ長さの入力で上限列がこの規約を満たさなければ `invalid_argument`。$b_i=i$ はその位置から開始不可で、単調性よりそれ以前の区間でも位置 $i$ を覆えない。したがってその位置だけは $P_i=Q_i$ が必要。他の位置は単独で増やせるので、これで十分。例えば区間がある境界を越えられない場合、$b_i$ をその区画の右端にする。非単調な終了条件には対応しない。

~~~cpp
#include "daily/algorithm/LengthCappedRangeIncrement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,2,1,1};
    auto plan=length_capped_range_increment_plan(p,q,3);
    assert(plan && plan->count.decimal()=="2");
    for (auto [l,r,delta,times]:plan->batches) {
        assert(r-l<=3 && delta==1);
        for (auto i=l;i<r;++i) p[i]+=static_cast<int>(times); // この例では times=1
    }
    assert(p==q);
    std::vector<std::size_t> barrier{2,2,4,4};
    assert(right_capped_range_increment_count(std::vector<int>(4),std::vector<int>(4,1),barrier)->lo==2);
}
~~~

## 最短になる理由

高さの差を $d_i=Q_i-P_i$ とする。位置 $i$ をちょうど $d_i$ 本の区間が覆えばよい。左から走査して、右端の上限に達したものを閉じる。残りが多ければ開始位置が古いものから閉じ、足りなければ不足した分だけ $i$ で開く。固定上限版は $b_l=\min(N,l+K)$ の場合にあたる。

この方針と $i$ の直前まで同じ決定をした最適解を取る。

1. **余計な終了と開始をなくせる。** まだ続けられる $[l,i)$ を閉じながら $[i,t)$ を新しく開いた場合、$t\le b_l$ なら一本にできる。$t>b_l$ なら二本を $[l,b_l),[b_l,t)$ に替える。$i<b_l<t$ かつ $b_{b_l}\ge b_i\ge t$ なので両方とも合法である。どちらも被覆数を変えず、手数を増やさず、$i$ での余計な開始を取り除ける。
2. **古い開始を先に閉じてよい。** $u<v<i$ で、古い方の $[u,t)$ が続いて新しい方の $[v,i)$ が終わるなら、$[u,i),[v,t)$ に替える。$b_u\le b_v$ なので新しい方は $t$ まで伸ばせる。被覆も手数も同じで、以前の判断は変わらない。

よって毎回この走査に合わせた最適解が存在する。実装では同じ位置で開く区間を本数でまとめ、両端キューから古い順に閉じる。各開始グループがすべて閉じられるのは一度で、部分的に閉じるのは 1 位置に高々一度。その位置では新規に開かないので、出力は合計でも **$N$ バッチ以下**。単位操作数に比例した展開は不要である。

## 計算量・検証

すべて $O(N)$ 時間。固定上限が $1\le K<N$ なら出力以外の空間は $O(K)$、位置別上限版は $O(N)$。$K\ge N$ では上限なしの実装を再利用し、手数のみは追加 $O(1)$、手順構成は $O(N)$ 空間。$K=0$ は追加 $O(1)$ 空間。

各座標の高さを 0・1・2 とした小さい列で、許された区間を実際に加算する BFS と 91,676 組を比較した。非減少の右端上限や「開始不可」も列挙し、最短手順を再生する。長さ 200,001 の列で、符号付き 64 bit の最小値から最大値までの一様増加と、増やす位置が交互に現れる例について、圧縮手順のまま正確な 2 語の手数と全位置を検証する。
