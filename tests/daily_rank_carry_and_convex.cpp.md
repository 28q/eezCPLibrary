---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/BinomialValuationHistogram.hpp
    title: "\u4E8C\u9805\u4FC2\u6570\u884C\u306E p \u9032\u4ED8\u5024\u5206\u5E03"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':warning:'
    path: daily/math/IntegerPartitionIndex.hpp
    title: "\u6574\u6570\u5206\u5272\u306E\u500B\u6570\u30FB\u9806\u4F4D\u30FB\u5FA9\
      \u5143"
  - icon: ':warning:'
    path: daily/math/PermutationKthRoot.hpp
    title: "\u9806\u5217\u306E K \u4E57\u6839\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/optimization/DiscreteConvexMinimum.hpp
    title: "\u6574\u6570\u533A\u9593\u4E0A\u306E\u96E2\u6563\u51F8\u6700\u5C0F\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/BinomialValuationHistogram.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinomialValuationHistogram.hpp.html\n\
    #line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline\
    \ constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\n\
    inline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a,\
    \ U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U\
    \ a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n   \
    \     if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s)\
    \ {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 7 \"daily/math/BinomialValuationHistogram.hpp\"\
    \n#include <limits>\n#line 10 \"daily/math/BinomialValuationHistogram.hpp\"\n\n\
    namespace eez::daily {\n\nstruct BinomialValuationCount {\n    std::uint64_t value=0;\n\
    \    bool two_to_64=false;\n};\n\n// Entry e counts k in [0,n] for which v_p(C(n,k))=e.\n\
    inline std::vector<BinomialValuationCount> binomial_valuation_histogram(std::uint64_t\
    \ n,\n                                                                       std::uint64_t\
    \ p) {\n    using U=std::uint64_t;\n    using C=BinomialValuationCount;\n    constexpr\
    \ auto max=std::numeric_limits<U>::max();\n    if(!is_prime_64(p)) throw std::invalid_argument(\"\
    Kummer base must be prime\");\n    const auto plus=[](C a,C b) {\n        if(a.two_to_64\
    \ || b.two_to_64 || a.value>max-b.value) return C{0,true};\n        return C{a.value+b.value,false};\n\
    \    };\n    const auto times=[](C a,U b) {\n        if(!b) return C{};\n    \
    \    if(a.two_to_64 || a.value>max/b) return C{0,true};\n        return C{a.value*b,false};\n\
    \    };\n    std::vector<std::array<C,2>> dp(1);\n    dp[0][0]={1,false};\n  \
    \  do {\n        const auto digit=n%p;\n        std::vector<std::array<C,2>> next(dp.size()+1);\n\
    \        for(std::size_t e=0;e<dp.size();++e) for(U borrow=0;borrow<2;++borrow)\
    \ {\n            const auto no=digit+1-borrow;\n            next[e][0]=plus(next[e][0],times(dp[e][borrow],no));\n\
    \            next[e+1][1]=plus(next[e+1][1],times(dp[e][borrow],p-no));\n    \
    \    }\n        dp.swap(next);\n        n/=p;\n    } while(n);\n    std::vector<C>\
    \ out;\n    out.reserve(dp.size());\n    for(const auto& a:dp) out.push_back(a[0]);\n\
    \    while(out.size()>1 && !out.back().two_to_64 && !out.back().value) out.pop_back();\n\
    \    return out;\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/IntegerPartitionIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/IntegerPartitionIndex.hpp.html\n\
    #line 7 \"daily/math/IntegerPartitionIndex.hpp\"\n#include <optional>\n#include\
    \ <span>\n#line 11 \"daily/math/IntegerPartitionIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass IntegerPartitionIndex {\npublic:\n    struct Count {\n        std::uint64_t\
    \ value=0;\n        bool at_least_two_to_64=false;\n    };\nprivate:\n    using\
    \ I=std::size_t;\n    using U=std::uint64_t;\n    I n_,m_,stride_;\n    bool distinct_;\n\
    \    std::vector<Count> table_;\n    static Count plus(Count a,Count b) {\n  \
    \      constexpr auto max=std::numeric_limits<U>::max();\n        if(a.at_least_two_to_64\
    \ || b.at_least_two_to_64 || a.value>max-b.value)\n            return {0,true};\n\
    \        return {a.value+b.value,false};\n    }\n    Count at(I s,I m) const {\
    \ return table_[s*stride_+m]; }\n    static bool above(Count c,U k) { return c.at_least_two_to_64\
    \ || c.value>k; }\n\npublic:\n    // Partitions are nonincreasing lists, ordered\
    \ lexicographically by those lists.\n    explicit IntegerPartitionIndex(I n,I\
    \ max_part=std::numeric_limits<I>::max(),bool distinct=false)\n        : n_(n),m_(std::min(n,max_part)),stride_(0),distinct_(distinct)\
    \ {\n        if(n==std::numeric_limits<I>::max()) throw std::length_error(\"partition\
    \ index too large\");\n        stride_=m_+1;\n        if(n+1>table_.max_size()/stride_)\
    \ throw std::length_error(\"partition index too large\");\n        table_.resize((n+1)*stride_);\n\
    \        for(I m=0;m<=m_;++m) table_[m]={1,false};\n        for(I s=1;s<=n_;++s)\
    \ for(I m=1;m<=m_;++m) {\n            auto c=at(s,m-1);\n            if(m<=s)\
    \ c=plus(c,at(s-m,distinct_?m-1:m));\n            table_[s*stride_+m]=c;\n   \
    \     }\n    }\n\n    Count count() const { return at(n_,m_); }\n\n    std::optional<std::vector<I>>\
    \ kth(U k) const {\n        if(!above(count(),k)) return std::nullopt;\n     \
    \   I remaining=n_,cap=m_;\n        std::vector<I> out;\n        while(remaining)\
    \ {\n            I l=1,r=std::min(cap,remaining);\n            while(l<r) {\n\
    \                const auto mid=l+(r-l)/2;\n                if(above(at(remaining,mid),k))\
    \ r=mid;\n                else l=mid+1;\n            }\n            k-=at(remaining,l-1).value;\n\
    \            out.push_back(l);\n            remaining-=l;\n            cap=distinct_?l-1:l;\n\
    \        }\n        return out;\n    }\n\n    // nullopt means malformed/out-of-scope\
    \ partition, or a rank at least 2^64.\n    std::optional<U> rank(std::span<const\
    \ I> parts) const {\n        I remaining=n_,cap=m_;\n        Count acc;\n    \
    \    for(const auto x:parts) {\n            if(!x || x>cap || x>remaining) return\
    \ std::nullopt;\n            acc=plus(acc,at(remaining,x-1));\n            if(acc.at_least_two_to_64)\
    \ return std::nullopt;\n            remaining-=x;\n            cap=distinct_?x-1:x;\n\
    \        }\n        if(remaining) return std::nullopt;\n        return acc.value;\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/PermutationKthRoot.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PermutationKthRoot.hpp.html\n\
    #line 11 \"daily/math/PermutationKthRoot.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Returns any q satisfying q^k=p, where p uses zero-based images.\ninline std::optional<std::vector<std::size_t>>\
    \ permutation_kth_root(\n    std::span<const std::size_t> p,std::uint64_t k) {\n\
    \    using I=std::size_t;\n    using U=std::uint64_t;\n    static_assert(std::numeric_limits<I>::digits<=64);\n\
    \    if(p.size()==std::numeric_limits<I>::max()) throw std::length_error(\"permutation\
    \ too large\");\n    const auto n=p.size();\n    std::vector<bool> seen(n,false);\n\
    \    for(const auto i:p) {\n        if(i>=n || seen[i]) throw std::invalid_argument(\"\
    invalid permutation image\");\n        seen[i]=true;\n    }\n    if(!k) {\n  \
    \      for(I i=0;i<n;++i) if(p[i]!=i) return std::nullopt;\n        return std::vector<I>(p.begin(),p.end());\n\
    \    }\n    if(k==1) return std::vector<I>(p.begin(),p.end());\n    seen.assign(n,false);\n\
    \    std::vector<std::vector<I>> heads(n+1);\n    for(I i=0;i<n;++i) if(!seen[i])\
    \ {\n        I v=i,len=0;\n        do { seen[v]=true;++len;v=p[v]; } while(v!=i);\n\
    \        heads[len].push_back(i);\n    }\n    std::vector<I> q(n),cycle;\n   \
    \ for(I len=1;len<=n;++len) {\n        const auto& group=heads[len];\n       \
    \ if(group.empty()) continue;\n        U core=k;\n        for(auto g=std::gcd(core,U(len));g>1;g=std::gcd(core,U(len)))\
    \ core/=g;\n        const auto need=k/core;\n        if(need>group.size() || group.size()%need)\
    \ return std::nullopt;\n        const auto width=static_cast<I>(need),step=static_cast<I>(core%len);\n\
    \        cycle.resize(width*len);\n        for(I i=0;i<group.size();i+=width)\
    \ {\n            for(I j=0;j<width;++j) {\n                I row=0,v=group[i+j];\n\
    \                for(I t=0;t<len;++t) {\n                    cycle[row*width+j]=v;\n\
    \                    v=p[v];\n                    row=row>=len-step?row-(len-step):row+step;\n\
    \                }\n            }\n            for(I j=0;j+1<cycle.size();++j)\
    \ q[cycle[j]]=cycle[j+1];\n            q[cycle.back()]=cycle[0];\n        }\n\
    \    }\n    return q;\n}\n}  // namespace eez::daily\n#line 2 \"daily/optimization/DiscreteConvexMinimum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/DiscreteConvexMinimum.hpp.html\n\
    #line 6 \"daily/optimization/DiscreteConvexMinimum.hpp\"\n#include <type_traits>\n\
    \nnamespace eez::daily {\ntemplate<class T>\nstruct DiscreteConvexMinimum {\n\
    \    std::int64_t first,last;\n    T value;\n};\n\n// f must be discrete convex\
    \ on [lo,hi]: adjacent differences are nondecreasing.\n// Only comparisons of\
    \ f's values are used, not their differences.\ntemplate<class Eval>\nauto discrete_convex_minimum(std::int64_t\
    \ lo,std::int64_t hi,Eval&& f) {\n    using I=std::int64_t;\n    using T=std::remove_cvref_t<decltype(f(lo))>;\n\
    \    if(lo>hi) throw std::invalid_argument(\"empty discrete convex interval\"\
    );\n    const auto search=[&](I l,I r,bool right) {\n        while(l<r) {\n  \
    \          const auto m=std::midpoint(l,r);\n            const auto a=f(m),b=f(m+1);\n\
    \            const bool move_right=right?!(a<b):(b<a);\n            if(move_right)\
    \ l=m+1;\n            else r=m;\n        }\n        return l;\n    };\n    const\
    \ auto left=search(lo,hi,false),right=search(left,hi,true);\n    return DiscreteConvexMinimum<T>{left,right,f(left)};\n\
    }\n}  // namespace eez::daily\n#line 6 \"tests/daily_rank_carry_and_convex.cpp\"\
    \n#include <cassert>\n#line 11 \"tests/daily_rank_carry_and_convex.cpp\"\n#include\
    \ <random>\n#include <set>\n#line 15 \"tests/daily_rank_carry_and_convex.cpp\"\
    \n\nusing namespace eez::daily;\nusing I=std::size_t;\nusing U=std::uint64_t;\n\
    using S=std::int64_t;\nusing P=std::vector<I>;\n\nP power(P p,U e) {\n    P q(p.size()),aux(p.size());\n\
    \    std::iota(q.begin(),q.end(),I{0});\n    while(e) {\n        if(e&1) {\n \
    \           for(I i=0;i<q.size();++i) aux[i]=p[q[i]];\n            q.swap(aux);\n\
    \        }\n        e>>=1;\n        if(e) {\n            for(I i=0;i<p.size();++i)\
    \ aux[i]=p[p[i]];\n            p.swap(aux);\n        }\n    }\n    return q;\n\
    }\n\nint main() {\n    constexpr auto max=std::numeric_limits<U>::max();\n   \
    \ std::mt19937_64 rng(28899);\n    for(I n=0;n<=7;++n) for(const U exponent:{U{0},U{1},U{2},U{3},U{4},U{6},U{8},U{12},max,max-1})\
    \ {\n        P p(n);\n        std::iota(p.begin(),p.end(),I{0});\n        std::set<P>\
    \ image;\n        do { image.insert(power(p,exponent)); } while(std::next_permutation(p.begin(),p.end()));\n\
    \        do {\n            const auto q=permutation_kth_root(p,exponent);\n  \
    \          assert(q.has_value()==image.contains(p));\n            if(q) {\n  \
    \              auto sorted=*q;\n                std::sort(sorted.begin(),sorted.end());\n\
    \                for(I i=0;i<n;++i) assert(sorted[i]==i);\n                assert(power(*q,exponent)==p);\n\
    \            }\n        } while(std::next_permutation(p.begin(),p.end()));\n \
    \   }\n    for(int rep=0;rep<350;++rep) {\n        P q(3+rng()%600);\n       \
    \ std::iota(q.begin(),q.end(),I{0});std::shuffle(q.begin(),q.end(),rng);\n   \
    \     const U k=rng();\n        const auto p=power(q,k),root=permutation_kth_root(p,k).value();\n\
    \        assert(power(root,k)==p);\n    }\n    {\n        P p(1000000);\n    \
    \    for(I i=0;i<p.size();++i) p[i]=i^1;\n        const auto q=permutation_kth_root(p,2);\n\
    \        assert(q && power(*q,2)==p);\n        bool bad=false;\n        try {\
    \ (void)permutation_kth_root(P{0,0},2); }\n        catch(const std::invalid_argument&)\
    \ { bad=true; }\n        assert(bad);\n    }\n\n    for(U n=0;n<=500;++n) for(const\
    \ U p:{2,3,5,7,11,19,97,499,1009}) {\n        std::vector<U> want(64);\n     \
    \   const auto v=[&](U x) {\n            U r=0;\n            while(x) { x/=p;r+=x;\
    \ }\n            return r;\n        };\n        const auto vn=v(n);\n        for(U\
    \ k=0;k<=n;++k) ++want[vn-v(k)-v(n-k)];\n        const auto got=binomial_valuation_histogram(n,p);\n\
    \        for(I i=0;i<want.size();++i) {\n            if(i<got.size()) assert(!got[i].two_to_64\
    \ && got[i].value==want[i]);\n            else assert(want[i]==0);\n        }\n\
    \    }\n    const auto all=binomial_valuation_histogram(max,2);\n    assert(all.size()==1\
    \ && all[0].two_to_64);\n    for(int rep=0;rep<420;++rep) {\n        const U n=rep<6?max-U(rep):rng();\n\
    \        for(const U p:{U{2},U{5},U{19},U{65537},U{4294967291},U{18446744073709551557ULL}})\
    \ {\n            U zero=1,high=0;\n            for(U d=n;d;d/=p) {\n         \
    \       const auto mult=d%p+1;\n                if(high || zero>max/mult) { high=1;zero=0;\
    \ }\n                else zero*=mult;\n            }\n            const auto got=binomial_valuation_histogram(n,p);\n\
    \            assert(got[0].two_to_64==bool(high) && got[0].value==zero);\n   \
    \         U lo=0,hi=0;\n            for(const auto v:got) {\n                lo+=v.value;\n\
    \                hi+=v.two_to_64+(lo<v.value);\n            }\n            assert(lo==n+1\
    \ && hi==(n==max));\n        }\n    }\n    bool rejected=false;\n    try { (void)binomial_valuation_histogram(99,49);\
    \ }\n    catch(const std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n\
    \n    for(I n=0;n<=25;++n) for(I cap=0;cap<=n+2;++cap)\n        for(bool distinct:{false,true})\
    \ {\n            std::vector<P> want;\n            P cur;\n            const auto\
    \ dfs=[&](auto&& self,I remain,I limit)->void {\n                if(!remain) {\
    \ want.push_back(cur);return; }\n                for(I j=1;j<=std::min(remain,limit);++j)\
    \ {\n                    cur.push_back(j);\n                    self(self,remain-j,distinct?j-1:j);\n\
    \                    cur.pop_back();\n                }\n            };\n    \
    \        dfs(dfs,n,cap);\n            const IntegerPartitionIndex index(n,cap,distinct);\n\
    \            assert(index.count().value==want.size() && !index.count().at_least_two_to_64);\n\
    \            assert(std::is_sorted(want.begin(),want.end()));\n            for(I\
    \ i=0;i<want.size();++i) {\n                assert(index.kth(i).value()==want[i]);\n\
    \                assert(index.rank(want[i]).value()==i);\n            }\n    \
    \        assert(!index.kth(want.size()));\n            if(n) assert(!index.rank(P{}));\n\
    \        }\n    {\n        const IntegerPartitionIndex index(600);\n        assert(index.count().at_least_two_to_64);\n\
    \        assert(index.rank(index.kth(max).value())==max);\n        assert(index.rank(index.kth(0).value())==0);\n\
    \        assert(!index.rank(P{600,1}));\n    }\n\n    constexpr auto lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    const auto dist=[](S x,S l,S r) {\n        if(x<l) return U(l)-U(x);\n  \
    \      if(x>r) return U(x)-U(r);\n        return U{0};\n    };\n    for(int rep=0;rep<4000;++rep)\
    \ {\n        S l=static_cast<S>(rng()),r=static_cast<S>(rng());\n        if(l>r)\
    \ std::swap(l,r);\n        unsigned calls=0;\n        const auto got=discrete_convex_minimum(lo,hi,[&](S\
    \ x){++calls;return dist(x,l,r);});\n        assert(got.first==l && got.last==r\
    \ && got.value==0 && calls<=257);\n    }\n    for(const S boundary:{lo,lo+1,hi-1,hi})\
    \ {\n        const auto got=discrete_convex_minimum(lo,hi,[&](S x){return dist(x,boundary,boundary);});\n\
    \        assert(got.first==boundary && got.last==boundary);\n    }\n    const\
    \ auto flat=discrete_convex_minimum(lo,hi,[](S){return 0;});\n    assert(flat.first==lo\
    \ && flat.last==hi && flat.value==0);\n}\n"
  code: "#include \"../daily/math/BinomialValuationHistogram.hpp\"\n#include \"../daily/math/IntegerPartitionIndex.hpp\"\
    \n#include \"../daily/math/PermutationKthRoot.hpp\"\n#include \"../daily/optimization/DiscreteConvexMinimum.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <set>\n#include\
    \ <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\nusing I=std::size_t;\n\
    using U=std::uint64_t;\nusing S=std::int64_t;\nusing P=std::vector<I>;\n\nP power(P\
    \ p,U e) {\n    P q(p.size()),aux(p.size());\n    std::iota(q.begin(),q.end(),I{0});\n\
    \    while(e) {\n        if(e&1) {\n            for(I i=0;i<q.size();++i) aux[i]=p[q[i]];\n\
    \            q.swap(aux);\n        }\n        e>>=1;\n        if(e) {\n      \
    \      for(I i=0;i<p.size();++i) aux[i]=p[p[i]];\n            p.swap(aux);\n \
    \       }\n    }\n    return q;\n}\n\nint main() {\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    std::mt19937_64 rng(28899);\n    for(I n=0;n<=7;++n) for(const U exponent:{U{0},U{1},U{2},U{3},U{4},U{6},U{8},U{12},max,max-1})\
    \ {\n        P p(n);\n        std::iota(p.begin(),p.end(),I{0});\n        std::set<P>\
    \ image;\n        do { image.insert(power(p,exponent)); } while(std::next_permutation(p.begin(),p.end()));\n\
    \        do {\n            const auto q=permutation_kth_root(p,exponent);\n  \
    \          assert(q.has_value()==image.contains(p));\n            if(q) {\n  \
    \              auto sorted=*q;\n                std::sort(sorted.begin(),sorted.end());\n\
    \                for(I i=0;i<n;++i) assert(sorted[i]==i);\n                assert(power(*q,exponent)==p);\n\
    \            }\n        } while(std::next_permutation(p.begin(),p.end()));\n \
    \   }\n    for(int rep=0;rep<350;++rep) {\n        P q(3+rng()%600);\n       \
    \ std::iota(q.begin(),q.end(),I{0});std::shuffle(q.begin(),q.end(),rng);\n   \
    \     const U k=rng();\n        const auto p=power(q,k),root=permutation_kth_root(p,k).value();\n\
    \        assert(power(root,k)==p);\n    }\n    {\n        P p(1000000);\n    \
    \    for(I i=0;i<p.size();++i) p[i]=i^1;\n        const auto q=permutation_kth_root(p,2);\n\
    \        assert(q && power(*q,2)==p);\n        bool bad=false;\n        try {\
    \ (void)permutation_kth_root(P{0,0},2); }\n        catch(const std::invalid_argument&)\
    \ { bad=true; }\n        assert(bad);\n    }\n\n    for(U n=0;n<=500;++n) for(const\
    \ U p:{2,3,5,7,11,19,97,499,1009}) {\n        std::vector<U> want(64);\n     \
    \   const auto v=[&](U x) {\n            U r=0;\n            while(x) { x/=p;r+=x;\
    \ }\n            return r;\n        };\n        const auto vn=v(n);\n        for(U\
    \ k=0;k<=n;++k) ++want[vn-v(k)-v(n-k)];\n        const auto got=binomial_valuation_histogram(n,p);\n\
    \        for(I i=0;i<want.size();++i) {\n            if(i<got.size()) assert(!got[i].two_to_64\
    \ && got[i].value==want[i]);\n            else assert(want[i]==0);\n        }\n\
    \    }\n    const auto all=binomial_valuation_histogram(max,2);\n    assert(all.size()==1\
    \ && all[0].two_to_64);\n    for(int rep=0;rep<420;++rep) {\n        const U n=rep<6?max-U(rep):rng();\n\
    \        for(const U p:{U{2},U{5},U{19},U{65537},U{4294967291},U{18446744073709551557ULL}})\
    \ {\n            U zero=1,high=0;\n            for(U d=n;d;d/=p) {\n         \
    \       const auto mult=d%p+1;\n                if(high || zero>max/mult) { high=1;zero=0;\
    \ }\n                else zero*=mult;\n            }\n            const auto got=binomial_valuation_histogram(n,p);\n\
    \            assert(got[0].two_to_64==bool(high) && got[0].value==zero);\n   \
    \         U lo=0,hi=0;\n            for(const auto v:got) {\n                lo+=v.value;\n\
    \                hi+=v.two_to_64+(lo<v.value);\n            }\n            assert(lo==n+1\
    \ && hi==(n==max));\n        }\n    }\n    bool rejected=false;\n    try { (void)binomial_valuation_histogram(99,49);\
    \ }\n    catch(const std::invalid_argument&) { rejected=true; }\n    assert(rejected);\n\
    \n    for(I n=0;n<=25;++n) for(I cap=0;cap<=n+2;++cap)\n        for(bool distinct:{false,true})\
    \ {\n            std::vector<P> want;\n            P cur;\n            const auto\
    \ dfs=[&](auto&& self,I remain,I limit)->void {\n                if(!remain) {\
    \ want.push_back(cur);return; }\n                for(I j=1;j<=std::min(remain,limit);++j)\
    \ {\n                    cur.push_back(j);\n                    self(self,remain-j,distinct?j-1:j);\n\
    \                    cur.pop_back();\n                }\n            };\n    \
    \        dfs(dfs,n,cap);\n            const IntegerPartitionIndex index(n,cap,distinct);\n\
    \            assert(index.count().value==want.size() && !index.count().at_least_two_to_64);\n\
    \            assert(std::is_sorted(want.begin(),want.end()));\n            for(I\
    \ i=0;i<want.size();++i) {\n                assert(index.kth(i).value()==want[i]);\n\
    \                assert(index.rank(want[i]).value()==i);\n            }\n    \
    \        assert(!index.kth(want.size()));\n            if(n) assert(!index.rank(P{}));\n\
    \        }\n    {\n        const IntegerPartitionIndex index(600);\n        assert(index.count().at_least_two_to_64);\n\
    \        assert(index.rank(index.kth(max).value())==max);\n        assert(index.rank(index.kth(0).value())==0);\n\
    \        assert(!index.rank(P{600,1}));\n    }\n\n    constexpr auto lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    const auto dist=[](S x,S l,S r) {\n        if(x<l) return U(l)-U(x);\n  \
    \      if(x>r) return U(x)-U(r);\n        return U{0};\n    };\n    for(int rep=0;rep<4000;++rep)\
    \ {\n        S l=static_cast<S>(rng()),r=static_cast<S>(rng());\n        if(l>r)\
    \ std::swap(l,r);\n        unsigned calls=0;\n        const auto got=discrete_convex_minimum(lo,hi,[&](S\
    \ x){++calls;return dist(x,l,r);});\n        assert(got.first==l && got.last==r\
    \ && got.value==0 && calls<=257);\n    }\n    for(const S boundary:{lo,lo+1,hi-1,hi})\
    \ {\n        const auto got=discrete_convex_minimum(lo,hi,[&](S x){return dist(x,boundary,boundary);});\n\
    \        assert(got.first==boundary && got.last==boundary);\n    }\n    const\
    \ auto flat=discrete_convex_minimum(lo,hi,[](S){return 0;});\n    assert(flat.first==lo\
    \ && flat.last==hi && flat.value==0);\n}\n"
  dependsOn:
  - daily/math/BinomialValuationHistogram.hpp
  - daily/math/Factor64.hpp
  - daily/math/IntegerPartitionIndex.hpp
  - daily/math/PermutationKthRoot.hpp
  - daily/optimization/DiscreteConvexMinimum.hpp
  isVerificationFile: false
  path: tests/daily_rank_carry_and_convex.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rank_carry_and_convex.cpp
layout: document
redirect_from:
- /library/tests/daily_rank_carry_and_convex.cpp
- /library/tests/daily_rank_carry_and_convex.cpp.html
title: tests/daily_rank_carry_and_convex.cpp
---
