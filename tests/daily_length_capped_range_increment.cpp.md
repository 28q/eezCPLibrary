---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LengthCappedRangeIncrement.hpp
    title: "\u9577\u3055\u4E0A\u9650\u3064\u304D\u306E\u533A\u9593 +1 \u3067\u76EE\
      \u6A19\u5217\u306B\u3059\u308B\u6700\u5C0F\u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/UnitRangeAdditionTransform.hpp
    title: "\u533A\u9593\u3092\u4E00\u5B9A\u5024\u305A\u3064\u5897\u6E1B\u3057\u3066\
      \u76EE\u6A19\u5217\u306B\u5408\u308F\u305B\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ max_right[i];});\n}\n} // namespace eez::daily\n#line 3 \"tests/daily_length_capped_range_increment.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_length_capped_range_increment.cpp\"\
    \n#include <iostream>\n#line 7 \"tests/daily_length_capped_range_increment.cpp\"\
    \n#include <queue>\n#line 9 \"tests/daily_length_capped_range_increment.cpp\"\n\
    \nusing namespace eez::daily;\nusing I=std::int64_t;using U=std::uint64_t;using\
    \ Z=std::size_t;\nusing Caps=std::vector<Z>;using Values=std::vector<I>;\nstatic\
    \ constexpr U umax=std::numeric_limits<U>::max();\nstatic void checked_add(U&\
    \ a,U b){assert(b<=umax-a);a+=b;}\nstatic void replay(const Values& p,const Values&\
    \ q,const Caps& b,const UnitRangeAdditionPlan& a){\n    const Z n=p.size();std::vector<U>\
    \ begin(n+1),finish(n+1);\n    assert(a.batches.size()<=n);UnitRangeAdditionCount\
    \ total;\n    for(auto [l,r,delta,times]:a.batches){\n        assert(delta==1\
    \ && l<r && r<=b.at(l) && r<=n && times);\n        checked_add(begin[l],times);checked_add(finish[r],times);\n\
    \        total.lo+=times;total.hi+=total.lo<times;\n    }\n    assert(total==a.count);\n\
    \    U live=0;\n    for(Z i=0;i<n;++i){\n        assert(finish[i]<=live);live-=finish[i];checked_add(live,begin[i]);\n\
    \        assert(p[i]<=q[i] && static_cast<U>(q[i])-static_cast<U>(p[i])==live);\n\
    \    }\n    assert(finish[n]==live);\n}\nstatic std::size_t count_checks=0;\n\
    static void check_small(const Caps& b,int k=-1){\n    const int n=static_cast<int>(b.size());std::vector<int>\
    \ pow3(n+1,1);\n    for(int i=0;i<n;++i)pow3[i+1]=3*pow3[i];\n    std::vector<int>\
    \ dist(pow3[n],-1),fifo{0};dist[0]=0;\n    // A state consists of all cell heights.\
    \ Enumerate each legal nonempty interval\n    // literally, stopping when one\
    \ of its cells already has height 2.\n    for(Z head=0;head<fifo.size();++head){\n\
    \        const int x=fifo[head];\n        for(int l=0;l<n;++l){int y=x;\n    \
    \        for(int r=l;r<static_cast<int>(b[l]);++r){\n                if(x/pow3[r]%3==2)break;\n\
    \                y+=pow3[r];\n                if(dist[y]<0){dist[y]=dist[x]+1;fifo.push_back(y);}\n\
    \            }\n        }\n    }\n    Values p(n),q(n);\n    for(int i=0;i<n;++i)p[i]=i%4-2;\n\
    \    for(int s=0;s<pow3[n];++s){\n        for(int i=0;i<n;++i)q[i]=p[i]+s/pow3[i]%3;\n\
    \        auto rc=right_capped_range_increment_count(p,q,b); auto rp=right_capped_range_increment_plan(p,q,b);\n\
    \        auto compare=[&](const auto& c,const auto& plan){\n            ++count_checks;\
    \ assert(bool(c)==(dist[s]>=0) && bool(plan)==bool(c));\n            if(!c)return;\n\
    \            const UnitRangeAdditionCount e{0,static_cast<U>(dist[s])};\n    \
    \        assert(*c==e && plan->count==e);replay(p,q,b,*plan);\n        };\n  \
    \      compare(rc,rp);\n        if(k>=0)compare(length_capped_range_increment_count(p,q,k),length_capped_range_increment_plan(p,q,k));\n\
    \    }\n}\nstatic void caps(Caps& b,Z i){\n    if(i==b.size()){check_small(b);return;}\n\
    \    for(Z t=std::max(i,i?b[i-1]:Z{0});t<=b.size();++t){b[i]=t;caps(b,i+1);}\n\
    }\nstatic Caps fixed(Z n,Z k){Caps b(n);for(Z i=0;i<n;++i)b[i]=i+std::min(k,n-i);return\
    \ b;}\nint main(){\n    for(Z n=0;n<=5;++n){Caps b(n);caps(b,0);}\n    for(Z n=0;n<=7;++n)for(Z\
    \ k=0;k<=n+1;++k)check_small(fixed(n,k),static_cast<int>(k));\n    const Values\
    \ p4(4);\n    auto oldfirst=length_capped_range_increment_plan(p4,Values{1,2,1,1},3);\n\
    \    assert(oldfirst && oldfirst->count.lo==2); // newest-first would need three\n\
    \    auto barriers=right_capped_range_increment_plan(p4,Values(4,1),Caps{2,2,4,4});\n\
    \    assert(barriers && barriers->count.lo==2);\n    assert(!length_capped_range_increment_count(Values{0},Values{-1},1));\n\
    \    assert(!length_capped_range_increment_plan(Values{0},Values{},1));\n    assert(!right_capped_range_increment_plan(Values{0},Values{1},Caps{0}));\n\
    \    assert(!length_capped_range_increment_plan(Values{0},Values{1},0));\n   \
    \ assert(length_capped_range_increment_plan(Values{-4},Values{-4},0)->batches.empty());\n\
    \    for(const Caps& invalid:std::vector<Caps>{{4,3,4,4},{1,1,1,4},{1,5,5,5},{1,2,3}}){\n\
    \        bool threw=false;try{(void)right_capped_range_increment_plan(p4,p4,invalid);}\n\
    \        catch(const std::invalid_argument&){threw=true;}assert(threw);\n    }\n\
    \    const Z n=200001;Values a(n,std::numeric_limits<I>::min()),q(n,std::numeric_limits<I>::max());\n\
    \    for(Z k:{Z{1},Z{997},std::numeric_limits<Z>::max()}){\n        const Z blocks=1+(n-1)/k;\n\
    \        const auto u=static_cast<U>(blocks);UnitRangeAdditionCount e{u-1,U{0}-u};\n\
    \        auto plan=length_capped_range_increment_plan(a,q,k);\n        assert(plan\
    \ && plan->count==e && plan->batches.size()==blocks);\n        assert(length_capped_range_increment_count(a,q,k)==e);replay(a,q,fixed(n,k),*plan);\n\
    \    }\n    Values alt(n);for(Z i=0;i<n;++i)alt[i]=i%2?q[i]:a[i];\n    auto p=length_capped_range_increment_plan(a,alt,963);\n\
    \    const U blocks=n/2;UnitRangeAdditionCount e{blocks-1,U{0}-blocks};\n    assert(p\
    \ && p->count==e && p->batches.size()==blocks);replay(a,alt,fixed(n,963),*p);\n\
    \    std::cout<<count_checks<<\" demand/cap BFS comparisons, extreme batches replayed\\\
    n\";\n}\n"
  code: "#include \"../daily/algorithm/LengthCappedRangeIncrement.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <queue>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;using U=std::uint64_t;using Z=std::size_t;\nusing Caps=std::vector<Z>;using\
    \ Values=std::vector<I>;\nstatic constexpr U umax=std::numeric_limits<U>::max();\n\
    static void checked_add(U& a,U b){assert(b<=umax-a);a+=b;}\nstatic void replay(const\
    \ Values& p,const Values& q,const Caps& b,const UnitRangeAdditionPlan& a){\n \
    \   const Z n=p.size();std::vector<U> begin(n+1),finish(n+1);\n    assert(a.batches.size()<=n);UnitRangeAdditionCount\
    \ total;\n    for(auto [l,r,delta,times]:a.batches){\n        assert(delta==1\
    \ && l<r && r<=b.at(l) && r<=n && times);\n        checked_add(begin[l],times);checked_add(finish[r],times);\n\
    \        total.lo+=times;total.hi+=total.lo<times;\n    }\n    assert(total==a.count);\n\
    \    U live=0;\n    for(Z i=0;i<n;++i){\n        assert(finish[i]<=live);live-=finish[i];checked_add(live,begin[i]);\n\
    \        assert(p[i]<=q[i] && static_cast<U>(q[i])-static_cast<U>(p[i])==live);\n\
    \    }\n    assert(finish[n]==live);\n}\nstatic std::size_t count_checks=0;\n\
    static void check_small(const Caps& b,int k=-1){\n    const int n=static_cast<int>(b.size());std::vector<int>\
    \ pow3(n+1,1);\n    for(int i=0;i<n;++i)pow3[i+1]=3*pow3[i];\n    std::vector<int>\
    \ dist(pow3[n],-1),fifo{0};dist[0]=0;\n    // A state consists of all cell heights.\
    \ Enumerate each legal nonempty interval\n    // literally, stopping when one\
    \ of its cells already has height 2.\n    for(Z head=0;head<fifo.size();++head){\n\
    \        const int x=fifo[head];\n        for(int l=0;l<n;++l){int y=x;\n    \
    \        for(int r=l;r<static_cast<int>(b[l]);++r){\n                if(x/pow3[r]%3==2)break;\n\
    \                y+=pow3[r];\n                if(dist[y]<0){dist[y]=dist[x]+1;fifo.push_back(y);}\n\
    \            }\n        }\n    }\n    Values p(n),q(n);\n    for(int i=0;i<n;++i)p[i]=i%4-2;\n\
    \    for(int s=0;s<pow3[n];++s){\n        for(int i=0;i<n;++i)q[i]=p[i]+s/pow3[i]%3;\n\
    \        auto rc=right_capped_range_increment_count(p,q,b); auto rp=right_capped_range_increment_plan(p,q,b);\n\
    \        auto compare=[&](const auto& c,const auto& plan){\n            ++count_checks;\
    \ assert(bool(c)==(dist[s]>=0) && bool(plan)==bool(c));\n            if(!c)return;\n\
    \            const UnitRangeAdditionCount e{0,static_cast<U>(dist[s])};\n    \
    \        assert(*c==e && plan->count==e);replay(p,q,b,*plan);\n        };\n  \
    \      compare(rc,rp);\n        if(k>=0)compare(length_capped_range_increment_count(p,q,k),length_capped_range_increment_plan(p,q,k));\n\
    \    }\n}\nstatic void caps(Caps& b,Z i){\n    if(i==b.size()){check_small(b);return;}\n\
    \    for(Z t=std::max(i,i?b[i-1]:Z{0});t<=b.size();++t){b[i]=t;caps(b,i+1);}\n\
    }\nstatic Caps fixed(Z n,Z k){Caps b(n);for(Z i=0;i<n;++i)b[i]=i+std::min(k,n-i);return\
    \ b;}\nint main(){\n    for(Z n=0;n<=5;++n){Caps b(n);caps(b,0);}\n    for(Z n=0;n<=7;++n)for(Z\
    \ k=0;k<=n+1;++k)check_small(fixed(n,k),static_cast<int>(k));\n    const Values\
    \ p4(4);\n    auto oldfirst=length_capped_range_increment_plan(p4,Values{1,2,1,1},3);\n\
    \    assert(oldfirst && oldfirst->count.lo==2); // newest-first would need three\n\
    \    auto barriers=right_capped_range_increment_plan(p4,Values(4,1),Caps{2,2,4,4});\n\
    \    assert(barriers && barriers->count.lo==2);\n    assert(!length_capped_range_increment_count(Values{0},Values{-1},1));\n\
    \    assert(!length_capped_range_increment_plan(Values{0},Values{},1));\n    assert(!right_capped_range_increment_plan(Values{0},Values{1},Caps{0}));\n\
    \    assert(!length_capped_range_increment_plan(Values{0},Values{1},0));\n   \
    \ assert(length_capped_range_increment_plan(Values{-4},Values{-4},0)->batches.empty());\n\
    \    for(const Caps& invalid:std::vector<Caps>{{4,3,4,4},{1,1,1,4},{1,5,5,5},{1,2,3}}){\n\
    \        bool threw=false;try{(void)right_capped_range_increment_plan(p4,p4,invalid);}\n\
    \        catch(const std::invalid_argument&){threw=true;}assert(threw);\n    }\n\
    \    const Z n=200001;Values a(n,std::numeric_limits<I>::min()),q(n,std::numeric_limits<I>::max());\n\
    \    for(Z k:{Z{1},Z{997},std::numeric_limits<Z>::max()}){\n        const Z blocks=1+(n-1)/k;\n\
    \        const auto u=static_cast<U>(blocks);UnitRangeAdditionCount e{u-1,U{0}-u};\n\
    \        auto plan=length_capped_range_increment_plan(a,q,k);\n        assert(plan\
    \ && plan->count==e && plan->batches.size()==blocks);\n        assert(length_capped_range_increment_count(a,q,k)==e);replay(a,q,fixed(n,k),*plan);\n\
    \    }\n    Values alt(n);for(Z i=0;i<n;++i)alt[i]=i%2?q[i]:a[i];\n    auto p=length_capped_range_increment_plan(a,alt,963);\n\
    \    const U blocks=n/2;UnitRangeAdditionCount e{blocks-1,U{0}-blocks};\n    assert(p\
    \ && p->count==e && p->batches.size()==blocks);replay(a,alt,fixed(n,963),*p);\n\
    \    std::cout<<count_checks<<\" demand/cap BFS comparisons, extreme batches replayed\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/LengthCappedRangeIncrement.hpp
  - daily/algorithm/UnitRangeAdditionTransform.hpp
  isVerificationFile: false
  path: tests/daily_length_capped_range_increment.cpp
  requiredBy: []
  timestamp: '2026-12-25 01:56:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_length_capped_range_increment.cpp
layout: document
redirect_from:
- /library/tests/daily_length_capped_range_increment.cpp
- /library/tests/daily_length_capped_range_increment.cpp.html
title: tests/daily_length_capped_range_increment.cpp
---
