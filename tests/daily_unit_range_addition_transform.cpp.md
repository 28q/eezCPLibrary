---
data:
  _extendedDependsOn:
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
    }  // namespace eez::daily\n#line 2 \"tests/daily_unit_range_addition_transform.cpp\"\
    \n\n#line 4 \"tests/daily_unit_range_addition_transform.cpp\"\n#include <cassert>\n\
    #line 6 \"tests/daily_unit_range_addition_transform.cpp\"\n#include <iostream>\n\
    #line 8 \"tests/daily_unit_range_addition_transform.cpp\"\n#include <map>\n#include\
    \ <queue>\n#include <random>\n#line 12 \"tests/daily_unit_range_addition_transform.cpp\"\
    \n\nusing namespace eez::daily;\nusing Mode = UnitRangeAdditionMode;\n\n// Replay\
    \ every compressed batch without expanding its multiplicity. Encoding the\n//\
    \ signed axis in ascending order lets the oracle check all intermediate bounds.\n\
    template<class P, class Q>\nvoid replay(const P& p, const Q& q, const UnitRangeAdditionPlan&\
    \ plan, Mode mode) {\n    const auto key = [](std::int64_t v) { return std::uint64_t(v)\
    \ ^ (std::uint64_t{1} << 63); };\n    std::vector<std::uint64_t> actual;\n   \
    \ for (auto v : p) actual.push_back(key(v));\n    assert(plan.batches.size() <=\
    \ p.size());\n    UnitRangeAdditionCount counted;\n    for (auto [l, r, delta,\
    \ times] : plan.batches) {\n        assert(l < r && r <= actual.size() && times);\n\
    \        assert(delta == 1 || (delta == -1 && mode == Mode::signed_unit));\n \
    \       for (auto j = l; j < r; ++j) {\n            const auto end = key(q[j]);\n\
    \            if (delta == 1) {\n                assert(actual[j] <= end && times\
    \ <= end - actual[j]);\n                actual[j] += times;\n            } else\
    \ {\n                assert(end <= actual[j] && times <= actual[j] - end);\n \
    \               actual[j] -= times;\n            }\n        }\n        if (times\
    \ > std::numeric_limits<std::uint64_t>::max() - counted.lo) ++counted.hi;\n  \
    \      counted.lo += times;\n    }\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) assert(actual[i] == key(q[i]));\n    assert(counted == plan.count);\n}\n\
    \nusing Row = std::vector<int>;\n// Unbounded integer state graph: enumerate all\
    \ walks out to a finite depth,\n// clipping only path length, never a coordinate\
    \ or the intervals available.\nstd::map<Row, int> bfs(int n, int depth, Mode mode)\
    \ {\n    Row zero(n);\n    std::map<Row, int> distance{{zero, 0}};\n    std::queue<Row>\
    \ pending;\n    pending.push(zero);\n    while (!pending.empty()) {\n        Row\
    \ cur = pending.front();\n        pending.pop();\n        const int d = distance.at(cur);\n\
    \        if (d == depth) continue;\n        for (int left = 0; left < n; ++left)\
    \ for (int delta : {-1, 1}) {\n            if (delta == -1 && mode == Mode::increment_only)\
    \ continue;\n            Row next = cur;\n            for (int right = left; right\
    \ < n; ++right) {\n                next[right] += delta;\n                if (distance.emplace(next,\
    \ d + 1).second) pending.push(next);\n            }\n        }\n    }\n    return\
    \ distance;\n}\n\nint main() {\n    std::mt19937 rng(20261224);\n    std::size_t\
    \ oracle_cases = 0;\n    for (int n = 0; n <= 4; ++n) for (auto mode : {Mode::signed_unit,\
    \ Mode::increment_only}) {\n        auto dist = bfs(n, 6, mode);\n        for\
    \ (auto& [delta, expected] : dist) {\n            Row p(n), q(n);\n          \
    \  for (int i = 0; i < n; ++i) {\n                p[i] = int(rng() % 31) - 15;\n\
    \                q[i] = p[i] + delta[i];\n            }\n            const auto\
    \ count = unit_range_addition_count(p, q, mode);\n            const auto plan\
    \ = unit_range_addition_plan(p, q, mode);\n            assert(count && plan &&\
    \ count->hi == 0 && count->lo == std::uint64_t(expected));\n            assert(plan->count\
    \ == *count);\n            replay(p, q, *plan, mode);\n            ++oracle_cases;\n\
    \        }\n    }\n    Row z(4);\n    for (int a = -2; a <= 2; ++a) for (int b\
    \ = -2; b <= 2; ++b)\n        for (int c = -2; c <= 2; ++c) for (int d = -2; d\
    \ <= 2; ++d) {\n            Row q{a, b, c, d};\n            const bool possible\
    \ = a >= 0 && b >= 0 && c >= 0 && d >= 0;\n            assert(bool(unit_range_addition_count(z,\
    \ q, Mode::increment_only)) == possible);\n            assert(bool(unit_range_addition_plan(z,\
    \ q, Mode::increment_only)) == possible);\n        }\n\n    const auto min = std::numeric_limits<std::int64_t>::min();\n\
    \    const auto max = std::numeric_limits<std::int64_t>::max();\n    const auto\
    \ umax = std::numeric_limits<std::uint64_t>::max();\n    std::vector<std::int64_t>\
    \ p{min, max, min, max}, q{max, min, max, min};\n    auto plan = unit_range_addition_plan(p,\
    \ q);\n    assert(plan && plan->count.hi == 3 && plan->count.lo == umax - 3);\n\
    \    assert(plan->count.decimal() == \"73786976294838206460\");\n    assert(plan->batches.size()\
    \ == 4);\n    for (const auto& batch : plan->batches) assert(batch.repeat == umax);\n\
    \    replay(p, q, *plan, Mode::signed_unit);\n\n    assert(!unit_range_addition_plan(p,\
    \ q, Mode::increment_only));\n    assert(!unit_range_addition_count(p, Row{0}));\n\
    \    assert(!unit_range_addition_plan(Row{}, Row{3}));\n    std::array<short,\
    \ 5> mixed{0, 1, 0, 2, 0};\n    auto add = unit_range_addition_plan(mixed, Row{4,\
    \ 3, 3, 2, 5}, Mode::increment_only);\n    assert(add && add->count.decimal()\
    \ == \"10\");\n    replay(mixed, Row{4, 3, 3, 2, 5}, *add, Mode::increment_only);\n\
    \n    // Dense, nested plan. Expanding repetitions or replaying each interval\n\
    \    // element by element here would be enormous; test endpoints via a diff scan.\n\
    \    constexpr int n = 200000;\n    p.assign(n, 0);\n    q.resize(n);\n    for\
    \ (int i = 0; i < n; ++i) q[i] = std::int64_t(std::min(i + 1, n - i)) * 1000000000;\n\
    \    plan = unit_range_addition_plan(p, q);\n    assert(plan && plan->count.decimal()\
    \ == \"100000000000000\");\n    assert(plan->batches.size() == n / 2);\n    std::vector<std::int64_t>\
    \ diff(n + 1);\n    for (auto [l, r, delta, times] : plan->batches) {\n      \
    \  assert(l < r && r <= q.size() && delta == 1 && times == 1000000000);\n    \
    \    diff[l] += std::int64_t(times);\n        diff[r] -= std::int64_t(times);\n\
    \    }\n    std::int64_t offset = 0;\n    for (int i = 0; i < n; ++i) assert((offset\
    \ += diff[i]) == q[i]);\n\n    std::cout << \"unbounded BFS: \" << oracle_cases\n\
    \              << \" optimum counts + witness replays; 625 increment-only feasibility\
    \ cases\\n\";\n}\n"
  code: "#include \"../daily/algorithm/UnitRangeAdditionTransform.hpp\"\n\n#include\
    \ <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <map>\n#include <queue>\n#include <random>\n#include <vector>\n\
    \nusing namespace eez::daily;\nusing Mode = UnitRangeAdditionMode;\n\n// Replay\
    \ every compressed batch without expanding its multiplicity. Encoding the\n//\
    \ signed axis in ascending order lets the oracle check all intermediate bounds.\n\
    template<class P, class Q>\nvoid replay(const P& p, const Q& q, const UnitRangeAdditionPlan&\
    \ plan, Mode mode) {\n    const auto key = [](std::int64_t v) { return std::uint64_t(v)\
    \ ^ (std::uint64_t{1} << 63); };\n    std::vector<std::uint64_t> actual;\n   \
    \ for (auto v : p) actual.push_back(key(v));\n    assert(plan.batches.size() <=\
    \ p.size());\n    UnitRangeAdditionCount counted;\n    for (auto [l, r, delta,\
    \ times] : plan.batches) {\n        assert(l < r && r <= actual.size() && times);\n\
    \        assert(delta == 1 || (delta == -1 && mode == Mode::signed_unit));\n \
    \       for (auto j = l; j < r; ++j) {\n            const auto end = key(q[j]);\n\
    \            if (delta == 1) {\n                assert(actual[j] <= end && times\
    \ <= end - actual[j]);\n                actual[j] += times;\n            } else\
    \ {\n                assert(end <= actual[j] && times <= actual[j] - end);\n \
    \               actual[j] -= times;\n            }\n        }\n        if (times\
    \ > std::numeric_limits<std::uint64_t>::max() - counted.lo) ++counted.hi;\n  \
    \      counted.lo += times;\n    }\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) assert(actual[i] == key(q[i]));\n    assert(counted == plan.count);\n}\n\
    \nusing Row = std::vector<int>;\n// Unbounded integer state graph: enumerate all\
    \ walks out to a finite depth,\n// clipping only path length, never a coordinate\
    \ or the intervals available.\nstd::map<Row, int> bfs(int n, int depth, Mode mode)\
    \ {\n    Row zero(n);\n    std::map<Row, int> distance{{zero, 0}};\n    std::queue<Row>\
    \ pending;\n    pending.push(zero);\n    while (!pending.empty()) {\n        Row\
    \ cur = pending.front();\n        pending.pop();\n        const int d = distance.at(cur);\n\
    \        if (d == depth) continue;\n        for (int left = 0; left < n; ++left)\
    \ for (int delta : {-1, 1}) {\n            if (delta == -1 && mode == Mode::increment_only)\
    \ continue;\n            Row next = cur;\n            for (int right = left; right\
    \ < n; ++right) {\n                next[right] += delta;\n                if (distance.emplace(next,\
    \ d + 1).second) pending.push(next);\n            }\n        }\n    }\n    return\
    \ distance;\n}\n\nint main() {\n    std::mt19937 rng(20261224);\n    std::size_t\
    \ oracle_cases = 0;\n    for (int n = 0; n <= 4; ++n) for (auto mode : {Mode::signed_unit,\
    \ Mode::increment_only}) {\n        auto dist = bfs(n, 6, mode);\n        for\
    \ (auto& [delta, expected] : dist) {\n            Row p(n), q(n);\n          \
    \  for (int i = 0; i < n; ++i) {\n                p[i] = int(rng() % 31) - 15;\n\
    \                q[i] = p[i] + delta[i];\n            }\n            const auto\
    \ count = unit_range_addition_count(p, q, mode);\n            const auto plan\
    \ = unit_range_addition_plan(p, q, mode);\n            assert(count && plan &&\
    \ count->hi == 0 && count->lo == std::uint64_t(expected));\n            assert(plan->count\
    \ == *count);\n            replay(p, q, *plan, mode);\n            ++oracle_cases;\n\
    \        }\n    }\n    Row z(4);\n    for (int a = -2; a <= 2; ++a) for (int b\
    \ = -2; b <= 2; ++b)\n        for (int c = -2; c <= 2; ++c) for (int d = -2; d\
    \ <= 2; ++d) {\n            Row q{a, b, c, d};\n            const bool possible\
    \ = a >= 0 && b >= 0 && c >= 0 && d >= 0;\n            assert(bool(unit_range_addition_count(z,\
    \ q, Mode::increment_only)) == possible);\n            assert(bool(unit_range_addition_plan(z,\
    \ q, Mode::increment_only)) == possible);\n        }\n\n    const auto min = std::numeric_limits<std::int64_t>::min();\n\
    \    const auto max = std::numeric_limits<std::int64_t>::max();\n    const auto\
    \ umax = std::numeric_limits<std::uint64_t>::max();\n    std::vector<std::int64_t>\
    \ p{min, max, min, max}, q{max, min, max, min};\n    auto plan = unit_range_addition_plan(p,\
    \ q);\n    assert(plan && plan->count.hi == 3 && plan->count.lo == umax - 3);\n\
    \    assert(plan->count.decimal() == \"73786976294838206460\");\n    assert(plan->batches.size()\
    \ == 4);\n    for (const auto& batch : plan->batches) assert(batch.repeat == umax);\n\
    \    replay(p, q, *plan, Mode::signed_unit);\n\n    assert(!unit_range_addition_plan(p,\
    \ q, Mode::increment_only));\n    assert(!unit_range_addition_count(p, Row{0}));\n\
    \    assert(!unit_range_addition_plan(Row{}, Row{3}));\n    std::array<short,\
    \ 5> mixed{0, 1, 0, 2, 0};\n    auto add = unit_range_addition_plan(mixed, Row{4,\
    \ 3, 3, 2, 5}, Mode::increment_only);\n    assert(add && add->count.decimal()\
    \ == \"10\");\n    replay(mixed, Row{4, 3, 3, 2, 5}, *add, Mode::increment_only);\n\
    \n    // Dense, nested plan. Expanding repetitions or replaying each interval\n\
    \    // element by element here would be enormous; test endpoints via a diff scan.\n\
    \    constexpr int n = 200000;\n    p.assign(n, 0);\n    q.resize(n);\n    for\
    \ (int i = 0; i < n; ++i) q[i] = std::int64_t(std::min(i + 1, n - i)) * 1000000000;\n\
    \    plan = unit_range_addition_plan(p, q);\n    assert(plan && plan->count.decimal()\
    \ == \"100000000000000\");\n    assert(plan->batches.size() == n / 2);\n    std::vector<std::int64_t>\
    \ diff(n + 1);\n    for (auto [l, r, delta, times] : plan->batches) {\n      \
    \  assert(l < r && r <= q.size() && delta == 1 && times == 1000000000);\n    \
    \    diff[l] += std::int64_t(times);\n        diff[r] -= std::int64_t(times);\n\
    \    }\n    std::int64_t offset = 0;\n    for (int i = 0; i < n; ++i) assert((offset\
    \ += diff[i]) == q[i]);\n\n    std::cout << \"unbounded BFS: \" << oracle_cases\n\
    \              << \" optimum counts + witness replays; 625 increment-only feasibility\
    \ cases\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/UnitRangeAdditionTransform.hpp
  isVerificationFile: false
  path: tests/daily_unit_range_addition_transform.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_unit_range_addition_transform.cpp
layout: document
redirect_from:
- /library/tests/daily_unit_range_addition_transform.cpp
- /library/tests/daily_unit_range_addition_transform.cpp.html
title: tests/daily_unit_range_addition_transform.cpp
---
