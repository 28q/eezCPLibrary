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
    }  // namespace eez::daily\n#line 2 \"tests/daily_fixed_step_range_addition.cpp\"\
    \n#include <cassert>\n#include <cstdlib>\n#include <iostream>\n#include <map>\n\
    #include <queue>\n#include <random>\nusing namespace eez::daily;\nusing Mode=FixedStepRangeAdditionMode;using\
    \ U=std::uint64_t;using I=std::int64_t;\nusing V=std::vector<int>;using A=std::vector<I>;\n\
    \nstd::map<V,int> bfs(int n,int h,Mode mode,int radius) {\n    const V p(n);\n\
    \    std::map<V,int> d{{p,0}};std::queue<V> q;q.push(p);\n    while(!q.empty()){\n\
    \        V a=q.front();q.pop();int distance=d.at(a);\n        if(distance>=radius)continue;\n\
    \        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r)for(int s:{1,-1}){\n     \
    \       if(s<0 && mode==Mode::literal_only)continue;\n            auto b=a;for(int\
    \ i=l;i<r;++i)b[i]+=s*h;\n            if(d.emplace(b,distance+1).second)q.push(b);\n\
    \        }\n    }\n    return d;\n}\nint main() {\n    U cases=0,witness=0;\n\
    \    for(int n=0,m=1;n<=4;++n,m*=5)for(int h:{-3,-2,-1,0,1,2,3})for(auto mode:{Mode::both_signs,Mode::literal_only}){\n\
    \        // In [-2,2]^n, if a target can be reached, singleton operations give\n\
    \        // an upper bound n*floor(2/|h|); BFS itself imposes no coordinate box.\n\
    \        auto d=bfs(n,h,mode,h?n*(2/std::abs(h)):0);\n        for(int v=0;v<m;++v){\n\
    \            V delta(n),p(n),q(n);int k=v;\n            for(int i=0;i<n;++i){delta[i]=k%5-2;k/=5;p[i]=(i*7+v)%19-9;q[i]=p[i]+delta[i];}\n\
    \            auto it=d.find(delta);auto c=fixed_step_range_addition_count(p,q,h,mode);\n\
    \            auto w=fixed_step_range_addition_plan(p,q,h,mode);++cases;\n    \
    \        assert(bool(c)==(it!=d.end()) && bool(c)==bool(w));if(!w)continue;\n\
    \            ++witness;assert(w->count==*c && c->hi==0 && c->lo==U(it->second));U\
    \ steps=0;V x=p;\n            for(auto [l,r,s,t]:w->batches) {\n             \
    \   assert(l<r && r<=x.size() && (s==1 || s==-1) && t>0);\n                if(mode==Mode::literal_only)assert(s*h>0);\n\
    \                for(U j=0;j<t;++j){\n                    for(auto i=l;i<r;++i){\n\
    \                        x[i]+=s*std::abs(h);\n                        assert(std::min(p[i],q[i])<=x[i]\
    \ && x[i]<=std::max(p[i],q[i]));\n                    }\n                    ++steps;\n\
    \                }\n            }\n            assert(x==q && steps==c->lo &&\
    \ w->replay(p)==A(q.begin(),q.end()));\n        }\n    }\n    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const U mx=std::numeric_limits<U>::max();\n    {\n        A p{lo,hi,lo,hi},q{hi,lo,hi,lo};\n\
    \        auto w=fixed_step_range_addition_plan(p,q,mx);assert(w && w->count.decimal()==\"\
    4\");\n        for(auto b:w->batches)assert(b.repeat==1);\n        assert(w->magnitude==mx\
    \ && w->replay(p)==q && !w->replay(q) && !w->replay(A{}));\n        auto minusmax=FixedRangeAdditionStep::negative(mx);\n\
    \        auto onlyminus=fixed_step_range_addition_plan(A{hi,hi},A{lo,lo},minusmax,Mode::literal_only);\n\
    \        assert((onlyminus && onlyminus->count.lo==1 && onlyminus->batches[0].delta==-1\
    \ &&\n                onlyminus->replay(A{hi,hi})==A{lo,lo}));\n        assert(!fixed_step_range_addition_count(A{lo},A{hi},minusmax,Mode::literal_only));\n\
    \        assert(fixed_step_range_addition_count(A{lo},A{hi},minusmax)->lo==1);\n\
    \        assert(fixed_step_range_addition_plan(A{hi},A{hi},FixedRangeAdditionStep::negative(0))->count.lo==0);\n\
    \        auto unit=fixed_step_range_addition_plan(p,q,U{1});\n        assert((unit\
    \ && unit->count==UnitRangeAdditionCount{3,mx-3} && unit->replay(p)==q));\n  \
    \      assert(!fixed_step_range_addition_plan(p,q,2) && !fixed_step_range_addition_plan(p,q,mx,Mode::literal_only));\n\
    \        auto zero=fixed_step_range_addition_plan(p,p,U{0});assert(zero && zero->count.lo==0\
    \ && zero->replay(p)==p);\n        assert(!fixed_step_range_addition_count(p,q,0)\
    \ && !fixed_step_range_addition_count(p,A{},0));\n        auto neg=fixed_step_range_addition_plan(A{0,hi},A{lo,-1},lo,Mode::literal_only);\n\
    \        assert((neg && neg->count.lo==1 && neg->magnitude==(U{1}<<63) && neg->batches[0].delta==-1));\n\
    \        assert((neg->replay(A{0,hi})==A{lo,-1}));\n        assert(!fixed_step_range_addition_plan(A{lo},A{0},lo,Mode::literal_only));\n\
    \        assert(fixed_step_range_addition_plan(A{lo},A{0},lo)->replay(A{lo})==A{0});\n\
    \        auto even=fixed_step_range_addition_plan(A{lo},A{hi-1},2);\n        assert(even\
    \ && even->batches[0].repeat==(mx/2) && even->replay(A{lo})==A{hi-1});\n     \
    \   for(auto val:{U(0),U(2),mx})assert(fixed_step_range_addition_plan(A{},A{},val)->replay(A{})==A{});\n\
    \    }\n#if defined(__SIZEOF_INT128__)\n    using W=__int128_t;\n    std::mt19937_64\
    \ rng(20261224);U wide_cases=0;\n    auto check=[&](I first,I second,auto h,Mode\
    \ mode){\n        W sign=W(h)<0?-1:1,mag=W(h)*sign;\n        A p{first,second,lo,0,hi},q{second,first,lo,0,hi};\n\
    \        if(rng()&1)for(std::size_t i=0;i<p.size();++i){\n            W t=W(p[i])+(int(rng()%7)-3)*mag;if(W(lo)<=t\
    \ && t<=W(hi))q[i]=I(t);else q[i]=p[i];\n        }\n        W prev=0,sum=0;\n\
    \        auto abs=[](W x){return x<0?-x:x;};bool yes=true;\n        for(std::size_t\
    \ i=0;i<p.size();++i){\n            W v=W(q[i])-p[i];\n            if((!mag &&\
    \ v) || (mag && v%mag) || (mode==Mode::literal_only && v*sign<0)){yes=false;break;}\n\
    \            W k=mag?v/mag:0;sum+=abs(k-prev);prev=k;\n        }\n        sum=(sum+abs(prev))/2;\n\
    \        auto c=fixed_step_range_addition_count(p,q,h,mode);auto w=fixed_step_range_addition_plan(p,q,h,mode);\n\
    \        assert(bool(c)==yes && bool(c)==bool(w));++wide_cases;if(!yes)return;\n\
    \        assert(w->replay(p)==q && W(c->hi)*(W{1}<<64)+c->lo==sum);\n        std::vector<W>\
    \ a(p.begin(),p.end());\n        for(auto [l,r,s,t]:w->batches)for(auto i=l;i<r;++i){\n\
    \            a[i]+=s*W(t)*mag;\n            assert(std::min<W>(p[i],q[i])<=a[i]\
    \ && a[i]<=std::max<W>(p[i],q[i]));\n        }\n        assert(std::equal(a.begin(),a.end(),q.begin()));\n\
    \    };\n    const std::array<I,8> vals{lo,lo+1,-1,0,1,2,hi-1,hi};\n    const\
    \ std::array<U,7> steps{0,1,2,255,U{1}<<63,mx-1,mx};\n    for(int it=0;it<12000;++it){\n\
    \        I a=vals[rng()%vals.size()],b=vals[rng()%vals.size()];\n        for(auto\
    \ m:{Mode::both_signs,Mode::literal_only}){\n            check(a,b,steps[rng()%steps.size()],m);\n\
    \            check(a,b,vals[rng()%vals.size()],m);\n        }\n    }\n    std::cout<<wide_cases<<\"\
    \ independent wide arithmetic checks; \";\n#endif\n    {\n        constexpr int\
    \ n=200000;A a(n),b(n);\n        for(int i=0;i<n;++i)b[i]=I(2)*std::min(i,n-1-i);\n\
    \        auto w=fixed_step_range_addition_plan(a,b,2,Mode::literal_only);\n  \
    \      assert(w && w->count.lo==99999 && w->replay(a)==b);\n    }\n    std::cout<<cases<<\"\
    \ unrestricted-radius literal-step BFS cases, \"<<witness<<\" expanded witnesses;\
    \ 200k replay passed\\n\";\n}\n"
  code: "#include \"../daily/algorithm/UnitRangeAdditionTransform.hpp\"\n#include\
    \ <cassert>\n#include <cstdlib>\n#include <iostream>\n#include <map>\n#include\
    \ <queue>\n#include <random>\nusing namespace eez::daily;\nusing Mode=FixedStepRangeAdditionMode;using\
    \ U=std::uint64_t;using I=std::int64_t;\nusing V=std::vector<int>;using A=std::vector<I>;\n\
    \nstd::map<V,int> bfs(int n,int h,Mode mode,int radius) {\n    const V p(n);\n\
    \    std::map<V,int> d{{p,0}};std::queue<V> q;q.push(p);\n    while(!q.empty()){\n\
    \        V a=q.front();q.pop();int distance=d.at(a);\n        if(distance>=radius)continue;\n\
    \        for(int l=0;l<n;++l)for(int r=l+1;r<=n;++r)for(int s:{1,-1}){\n     \
    \       if(s<0 && mode==Mode::literal_only)continue;\n            auto b=a;for(int\
    \ i=l;i<r;++i)b[i]+=s*h;\n            if(d.emplace(b,distance+1).second)q.push(b);\n\
    \        }\n    }\n    return d;\n}\nint main() {\n    U cases=0,witness=0;\n\
    \    for(int n=0,m=1;n<=4;++n,m*=5)for(int h:{-3,-2,-1,0,1,2,3})for(auto mode:{Mode::both_signs,Mode::literal_only}){\n\
    \        // In [-2,2]^n, if a target can be reached, singleton operations give\n\
    \        // an upper bound n*floor(2/|h|); BFS itself imposes no coordinate box.\n\
    \        auto d=bfs(n,h,mode,h?n*(2/std::abs(h)):0);\n        for(int v=0;v<m;++v){\n\
    \            V delta(n),p(n),q(n);int k=v;\n            for(int i=0;i<n;++i){delta[i]=k%5-2;k/=5;p[i]=(i*7+v)%19-9;q[i]=p[i]+delta[i];}\n\
    \            auto it=d.find(delta);auto c=fixed_step_range_addition_count(p,q,h,mode);\n\
    \            auto w=fixed_step_range_addition_plan(p,q,h,mode);++cases;\n    \
    \        assert(bool(c)==(it!=d.end()) && bool(c)==bool(w));if(!w)continue;\n\
    \            ++witness;assert(w->count==*c && c->hi==0 && c->lo==U(it->second));U\
    \ steps=0;V x=p;\n            for(auto [l,r,s,t]:w->batches) {\n             \
    \   assert(l<r && r<=x.size() && (s==1 || s==-1) && t>0);\n                if(mode==Mode::literal_only)assert(s*h>0);\n\
    \                for(U j=0;j<t;++j){\n                    for(auto i=l;i<r;++i){\n\
    \                        x[i]+=s*std::abs(h);\n                        assert(std::min(p[i],q[i])<=x[i]\
    \ && x[i]<=std::max(p[i],q[i]));\n                    }\n                    ++steps;\n\
    \                }\n            }\n            assert(x==q && steps==c->lo &&\
    \ w->replay(p)==A(q.begin(),q.end()));\n        }\n    }\n    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const U mx=std::numeric_limits<U>::max();\n    {\n        A p{lo,hi,lo,hi},q{hi,lo,hi,lo};\n\
    \        auto w=fixed_step_range_addition_plan(p,q,mx);assert(w && w->count.decimal()==\"\
    4\");\n        for(auto b:w->batches)assert(b.repeat==1);\n        assert(w->magnitude==mx\
    \ && w->replay(p)==q && !w->replay(q) && !w->replay(A{}));\n        auto minusmax=FixedRangeAdditionStep::negative(mx);\n\
    \        auto onlyminus=fixed_step_range_addition_plan(A{hi,hi},A{lo,lo},minusmax,Mode::literal_only);\n\
    \        assert((onlyminus && onlyminus->count.lo==1 && onlyminus->batches[0].delta==-1\
    \ &&\n                onlyminus->replay(A{hi,hi})==A{lo,lo}));\n        assert(!fixed_step_range_addition_count(A{lo},A{hi},minusmax,Mode::literal_only));\n\
    \        assert(fixed_step_range_addition_count(A{lo},A{hi},minusmax)->lo==1);\n\
    \        assert(fixed_step_range_addition_plan(A{hi},A{hi},FixedRangeAdditionStep::negative(0))->count.lo==0);\n\
    \        auto unit=fixed_step_range_addition_plan(p,q,U{1});\n        assert((unit\
    \ && unit->count==UnitRangeAdditionCount{3,mx-3} && unit->replay(p)==q));\n  \
    \      assert(!fixed_step_range_addition_plan(p,q,2) && !fixed_step_range_addition_plan(p,q,mx,Mode::literal_only));\n\
    \        auto zero=fixed_step_range_addition_plan(p,p,U{0});assert(zero && zero->count.lo==0\
    \ && zero->replay(p)==p);\n        assert(!fixed_step_range_addition_count(p,q,0)\
    \ && !fixed_step_range_addition_count(p,A{},0));\n        auto neg=fixed_step_range_addition_plan(A{0,hi},A{lo,-1},lo,Mode::literal_only);\n\
    \        assert((neg && neg->count.lo==1 && neg->magnitude==(U{1}<<63) && neg->batches[0].delta==-1));\n\
    \        assert((neg->replay(A{0,hi})==A{lo,-1}));\n        assert(!fixed_step_range_addition_plan(A{lo},A{0},lo,Mode::literal_only));\n\
    \        assert(fixed_step_range_addition_plan(A{lo},A{0},lo)->replay(A{lo})==A{0});\n\
    \        auto even=fixed_step_range_addition_plan(A{lo},A{hi-1},2);\n        assert(even\
    \ && even->batches[0].repeat==(mx/2) && even->replay(A{lo})==A{hi-1});\n     \
    \   for(auto val:{U(0),U(2),mx})assert(fixed_step_range_addition_plan(A{},A{},val)->replay(A{})==A{});\n\
    \    }\n#if defined(__SIZEOF_INT128__)\n    using W=__int128_t;\n    std::mt19937_64\
    \ rng(20261224);U wide_cases=0;\n    auto check=[&](I first,I second,auto h,Mode\
    \ mode){\n        W sign=W(h)<0?-1:1,mag=W(h)*sign;\n        A p{first,second,lo,0,hi},q{second,first,lo,0,hi};\n\
    \        if(rng()&1)for(std::size_t i=0;i<p.size();++i){\n            W t=W(p[i])+(int(rng()%7)-3)*mag;if(W(lo)<=t\
    \ && t<=W(hi))q[i]=I(t);else q[i]=p[i];\n        }\n        W prev=0,sum=0;\n\
    \        auto abs=[](W x){return x<0?-x:x;};bool yes=true;\n        for(std::size_t\
    \ i=0;i<p.size();++i){\n            W v=W(q[i])-p[i];\n            if((!mag &&\
    \ v) || (mag && v%mag) || (mode==Mode::literal_only && v*sign<0)){yes=false;break;}\n\
    \            W k=mag?v/mag:0;sum+=abs(k-prev);prev=k;\n        }\n        sum=(sum+abs(prev))/2;\n\
    \        auto c=fixed_step_range_addition_count(p,q,h,mode);auto w=fixed_step_range_addition_plan(p,q,h,mode);\n\
    \        assert(bool(c)==yes && bool(c)==bool(w));++wide_cases;if(!yes)return;\n\
    \        assert(w->replay(p)==q && W(c->hi)*(W{1}<<64)+c->lo==sum);\n        std::vector<W>\
    \ a(p.begin(),p.end());\n        for(auto [l,r,s,t]:w->batches)for(auto i=l;i<r;++i){\n\
    \            a[i]+=s*W(t)*mag;\n            assert(std::min<W>(p[i],q[i])<=a[i]\
    \ && a[i]<=std::max<W>(p[i],q[i]));\n        }\n        assert(std::equal(a.begin(),a.end(),q.begin()));\n\
    \    };\n    const std::array<I,8> vals{lo,lo+1,-1,0,1,2,hi-1,hi};\n    const\
    \ std::array<U,7> steps{0,1,2,255,U{1}<<63,mx-1,mx};\n    for(int it=0;it<12000;++it){\n\
    \        I a=vals[rng()%vals.size()],b=vals[rng()%vals.size()];\n        for(auto\
    \ m:{Mode::both_signs,Mode::literal_only}){\n            check(a,b,steps[rng()%steps.size()],m);\n\
    \            check(a,b,vals[rng()%vals.size()],m);\n        }\n    }\n    std::cout<<wide_cases<<\"\
    \ independent wide arithmetic checks; \";\n#endif\n    {\n        constexpr int\
    \ n=200000;A a(n),b(n);\n        for(int i=0;i<n;++i)b[i]=I(2)*std::min(i,n-1-i);\n\
    \        auto w=fixed_step_range_addition_plan(a,b,2,Mode::literal_only);\n  \
    \      assert(w && w->count.lo==99999 && w->replay(a)==b);\n    }\n    std::cout<<cases<<\"\
    \ unrestricted-radius literal-step BFS cases, \"<<witness<<\" expanded witnesses;\
    \ 200k replay passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/UnitRangeAdditionTransform.hpp
  isVerificationFile: false
  path: tests/daily_fixed_step_range_addition.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fixed_step_range_addition.cpp
layout: document
redirect_from:
- /library/tests/daily_fixed_step_range_addition.cpp
- /library/tests/daily_fixed_step_range_addition.cpp.html
title: tests/daily_fixed_step_range_addition.cpp
---
