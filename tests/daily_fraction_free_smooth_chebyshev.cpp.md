---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/FractionFreeSolvePlan.hpp
    title: "\u6574\u6570\u884C\u5217\u306E\u5206\u6570\u306A\u3057\u9023\u7ACB\u65B9\
      \u7A0B\u5F0F"
  - icon: ':warning:'
    path: daily/math/ChebyshevSeries.hpp
    title: "Chebyshev \u7D1A\u6570\u306E\u88DC\u9593\u30FB\u5FAE\u5206"
  - icon: ':warning:'
    path: daily/math/SmoothNumberIndex.hpp
    title: "\u6307\u5B9A\u7D20\u56E0\u6570\u3060\u3051\u304B\u3089\u306A\u308B\u6574\
      \u6570\u306E\u9806\u4F4D\u30FB\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/FractionFreeSolvePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FractionFreeSolvePlan.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class Int>\nclass FractionFreeSolvePlan\
    \ {\n    std::vector<std::vector<Int>> a_;\n    std::vector<std::size_t> swaps_;\n\
    \    Int det_=1;\n\npublic:\n    struct Solution { std::vector<Int> numerators;\
    \ Int denominator; };\n\n    // Exact integer / with no rounding at each elimination\
    \ and substitution division.\n    explicit FractionFreeSolvePlan(std::vector<std::vector<Int>>\
    \ a):a_(std::move(a)) {\n        const auto n=a_.size();\n        for (const auto&\
    \ row:a_)\n            if (row.size()!=n) throw std::invalid_argument(\"fraction-free\
    \ matrix shape\");\n        if (!n) return;\n        Int prev=1;\n        bool\
    \ negate=false;\n        swaps_.reserve(n-1);\n        for (std::size_t k=0;k+1<n;++k)\
    \ {\n            auto p=k;\n            while (p<n&&a_[p][k]==0) ++p;\n      \
    \      if (p==n) { det_=0; return; }\n            swaps_.push_back(p);\n     \
    \       if (p!=k) {\n                // Earlier entries store multipliers in the\
    \ original chronological row order.\n                for (std::size_t j=k;j<n;++j)\
    \ std::swap(a_[k][j],a_[p][j]);\n                negate=!negate;\n           \
    \ }\n            const Int& pivot=a_[k][k];\n            for (std::size_t i=k+1;i<n;++i)\n\
    \                for (std::size_t j=k+1;j<n;++j)\n                    a_[i][j]=(a_[i][j]*pivot-a_[i][k]*a_[k][j])/prev;\n\
    \            prev=pivot;\n        }\n        det_=a_.back().back();\n        if\
    \ (negate) det_=-det_;\n    }\n\n    const Int& determinant() const noexcept {\
    \ return det_; }\n\n    std::optional<Solution> solve(std::vector<Int> b) const\
    \ {\n        const auto n=a_.size();\n        if (b.size()!=n) throw std::invalid_argument(\"\
    fraction-free RHS size\");\n        if (det_==0) return std::nullopt;\n      \
    \  Int denom=det_;\n        if (denom<0) denom=-denom;\n        Int prev=1;\n\
    \        for (std::size_t k=0;k+1<n;++k) {\n            std::swap(b[k],b[swaps_[k]]);\n\
    \            const Int& pivot=a_[k][k];\n            for (std::size_t i=k+1;i<n;++i)\
    \ b[i]=(b[i]*pivot-a_[i][k]*b[k])/prev;\n            prev=pivot;\n        }\n\
    \        for (std::size_t i=n;i-->0;) {\n            Int z=b[i]*denom;\n     \
    \       for (std::size_t j=i+1;j<n;++j) z-=a_[i][j]*b[j];\n            b[i]=z/a_[i][i];\n\
    \        }\n        return Solution{std::move(b),std::move(denom)};\n    }\n};\n\
    \n} // namespace eez::daily\n#line 2 \"daily/math/SmoothNumberIndex.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/SmoothNumberIndex.hpp.html\n#include\
    \ <algorithm>\n#line 5 \"daily/math/SmoothNumberIndex.hpp\"\n#include <cstdint>\n\
    #line 9 \"daily/math/SmoothNumberIndex.hpp\"\n\nnamespace eez::daily {\n\nclass\
    \ SmoothNumberIndex {\n    using U=std::uint64_t;\n    U limit_;\n    std::vector<U>\
    \ left_,right_;\n\n    static void append_prime(std::vector<U>& products,U prime,U\
    \ limit,std::size_t max_products) {\n        const auto n=products.size();\n \
    \       for (std::size_t i=0;i<n;++i)\n            for (U x=products[i];x<=limit/prime;)\
    \ {\n                x*=prime;\n                if (products.size()==max_products)\
    \ throw std::length_error(\"smooth product budget\");\n                products.push_back(x);\n\
    \            }\n    }\n\npublic:\n    // All supplied generators must be prime;\
    \ testing primality is the caller's responsibility.\n    SmoothNumberIndex(std::vector<U>\
    \ primes,U limit,std::size_t max_products=1000000):limit_(limit) {\n        std::sort(primes.begin(),primes.end());\n\
    \        primes.erase(std::unique(primes.begin(),primes.end()),primes.end());\n\
    \        if (!primes.empty()&&primes.front()<2) throw std::invalid_argument(\"\
    invalid prime factor\");\n        if (!limit_) return;\n        if (!max_products)\
    \ throw std::length_error(\"smooth product budget\");\n        left_.push_back(1);\n\
    \        right_.push_back(1);\n        for (std::size_t i=0;i<primes.size()&&primes[i]<=limit;++i)\n\
    \            append_prime(i%2?right_:left_,primes[i],limit,max_products);\n  \
    \      std::sort(left_.begin(),left_.end());\n        std::sort(right_.begin(),right_.end());\n\
    \    }\n\n    // Count admissible positive integers <= x within the constructed\
    \ universe.\n    U count_leq(U x) const noexcept {\n        x=std::min(x,limit_);\n\
    \        auto j=right_.size();\n        U count=0;\n        for (const auto a:left_)\
    \ {\n            const auto cut=x/a;\n            while (j&&right_[j-1]>cut) --j;\n\
    \            if (!j) break;\n            count+=j;\n        }\n        return\
    \ count;\n    }\n\n    U count_range(U first,U last) const noexcept {\n      \
    \  if (last<first) return 0;\n        return count_leq(last)-(first?count_leq(first-1):0);\n\
    \    }\n\n    // Zero-based order statistic. Empty when rank >= total.\n    std::optional<U>\
    \ kth(U rank) const noexcept {\n        if (rank>=count_leq(limit_)) return std::nullopt;\n\
    \        U l=1,r=limit_;\n        while (l<r) {\n            const auto m=l+(r-l)/2;\n\
    \            if (count_leq(m)>rank) r=m;\n            else l=m+1;\n        }\n\
    \        return l;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ChebyshevSeries.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ChebyshevSeries.hpp.html\n\
    #include <cmath>\n#line 5 \"daily/math/ChebyshevSeries.hpp\"\n#include <numbers>\n\
    #include <numeric>\n#line 10 \"daily/math/ChebyshevSeries.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass ChebyshevSeries {\n    long double a_,b_,half_;\n    std::vector<long\
    \ double> c_;\n\npublic:\n    // Coefficients of sum_k c[k] T_k(t), with t linearly\
    \ mapped from [a,b] to [-1,1].\n    ChebyshevSeries(long double a,long double\
    \ b,std::vector<long double> coefficients):\n        a_(a),b_(b),half_(std::midpoint(-a,b)),c_(std::move(coefficients))\
    \ {\n        if (!std::isfinite(a)||!std::isfinite(b)||!(a<b)||!(half_>0))\n \
    \           throw std::invalid_argument(\"invalid Chebyshev interval\");\n   \
    \     for (const auto c:c_)\n            if (!std::isfinite(c)) throw std::invalid_argument(\"\
    invalid Chebyshev coefficient\");\n    }\n\n    const auto& coefficients() const\
    \ noexcept { return c_; }\n\n    template<class F>\n    static ChebyshevSeries\
    \ interpolate(long double a,long double b,std::size_t n,F&& f) {\n        ChebyshevSeries\
    \ out(a,b,{});\n        if (!n) throw std::invalid_argument(\"need Chebyshev nodes\"\
    );\n        out.c_.resize(n);\n        for (std::size_t j=0;j<n;++j) {\n     \
    \       const auto theta=std::numbers::pi_v<long double>*(static_cast<long double>(j)+0.5L)/n;\n\
    \            const auto t=std::cos(theta);\n            const auto v=f(std::lerp(a,b,(1+t)/2));\n\
    \            if (!std::isfinite(v)) throw std::invalid_argument(\"invalid Chebyshev\
    \ sample\");\n            out.c_[0]+=v/n;\n            // Sample tracks cos(k\
    \ theta) by the Chebyshev recurrence.\n            long double prev=1,curr=t;\n\
    \            for (std::size_t k=1;k<n;++k) {\n                out.c_[k]+=(v/n)*2*curr;\n\
    \                const auto next=2*t*curr-prev;\n                prev=curr;\n\
    \                curr=next;\n            }\n        }\n        for (const auto\
    \ c:out.c_)\n            if (!std::isfinite(c)) throw std::overflow_error(\"Chebyshev\
    \ coefficient overflow\");\n        return out;\n    }\n\n    long double evaluate(long\
    \ double x) const {\n        if (!(x>=a_&&x<=b_)) throw std::out_of_range(\"Chebyshev\
    \ evaluation outside interval\");\n        if (c_.empty()) return 0;\n       \
    \ const auto t=x==a_?-1.L:x==b_?1.L:(x-std::midpoint(a_,b_))/half_;\n        long\
    \ double next=0,next2=0;\n        for (std::size_t i=c_.size();i-->1;) {\n   \
    \         const auto value=c_[i]+2*t*next-next2;\n            next2=next;\n  \
    \          next=value;\n        }\n        return c_[0]+t*next-next2;\n    }\n\
    \n    ChebyshevSeries derivative() const {\n        if (c_.size()<=1) return {a_,b_,{}};\n\
    \        std::vector<long double> d(c_.size()-1);\n        long double next=0,next2=0;\n\
    \        for (std::size_t k=c_.size();k-->1;) {\n            d[k-1]=next2+2*static_cast<long\
    \ double>(k)*c_[k];\n            next2=next;\n            next=d[k-1];\n     \
    \   }\n        d[0]*=0.5L;\n        for (auto& v:d) v/=half_;\n        return\
    \ {a_,b_,std::move(d)};\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"tests/daily_fraction_free_smooth_chebyshev.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_fraction_free_smooth_chebyshev.cpp\"\
    \n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing Mat=std::vector<std::vector<I>>;\n\nstatic I laplace(const\
    \ Mat& a) {\n    if (a.empty()) return 1;\n    I ans=0;\n    for (std::size_t\
    \ j=0;j<a.size();++j) {\n        Mat b(a.begin()+1,a.end());\n        for (auto&\
    \ row:b) row.erase(row.begin()+j);\n        ans+=(j%2?-1:1)*a[0][j]*laplace(b);\n\
    \    }\n    return ans;\n}\n\nstatic long double horner(const std::vector<long\
    \ double>& c,long double x) {\n    long double v=0;\n    for (std::size_t k=c.size();k-->0;)\
    \ v=v*x+c[k];\n    return v;\n}\n\nint main() {\n    std::mt19937 gen(548622);\n\
    \    for (int z=0;z<2800;++z) {\n        const std::size_t n=gen()%6;\n      \
    \  Mat a(n,std::vector<I>(n));\n        for (auto& row:a) for (auto& v:row) v=I(gen()%9)-4;\n\
    \        if (z%5==0&&n>1) a.back()=a.front();\n        if (z%3==0&&n>1) a[0][0]=0;\n\
    \        const auto det=laplace(a);\n        const FractionFreeSolvePlan<I> plan(a);\n\
    \        assert(det==plan.determinant());\n        for (int q=0;q<3;++q) {\n \
    \           std::vector<I> b(n);\n            for (auto& v:b) v=I(gen()%17)-8;\n\
    \            const auto solution=plan.solve(b);\n            assert(bool(solution)==(det!=0));\n\
    \            if (!solution) continue;\n            assert(solution->denominator==(det<0?-det:det));\n\
    \            for (std::size_t i=0;i<n;++i) {\n                Mat c=a;\n     \
    \           for (std::size_t j=0;j<n;++j) c[j][i]=b[j];\n                const\
    \ auto num=laplace(c);\n                assert(solution->numerators[i]==(det<0?-num:num));\n\
    \            }\n        }\n    }\n    try { (void)FractionFreeSolvePlan<I>(Mat{\
    \ {1,2} }); assert(false); }\n    catch (const std::invalid_argument&) {}\n  \
    \  try { (void)FractionFreeSolvePlan<I>(Mat{}).solve({1}); assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n\n    const std::vector<U> pool{2,3,5,7,11,13,17,19,23};\n\
    \    for (int trial=0;trial<1600;++trial) {\n        std::vector<U> primes;\n\
    \        for (const auto p:pool) if (gen()%2) primes.push_back(p);\n        if\
    \ (!primes.empty()) primes.push_back(primes.front());\n        const U limit=gen()%600;\n\
    \        const SmoothNumberIndex index(primes,limit);\n        std::vector<U>\
    \ direct;\n        for (U v=1;v<=limit;++v) {\n            auto x=v;\n       \
    \     for (const auto p:primes) while (x%p==0) x/=p;\n            if (x==1) direct.push_back(v);\n\
    \            assert(index.count_leq(v)==direct.size());\n        }\n        for\
    \ (std::size_t k=0;k<direct.size();++k) assert(index.kth(k)==direct[k]);\n   \
    \     assert(!index.kth(direct.size()));\n        assert(index.count_range(0,limit)==direct.size());\n\
    \        const U a=gen()%800,b=gen()%800;\n        U c=0;\n        for (const\
    \ auto x:direct) if (a<=x&&x<=b) ++c;\n        assert(index.count_range(a,b)==c);\n\
    \    }\n    const U max=std::numeric_limits<U>::max();\n    const SmoothNumberIndex\
    \ powers({2},max);\n    assert(powers.count_leq(max)==64 && powers.kth(63)==(U(1)<<63)\
    \ && !powers.kth(64));\n    const SmoothNumberIndex near_max({18446744073709551557ULL},max);\n\
    \    assert(near_max.kth(1)==18446744073709551557ULL && near_max.count_leq(max)==2);\n\
    \    try { (void)SmoothNumberIndex({2,3},100,2); assert(false); }\n    catch (const\
    \ std::length_error&) {}\n\n    for (int z=0;z<1000;++z) {\n        const auto\
    \ n=1+gen()%16;\n        const long double a=I(gen()%15)-7,b=a+1+gen()%9;\n  \
    \      std::vector<long double> coef(n),deriv(n-1);\n        for (auto& p:coef)\
    \ p=(I(gen()%41)-20)/20.L;\n        const long double half=(b-a)/2,mid=(a+b)/2;\n\
    \        for (std::size_t k=1;k<n;++k) deriv[k-1]=coef[k]*k/half;\n        const\
    \ auto f=[&](long double x){return horner(coef,(x-mid)/half);};\n        const\
    \ auto q=ChebyshevSeries::interpolate(a,b,n,f);\n        const auto d=q.derivative();\n\
    \        for (int j=0;j<=24;++j) {\n            const auto x=a+(b-a)*j/24;\n \
    \           assert(std::abs(q.evaluate(x)-f(x))<5e-11L);\n            assert(std::abs(d.evaluate(x)-horner(deriv,(x-mid)/half))<5e-10L);\n\
    \        }\n    }\n    const auto q=ChebyshevSeries::interpolate(-4,4,32,[](long\
    \ double x){return std::exp(x);});\n    for (int i=-100;i<=100;++i) {\n      \
    \  const auto x=i/25.L;\n        assert(std::abs(q.evaluate(x)-std::exp(x))<1e-10L);\n\
    \        assert(std::abs(q.derivative().evaluate(x)-std::exp(x))<1e-9L);\n   \
    \ }\n    try { (void)q.evaluate(5); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)ChebyshevSeries::interpolate(1,1,1,[](long double){return\
    \ 1;}); assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/linear-algebra/FractionFreeSolvePlan.hpp\"\n#include\
    \ \"../daily/math/SmoothNumberIndex.hpp\"\n#include \"../daily/math/ChebyshevSeries.hpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    using Mat=std::vector<std::vector<I>>;\n\nstatic I laplace(const Mat& a) {\n \
    \   if (a.empty()) return 1;\n    I ans=0;\n    for (std::size_t j=0;j<a.size();++j)\
    \ {\n        Mat b(a.begin()+1,a.end());\n        for (auto& row:b) row.erase(row.begin()+j);\n\
    \        ans+=(j%2?-1:1)*a[0][j]*laplace(b);\n    }\n    return ans;\n}\n\nstatic\
    \ long double horner(const std::vector<long double>& c,long double x) {\n    long\
    \ double v=0;\n    for (std::size_t k=c.size();k-->0;) v=v*x+c[k];\n    return\
    \ v;\n}\n\nint main() {\n    std::mt19937 gen(548622);\n    for (int z=0;z<2800;++z)\
    \ {\n        const std::size_t n=gen()%6;\n        Mat a(n,std::vector<I>(n));\n\
    \        for (auto& row:a) for (auto& v:row) v=I(gen()%9)-4;\n        if (z%5==0&&n>1)\
    \ a.back()=a.front();\n        if (z%3==0&&n>1) a[0][0]=0;\n        const auto\
    \ det=laplace(a);\n        const FractionFreeSolvePlan<I> plan(a);\n        assert(det==plan.determinant());\n\
    \        for (int q=0;q<3;++q) {\n            std::vector<I> b(n);\n         \
    \   for (auto& v:b) v=I(gen()%17)-8;\n            const auto solution=plan.solve(b);\n\
    \            assert(bool(solution)==(det!=0));\n            if (!solution) continue;\n\
    \            assert(solution->denominator==(det<0?-det:det));\n            for\
    \ (std::size_t i=0;i<n;++i) {\n                Mat c=a;\n                for (std::size_t\
    \ j=0;j<n;++j) c[j][i]=b[j];\n                const auto num=laplace(c);\n   \
    \             assert(solution->numerators[i]==(det<0?-num:num));\n           \
    \ }\n        }\n    }\n    try { (void)FractionFreeSolvePlan<I>(Mat{ {1,2} });\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)FractionFreeSolvePlan<I>(Mat{}).solve({1});\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    const std::vector<U>\
    \ pool{2,3,5,7,11,13,17,19,23};\n    for (int trial=0;trial<1600;++trial) {\n\
    \        std::vector<U> primes;\n        for (const auto p:pool) if (gen()%2)\
    \ primes.push_back(p);\n        if (!primes.empty()) primes.push_back(primes.front());\n\
    \        const U limit=gen()%600;\n        const SmoothNumberIndex index(primes,limit);\n\
    \        std::vector<U> direct;\n        for (U v=1;v<=limit;++v) {\n        \
    \    auto x=v;\n            for (const auto p:primes) while (x%p==0) x/=p;\n \
    \           if (x==1) direct.push_back(v);\n            assert(index.count_leq(v)==direct.size());\n\
    \        }\n        for (std::size_t k=0;k<direct.size();++k) assert(index.kth(k)==direct[k]);\n\
    \        assert(!index.kth(direct.size()));\n        assert(index.count_range(0,limit)==direct.size());\n\
    \        const U a=gen()%800,b=gen()%800;\n        U c=0;\n        for (const\
    \ auto x:direct) if (a<=x&&x<=b) ++c;\n        assert(index.count_range(a,b)==c);\n\
    \    }\n    const U max=std::numeric_limits<U>::max();\n    const SmoothNumberIndex\
    \ powers({2},max);\n    assert(powers.count_leq(max)==64 && powers.kth(63)==(U(1)<<63)\
    \ && !powers.kth(64));\n    const SmoothNumberIndex near_max({18446744073709551557ULL},max);\n\
    \    assert(near_max.kth(1)==18446744073709551557ULL && near_max.count_leq(max)==2);\n\
    \    try { (void)SmoothNumberIndex({2,3},100,2); assert(false); }\n    catch (const\
    \ std::length_error&) {}\n\n    for (int z=0;z<1000;++z) {\n        const auto\
    \ n=1+gen()%16;\n        const long double a=I(gen()%15)-7,b=a+1+gen()%9;\n  \
    \      std::vector<long double> coef(n),deriv(n-1);\n        for (auto& p:coef)\
    \ p=(I(gen()%41)-20)/20.L;\n        const long double half=(b-a)/2,mid=(a+b)/2;\n\
    \        for (std::size_t k=1;k<n;++k) deriv[k-1]=coef[k]*k/half;\n        const\
    \ auto f=[&](long double x){return horner(coef,(x-mid)/half);};\n        const\
    \ auto q=ChebyshevSeries::interpolate(a,b,n,f);\n        const auto d=q.derivative();\n\
    \        for (int j=0;j<=24;++j) {\n            const auto x=a+(b-a)*j/24;\n \
    \           assert(std::abs(q.evaluate(x)-f(x))<5e-11L);\n            assert(std::abs(d.evaluate(x)-horner(deriv,(x-mid)/half))<5e-10L);\n\
    \        }\n    }\n    const auto q=ChebyshevSeries::interpolate(-4,4,32,[](long\
    \ double x){return std::exp(x);});\n    for (int i=-100;i<=100;++i) {\n      \
    \  const auto x=i/25.L;\n        assert(std::abs(q.evaluate(x)-std::exp(x))<1e-10L);\n\
    \        assert(std::abs(q.derivative().evaluate(x)-std::exp(x))<1e-9L);\n   \
    \ }\n    try { (void)q.evaluate(5); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)ChebyshevSeries::interpolate(1,1,1,[](long double){return\
    \ 1;}); assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/linear-algebra/FractionFreeSolvePlan.hpp
  - daily/math/SmoothNumberIndex.hpp
  - daily/math/ChebyshevSeries.hpp
  isVerificationFile: false
  path: tests/daily_fraction_free_smooth_chebyshev.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_fraction_free_smooth_chebyshev.cpp
layout: document
redirect_from:
- /library/tests/daily_fraction_free_smooth_chebyshev.cpp
- /library/tests/daily_fraction_free_smooth_chebyshev.cpp.html
title: tests/daily_fraction_free_smooth_chebyshev.cpp
---
