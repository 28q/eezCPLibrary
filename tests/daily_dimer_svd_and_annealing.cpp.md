---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/GridDimerCover.hpp
    title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u91CD\u307F\u4ED8\u304D\
      \u30C9\u30DF\u30CE\u88AB\u8986"
  - icon: ':warning:'
    path: daily/linear-algebra/JacobiSVD.hpp
    title: "Jacobi \u6CD5\u306B\u3088\u308B\u5B9F\u884C\u5217\u306E\u7279\u7570\u5024\
      \u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':warning:'
    path: daily/math/MultipleUnionCounter.hpp
    title: "\u3044\u305A\u308C\u304B\u306E\u7D04\u6570\u3067\u5272\u308A\u5207\u308C\
      \u308B\u6574\u6570\u306E\u500B\u6570\u3068\u548C"
  - icon: ':warning:'
    path: daily/optimization/SimulatedAnnealing.hpp
    title: "\u53CD\u5FA9\u4E88\u7B97\u3068\u518D\u59CB\u52D5\u3092\u6307\u5B9A\u3059\
      \u308B\u713C\u304D\u306A\u307E\u3057"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/GridDimerCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/GridDimerCover.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <string>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class GridDimerPlacement { Monomer,\
    \ Horizontal, Vertical };\n\n// Blocked cells are '#'; all other cells must be\
    \ covered by a weighted piece.\ntemplate<class T,class Weight>\nT weighted_grid_dimer_cover(const\
    \ std::vector<std::string>& grid,Weight weight,\n                            const\
    \ T& zero=T{0},const T& one=T{1},\n                            std::size_t state_budget=1<<20)\
    \ {\n    using I=std::size_t;\n    if(grid.empty()) return one;\n    const auto\
    \ h=grid.size(),w=grid.front().size();\n    for(const auto& row:grid) {\n    \
    \    if(row.size()!=w) throw std::invalid_argument(\"ragged dimer grid\");\n \
    \       for(auto x:row) if(x!='.' && x!='#') throw std::invalid_argument(\"invalid\
    \ dimer cell\");\n    }\n    if(!w) return one;\n    if(w>=std::numeric_limits<I>::digits\
    \ || (I{1}<<w)>state_budget)\n        throw std::length_error(\"dimer frontier\
    \ budget exceeded\");\n    const auto count=I{1}<<w,high=count/2;\n    std::vector<T>\
    \ dp(count,zero),next(count,zero);\n    dp[0]=one;\n    using P=GridDimerPlacement;\n\
    \    for(I i=0;i<h;++i) for(I j=0;j<w;++j) {\n        const bool free=grid[i][j]=='.';\n\
    \        const auto a=free?weight(i,j,P::Monomer):zero;\n        const auto b=free\
    \ && j+1<w && grid[i][j+1]=='.'?weight(i,j,P::Horizontal):zero;\n        const\
    \ auto c=free && i+1<h && grid[i+1][j]=='.'?weight(i,j,P::Vertical):zero;\n  \
    \      const bool monomer=!(a==zero),horizontal=!(b==zero),vertical=!(c==zero);\n\
    \        for(auto& x:next) x=zero;\n        for(I mask=0;mask<count;++mask) {\n\
    \            if(dp[mask]==zero) continue;\n            const auto shift=mask>>1;\n\
    \            if(mask&1) { if(free) next[shift]=next[shift]+dp[mask]; }\n     \
    \       else if(!free) next[shift]=next[shift]+dp[mask];\n            else {\n\
    \                if(monomer) next[shift]=next[shift]+dp[mask]*a;\n           \
    \     if(horizontal && !(mask&2)) next[shift|1]=next[shift|1]+dp[mask]*b;\n  \
    \              if(vertical) next[shift|high]=next[shift|high]+dp[mask]*c;\n  \
    \          }\n        }\n        dp.swap(next);\n    }\n    return dp[0];\n}\n\
    \ntemplate<class T>\nT count_domino_tilings(const std::vector<std::string>& grid,std::size_t\
    \ state_budget=1<<20) {\n    return weighted_grid_dimer_cover<T>(grid,[](std::size_t,std::size_t,GridDimerPlacement\
    \ p) {\n        return p==GridDimerPlacement::Monomer?T{0}:T{1};\n    },T{0},T{1},state_budget);\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/linear-algebra/JacobiSVD.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/JacobiSVD.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#line 7 \"daily/linear-algebra/JacobiSVD.hpp\"\
    \n#include <numeric>\n#include <span>\n#line 10 \"daily/linear-algebra/JacobiSVD.hpp\"\
    \n#include <utility>\n#line 12 \"daily/linear-algebra/JacobiSVD.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct JacobiSVDOptions {\n    long double rank_tolerance=1e-12L;\n\
    \    long double orthogonality_tolerance=64*std::numeric_limits<long double>::epsilon();\n\
    \    std::size_t max_sweeps=64;\n};\n\n// One-sided Jacobi. Stores singular vectors\
    \ only for the selected numerical rank.\nclass JacobiSVD {\n    using R=long double;\n\
    \    using V=std::vector<R>;\n    std::size_t rows_,cols_;\n    bool converged_=true;\n\
    \    V values_;\n    std::vector<V> left_,right_;\n\npublic:\n    JacobiSVD(std::size_t\
    \ columns,const std::vector<V>& a,JacobiSVDOptions options={})\n        : rows_(a.size()),cols_(columns)\
    \ {\n        if(!(options.rank_tolerance>=0 && options.rank_tolerance<1) ||\n\
    \           !(options.orthogonality_tolerance>0 && options.orthogonality_tolerance<1))\n\
    \            throw std::invalid_argument(\"invalid Jacobi SVD tolerances\");\n\
    \        const auto d=std::min(rows_,cols_),m=std::max(rows_,cols_);\n       \
    \ values_.resize(d,0);\n        R scale=0;\n        for(const auto& row:a) {\n\
    \            if(row.size()!=cols_) throw std::invalid_argument(\"ragged Jacobi\
    \ SVD matrix\");\n            for(auto x:row) {\n                if(!std::isfinite(x))\
    \ throw std::invalid_argument(\"nonfinite Jacobi SVD matrix\");\n            \
    \    scale=std::max(scale,std::abs(x));\n            }\n        }\n        if(!scale)\
    \ return;\n        std::vector<V> b(d,V(m)),v(d,V(d));\n        const bool transposed=rows_<cols_;\n\
    \        for(std::size_t i=0;i<d;++i) {\n            v[i][i]=1;\n            for(std::size_t\
    \ j=0;j<m;++j) b[i][j]=(transposed?a[i][j]:a[j][i])/scale;\n        }\n      \
    \  const auto negligible=options.rank_tolerance*options.rank_tolerance;\n    \
    \    const auto sweep=[&](bool rotate) {\n            bool complete=true;\n  \
    \          for(std::size_t p=0;p<d;++p) for(auto q=p+1;q<d;++q) {\n          \
    \      R aa=0,bb=0,ab=0;\n                for(std::size_t i=0;i<m;++i) {\n   \
    \                 aa=std::fma(b[p][i],b[p][i],aa);\n                    bb=std::fma(b[q][i],b[q][i],bb);\n\
    \                    ab=std::fma(b[p][i],b[q][i],ab);\n                }\n   \
    \             if(std::min(aa,bb)<=negligible ||\n                   std::abs(ab)<=options.orthogonality_tolerance*std::sqrt(aa)*std::sqrt(bb))\
    \ continue;\n                if(!rotate) return false;\n                complete=false;\n\
    \                const auto delta=(bb-aa)/2;\n                const auto t=delta==0?std::copysign(R{1},ab):\n\
    \                    std::copysign(R{1},delta)*(ab/(std::abs(delta)+std::hypot(delta,ab)));\n\
    \                const auto c=1/std::sqrt(1+t*t),s=c*t;\n                const\
    \ auto spin=[&](V& x,V& y) {\n                    for(std::size_t i=0;i<x.size();++i)\
    \ {\n                        const auto a0=x[i],b0=y[i];\n                   \
    \     x[i]=std::fma(-s,b0,c*a0);\n                        y[i]=std::fma(s,a0,c*b0);\n\
    \                    }\n                };\n                spin(b[p],b[q]);spin(v[p],v[q]);\n\
    \            }\n            return complete;\n        };\n        converged_=false;\n\
    \        for(std::size_t i=0;i<options.max_sweeps;++i)\n            if(sweep(true))\
    \ { converged_=true;break; }\n        if(!converged_) converged_=sweep(false);\n\
    \        V norm(d,0);\n        for(std::size_t i=0;i<d;++i) for(auto x:b[i]) norm[i]=std::hypot(norm[i],x);\n\
    \        std::vector<std::size_t> index(d);\n        std::iota(index.begin(),index.end(),0);\n\
    \        std::stable_sort(index.begin(),index.end(),[&](auto p,auto q){return\
    \ norm[p]>norm[q];});\n        const auto min_norm=options.rank_tolerance*norm[index[0]];\n\
    \        for(std::size_t i=0;i<d;++i) {\n            const auto k=index[i];\n\
    \            values_[i]=norm[k]*scale;\n            if(!std::isfinite(values_[i]))\
    \ throw std::overflow_error(\"singular value overflows\");\n            if(norm[k]<=min_norm\
    \ || !values_[i]) continue;\n            for(auto& x:b[k]) x/=norm[k];\n     \
    \       if(transposed) {\n                left_.push_back(std::move(v[k]));right_.push_back(std::move(b[k]));\n\
    \            } else {\n                left_.push_back(std::move(b[k]));right_.push_back(std::move(v[k]));\n\
    \            }\n        }\n    }\n\n    bool converged() const { return converged_;\
    \ }\n    std::size_t rank() const { return left_.size(); }\n    const V& singular_values()\
    \ const { return values_; }\n    const std::vector<V>& left_vectors() const {\
    \ return left_; }\n    const std::vector<V>& right_vectors() const { return right_;\
    \ }\n\n    V solve_least_squares(std::span<const R> b) const {\n        if(b.size()!=rows_)\
    \ throw std::invalid_argument(\"SVD right-hand side length mismatch\");\n    \
    \    for(auto x:b) if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite\
    \ SVD right-hand side\");\n        if(!converged_) throw std::domain_error(\"\
    Jacobi SVD did not converge\");\n        V x(cols_,0);\n        for(std::size_t\
    \ k=0;k<rank();++k) {\n            R projection=0;\n            for(std::size_t\
    \ i=0;i<rows_;++i) projection=std::fma(left_[k][i],b[i],projection);\n       \
    \     projection/=values_[k];\n            for(std::size_t i=0;i<cols_;++i) x[i]=std::fma(projection,right_[k][i],x[i]);\n\
    \        }\n        for(auto v:x) if(!std::isfinite(v)) throw std::overflow_error(\"\
    SVD solution overflows\");\n        return x;\n    }\n};\n}  // namespace eez::daily\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/MultipleUnionCounter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/MultipleUnionCounter.hpp.html\n\
    #line 6 \"daily/math/MultipleUnionCounter.hpp\"\n#include <map>\n#line 11 \"daily/math/MultipleUnionCounter.hpp\"\
    \n\nnamespace eez::daily {\n\n// Sparse inclusion-exclusion for the union of positive\
    \ multiples.\ntemplate<class T>\nclass MultipleUnionCounter {\n    using U=std::uint64_t;\n\
    \    U limit_;\n    std::map<U,T> coeff_;\n\npublic:\n    MultipleUnionCounter(std::vector<U>\
    \ divisors,U max_query,std::size_t state_budget=100000)\n        : limit_(max_query)\
    \ {\n        if(!state_budget) throw std::invalid_argument(\"multiple union budget\
    \ must be positive\");\n        std::sort(divisors.begin(),divisors.end());\n\
    \        if(!divisors.empty() && !divisors.front()) throw std::invalid_argument(\"\
    divisor must be positive\");\n        const T zero{0};\n        std::vector<U>\
    \ kept;\n        for(const auto d:divisors) {\n            if(d>limit_) break;\n\
    \            if(std::any_of(kept.begin(),kept.end(),[&](U c){return d%c==0;}))\
    \ continue;\n            kept.push_back(d);\n            std::map<U,T> delta;\n\
    \            delta.emplace(d,T{1});\n            for(const auto& [l,w]:coeff_)\
    \ {\n                const auto a=l/std::gcd(l,d);\n                if(a>limit_/d)\
    \ continue;\n                auto [it,fresh]=delta.try_emplace(a*d,zero);\n  \
    \              (void)fresh;\n                it->second=it->second-w;\n      \
    \      }\n            for(const auto& [l,w]:delta) {\n                if(w==zero)\
    \ continue;\n                auto [it,fresh]=coeff_.try_emplace(l,zero);\n   \
    \             (void)fresh;\n                it->second=it->second+w;\n       \
    \         if(it->second==zero) coeff_.erase(it);\n            }\n            if(coeff_.size()>state_budget)\
    \ throw std::length_error(\"multiple union state budget exceeded\");\n       \
    \ }\n    }\n\n    std::size_t states() const { return coeff_.size(); }\n\n   \
    \ T count_leq(U x) const {\n        if(x>limit_) throw std::out_of_range(\"multiple\
    \ union query exceeds indexed bound\");\n        T result{0};\n        for(const\
    \ auto& [l,w]:coeff_) {\n            if(l>x) break;\n            result=result+w*T(x/l);\n\
    \        }\n        return result;\n    }\n\n    T sum_leq(U x) const {\n    \
    \    if(x>limit_) throw std::out_of_range(\"multiple union query exceeds indexed\
    \ bound\");\n        T result{0};\n        for(const auto& [l,w]:coeff_) {\n \
    \           if(l>x) break;\n            const auto q=x/l;\n            const T\
    \ triangular=q%2?T(q)*T(q/2+1):T(q/2)*(T(q)+T{1});\n            result=result+w*T(l)*triangular;\n\
    \        }\n        return result;\n    }\n};\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/optimization/SimulatedAnnealing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SimulatedAnnealing.hpp.html\n\
    #line 9 \"daily/optimization/SimulatedAnnealing.hpp\"\n#include <random>\n#line\
    \ 11 \"daily/optimization/SimulatedAnnealing.hpp\"\n#include <type_traits>\n#line\
    \ 13 \"daily/optimization/SimulatedAnnealing.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct SimulatedAnnealingOptions {\n    std::size_t restarts=1,iterations=10000;\n\
    \    long double hot=1,cold=0.001L;\n    std::uint64_t seed=0x3af9d830591f37a3ULL;\n\
    \    bool maximize=true;\n};\n\ntemplate<class State>\nstruct SimulatedAnnealingResult\
    \ {\n    State best;\n    long double score;\n    std::size_t attempted,accepted;\n\
    };\n\n// propose(const State&, rng) returns optional<Move>. Apply only runs on\
    \ acceptance.\ntemplate<class Make,class Score,class Propose,class CandidateScore,class\
    \ Apply>\nauto simulated_annealing(Make make,Score score,Propose propose,CandidateScore\
    \ candidate_score,\n                         Apply apply,SimulatedAnnealingOptions\
    \ options={}) {\n    using R=long double;\n    using State=std::remove_cvref_t<std::invoke_result_t<Make&,std::size_t,std::mt19937_64&>>;\n\
    \    using Result=SimulatedAnnealingResult<State>;\n    if(!options.restarts ||\
    \ options.iterations>std::numeric_limits<std::size_t>::max()/options.restarts\
    \ ||\n       !std::isfinite(options.hot) || !std::isfinite(options.cold) ||\n\
    \       !(options.hot>=options.cold && options.cold>=0) || (options.hot>0 && options.cold==0))\n\
    \        throw std::invalid_argument(\"invalid annealing budget or temperatures\"\
    );\n    const bool greedy=options.hot==0;\n    const R log_hot=greedy?0:std::log(options.hot),log_cold=greedy?0:std::log(options.cold);\n\
    \    auto rng=std::mt19937_64(options.seed);\n    std::optional<Result> result;\n\
    \    std::size_t attempted=0,accepted=0;\n    const auto better=[&](R a,R b){\
    \ return options.maximize?a>b:a<b; };\n    for(std::size_t restart=0;restart<options.restarts;++restart)\
    \ {\n        auto state=make(restart,rng);\n        R current=score(static_cast<const\
    \ State&>(state));\n        if(!std::isfinite(current)) throw std::invalid_argument(\"\
    nonfinite annealing score\");\n        if(!result || better(current,result->score))\
    \ result=Result{state,current,0,0};\n        for(std::size_t i=0;i<options.iterations;++i)\
    \ {\n            ++attempted;\n            const auto move=propose(static_cast<const\
    \ State&>(state),rng);\n            if(!move) continue;\n            const R next=candidate_score(static_cast<const\
    \ State&>(state),*move,current);\n            if(!std::isfinite(next)) throw std::domain_error(\"\
    nonfinite annealing candidate score\");\n            bool accept=!better(current,next);\n\
    \            if(!accept && !greedy) {\n                const R f=options.iterations>1?R(i)/R(options.iterations-1):0;\n\
    \                const R t=std::clamp(std::exp(std::lerp(log_hot,log_cold,f)),options.cold,options.hot);\n\
    \                const R gain=options.maximize?next-current:current-next;\n  \
    \              const R u=R((rng()>>12)+1)/4503599627370497.0L;\n             \
    \   accept=std::log(u)*t<gain;\n            }\n            if(!accept) continue;\n\
    \            apply(state,*move);current=next;++accepted;\n            if(better(current,result->score))\
    \ result=Result{state,current,0,0};\n        }\n    }\n    result->attempted=attempted;result->accepted=accepted;\n\
    \    return std::move(*result);\n}\n}  // namespace eez::daily\n#line 7 \"tests/daily_dimer_svd_and_annealing.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 19 \"tests/daily_dimer_svd_and_annealing.cpp\"\
    \n\nusing namespace eez::daily;\nusing R=long double;\nusing L=long long;\nusing\
    \ U=std::uint64_t;\nusing I=std::size_t;\nusing V=std::vector<R>;\nusing M=std::vector<V>;\n\
    \nR dot(const V& a,const V& b) {\n    return std::inner_product(a.begin(),a.end(),b.begin(),R{0});\n\
    }\n\nint main() {\n    std::mt19937_64 rng(829481);\n    for(int t=0;t<900;++t)\
    \ {\n        const I m=1+rng()%14,n=1+rng()%14,d=std::min(m,n),rank=rng()%(d+1);\n\
    \        const auto orth=[&](I len) {\n            M o(rank,V(len));\n       \
    \     for(I i=0;i<rank;++i) o[i][i]=1;\n            for(int step=0;step<25;++step)\
    \ {\n                const auto p=rng()%len,q=rng()%len;\n                if(p==q)\
    \ continue;\n                const auto angle=R(rng()%101)/77;\n             \
    \   const auto c=std::cos(angle),s=std::sin(angle);\n                for(auto&\
    \ col:o) {\n                    const auto u=col[p],v=col[q];\n              \
    \      col[p]=c*u-s*v;col[q]=s*u+c*v;\n                }\n            }\n    \
    \        return o;\n        };\n        const auto left=orth(m),right=orth(n);\n\
    \        V singular(rank);\n        for(I i=0;i<rank;++i) singular[i]=R(rank-i)/7;\n\
    \        M a(m,V(n));\n        for(I i=0;i<m;++i) for(I j=0;j<n;++j)\n       \
    \     for(I k=0;k<rank;++k) a[i][j]+=left[k][i]*singular[k]*right[k][j];\n   \
    \     const JacobiSVD f(n,a);\n        assert(f.converged() && f.rank()==rank);\n\
    \        for(I k=0;k<rank;++k) assert(std::abs(f.singular_values()[k]-singular[k])<1e-11L);\n\
    \        for(I i=0;i<m;++i) for(I j=0;j<n;++j) {\n            R v=0;\n       \
    \     for(I k=0;k<rank;++k) v+=f.left_vectors()[k][i]*f.singular_values()[k]*f.right_vectors()[k][j];\n\
    \            assert(std::abs(v-a[i][j])<1e-11L);\n        }\n        for(I p=0;p<rank;++p)\
    \ for(I q=0;q<rank;++q) {\n            assert(std::abs(dot(f.left_vectors()[p],f.left_vectors()[q])-R(p==q))<1e-11L);\n\
    \            assert(std::abs(dot(f.right_vectors()[p],f.right_vectors()[q])-R(p==q))<1e-11L);\n\
    \        }\n        V b(m),want(n);\n        for(auto& x:b) x=R(int(rng()%17)-8);\n\
    \        for(I k=0;k<rank;++k) {\n            const auto c=dot(left[k],b)/singular[k];\n\
    \            for(I i=0;i<n;++i) want[i]+=c*right[k][i];\n        }\n        const\
    \ auto answer=f.solve_least_squares(b);\n        for(I i=0;i<n;++i) assert(std::abs(answer[i]-want[i])<1e-9L);\n\
    \    }\n    {\n        const JacobiSVD f(2,{ {1,1},{1,1+1e-9L} });\n        const\
    \ auto v=f.solve_least_squares(V{2,2+1e-9L});\n        assert(f.converged() &&\
    \ f.rank()==2 && std::abs(v[0]-1)<1e-7L && std::abs(v[1]-1)<1e-7L);\n        JacobiSVDOptions\
    \ o;o.max_sweeps=0;\n        const JacobiSVD g(2,{ {1,1},{0,1} },o);\n       \
    \ assert(!g.converged());\n        bool fail=false;\n        try { (void)g.solve_least_squares(V{0,0});\
    \ } catch(const std::domain_error&) { fail=true; }\n        assert(fail);\n  \
    \  }\n\n    for(int t=0;t<1550;++t) {\n        const U bound=1+rng()%1000;\n \
    \       std::vector<U> d(rng()%13);\n        for(auto& x:d) x=1+rng()%1300;\n\
    \        const MultipleUnionCounter<L> c(d,bound);\n        U count=0,sum=0;\n\
    \        for(U x=0;x<=bound;++x) {\n            if(x && std::any_of(d.begin(),d.end(),[&](U\
    \ e){return x%e==0;})) { ++count;sum+=x; }\n            assert(c.count_leq(x)==L(count)\
    \ && c.sum_leq(x)==L(sum));\n        }\n    }\n    {\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        using F=ModInt<101>;\n        const MultipleUnionCounter<F> all({1,2,5,7},max);\n\
    \        assert(all.count_leq(max)==F(max) && all.sum_leq(max)==F(max)*F(max/2+1));\n\
    \        const MultipleUnionCounter<F> high({max-6,max-5},max);\n        assert(high.count_leq(max)==F(2)\
    \ && high.sum_leq(max)==F(max-6)+F(max-5));\n        bool fail=false;\n      \
    \  try { (void)MultipleUnionCounter<L>({2,3},100,1); } catch(const std::length_error&)\
    \ { fail=true; }\n        assert(fail);\n    }\n\n    for(int t=0;t<1500;++t)\
    \ {\n        using F=ModInt<8>;\n        using P=GridDimerPlacement;\n       \
    \ const I h=1+rng()%5,w=1+rng()%5;\n        std::vector<std::string> grid(h,std::string(w,'.'));\n\
    \        U used=0;\n        for(I i=0;i<h;++i) for(I j=0;j<w;++j) if(rng()%5==0)\
    \ {\n            grid[i][j]='#';used|=U{1}<<(i*w+j);\n        }\n        const\
    \ int variant=static_cast<int>(rng()%8);\n        const auto weight=[&](I i,I\
    \ j,P p) {\n            if(p==P::Monomer && variant%2) return F(0);\n        \
    \    return F((i+1)*(j+2)+variant+static_cast<int>(p));\n        };\n        const\
    \ auto brute=[&](auto&& self,U mask)->F {\n            if(mask==(U{1}<<(h*w))-1)\
    \ return F(1);\n            const auto v=static_cast<I>(std::countr_zero(~mask)),\
    \ i=v/w,j=v%w;\n            mask|=U{1}<<v;\n            const auto single=weight(i,j,P::Monomer);\n\
    \            F r=0;\n            if(single!=F(0)) r=r+single*self(self,mask);\n\
    \            if(j+1<w && !(mask&(U{1}<<(v+1)))) r=r+weight(i,j,P::Horizontal)*self(self,mask|(U{1}<<(v+1)));\n\
    \            if(i+1<h && !(mask&(U{1}<<(v+w)))) r=r+weight(i,j,P::Vertical)*self(self,mask|(U{1}<<(v+w)));\n\
    \            return r;\n        };\n        assert(weighted_grid_dimer_cover<F>(grid,weight)==brute(brute,used));\n\
    \    }\n    {\n        using F=ModInt<1000000007>;\n        F a=1,b=1;\n     \
    \   for(I n=1;n<=1000;++n) {\n            assert(count_domino_tilings<F>(std::vector<std::string>(n,\"\
    ..\"))==b);\n            const auto next=a+b;a=b;b=next;\n        }\n    }\n\n\
    \    {\n        auto initial=[](I r,auto&){return int(r)*17-91;};\n        auto\
    \ score=[](int x){return -(x-23)*(x-23);};\n        auto propose=[](int,auto&\
    \ rng0)->std::optional<int>{ return (rng0()&1)?1:-1; };\n        auto candidate=[&](int\
    \ x,int delta,R){return score(x+delta);};\n        auto apply=[](int& x,int delta){x+=delta;};\n\
    \        SimulatedAnnealingOptions o;\n        o.restarts=5;o.iterations=500;o.hot=15;o.cold=0.001L;\n\
    \        const auto a=simulated_annealing(initial,score,propose,candidate,apply,o);\n\
    \        const auto b=simulated_annealing(initial,score,propose,candidate,apply,o);\n\
    \        assert(a.best==23 && a.score==0 && a.attempted==2500 && a.accepted==b.accepted);\n\
    \    }\n    {\n        auto make=[](I,auto&){return 0;};\n        auto score=[](int\
    \ x){return x;};\n        auto propose=[](int,auto&)->std::optional<int>{return\
    \ -1;};\n        auto after=[](int x,int d,R){return x+d;};\n        auto apply=[](int&\
    \ x,int d){x+=d;};\n        SimulatedAnnealingOptions o;\n        o.iterations=1;o.hot=o.cold=1e30L;\n\
    \        const auto r=simulated_annealing(make,score,propose,after,apply,o);\n\
    \        assert(r.accepted==1 && r.best==0 && r.score==0);\n        o.hot=o.cold=0;\n\
    \        assert(simulated_annealing(make,score,propose,after,apply,o).accepted==0);\n\
    \        o.maximize=false;\n        assert(simulated_annealing(make,score,propose,after,apply,o).best==-1);\n\
    \    }\n}\n"
  code: "#include \"../daily/dp/GridDimerCover.hpp\"\n#include \"../daily/linear-algebra/JacobiSVD.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/MultipleUnionCounter.hpp\"\
    \n#include \"../daily/optimization/SimulatedAnnealing.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <random>\n#include <stdexcept>\n#include <string>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing R=long double;\nusing L=long long;\nusing U=std::uint64_t;\n\
    using I=std::size_t;\nusing V=std::vector<R>;\nusing M=std::vector<V>;\n\nR dot(const\
    \ V& a,const V& b) {\n    return std::inner_product(a.begin(),a.end(),b.begin(),R{0});\n\
    }\n\nint main() {\n    std::mt19937_64 rng(829481);\n    for(int t=0;t<900;++t)\
    \ {\n        const I m=1+rng()%14,n=1+rng()%14,d=std::min(m,n),rank=rng()%(d+1);\n\
    \        const auto orth=[&](I len) {\n            M o(rank,V(len));\n       \
    \     for(I i=0;i<rank;++i) o[i][i]=1;\n            for(int step=0;step<25;++step)\
    \ {\n                const auto p=rng()%len,q=rng()%len;\n                if(p==q)\
    \ continue;\n                const auto angle=R(rng()%101)/77;\n             \
    \   const auto c=std::cos(angle),s=std::sin(angle);\n                for(auto&\
    \ col:o) {\n                    const auto u=col[p],v=col[q];\n              \
    \      col[p]=c*u-s*v;col[q]=s*u+c*v;\n                }\n            }\n    \
    \        return o;\n        };\n        const auto left=orth(m),right=orth(n);\n\
    \        V singular(rank);\n        for(I i=0;i<rank;++i) singular[i]=R(rank-i)/7;\n\
    \        M a(m,V(n));\n        for(I i=0;i<m;++i) for(I j=0;j<n;++j)\n       \
    \     for(I k=0;k<rank;++k) a[i][j]+=left[k][i]*singular[k]*right[k][j];\n   \
    \     const JacobiSVD f(n,a);\n        assert(f.converged() && f.rank()==rank);\n\
    \        for(I k=0;k<rank;++k) assert(std::abs(f.singular_values()[k]-singular[k])<1e-11L);\n\
    \        for(I i=0;i<m;++i) for(I j=0;j<n;++j) {\n            R v=0;\n       \
    \     for(I k=0;k<rank;++k) v+=f.left_vectors()[k][i]*f.singular_values()[k]*f.right_vectors()[k][j];\n\
    \            assert(std::abs(v-a[i][j])<1e-11L);\n        }\n        for(I p=0;p<rank;++p)\
    \ for(I q=0;q<rank;++q) {\n            assert(std::abs(dot(f.left_vectors()[p],f.left_vectors()[q])-R(p==q))<1e-11L);\n\
    \            assert(std::abs(dot(f.right_vectors()[p],f.right_vectors()[q])-R(p==q))<1e-11L);\n\
    \        }\n        V b(m),want(n);\n        for(auto& x:b) x=R(int(rng()%17)-8);\n\
    \        for(I k=0;k<rank;++k) {\n            const auto c=dot(left[k],b)/singular[k];\n\
    \            for(I i=0;i<n;++i) want[i]+=c*right[k][i];\n        }\n        const\
    \ auto answer=f.solve_least_squares(b);\n        for(I i=0;i<n;++i) assert(std::abs(answer[i]-want[i])<1e-9L);\n\
    \    }\n    {\n        const JacobiSVD f(2,{ {1,1},{1,1+1e-9L} });\n        const\
    \ auto v=f.solve_least_squares(V{2,2+1e-9L});\n        assert(f.converged() &&\
    \ f.rank()==2 && std::abs(v[0]-1)<1e-7L && std::abs(v[1]-1)<1e-7L);\n        JacobiSVDOptions\
    \ o;o.max_sweeps=0;\n        const JacobiSVD g(2,{ {1,1},{0,1} },o);\n       \
    \ assert(!g.converged());\n        bool fail=false;\n        try { (void)g.solve_least_squares(V{0,0});\
    \ } catch(const std::domain_error&) { fail=true; }\n        assert(fail);\n  \
    \  }\n\n    for(int t=0;t<1550;++t) {\n        const U bound=1+rng()%1000;\n \
    \       std::vector<U> d(rng()%13);\n        for(auto& x:d) x=1+rng()%1300;\n\
    \        const MultipleUnionCounter<L> c(d,bound);\n        U count=0,sum=0;\n\
    \        for(U x=0;x<=bound;++x) {\n            if(x && std::any_of(d.begin(),d.end(),[&](U\
    \ e){return x%e==0;})) { ++count;sum+=x; }\n            assert(c.count_leq(x)==L(count)\
    \ && c.sum_leq(x)==L(sum));\n        }\n    }\n    {\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        using F=ModInt<101>;\n        const MultipleUnionCounter<F> all({1,2,5,7},max);\n\
    \        assert(all.count_leq(max)==F(max) && all.sum_leq(max)==F(max)*F(max/2+1));\n\
    \        const MultipleUnionCounter<F> high({max-6,max-5},max);\n        assert(high.count_leq(max)==F(2)\
    \ && high.sum_leq(max)==F(max-6)+F(max-5));\n        bool fail=false;\n      \
    \  try { (void)MultipleUnionCounter<L>({2,3},100,1); } catch(const std::length_error&)\
    \ { fail=true; }\n        assert(fail);\n    }\n\n    for(int t=0;t<1500;++t)\
    \ {\n        using F=ModInt<8>;\n        using P=GridDimerPlacement;\n       \
    \ const I h=1+rng()%5,w=1+rng()%5;\n        std::vector<std::string> grid(h,std::string(w,'.'));\n\
    \        U used=0;\n        for(I i=0;i<h;++i) for(I j=0;j<w;++j) if(rng()%5==0)\
    \ {\n            grid[i][j]='#';used|=U{1}<<(i*w+j);\n        }\n        const\
    \ int variant=static_cast<int>(rng()%8);\n        const auto weight=[&](I i,I\
    \ j,P p) {\n            if(p==P::Monomer && variant%2) return F(0);\n        \
    \    return F((i+1)*(j+2)+variant+static_cast<int>(p));\n        };\n        const\
    \ auto brute=[&](auto&& self,U mask)->F {\n            if(mask==(U{1}<<(h*w))-1)\
    \ return F(1);\n            const auto v=static_cast<I>(std::countr_zero(~mask)),\
    \ i=v/w,j=v%w;\n            mask|=U{1}<<v;\n            const auto single=weight(i,j,P::Monomer);\n\
    \            F r=0;\n            if(single!=F(0)) r=r+single*self(self,mask);\n\
    \            if(j+1<w && !(mask&(U{1}<<(v+1)))) r=r+weight(i,j,P::Horizontal)*self(self,mask|(U{1}<<(v+1)));\n\
    \            if(i+1<h && !(mask&(U{1}<<(v+w)))) r=r+weight(i,j,P::Vertical)*self(self,mask|(U{1}<<(v+w)));\n\
    \            return r;\n        };\n        assert(weighted_grid_dimer_cover<F>(grid,weight)==brute(brute,used));\n\
    \    }\n    {\n        using F=ModInt<1000000007>;\n        F a=1,b=1;\n     \
    \   for(I n=1;n<=1000;++n) {\n            assert(count_domino_tilings<F>(std::vector<std::string>(n,\"\
    ..\"))==b);\n            const auto next=a+b;a=b;b=next;\n        }\n    }\n\n\
    \    {\n        auto initial=[](I r,auto&){return int(r)*17-91;};\n        auto\
    \ score=[](int x){return -(x-23)*(x-23);};\n        auto propose=[](int,auto&\
    \ rng0)->std::optional<int>{ return (rng0()&1)?1:-1; };\n        auto candidate=[&](int\
    \ x,int delta,R){return score(x+delta);};\n        auto apply=[](int& x,int delta){x+=delta;};\n\
    \        SimulatedAnnealingOptions o;\n        o.restarts=5;o.iterations=500;o.hot=15;o.cold=0.001L;\n\
    \        const auto a=simulated_annealing(initial,score,propose,candidate,apply,o);\n\
    \        const auto b=simulated_annealing(initial,score,propose,candidate,apply,o);\n\
    \        assert(a.best==23 && a.score==0 && a.attempted==2500 && a.accepted==b.accepted);\n\
    \    }\n    {\n        auto make=[](I,auto&){return 0;};\n        auto score=[](int\
    \ x){return x;};\n        auto propose=[](int,auto&)->std::optional<int>{return\
    \ -1;};\n        auto after=[](int x,int d,R){return x+d;};\n        auto apply=[](int&\
    \ x,int d){x+=d;};\n        SimulatedAnnealingOptions o;\n        o.iterations=1;o.hot=o.cold=1e30L;\n\
    \        const auto r=simulated_annealing(make,score,propose,after,apply,o);\n\
    \        assert(r.accepted==1 && r.best==0 && r.score==0);\n        o.hot=o.cold=0;\n\
    \        assert(simulated_annealing(make,score,propose,after,apply,o).accepted==0);\n\
    \        o.maximize=false;\n        assert(simulated_annealing(make,score,propose,after,apply,o).best==-1);\n\
    \    }\n}\n"
  dependsOn:
  - daily/dp/GridDimerCover.hpp
  - daily/linear-algebra/JacobiSVD.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/MultipleUnionCounter.hpp
  - daily/optimization/SimulatedAnnealing.hpp
  isVerificationFile: false
  path: tests/daily_dimer_svd_and_annealing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dimer_svd_and_annealing.cpp
layout: document
redirect_from:
- /library/tests/daily_dimer_svd_and_annealing.cpp
- /library/tests/daily_dimer_svd_and_annealing.cpp.html
title: tests/daily_dimer_svd_and_annealing.cpp
---
