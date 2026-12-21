---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/convolution/RingKaratsuba.hpp
    title: "\u4EFB\u610F\u74B0\u306E Karatsuba \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: daily/linear-algebra/PowerOfTwoLinearSystem.hpp
    title: "2 \u306E\u51AA\u3092\u6CD5\u3068\u3059\u308B\u9023\u7ACB\u5408\u540C\u5F0F"
  - icon: ':warning:'
    path: daily/math/DescentSetPermutationCount.hpp
    title: "\u4E0B\u964D\u4F4D\u7F6E\u3092\u3061\u3087\u3046\u3069\u6307\u5B9A\u3057\
      \u305F\u9806\u5217\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/IntervalWalkCount.hpp
    title: "\u4E0A\u4E0B\u9650\u3092\u8D8A\u3048\u306A\u3044\u6B69\u6570\u56FA\u5B9A\
      \u306E\u6B69\u9053\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/convolution/RingKaratsuba.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/RingKaratsuba.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    namespace ring_karatsuba_detail {\ntemplate<class R>\nstd::vector<R> square_size(std::span<const\
    \ R> a,std::span<const R> b,const R& zero) {\n    const auto n=a.size();\n   \
    \ std::vector<R> out(2*n,zero);\n    if(n<=32) {\n        for(std::size_t i=0;i<n;++i)\n\
    \            for(std::size_t j=0;j<n;++j) out[i+j]=out[i+j]+a[i]*b[j];\n     \
    \   return out;\n    }\n    const auto h=n/2;\n    auto low=square_size(a.first(h),b.first(h),zero);\n\
    \    auto high=square_size(a.last(h),b.last(h),zero);\n    std::vector<R> x(h,zero),y(h,zero);\n\
    \    for(std::size_t i=0;i<h;++i) {\n        x[i]=a[i]+a[i+h];\n        y[i]=b[i]+b[i+h];\n\
    \    }\n    const auto mid=square_size<R>(x,y,zero);\n    for(std::size_t i=0;i<n;++i)\
    \ {\n        out[i]=out[i]+low[i];\n        out[h+i]=out[h+i]+(mid[i]-low[i]-high[i]);\n\
    \        out[n+i]=out[n+i]+high[i];\n    }\n    return out;\n}\n}  // namespace\
    \ ring_karatsuba_detail\n\n// Multiplication order is always a[i]*b[j], including\
    \ for noncommutative rings.\ntemplate<class R>\nstd::vector<R> ring_karatsuba(std::span<const\
    \ R> a,std::span<const R> b,const R& zero=R{0}) {\n    if(a.empty() || b.empty())\
    \ return {};\n    const auto max=std::vector<R>().max_size();\n    if(a.size()>max\
    \ || b.size()-1>max-a.size()) throw std::length_error(\"convolution too large\"\
    );\n    const auto shorter=std::min(a.size(),b.size());\n    std::vector<R> out(a.size()+b.size()-1,zero);\n\
    \    if(shorter<=32) {\n        for(std::size_t i=0;i<a.size();++i)\n        \
    \    for(std::size_t j=0;j<b.size();++j) out[i+j]=out[i+j]+a[i]*b[j];\n      \
    \  return out;\n    }\n    if(shorter>std::bit_floor(max/2)) throw std::length_error(\"\
    Karatsuba padding too large\");\n    const auto block=std::bit_ceil(shorter);\n\
    \    const auto small=a.size()<=b.size()?a:b, large=a.size()<=b.size()?b:a;\n\
    \    const bool small_first=a.size()<=b.size();\n    std::vector<R> x(block,zero),y(block,zero);\n\
    \    std::copy(small.begin(),small.end(),x.begin());\n    for(std::size_t i=0;i<large.size();)\
    \ {\n        const auto len=std::min(block,large.size()-i);\n        std::fill(y.begin(),y.end(),zero);\n\
    \        std::copy_n(large.begin()+i,len,y.begin());\n        const auto prod=small_first?ring_karatsuba_detail::square_size<R>(x,y,zero)\n\
    \                                   :ring_karatsuba_detail::square_size<R>(y,x,zero);\n\
    \        for(std::size_t j=0;j<len+shorter-1;++j) out[i+j]=out[i+j]+prod[j];\n\
    \        i+=len;\n    }\n    return out;\n}\n}  // namespace eez::daily\n#line\
    \ 2 \"daily/linear-algebra/PowerOfTwoLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PowerOfTwoLinearSystem.hpp.html\n\
    #line 6 \"daily/linear-algebra/PowerOfTwoLinearSystem.hpp\"\n#include <cstdint>\n\
    #include <optional>\n#line 11 \"daily/linear-algebra/PowerOfTwoLinearSystem.hpp\"\
    \n\nnamespace eez::daily {\nstruct PowerOfTwoSolution {\n    struct Axis {\n \
    \       std::vector<std::uint64_t> direction;\n        unsigned order_log2;\n\
    \    };\n    std::vector<std::uint64_t> particular;\n    std::vector<Axis> kernel;\n\
    };\n\n// Solve A*x == b (mod 2^bits). Each axis coefficient is in [0,2^order_log2).\n\
    inline std::optional<PowerOfTwoSolution> power_of_two_linear_solve(\n    unsigned\
    \ bits,std::size_t cols,std::vector<std::vector<std::uint64_t>> a,\n    std::vector<std::uint64_t>\
    \ b) {\n    using U=std::uint64_t;\n    if(bits>64 || a.size()!=b.size()) throw\
    \ std::invalid_argument(\"invalid congruence dimensions\");\n    const auto mask=bits==64\
    \ ? ~U{0} : (U{1}<<bits)-1;\n    for(auto& row:a) {\n        if(row.size()!=cols)\
    \ throw std::invalid_argument(\"ragged coefficient matrix\");\n        for(auto&\
    \ x:row) x&=mask;\n    }\n    for(auto& x:b) x&=mask;\n    PowerOfTwoSolution\
    \ result{std::vector<U>(cols),{}};\n    if(!bits || !cols) {\n        for(auto\
    \ x:b) if(x) return std::nullopt;\n        return result;\n    }\n    std::vector<std::vector<U>>\
    \ v(cols,std::vector<U>(cols));\n    for(std::size_t i=0;i<cols;++i) v[i][i]=1;\n\
    \    std::vector<unsigned> valuations;\n    const auto rows=a.size();\n    std::size_t\
    \ r=0;\n    for(;r<std::min(rows,cols);++r) {\n        auto p=r,q=r;\n       \
    \ unsigned best=bits;\n        for(auto i=r;i<rows && best!=0;++i)\n         \
    \   for(auto j=r;j<cols;++j) {\n                const auto s=static_cast<unsigned>(std::countr_zero(a[i][j]));\n\
    \                if(s<best) { best=s;p=i;q=j; }\n                if(!best) break;\n\
    \            }\n        if(best==bits) break;\n        std::swap(a[r],a[p]);std::swap(b[r],b[p]);\n\
    \        for(auto& row:a) std::swap(row[r],row[q]);\n        std::swap(v[r],v[q]);\
    \ // Each row of v stores an entire transformation column.\n        const U odd=a[r][r]>>best;\n\
    \        U inv=1;\n        for(int i=0;i<6;++i) inv*=2-odd*inv;\n        for(auto\
    \ j=r;j<cols;++j) a[r][j]=(a[r][j]*inv)&mask;\n        b[r]=(b[r]*inv)&mask;\n\
    \        for(auto i=r+1;i<rows;++i) {\n            const auto c=a[i][r]>>best;\n\
    \            a[i][r]=0;\n            if(!c) continue;\n            b[i]=(b[i]-c*b[r])&mask;\n\
    \            for(auto j=r+1;j<cols;++j) a[i][j]=(a[i][j]-c*a[r][j])&mask;\n  \
    \      }\n        for(auto j=r+1;j<cols;++j) {\n            const auto c=a[r][j]>>best;\n\
    \            a[r][j]=0;\n            if(c) for(std::size_t i=0;i<cols;++i) v[j][i]=(v[j][i]-c*v[r][i])&mask;\n\
    \        }\n        valuations.push_back(best);\n    }\n    for(auto j=r;j<rows;++j)\
    \ if(b[j]) return std::nullopt;\n    for(std::size_t j=0;j<r;++j) {\n        const\
    \ auto s=valuations[j];\n        const auto low=(U{1}<<s)-1;\n        if(b[j]&low)\
    \ return std::nullopt;\n        const auto x=b[j]>>s;\n        for(std::size_t\
    \ i=0;i<cols;++i) result.particular[i]=(result.particular[i]+v[j][i]*x)&mask;\n\
    \        if(s) {\n            for(auto& t:v[j]) t=(t<<(bits-s))&mask;\n      \
    \      result.kernel.push_back({std::move(v[j]),s});\n        }\n    }\n    for(auto\
    \ j=r;j<cols;++j) result.kernel.push_back({std::move(v[j]),bits});\n    return\
    \ result;\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/DescentSetPermutationCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/DescentSetPermutationCount.hpp.html\n\
    #line 4 \"daily/math/DescentSetPermutationCount.hpp\"\n#include <limits>\n#line\
    \ 8 \"daily/math/DescentSetPermutationCount.hpp\"\n\nnamespace eez::daily {\n\
    // Descent i means permutation[i-1] > permutation[i], 1 <= i < n.\ntemplate<class\
    \ T,class Choose>\nT descent_set_permutation_count(std::size_t n,std::span<const\
    \ std::size_t> descents,Choose choose) {\n    if(!n && descents.empty()) return\
    \ T{1};\n    std::vector<std::size_t> ends{0};\n    for(const auto i:descents)\
    \ {\n        if(i<=ends.back() || i>=n) throw std::invalid_argument(\"invalid\
    \ descent set\");\n        ends.push_back(i);\n    }\n    ends.push_back(n);\n\
    \    std::vector<T> exact(ends.size(),T{0});\n    exact[0]=T{1};\n    for(std::size_t\
    \ j=1;j<ends.size();++j) {\n        for(std::size_t i=0;i<j;++i) {\n         \
    \   const auto term=exact[i]*choose(ends[j],ends[i]);\n            if((j-i)&1)\
    \ exact[j]=exact[j]+term;\n            else exact[j]=exact[j]-term;\n        }\n\
    \    }\n    return exact.back();\n}\n\ntemplate<class T>\nT descent_set_permutation_count(std::size_t\
    \ n,std::span<const std::size_t> descents) {\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"Pascal row too large\");\n    if(descents.empty())\
    \ return T{1};\n    std::vector<T> row(n+1,T{0});\n    row[0]=T{1};\n    std::size_t\
    \ last=0;\n    return descent_set_permutation_count<T>(n,descents,[&](std::size_t\
    \ a,std::size_t b) {\n        while(last<a) {\n            ++last;\n         \
    \   for(auto j=last;j>0;--j) row[j]=row[j]+row[j-1];\n        }\n        return\
    \ row[b];\n    });\n}\n}  // namespace eez::daily\n#line 2 \"daily/math/IntervalWalkCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/IntervalWalkCount.hpp.html\n\
    #line 6 \"daily/math/IntervalWalkCount.hpp\"\n\nnamespace eez::daily {\n// Number\
    \ of +/-1 walks from a to b in [0,h]. choose receives only in-range arguments.\n\
    template<class T,class Choose>\nT interval_walk_count(std::int64_t n,std::int64_t\
    \ h,std::int64_t a,std::int64_t b,Choose choose) {\n    constexpr auto limit=std::numeric_limits<std::int64_t>::max()/4;\n\
    \    if(n<0 || n>limit || h<0 || h>limit || a<0 || a>h || b<0 || b>h)\n      \
    \  throw std::invalid_argument(\"invalid interval walk dimensions\");\n    if(h==0)\
    \ return n==0?T{1}:T{0};\n    if(b-a>n || a-b>n || (n+b-a)%2!=0) return T{0};\n\
    \    const auto period=h+2;\n    const auto sum=[&](std::int64_t u) {\n      \
    \  T ans{0};\n        u%=period;\n        if(u<0) u+=period;\n        for(;u<=n;u+=period)\
    \ ans=ans+choose(n,u);\n        return ans;\n    };\n    return sum((n+b-a)/2)-sum((n+b+a+2)/2);\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 7 \"tests/daily_exact_walk_and_ring.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 11 \"tests/daily_exact_walk_and_ring.cpp\"\
    \n#include <numeric>\n#include <random>\n#include <set>\n#line 15 \"tests/daily_exact_walk_and_ring.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing F=ModInt<101>;\n\
    \nstruct Matrix {\n    std::array<F,4> a{};\n    explicit Matrix(int x=0) : a{F(x),F(0),F(0),F(x)}\
    \ {}\n    friend bool operator==(const Matrix&,const Matrix&)=default;\n    friend\
    \ Matrix operator+(Matrix x,const Matrix& y) {\n        for(std::size_t i=0;i<4;++i)\
    \ x.a[i]+=y.a[i];\n        return x;\n    }\n    friend Matrix operator-(Matrix\
    \ x,const Matrix& y) {\n        for(std::size_t i=0;i<4;++i) x.a[i]-=y.a[i];\n\
    \        return x;\n    }\n    friend Matrix operator*(const Matrix& x,const Matrix&\
    \ y) {\n        Matrix out;\n        for(std::size_t i=0;i<2;++i) for(std::size_t\
    \ j=0;j<2;++j)\n            for(std::size_t k=0;k<2;++k) out.a[i*2+j]+=x.a[i*2+k]*y.a[k*2+j];\n\
    \        return out;\n    }\n};\n\nint main() {\n    std::vector<std::vector<F>>\
    \ choose(202,std::vector<F>(202));\n    for(std::size_t i=0;i<choose.size();++i)\
    \ {\n        choose[i][0]=1;\n        for(std::size_t j=1;j<=i;++j) choose[i][j]=choose[i-1][j]+choose[i-1][j-1];\n\
    \    }\n    const auto binomial=[&](auto n,auto k){ return choose[n][k]; };\n\
    \    for(int h=0;h<17;++h) for(int a=0;a<=h;++a) {\n        std::vector<F> prev(h+1);\n\
    \        prev[a]=1;\n        for(int n=0;n<=125;++n) {\n            std::vector<F>\
    \ next(h+1);\n            for(int b=0;b<=h;++b) {\n                assert(interval_walk_count<F>(n,h,a,b,binomial)==prev[b]);\n\
    \                if(b) next[b-1]+=prev[b];\n                if(b<h) next[b+1]+=prev[b];\n\
    \            }\n            prev=std::move(next);\n        }\n    }\n    assert(interval_walk_count<F>(10,1'000'000'000'000'000LL,10,12,binomial)==choose[10][6]);\n\
    \    assert(interval_walk_count<F>(1'000'000'000'000'000LL,0,0,0,[](auto,auto){return\
    \ F(1);})==F(0));\n    for(std::size_t n=0;n<=9;++n) {\n        std::vector<std::size_t>\
    \ p(n);\n        std::iota(p.begin(),p.end(),std::size_t{0});\n        std::vector<unsigned>\
    \ freq(std::size_t{1}<<(n?n-1:0));\n        do {\n            std::size_t s=0;\n\
    \            for(std::size_t j=1;j<n;++j) if(p[j-1]>p[j]) s|=std::size_t{1}<<(j-1);\n\
    \            ++freq[s];\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(std::size_t s=0;s<freq.size();++s) {\n            std::vector<std::size_t>\
    \ d;\n            for(std::size_t j=1;j<n;++j) if((s>>(j-1))&1) d.push_back(j);\n\
    \            assert(descent_set_permutation_count<F>(n,d,binomial)==F(freq[s]));\n\
    \            assert(descent_set_permutation_count<F>(n,d)==F(freq[s]));\n    \
    \    }\n    }\n\n    std::mt19937_64 rng(4119);\n    for(int test=0;test<160;++test)\
    \ {\n        const auto n=rng()%220,m=rng()%220;\n        std::vector<Matrix>\
    \ a(n),b(m);\n        for(auto* seq:{&a,&b}) for(auto& x:*seq) for(auto& u:x.a)\
    \ u=F(rng()%101);\n        std::vector<Matrix> want(n&&m?n+m-1:0);\n        for(std::size_t\
    \ i=0;i<n;++i) for(std::size_t j=0;j<m;++j)\n            want[i+j]=want[i+j]+a[i]*b[j];\n\
    \        assert(ring_karatsuba<Matrix>(a,b)==want);\n    }\n    {\n        constexpr\
    \ std::size_t n=50000,m=99;\n        std::vector<F> a(n,F(1)),b(m,F(1));\n   \
    \     const auto got=ring_karatsuba<F>(a,b);\n        for(std::size_t i=0;i<got.size();++i)\n\
    \            assert(got[i]==F(std::min({n,m,i+1,got.size()-i})));\n    }\n   \
    \ for(int rep=0;rep<1250;++rep) {\n        const unsigned bits=rng()%5;\n    \
    \    const U mod=U{1}<<bits,mask=mod-1;\n        const std::size_t rows=rng()%5,\
    \ cols=rng()%4;\n        std::vector<std::vector<U>> a(rows,std::vector<U>(cols));\n\
    \        std::vector<U> b(rows);\n        for(auto& row:a) for(auto& x:row) x=rng();\n\
    \        for(auto& x:b) x=rng();\n        const U num=U{1}<<(bits*cols);\n   \
    \     std::set<std::vector<U>> want;\n        for(U id=0;id<num;++id) {\n    \
    \        std::vector<U> x(cols);\n            for(std::size_t j=0;j<cols;++j)\
    \ x[j]=(id>>(j*bits))&mask;\n            bool ok=true;\n            for(std::size_t\
    \ i=0;i<rows;++i)\n                ok&=(std::inner_product(a[i].begin(),a[i].end(),x.begin(),U{0})&mask)==(b[i]&mask);\n\
    \            if(ok) want.insert(x);\n        }\n        const auto sol=power_of_two_linear_solve(bits,cols,a,b);\n\
    \        assert(sol.has_value()==!want.empty());\n        if(!sol) continue;\n\
    \        std::set<std::vector<U>> got{sol->particular};\n        for(const auto&\
    \ [width,lg]:sol->kernel) {\n            std::set<std::vector<U>> expanded;\n\
    \            for(auto x:got) for(U t=0;t<(U{1}<<lg);++t) {\n                assert(expanded.insert(x).second);\n\
    \                for(std::size_t j=0;j<cols;++j) x[j]=(x[j]+width[j])&mask;\n\
    \            }\n            got=std::move(expanded);\n        }\n        assert(got==want);\n\
    \    }\n    for(int rep=0;rep<300;++rep) {\n        constexpr std::size_t n=9;\n\
    \        std::vector<std::vector<U>> a(n,std::vector<U>(n));\n        std::vector<U>\
    \ b(n),x(n);\n        for(auto& row:a) for(auto& v:row) v=rng();\n        for(auto&\
    \ v:x) v=rng();\n        for(std::size_t i=0;i<n;++i) b[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),U{0});\n\
    \        const auto sol=power_of_two_linear_solve(64,n,a,b);\n        assert(sol);\n\
    \        for(std::size_t i=0;i<n;++i) {\n            assert(std::inner_product(a[i].begin(),a[i].end(),sol->particular.begin(),U{0})==b[i]);\n\
    \            for(const auto& [z,lg]:sol->kernel) {\n                assert(std::inner_product(a[i].begin(),a[i].end(),z.begin(),U{0})==0);\n\
    \                const auto w=std::find_if(z.begin(),z.end(),[&](U u){return (u<<(lg-1))!=0;});\n\
    \                assert(w!=z.end());\n            }\n        }\n    }\n    const\
    \ auto mixed=power_of_two_linear_solve(64,2,{{U{1}<<63,0}},{U{1}<<63});\n    assert(mixed\
    \ && mixed->particular[0]==1 && mixed->kernel.size()==2);\n    assert(mixed->kernel[0].order_log2==63\
    \ && mixed->kernel[1].order_log2==64);\n}\n"
  code: "#include \"../daily/convolution/RingKaratsuba.hpp\"\n#include \"../daily/linear-algebra/PowerOfTwoLinearSystem.hpp\"\
    \n#include \"../daily/math/DescentSetPermutationCount.hpp\"\n#include \"../daily/math/IntervalWalkCount.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <random>\n#include <set>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nusing F=ModInt<101>;\n\nstruct Matrix {\n    std::array<F,4>\
    \ a{};\n    explicit Matrix(int x=0) : a{F(x),F(0),F(0),F(x)} {}\n    friend bool\
    \ operator==(const Matrix&,const Matrix&)=default;\n    friend Matrix operator+(Matrix\
    \ x,const Matrix& y) {\n        for(std::size_t i=0;i<4;++i) x.a[i]+=y.a[i];\n\
    \        return x;\n    }\n    friend Matrix operator-(Matrix x,const Matrix&\
    \ y) {\n        for(std::size_t i=0;i<4;++i) x.a[i]-=y.a[i];\n        return x;\n\
    \    }\n    friend Matrix operator*(const Matrix& x,const Matrix& y) {\n     \
    \   Matrix out;\n        for(std::size_t i=0;i<2;++i) for(std::size_t j=0;j<2;++j)\n\
    \            for(std::size_t k=0;k<2;++k) out.a[i*2+j]+=x.a[i*2+k]*y.a[k*2+j];\n\
    \        return out;\n    }\n};\n\nint main() {\n    std::vector<std::vector<F>>\
    \ choose(202,std::vector<F>(202));\n    for(std::size_t i=0;i<choose.size();++i)\
    \ {\n        choose[i][0]=1;\n        for(std::size_t j=1;j<=i;++j) choose[i][j]=choose[i-1][j]+choose[i-1][j-1];\n\
    \    }\n    const auto binomial=[&](auto n,auto k){ return choose[n][k]; };\n\
    \    for(int h=0;h<17;++h) for(int a=0;a<=h;++a) {\n        std::vector<F> prev(h+1);\n\
    \        prev[a]=1;\n        for(int n=0;n<=125;++n) {\n            std::vector<F>\
    \ next(h+1);\n            for(int b=0;b<=h;++b) {\n                assert(interval_walk_count<F>(n,h,a,b,binomial)==prev[b]);\n\
    \                if(b) next[b-1]+=prev[b];\n                if(b<h) next[b+1]+=prev[b];\n\
    \            }\n            prev=std::move(next);\n        }\n    }\n    assert(interval_walk_count<F>(10,1'000'000'000'000'000LL,10,12,binomial)==choose[10][6]);\n\
    \    assert(interval_walk_count<F>(1'000'000'000'000'000LL,0,0,0,[](auto,auto){return\
    \ F(1);})==F(0));\n    for(std::size_t n=0;n<=9;++n) {\n        std::vector<std::size_t>\
    \ p(n);\n        std::iota(p.begin(),p.end(),std::size_t{0});\n        std::vector<unsigned>\
    \ freq(std::size_t{1}<<(n?n-1:0));\n        do {\n            std::size_t s=0;\n\
    \            for(std::size_t j=1;j<n;++j) if(p[j-1]>p[j]) s|=std::size_t{1}<<(j-1);\n\
    \            ++freq[s];\n        } while(std::next_permutation(p.begin(),p.end()));\n\
    \        for(std::size_t s=0;s<freq.size();++s) {\n            std::vector<std::size_t>\
    \ d;\n            for(std::size_t j=1;j<n;++j) if((s>>(j-1))&1) d.push_back(j);\n\
    \            assert(descent_set_permutation_count<F>(n,d,binomial)==F(freq[s]));\n\
    \            assert(descent_set_permutation_count<F>(n,d)==F(freq[s]));\n    \
    \    }\n    }\n\n    std::mt19937_64 rng(4119);\n    for(int test=0;test<160;++test)\
    \ {\n        const auto n=rng()%220,m=rng()%220;\n        std::vector<Matrix>\
    \ a(n),b(m);\n        for(auto* seq:{&a,&b}) for(auto& x:*seq) for(auto& u:x.a)\
    \ u=F(rng()%101);\n        std::vector<Matrix> want(n&&m?n+m-1:0);\n        for(std::size_t\
    \ i=0;i<n;++i) for(std::size_t j=0;j<m;++j)\n            want[i+j]=want[i+j]+a[i]*b[j];\n\
    \        assert(ring_karatsuba<Matrix>(a,b)==want);\n    }\n    {\n        constexpr\
    \ std::size_t n=50000,m=99;\n        std::vector<F> a(n,F(1)),b(m,F(1));\n   \
    \     const auto got=ring_karatsuba<F>(a,b);\n        for(std::size_t i=0;i<got.size();++i)\n\
    \            assert(got[i]==F(std::min({n,m,i+1,got.size()-i})));\n    }\n   \
    \ for(int rep=0;rep<1250;++rep) {\n        const unsigned bits=rng()%5;\n    \
    \    const U mod=U{1}<<bits,mask=mod-1;\n        const std::size_t rows=rng()%5,\
    \ cols=rng()%4;\n        std::vector<std::vector<U>> a(rows,std::vector<U>(cols));\n\
    \        std::vector<U> b(rows);\n        for(auto& row:a) for(auto& x:row) x=rng();\n\
    \        for(auto& x:b) x=rng();\n        const U num=U{1}<<(bits*cols);\n   \
    \     std::set<std::vector<U>> want;\n        for(U id=0;id<num;++id) {\n    \
    \        std::vector<U> x(cols);\n            for(std::size_t j=0;j<cols;++j)\
    \ x[j]=(id>>(j*bits))&mask;\n            bool ok=true;\n            for(std::size_t\
    \ i=0;i<rows;++i)\n                ok&=(std::inner_product(a[i].begin(),a[i].end(),x.begin(),U{0})&mask)==(b[i]&mask);\n\
    \            if(ok) want.insert(x);\n        }\n        const auto sol=power_of_two_linear_solve(bits,cols,a,b);\n\
    \        assert(sol.has_value()==!want.empty());\n        if(!sol) continue;\n\
    \        std::set<std::vector<U>> got{sol->particular};\n        for(const auto&\
    \ [width,lg]:sol->kernel) {\n            std::set<std::vector<U>> expanded;\n\
    \            for(auto x:got) for(U t=0;t<(U{1}<<lg);++t) {\n                assert(expanded.insert(x).second);\n\
    \                for(std::size_t j=0;j<cols;++j) x[j]=(x[j]+width[j])&mask;\n\
    \            }\n            got=std::move(expanded);\n        }\n        assert(got==want);\n\
    \    }\n    for(int rep=0;rep<300;++rep) {\n        constexpr std::size_t n=9;\n\
    \        std::vector<std::vector<U>> a(n,std::vector<U>(n));\n        std::vector<U>\
    \ b(n),x(n);\n        for(auto& row:a) for(auto& v:row) v=rng();\n        for(auto&\
    \ v:x) v=rng();\n        for(std::size_t i=0;i<n;++i) b[i]=std::inner_product(a[i].begin(),a[i].end(),x.begin(),U{0});\n\
    \        const auto sol=power_of_two_linear_solve(64,n,a,b);\n        assert(sol);\n\
    \        for(std::size_t i=0;i<n;++i) {\n            assert(std::inner_product(a[i].begin(),a[i].end(),sol->particular.begin(),U{0})==b[i]);\n\
    \            for(const auto& [z,lg]:sol->kernel) {\n                assert(std::inner_product(a[i].begin(),a[i].end(),z.begin(),U{0})==0);\n\
    \                const auto w=std::find_if(z.begin(),z.end(),[&](U u){return (u<<(lg-1))!=0;});\n\
    \                assert(w!=z.end());\n            }\n        }\n    }\n    const\
    \ auto mixed=power_of_two_linear_solve(64,2,{{U{1}<<63,0}},{U{1}<<63});\n    assert(mixed\
    \ && mixed->particular[0]==1 && mixed->kernel.size()==2);\n    assert(mixed->kernel[0].order_log2==63\
    \ && mixed->kernel[1].order_log2==64);\n}\n"
  dependsOn:
  - daily/convolution/RingKaratsuba.hpp
  - daily/linear-algebra/PowerOfTwoLinearSystem.hpp
  - daily/math/DescentSetPermutationCount.hpp
  - daily/math/IntervalWalkCount.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_exact_walk_and_ring.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_walk_and_ring.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_walk_and_ring.cpp
- /library/tests/daily_exact_walk_and_ring.cpp.html
title: tests/daily_exact_walk_and_ring.cpp
---
