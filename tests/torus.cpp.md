---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/Torus.hpp
    title: "\u76F4\u7A4D\u5DE1\u56DE\u7FA4\u306E\u7573\u307F\u8FBC\u307F\u3068\u7DDA\
      \u5F62\u65B9\u7A0B\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/convolution/Torus.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/Torus.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <climits>\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::fast {\n\n// Translation-invariant operators on a product of cyclic groups\
    \ over F_p.\n// First axis fastest. Each axis length must divide p-1. Positive\
    \ forward DFT.\nclass Torus {\n    using U = std::uint32_t;\n    using W = std::uint64_t;\n\
    public:\n    using Vec = std::vector<U>;\n    struct Solution {\n        int rank;\n\
    \        int obstruction; // -1 or the first inconsistent frequency\n        Vec\
    \ values;      // particular solution (free frequencies 0), else empty\n    };\n\
    private:\n    static constexpr U P = 998244353, Q = 1004535809, R = 469762049;\n\
    \    static constexpr int direct = 64, limit = 1 << 20;\n    static constexpr\
    \ U powmod(U a, W k, U p) {\n        U b = 1;\n        for (; k; k >>= 1, a =\
    \ W(a) * a % p)\n            if (k & 1) b = W(b) * a % p;\n        return b;\n\
    \    }\n\n    static U generator(U p) {\n        if (p < 2 || p > INT_MAX) throw\
    \ std::invalid_argument(\"Torus: prime\");\n        U n = p - 1;\n        Vec\
    \ factors;\n        for (U d = 2; W(d) * d <= p; ++d) {\n            if (p % d\
    \ == 0) throw std::invalid_argument(\"Torus: composite\");\n            if (n\
    \ % d == 0) {\n                factors.push_back(d);\n                do n /=\
    \ d; while (n % d == 0);\n            }\n        }\n        if (n > 1) factors.push_back(n);\n\
    \        for (U g = 1;; ++g) {\n            bool good = true;\n            for\
    \ (U d : factors)\n                if (powmod(g, (p - 1) / d, p) == 1) { good\
    \ = false; break; }\n            if (good) return g;\n        }\n    }\n\n   \
    \ // DIF forward, DIT inverse; the shared scrambled order is internal.\n    template<U\
    \ M, bool inverse = false>\n    static void ntt(Vec& a) {\n        int n = int(a.size());\n\
    \        for (int h = inverse ? 1 : n / 2; h > 0 && h < n; h = inverse ? 2*h :\
    \ h/2) {\n            U e = (M - 1) / (2*h);\n            U step = powmod(3, inverse\
    \ ? M - 1 - e : e, M);\n            for (int i = 0; i < n; i += 2*h) {\n     \
    \           U w = 1;\n                for (int j = i; j < i + h; ++j) {\n    \
    \                U x = a[j], y = a[j+h];\n                    if constexpr (inverse)\
    \ y = W(y) * w % M;\n                    U add = x + y, sub = x + M - y;\n   \
    \                 a[j] = add >= M ? add - M : add;\n                    if (sub\
    \ >= M) sub -= M;\n                    a[j+h] = inverse ? sub : U(W(sub) * w %\
    \ M);\n                    w = W(w) * step % M;\n                }\n         \
    \   }\n        }\n        if constexpr (inverse) {\n            U scale = powmod(n,\
    \ M - 2, M);\n            for (U& x : a) x = W(x) * scale % M;\n        }\n  \
    \  }\n    template<U M>\n    static Vec prepare(Vec a) {\n        for (U& x :\
    \ a) x %= M;\n        ntt<M>(a);\n        return a;\n    }\n    template<U M>\n\
    \    static void convolve(const Vec& a, const Vec& spectrum, Vec& out) {\n   \
    \     out.resize(spectrum.size());\n        for (int i = 0; i < int(a.size());\
    \ ++i) out[i] = a[i] % M;\n        std::fill(out.begin() + a.size(), out.end(),\
    \ 0);\n        ntt<M>(out);\n        for (int i = 0; i < int(out.size()); ++i)\
    \ out[i] = W(out[i]) * spectrum[i] % M;\n        ntt<M,true>(out);\n    }\n\n\
    \    // d*(p-1)^2 < P*Q*R. Reconstruct before reducing modulo the user's prime.\n\
    \    static U recover(U x, U y, U z, U p) {\n        constexpr U qi = powmod(P,\
    \ Q-2, Q);\n        constexpr W pq = W(P)*Q;\n        constexpr U ri = powmod(pq\
    \ % R, R-2, R);\n        W lo = x + W(P) * (W(y + Q - x) * qi % Q);\n        W\
    \ hi = (z + R - lo % R) * ri % R;\n        return (lo % p + (pq % p) * hi) % p;\n\
    \    }\n\n    struct Axis {\n        int d, stride;\n        Vec small, pre, post,\
    \ twiddle, rev;\n        std::array<Vec,3> kernel;\n        Axis(int length, int\
    \ s, U root, U p) : d(length), stride(s) {\n            if (std::has_single_bit(U(d)))\
    \ {\n                twiddle.resize(d);\n                rev.resize(d);\n    \
    \            for (int i = 1; i < d; ++i)\n                    rev[i] = (rev[i\
    \ / 2] >> 1) | ((i & 1) ? d/2 : 0);\n                for (int h = 1; h < d; h\
    \ *= 2) {\n                    U step = powmod(root, d/(2*h), p);\n          \
    \          twiddle[h] = 1;\n                    for (int j = h+1; j < 2*h; ++j)\n\
    \                        twiddle[j] = W(twiddle[j-1])*step % p;\n            \
    \    }\n                return;\n            }\n            if (d <= direct) {\n\
    \                small.resize(d*d);\n                U step = 1;\n           \
    \     for (int j = 0; j < d; ++j) {\n                    U a = 1;\n          \
    \          for (int i = 0; i < d; ++i) {\n                        small[j*d+i]\
    \ = a;\n                        a = W(a)*step % p;\n                    }\n  \
    \                  step = W(step)*root % p;\n                }\n             \
    \   return;\n            }\n            // ij = C(i,2) + C(j+1,2) - C(j-i+1,2),\
    \ including even d.\n            pre.resize(d);\n            post.resize(d);\n\
    \            int len = int(std::bit_ceil(U(2*d - 1)));\n            Vec k(len);\n\
    \            k[0] = 1;\n            U step = 1, inv = powmod(root, p - 2, p);\n\
    \            U a = 1, b = 1, back = 1;\n            for (int i = 0; i < d; ++i)\
    \ {\n                pre[i] = a;\n                if (i) k[len-i] = b;\n     \
    \           a = W(a)*step % p;\n                b = W(b)*back % p;\n         \
    \       post[i] = a;\n                k[i] = b;\n                step = W(step)*root\
    \ % p;\n                back = W(back)*inv % p;\n            }\n            kernel\
    \ = {prepare<P>(k), prepare<Q>(k), prepare<R>(std::move(k))};\n        }\n\n \
    \       void run(Vec& a, U p, bool inverse) const {\n            Vec x(d), y(d);\n\
    \            std::array<Vec,3> tmp;\n            for (int base = 0; base < int(a.size());\
    \ base += d*stride)\n            for (int t = base; t < base + stride; ++t) {\n\
    \                if (!rev.empty()) {\n                    for (int i = 0; i <\
    \ d; ++i) y[rev[i]] = a[t+i*stride];\n                    for (int h = 1; h <\
    \ d; h *= 2)\n                    for (int i = 0; i < d; i += 2*h)\n         \
    \           for (int j = 0; j < h; ++j) {\n                        U u = y[i+j],\
    \ v = W(y[i+j+h])*twiddle[h+j] % p;\n                        U add = u + v, sub\
    \ = u + p - v;\n                        y[i+j] = add >= p ? add - p : add;\n \
    \                       y[i+j+h] = sub >= p ? sub - p : sub;\n               \
    \     }\n                } else if (d <= direct) {\n                    for (int\
    \ i = 0; i < d; ++i) x[i] = a[t+i*stride];\n                    for (int j = 0;\
    \ j < d; ++j) {\n                        W sum = 0;\n                        for\
    \ (int i = 0; i < d; ++i) {\n                            sum += W(x[i])*small[j*d+i];\n\
    \                            if ((i & 3) == 3) sum %= p;\n                   \
    \     }\n                        y[j] = sum % p;\n                    }\n    \
    \            } else {\n                    for (int i = 0; i < d; ++i) x[i] =\
    \ W(a[t+i*stride])*pre[i] % p;\n                    convolve<P>(x, kernel[0],\
    \ tmp[0]);\n                    convolve<Q>(x, kernel[1], tmp[1]);\n         \
    \           convolve<R>(x, kernel[2], tmp[2]);\n                    for (int j\
    \ = 0; j < d; ++j)\n                        y[j] = W(post[j])*recover(tmp[0][j],\
    \ tmp[1][j], tmp[2][j], p) % p;\n                }\n                for (int j\
    \ = 0; j < d; ++j)\n                    a[t+j*stride] = y[inverse && j ? d-j :\
    \ j];\n            }\n        }\n    };\n\n    U p_, scale_;\n    int n_ = 1;\n\
    \    std::vector<Axis> axes_;\n\n    void check(const Vec& a) const {\n      \
    \  if (a.size() != std::size_t(n_)) throw std::invalid_argument(\"Torus: volume\"\
    );\n        for (U x : a) if (x >= p_) throw std::invalid_argument(\"Torus: residue\"\
    );\n    }\n\npublic:\n    Torus(U p, const std::vector<int>& dims) : p_(p) {\n\
    \        U g = generator(p);\n        for (int d : dims) {\n            if (d\
    \ <= 0 || (p-1) % d) throw std::invalid_argument(\"Torus: axis\");\n         \
    \   if (d > limit/n_) throw std::length_error(\"Torus: volume\");\n          \
    \  n_ *= d;\n        }\n        int s = 1;\n        for (int d : dims) if (d >\
    \ 1) {\n            axes_.emplace_back(d, s, powmod(g, (p-1)/d, p), p);\n    \
    \        s *= d;\n        }\n        scale_ = powmod(n_, p-2, p);\n    }\n\n \
    \   Vec forward(Vec a) const {\n        check(a);\n        for (const Axis& axis\
    \ : axes_) axis.run(a, p_, false);\n        return a;\n    }\n    Vec inverse(Vec\
    \ a) const {\n        check(a);\n        for (const Axis& axis : axes_) axis.run(a,\
    \ p_, true);\n        for (U& x : a) x = W(x)*scale_ % p_;\n        return a;\n\
    \    }\n    Vec multiply(Vec a, Vec b) const {\n        a = forward(std::move(a));\n\
    \        b = forward(std::move(b));\n        for (int i = 0; i < n_; ++i) a[i]\
    \ = W(a[i])*b[i] % p_;\n        return inverse(std::move(a));\n    }\n    Vec\
    \ power(Vec kernel, W k) const {\n        kernel = forward(std::move(kernel));\n\
    \        for (U& x : kernel) x = powmod(x, k, p_);\n        return inverse(std::move(kernel));\n\
    \    }\n    Solution solve(Vec kernel, Vec rhs) const {\n        kernel = forward(std::move(kernel));\n\
    \        rhs = forward(std::move(rhs));\n        int rank = 0, bad = -1;\n   \
    \     for (int i = 0; i < n_; ++i) {\n            if (kernel[i]) {\n         \
    \       ++rank;\n                rhs[i] = W(rhs[i])*powmod(kernel[i], p_-2, p_)\
    \ % p_;\n            } else if (rhs[i] && bad < 0) bad = i;\n        }\n     \
    \   if (bad >= 0) return {rank, bad, {}};\n        return {rank, -1, inverse(std::move(rhs))};\n\
    \    }\n};\n} // namespace eez::fast\n#line 2 \"tests/torus.cpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\nusing T=eez::fast::Torus;\nusing V=T::Vec;\n\
    using U=std::uint32_t;\nusing W=std::uint64_t;\n\nU power(U x,int k,U p){U r=1;while(k--)r=W(r)*x%p;return\
    \ r;}\nint pos(int a,int b,const std::vector<int>& dims,bool sub=false){\n   \
    \ int i=0,stride=1;\n    for(int d:dims){i+=stride*((a%d+(sub?d-b%d:b%d))%d);a/=d;b/=d;stride*=d;}\n\
    \    return i;\n}\nV convolution(const V&a,const V&b,const std::vector<int>& d,U\
    \ p){\n    V c(a.size());\n    for(int i=0;i<int(a.size());++i)for(int j=0;j<int(b.size());++j){\n\
    \        int k=pos(i,j,d);c[k]=(W(c[k])+W(a[i])*b[j])%p;\n    }\n    return c;\n\
    }\nV dft(const V&a,const std::vector<int>& dims,U p){\n    U g=1;\n    for(;;++g){\n\
    \        U x=g,k=1;\n        while(x!=1){x=W(x)*g%p;++k;}\n        if(k==p-1)break;\n\
    \    }\n    V y(a.size());\n    for(int i=0;i<int(a.size());++i)for(int j=0;j<int(a.size());++j){\n\
    \        U f=1;\n        int x=i,z=j;\n        for(int d:dims){\n            auto\
    \ root=power(g,(p-1)/d,p);\n            f=W(f)*power(root,x%d*(z%d)%d,p)%p;\n\
    \            x/=d;z/=d;\n        }\n        y[i]=(W(y[i])+W(a[j])*f)%p;\n    }\n\
    \    return y;\n}\nstd::pair<int,bool> linear(const V& k,const V& rhs,const std::vector<int>&\
    \ d,U p){\n    int n=int(k.size()),r=0;\n    std::vector<V>a(n,V(n+1));\n    for(int\
    \ i=0;i<n;++i){\n        for(int j=0;j<n;++j)a[i][j]=k[pos(i,j,d,true)];\n   \
    \     a[i][n]=rhs[i];\n    }\n    for(int j=0;j<n;++j){\n        int u=r;while(u<n&&!a[u][j])++u;\n\
    \        if(u==n)continue;\n        std::swap(a[u],a[r]);\n        U inv=power(a[r][j],p-2,p);\n\
    \        for(int i=r+1;i<n;++i){\n            U b=W(a[i][j])*inv%p;\n        \
    \    for(int t=j;t<=n;++t)a[i][t]=(W(a[i][t])+p-W(b)*a[r][t]%p)%p;\n        }\n\
    \        ++r;\n    }\n    for(int i=r;i<n;++i)if(a[i][n])return {r,false};\n \
    \   return {r,true};\n}\nint main(){\n    std::mt19937 gen(6448);\n    for(int\
    \ t=0;t<320;++t){\n        U p=t%3==0?31:t%3==1?17:2;\n        std::vector<int>d;\n\
    \        if(p==31)d={2,3,1,5};\n        if(p==17)d={2,4,2};\n        T plan(p,d);\n\
    \        int n=std::accumulate(d.begin(),d.end(),1,[](int a,int b){return a*b;});\n\
    \        V a(n),b(n);\n        for(int i=0;i<n;++i){a[i]=t%7==0?0:gen()%p;b[i]=gen()%p;}\n\
    \        auto h=plan.forward(a);\n        assert(h==dft(a,d,p)&&plan.inverse(h)==a);\n\
    \        auto c=convolution(a,b,d,p);assert(plan.multiply(a,b)==c);\n        V\
    \ z(n);z[0]=1;int k=t%5;\n        for(int i=0;i<k;++i)z=convolution(z,a,d,p);\n\
    \        assert(plan.power(a,k)==z);\n        for(const V& rhs:{b,c}){\n     \
    \       auto [rank,ok]=linear(a,rhs,d,p);\n            auto s=plan.solve(a,rhs);\n\
    \            assert(rank==s.rank&&ok==(s.obstruction<0));\n            if(ok)assert(convolution(a,s.values,d,p)==rhs);\n\
    \            else{\n                assert(s.values.empty());auto h0=plan.forward(rhs);\n\
    \                int j=0;while(h[j]||!h0[j])++j;\n                assert(s.obstruction==j);\n\
    \            }\n        }\n    }\n    for(auto [p,d]:std::vector<std::pair<U,std::vector<int>>>{\
    \ {998244353,{119,2}}, {754974721,{180,2}}, {998244353,{128,7}} }){\n        T\
    \ plan(p,d);V a(d[0]*d[1]),b=a;\n        for(std::size_t i=0;i<a.size();++i){a[i]=p-1-gen()%10000;b[i]=gen()%p;}\n\
    \        assert(plan.multiply(a,b)==convolution(a,b,d,p));\n        assert(plan.inverse(plan.forward(a))==a);\n\
    \        b.assign(a.size(),0);b[1]=1;\n        auto shift=plan.power(b,UINT64_MAX);\n\
    \        for(std::size_t j=0;j<shift.size();++j)assert(shift[j]==(j==UINT64_MAX%d.front()?1U:0U));\n\
    \    }\n    bool caught=false;\n    try{T x(21,{1});}catch(const std::invalid_argument&){caught=true;}\n\
    \    assert(caught);caught=false;\n    try{T x(998244353,{1<<21});}catch(const\
    \ std::length_error&){caught=true;}\n    assert(caught);caught=false;\n    try{T(5,{2}).forward({0,5});}catch(const\
    \ std::invalid_argument&){caught=true;}\n    assert(caught);\n}\n"
  code: "#include \"../fast/convolution/Torus.hpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#include <random>\nusing T=eez::fast::Torus;\nusing V=T::Vec;\nusing\
    \ U=std::uint32_t;\nusing W=std::uint64_t;\n\nU power(U x,int k,U p){U r=1;while(k--)r=W(r)*x%p;return\
    \ r;}\nint pos(int a,int b,const std::vector<int>& dims,bool sub=false){\n   \
    \ int i=0,stride=1;\n    for(int d:dims){i+=stride*((a%d+(sub?d-b%d:b%d))%d);a/=d;b/=d;stride*=d;}\n\
    \    return i;\n}\nV convolution(const V&a,const V&b,const std::vector<int>& d,U\
    \ p){\n    V c(a.size());\n    for(int i=0;i<int(a.size());++i)for(int j=0;j<int(b.size());++j){\n\
    \        int k=pos(i,j,d);c[k]=(W(c[k])+W(a[i])*b[j])%p;\n    }\n    return c;\n\
    }\nV dft(const V&a,const std::vector<int>& dims,U p){\n    U g=1;\n    for(;;++g){\n\
    \        U x=g,k=1;\n        while(x!=1){x=W(x)*g%p;++k;}\n        if(k==p-1)break;\n\
    \    }\n    V y(a.size());\n    for(int i=0;i<int(a.size());++i)for(int j=0;j<int(a.size());++j){\n\
    \        U f=1;\n        int x=i,z=j;\n        for(int d:dims){\n            auto\
    \ root=power(g,(p-1)/d,p);\n            f=W(f)*power(root,x%d*(z%d)%d,p)%p;\n\
    \            x/=d;z/=d;\n        }\n        y[i]=(W(y[i])+W(a[j])*f)%p;\n    }\n\
    \    return y;\n}\nstd::pair<int,bool> linear(const V& k,const V& rhs,const std::vector<int>&\
    \ d,U p){\n    int n=int(k.size()),r=0;\n    std::vector<V>a(n,V(n+1));\n    for(int\
    \ i=0;i<n;++i){\n        for(int j=0;j<n;++j)a[i][j]=k[pos(i,j,d,true)];\n   \
    \     a[i][n]=rhs[i];\n    }\n    for(int j=0;j<n;++j){\n        int u=r;while(u<n&&!a[u][j])++u;\n\
    \        if(u==n)continue;\n        std::swap(a[u],a[r]);\n        U inv=power(a[r][j],p-2,p);\n\
    \        for(int i=r+1;i<n;++i){\n            U b=W(a[i][j])*inv%p;\n        \
    \    for(int t=j;t<=n;++t)a[i][t]=(W(a[i][t])+p-W(b)*a[r][t]%p)%p;\n        }\n\
    \        ++r;\n    }\n    for(int i=r;i<n;++i)if(a[i][n])return {r,false};\n \
    \   return {r,true};\n}\nint main(){\n    std::mt19937 gen(6448);\n    for(int\
    \ t=0;t<320;++t){\n        U p=t%3==0?31:t%3==1?17:2;\n        std::vector<int>d;\n\
    \        if(p==31)d={2,3,1,5};\n        if(p==17)d={2,4,2};\n        T plan(p,d);\n\
    \        int n=std::accumulate(d.begin(),d.end(),1,[](int a,int b){return a*b;});\n\
    \        V a(n),b(n);\n        for(int i=0;i<n;++i){a[i]=t%7==0?0:gen()%p;b[i]=gen()%p;}\n\
    \        auto h=plan.forward(a);\n        assert(h==dft(a,d,p)&&plan.inverse(h)==a);\n\
    \        auto c=convolution(a,b,d,p);assert(plan.multiply(a,b)==c);\n        V\
    \ z(n);z[0]=1;int k=t%5;\n        for(int i=0;i<k;++i)z=convolution(z,a,d,p);\n\
    \        assert(plan.power(a,k)==z);\n        for(const V& rhs:{b,c}){\n     \
    \       auto [rank,ok]=linear(a,rhs,d,p);\n            auto s=plan.solve(a,rhs);\n\
    \            assert(rank==s.rank&&ok==(s.obstruction<0));\n            if(ok)assert(convolution(a,s.values,d,p)==rhs);\n\
    \            else{\n                assert(s.values.empty());auto h0=plan.forward(rhs);\n\
    \                int j=0;while(h[j]||!h0[j])++j;\n                assert(s.obstruction==j);\n\
    \            }\n        }\n    }\n    for(auto [p,d]:std::vector<std::pair<U,std::vector<int>>>{\
    \ {998244353,{119,2}}, {754974721,{180,2}}, {998244353,{128,7}} }){\n        T\
    \ plan(p,d);V a(d[0]*d[1]),b=a;\n        for(std::size_t i=0;i<a.size();++i){a[i]=p-1-gen()%10000;b[i]=gen()%p;}\n\
    \        assert(plan.multiply(a,b)==convolution(a,b,d,p));\n        assert(plan.inverse(plan.forward(a))==a);\n\
    \        b.assign(a.size(),0);b[1]=1;\n        auto shift=plan.power(b,UINT64_MAX);\n\
    \        for(std::size_t j=0;j<shift.size();++j)assert(shift[j]==(j==UINT64_MAX%d.front()?1U:0U));\n\
    \    }\n    bool caught=false;\n    try{T x(21,{1});}catch(const std::invalid_argument&){caught=true;}\n\
    \    assert(caught);caught=false;\n    try{T x(998244353,{1<<21});}catch(const\
    \ std::length_error&){caught=true;}\n    assert(caught);caught=false;\n    try{T(5,{2}).forward({0,5});}catch(const\
    \ std::invalid_argument&){caught=true;}\n    assert(caught);\n}\n"
  dependsOn:
  - fast/convolution/Torus.hpp
  isVerificationFile: false
  path: tests/torus.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/torus.cpp
layout: document
redirect_from:
- /library/tests/torus.cpp
- /library/tests/torus.cpp.html
title: tests/torus.cpp
---
