---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/MultiMinPlus.hpp
    title: "\u591A\u6570\u306E\u77ED\u3044\u5217\u306E min-plus \u7573\u307F\u8FBC\
      \u307F\uFF08\u5168\u4FC2\u6570\u30FB\u591A\u80A2\u9078\u629E\u30CA\u30C3\u30D7\
      \u30B5\u30C3\u30AF\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/convolution/MultiMinPlus.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/MultiMinPlus.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <random>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\ninline constexpr\
    \ long long multi_min_plus_inf = std::numeric_limits<long long>::max();\nenum\
    \ class MultiMinPlusMode { Auto, Naive, Deterministic, Randomized };\n\nnamespace\
    \ multi_min_plus_detail {\nusing Cost = long long;\nusing Vec = std::vector<Cost>;\n\
    using Wide = __int128_t;\nusing Tag = __uint128_t;\nusing Mode = MultiMinPlusMode;\n\
    constexpr Cost inf = multi_min_plus_inf;\n\nstruct Node {\n    Vec a;\n    std::vector<Tag>\
    \ tie;\n    int width;\n};\n\n// An arbitrary sequence times a convex sequence\
    \ supported on 0,d,2d,...\n// Within each residue the leftmost minimizing source\
    \ is nondecreasing.\ninline Vec add_convex(const Vec& a, const Vec& kernel, int\
    \ d) {\n    const int n = int(a.size()), m = int(kernel.size());\n    Vec out(n\
    \ + d * (m - 1), inf);\n    std::vector<int> cols;\n    for (int r = 0; r < std::min(n,\
    \ d); ++r) {\n        cols.clear();\n        for (int i = 0; i <= (n - 1 - r)\
    \ / d; ++i)\n            if (a[r + i * d] != inf) cols.push_back(i);\n       \
    \ if (cols.empty()) continue;\n        if (cols.size() == 1) {\n            int\
    \ x = r + cols[0]*d;\n            for (int j = 0; j < m; ++j) out[x+j*d] = a[x]\
    \ + kernel[j];\n            continue;\n        }\n        auto solve = [&](auto&&\
    \ self, int lo, int hi, int l, int h) -> void {\n            if (lo >= hi || l\
    \ >= h) return;\n            int t = lo + (hi - lo) / 2;\n            int p =\
    \ l;\n            while (p < h && cols[p] <= t - m) ++p;\n            int best\
    \ = p;\n            Cost val = inf;\n            for (; p < h && cols[p] <= t;\
    \ ++p) {\n                int x = cols[p];\n                Cost v = a[r + x *\
    \ d] + kernel[t - x];\n                if (v < val) val = v, best = p;\n     \
    \       }\n            out[r + t * d] = val;\n            // Empty row: split\
    \ at the gap, without inventing an argmin.\n            self(self, lo, t, l, best\
    \ + int(val != inf));\n            self(self, t + 1, hi, best, h);\n        };\n\
    \        solve(solve, cols.front(), cols.back() + m, 0, int(cols.size()));\n \
    \   }\n    return out;\n}\n\n// Return the stride only when the finite support\
    \ is a complete progression\n// AND its successive marginal costs are nondecreasing.\n\
    inline int convex_stride(const Vec& a) {\n    int prev = 0, d = 0;\n    Wide last\
    \ = 0;\n    for (int j = 1; j < int(a.size()); ++j) if (a[j] != inf) {\n     \
    \   Wide delta = Wide(a[j]) - a[prev];\n        if (d && (j - prev != d || delta\
    \ < last)) return 0;\n        d = j - prev;\n        prev = j;\n        last =\
    \ delta;\n    }\n    return d;\n}\n\nstruct Group {\n    Cost base = 0;\n    std::vector<Wide>\
    \ slopes;\n    void insert(const Vec& a, int d) {\n        base += a[0];\n   \
    \     for (int j = d; j < int(a.size()); j += d)\n            slopes.push_back(Wide(a[j])\
    \ - a[j - d]);\n    }\n    Vec kernel() {\n        std::sort(slopes.begin(), slopes.end());\n\
    \        Vec k(slopes.size() + 1);\n        k[0] = base;\n        for (int j =\
    \ 0; j < int(slopes.size()); ++j)\n            k[j + 1] = Cost(Wide(k[j]) + slopes[j]);\n\
    \        return k;\n    }\n};\n\nconstexpr int block = 32;\n// Minimum of every\
    \ full block, including unaligned starts in the reversed RHS.\ninline Vec sliding_min(const\
    \ Vec& a) {\n    int n = int(a.size());\n    Vec f(n), out(n - block + 1);\n \
    \   for (int i = 0; i < n; ++i)\n        f[i] = i % block ? std::min(f[i-1], a[i])\
    \ : a[i];\n    Cost suf = inf;\n    for (int i = n - 1; i >= 0; --i) {\n     \
    \   if (i % block == block - 1) suf = inf;\n        suf = std::min(suf, a[i]);\n\
    \        if (i <= n - block) out[i] = std::min(suf, f[i + block - 1]);\n    }\n\
    \    return out;\n}\n\ntemplate<bool Random>\nNode merge(Node a, Node b, int radius)\
    \ {\n    // Use the sparser operand for indexed traversal.\n    auto count = [](const\
    \ Vec& v) { return int(v.size() - std::count(v.begin(), v.end(), inf)); };\n \
    \   int na = count(a.a), nb = count(b.a);\n    if (na > nb) std::swap(a, b), std::swap(na,\
    \ nb);\n    int n = int(a.a.size()), m = int(b.a.size()), len = n + m - 1;\n \
    \   Node c{Vec(len, inf), {}, std::max(a.width, b.width)};\n    if constexpr (Random)\
    \ c.tie.resize(len);\n    auto relax = [&](int k, int i, int j, Cost value, Cost&\
    \ best, int& pos) {\n        if constexpr (Random) {\n            if (value >\
    \ best) return;\n            Tag tag = a.tie[i] + b.tie[j];\n            if (value\
    \ == best && tag >= c.tie[k]) return;\n            c.tie[k] = tag;\n        }\
    \ else if (value >= best) return;\n        best = value;\n        pos = i;\n \
    \   };\n\n    // No window needed: use a cache-friendly outer product for small\
    \ nodes,\n    // or a Cartesian product of the actual finite supports.\n    if\
    \ (radius >= n - 1 && (n < 192 || m < 192 ||\n                             4LL\
    \ * na * nb <= 1LL * n * m)) {\n        std::vector<int> js;\n        if (nb !=\
    \ m) for (int j = 0; j < m; ++j) if (b.a[j] != inf) js.push_back(j);\n       \
    \ for (int i = 0; i < n; ++i) if (a.a[i] != inf) {\n            int dummy = 0;\n\
    \            if (js.empty()) {\n                for (int j = 0; j < m; ++j)\n\
    \                    relax(i+j, i, j, a.a[i]+b.a[j], c.a[i+j], dummy);\n     \
    \       } else {\n                for (int j : js) relax(i+j, i, j, a.a[i]+b.a[j],\
    \ c.a[i+j], dummy);\n            }\n        }\n        return c;\n    }\n    const\
    \ bool dense = na == n && nb == m;\n    std::vector<int> ids;\n    if (2LL * na\
    \ < n) for (int i = 0; i < n; ++i) if (a.a[i] != inf) ids.push_back(i);\n    std::reverse(b.a.begin(),\
    \ b.a.end());\n    const bool prune = ids.empty() && std::min({n, m, radius})\
    \ >= 96;\n    Vec left_min, right_min;\n    if (prune) {\n        for (int i =\
    \ 0; i <= n - block; i += block)\n            left_min.push_back(*std::min_element(a.a.begin()+i,\
    \ a.a.begin()+i+block));\n        right_min = sliding_min(b.a);\n    }\n    int\
    \ prev = 0;\n    for (int k = 0; k < len; ++k) {\n        int off = m - 1 - k;\n\
    \        int lo = std::max({0, -off, prev - radius});\n        int hi = std::min({n-1,\
    \ k, prev + std::min(radius, n-1-prev)});\n        if (lo > hi) continue;\n  \
    \      int pos = prev;\n        Cost best = inf;\n        auto visit = [&](int\
    \ i) {\n            Cost x = a.a[i], y = b.a[off+i];\n            if (dense ||\
    \ (x != inf && y != inf))\n                relax(k, i, k-i, x+y, best, pos);\n\
    \        };\n        if (!ids.empty()) {\n            auto it = std::lower_bound(ids.begin(),\
    \ ids.end(), lo);\n            for (; it != ids.end() && *it <= hi; ++it) visit(*it);\n\
    \        } else {\n            int i = lo;\n            if (prune && hi-lo >=\
    \ 2*block) {\n                // These guesses only seed an upper bound. Never\
    \ discard a\n                // possible improvement based on distance to a guess\
    \ alone.\n                int seed = std::clamp(prev, lo, hi);\n             \
    \   visit(seed);\n                if (seed < hi) visit(seed+1);\n            \
    \    while (i % block) visit(i++);\n                for (; i <= hi - block + 1;\
    \ i += block) {\n                    Cost x = left_min[i/block], y = right_min[off+i];\n\
    \                    if (x == inf || y == inf) continue;\n                   \
    \ if (Random ? x+y > best : x+y >= best) continue;\n                    for (int\
    \ j = i; j < i + block; ++j) visit(j);\n                }\n            }\n   \
    \         for (; i <= hi; ++i) visit(i);\n        }\n        c.a[k] = best;\n\
    \        if (best != inf) prev = pos; // Keep the last reachable split over holes.\n\
    \    }\n    return c;\n}\n\ntemplate<bool Random>\nNode product(std::vector<Node>&\
    \ nodes, int l, int r, double log_budget) {\n    if (r-l == 1) return std::move(nodes[l]);\n\
    \    int mid = l+(r-l)/2;\n    Node a = product<Random>(nodes, l, mid, log_budget);\n\
    \    Node b = product<Random>(nodes, mid, r, log_budget);\n    int w = std::max(a.width,\
    \ b.width);\n    // Zhou, Lemma 4.3: <=2w changes, each in [-w,w], total in [1,w].\n\
    \    // If >w are positive then at most w-1 are negative, so the positive\n  \
    \  // mass is still <= (w-1)w+w. Either child's shift is bounded by w^2.\n   \
    \ int radius = int(std::min<long long>(1LL*w*w, std::max(a.a.size(), b.a.size())));\n\
    \    if constexpr (Random) {\n        // At most min(r-l,2w) nonzero adjustments\
    \ in [-w,w]. Condition\n        // on their count in each half, then sample the\
    \ smaller count.\n        double changes = std::min<long long>(r-l, 2LL*w);\n\
    \        double u = w * (1.0 + std::sqrt(changes * log_budget));\n        if (u\
    \ < radius) radius = int(std::ceil(u));\n    }\n    return merge<Random>(std::move(a),\
    \ std::move(b), radius);\n}\n\ninline Vec naive(const std::vector<Vec>& f) {\n\
    \    Vec a{0};\n    for (const auto& b : f) {\n        Vec c(a.size()+b.size()-1,\
    \ inf);\n        for (int i = 0; i < int(a.size()); ++i) if (a[i] != inf)\n  \
    \          for (int j = 0; j < int(b.size()); ++j) if (b[j] != inf)\n        \
    \        c[i+j] = std::min(c[i+j], a[i]+b[j]);\n        a.swap(c);\n    }\n  \
    \  return a;\n}\n} // namespace multi_min_plus_detail\n\n// All coefficients of\
    \ the min-plus product. Auto is exact.\n// Randomized is opt-in Monte Carlo; pass\
    \ an independent seed for a new run.\ninline std::vector<long long> multi_min_plus(\n\
    \        const std::vector<std::vector<long long>>& f,\n        MultiMinPlusMode\
    \ mode = MultiMinPlusMode::Auto,\n        std::uint64_t seed = 0x9e3779b97f4a7c15ULL)\
    \ {\n    using namespace multi_min_plus_detail;\n    constexpr int limit = std::numeric_limits<int>::max()\
    \ - 1;\n    if (f.size() > std::size_t(limit)) throw std::length_error(\"too many\
    \ factors\");\n    int len = 1, shift = 0, stride = 0;\n    Wide bound = 0;\n\
    \    bool zero = false;\n    for (const auto& a : f) {\n        if (a.empty())\
    \ return {};\n        if (a.size()-1 > std::size_t(limit-len)) throw std::length_error(\"\
    product too long\");\n        len += int(a.size())-1;\n        int first = -1;\n\
    \        Wide mx = 0;\n        for (int i = 0; i < int(a.size()); ++i) if (a[i]\
    \ != inf) {\n            if (first == -1) first = i;\n            if (stride !=\
    \ 1) stride = std::gcd(stride, i-first);\n            mx = std::max(mx, std::max(Wide(a[i]),\
    \ -Wide(a[i])));\n        }\n        if (first == -1) zero = true;\n        else\
    \ shift += first;\n        bound += mx;\n    }\n    if (zero) return Vec(len,\
    \ inf);\n    if (bound >= inf) throw std::overflow_error(\"sum of per-factor absolute\
    \ bounds too large\");\n    if (mode == Mode::Naive || (mode == Mode::Auto &&\
    \ len <= 640 && f.size() <= 64))\n        return naive(f);\n    stride = std::max(1,\
    \ stride);\n    Cost bias = 0;\n    std::map<int, Group> groups;\n    std::vector<Node>\
    \ nodes;\n    for (const auto& a : f) {\n        int l = 0, r = int(a.size())-1;\n\
    \        while (a[l] == inf) ++l;\n        while (a[r] == inf) --r;\n        if\
    \ (l == r) { bias += a[l]; continue; }\n        int w = (r-l)/stride;\n      \
    \  Vec v(w+1);\n        for (int j = 0; j <= w; ++j) v[j] = a[l+j*stride];\n \
    \       int d = mode == Mode::Deterministic ? 0 : convex_stride(v);\n        if\
    \ (d) groups[d].insert(v, d);\n        else nodes.push_back({std::move(v), {},\
    \ w});\n    }\n\n    Vec ans{bias};\n    if (!nodes.empty()) {\n        int n\
    \ = int(nodes.size());\n        if (mode == Mode::Randomized) {\n            std::mt19937_64\
    \ rng(seed);\n            for (auto& a : nodes) {\n                a.tie.resize(a.a.size());\n\
    \                for (auto& x : a.tie) x = rng();\n            }\n           \
    \ std::shuffle(nodes.begin(), nodes.end(), rng);\n            double budget =\
    \ std::log(4e10 * len * double(n));\n            ans = product<true>(nodes, 0,\
    \ n, budget).a;\n        } else {\n            ans = product<false>(nodes, 0,\
    \ n, 0).a;\n        }\n        if (bias) for (auto& x : ans) if (x != inf) x +=\
    \ bias;\n    }\n\n    for (auto& item : groups) ans = add_convex(ans, item.second.kernel(),\
    \ item.first);\n    if (int(ans.size()) == len) return ans;\n    Vec out(len,\
    \ inf);\n    for (int j = 0; j < int(ans.size()); ++j) out[shift+j*stride] = ans[j];\n\
    \    return out;\n}\n\n} // namespace eez::fast\n#line 2 \"tests/multi_min_plus.cpp\"\
    \n#include <cassert>\n#include <iostream>\n\nusing namespace eez::fast;\nusing\
    \ V = std::vector<long long>;\nusing F = std::vector<V>;\nusing M = MultiMinPlusMode;\n\
    constexpr auto X = multi_min_plus_inf;\n\nstatic V reference(const F& f) {\n \
    \   V a{0};\n    for (const auto& b : f) {\n        if (b.empty()) return {};\n\
    \        V next(a.size()+b.size()-1, X);\n        for (int k = 0; k < int(next.size());\
    \ ++k)\n            for (int j = 0; j <= k && j < int(b.size()); ++j)\n      \
    \          if (k-j < int(a.size()) && a[k-j] != X && b[j] != X)\n            \
    \        next[k] = std::min(next[k], a[k-j]+b[j]);\n        a.swap(next);\n  \
    \  }\n    return a;\n}\nstatic int checked;\nstatic void check(const F& f) {\n\
    \    V want = reference(f);\n    for (auto m : {M::Naive, M::Auto, M::Deterministic,\
    \ M::Randomized}) {\n        auto got = multi_min_plus(f,m,checked+100);\n   \
    \     if (got != want) {\n            std::cerr << \"mismatch case \" << checked\
    \ << \" mode \" << int(m) << \"\\n\";\n            for (int i = 0; i < int(std::min(got.size(),want.size()));\
    \ ++i)\n                if (got[i]!=want[i]) { std::cerr << i << ' ' << got[i]\
    \ << ' ' << want[i] << \"\\n\"; break; }\n            std::abort();\n        }\n\
    \    }\n    ++checked;\n}\n\nint main() {\n    check({}); check({{}}); check({{X},\
    \ {}, {1}}); check({{1,2},{X,X}});\n    check({{X,-1,X,4,X},{X,X,2,X,1},{X,5,X}});\n\
    \    check({{X-1,-X+1},{0}}); check({{X,7,X},{-8},{12}});\n    check({{0,9,1},{X,0,X,-1,X,2},{2,1,1,4},{0,X,X,1}});\n\
    \    for (auto f : {F{{X-2},{2}},F{{std::numeric_limits<long long>::min()}}})\
    \ {\n        bool bad = false;\n        try { (void)multi_min_plus(f); } catch\
    \ (const std::overflow_error&) { bad = true; }\n        assert(bad);\n    }\n\
    \    for (int mask=0; mask<19683; ++mask) {\n        int t=mask;\n        F f(3,V(3));\n\
    \        for (auto& a:f) for (auto& x:a) {\n            x = t%3 == 0 ? X : t%3-2;\n\
    \            t/=3;\n        }\n        check(f);\n    }\n    std::mt19937 rng(39645);\n\
    \    for (int n=32; n<=180; ++n) {\n        V a(n);\n        for (auto& x:a) x\
    \ = rng()%3 ? int(rng()%20)-10 : X;\n        auto got = multi_min_plus_detail::sliding_min(a);\n\
    \        for (int i=0; i<=n-32; ++i)\n            assert(got[i]==*std::min_element(a.begin()+i,a.begin()+i+32));\n\
    \    }\n    rng.seed(39645);\n    for (int z=0; z<4000; ++z) {\n        F f(1+rng()%15);\n\
    \        for (auto& a : f) {\n            int n = 1+rng()%19;\n            a.resize(n,X);\n\
    \            if (rng()%3 == 0) {\n                int d = 1+rng()%5, step = -6,\
    \ val = int(rng()%10);\n                for (int i=rng()%n; i<n; i+=d) {\n   \
    \                 a[i]=val; step+=int(rng()%5); val+=step;\n                }\n\
    \            } else {\n                for (auto& x:a) if (rng()%4) x=int(rng()%23)-11;\n\
    \                a[rng()%n]=int(rng()%11)-5;\n            }\n        }\n     \
    \   check(f);\n    }\n    for (int z=0; z<70; ++z) {\n        F f(74,V(13,X));\n\
    \        for (int i=0; i<74; ++i) {\n            int d=1+int(rng()%6), step=-6,\
    \ v=int(rng()%10);\n            for (int j=0; j<13; j+=d) {\n                f[i][j]=v;\
    \ step+=int(rng()%5); v+=step;\n            }\n            if (i<9) f[i][3]=int(rng()%20)-10;\n\
    \        }\n        check(f);\n    }\n    for (int b : {5,9,17,31,45}) {\n   \
    \     F f(2*b-4,V(b+1));\n        for (int i=0; i<int(f.size()); ++i) {\n    \
    \        f[i][0]=0;\n            for (int j=1; j<=b; ++j)\n                f[i][j]=j==(i<b-3\
    \ ? b : b-2) ? i+1 : b*b*b;\n        }\n        check(f);\n        for (auto&\
    \ a:f) for (auto& x:a) if (x==b*b*b) x=X;\n        check(f);\n    }\n    for (int\
    \ z=0; z<12; ++z) {\n        F f(100+z,V(9));\n        for (auto& a:f) {\n   \
    \         for (auto& x:a) x=rng()%4 ? int(rng()%31)-15 : X;\n            a[0]=0;\
    \ a[8]=1;\n        }\n        check(f);\n    }\n    // Many ties and holes.\n\
    \    for (int z=0; z<2; ++z) {\n        F f(240,V(33));\n        for (auto& a:f)\
    \ {\n            for (auto& x:a) x=z && rng()%3 ? X : int(rng()%11)-5;\n     \
    \       a[0]=0; a[32]=1; a[7]=4;\n        }\n        check(f);\n    }\n    //\
    \ B=96, 384 factors: the randomized radius is strictly below B^2.\n    // With\
    \ costs [0,1,...,1,0], each nonmultiple only needs one interior term.\n    {\n\
    \        F f(384,V(97,1));\n        for (auto& a:f) a.front()=a.back()=0;\n  \
    \      auto got=multi_min_plus(f,M::Randomized,731);\n        assert(got.size()==384*96+1);\n\
    \        for (int i=0; i<int(got.size()); ++i) assert(got[i]==int(i%96!=0));\n\
    \    }\n    // Explicit sparse traversal with a moving window and unreachable\
    \ outputs.\n    F sparse(130,V(7,X));\n    for (auto& a:sparse) a[0]=0, a[6]=int(rng()%31);\n\
    \    sparse[0][1]=2;\n    check(sparse);\n    std::cout << checked << \" inputs\
    \ passed in all four modes\\n\";\n}\n"
  code: "#include \"../fast/convolution/MultiMinPlus.hpp\"\n#include <cassert>\n#include\
    \ <iostream>\n\nusing namespace eez::fast;\nusing V = std::vector<long long>;\n\
    using F = std::vector<V>;\nusing M = MultiMinPlusMode;\nconstexpr auto X = multi_min_plus_inf;\n\
    \nstatic V reference(const F& f) {\n    V a{0};\n    for (const auto& b : f) {\n\
    \        if (b.empty()) return {};\n        V next(a.size()+b.size()-1, X);\n\
    \        for (int k = 0; k < int(next.size()); ++k)\n            for (int j =\
    \ 0; j <= k && j < int(b.size()); ++j)\n                if (k-j < int(a.size())\
    \ && a[k-j] != X && b[j] != X)\n                    next[k] = std::min(next[k],\
    \ a[k-j]+b[j]);\n        a.swap(next);\n    }\n    return a;\n}\nstatic int checked;\n\
    static void check(const F& f) {\n    V want = reference(f);\n    for (auto m :\
    \ {M::Naive, M::Auto, M::Deterministic, M::Randomized}) {\n        auto got =\
    \ multi_min_plus(f,m,checked+100);\n        if (got != want) {\n            std::cerr\
    \ << \"mismatch case \" << checked << \" mode \" << int(m) << \"\\n\";\n     \
    \       for (int i = 0; i < int(std::min(got.size(),want.size())); ++i)\n    \
    \            if (got[i]!=want[i]) { std::cerr << i << ' ' << got[i] << ' ' <<\
    \ want[i] << \"\\n\"; break; }\n            std::abort();\n        }\n    }\n\
    \    ++checked;\n}\n\nint main() {\n    check({}); check({{}}); check({{X}, {},\
    \ {1}}); check({{1,2},{X,X}});\n    check({{X,-1,X,4,X},{X,X,2,X,1},{X,5,X}});\n\
    \    check({{X-1,-X+1},{0}}); check({{X,7,X},{-8},{12}});\n    check({{0,9,1},{X,0,X,-1,X,2},{2,1,1,4},{0,X,X,1}});\n\
    \    for (auto f : {F{{X-2},{2}},F{{std::numeric_limits<long long>::min()}}})\
    \ {\n        bool bad = false;\n        try { (void)multi_min_plus(f); } catch\
    \ (const std::overflow_error&) { bad = true; }\n        assert(bad);\n    }\n\
    \    for (int mask=0; mask<19683; ++mask) {\n        int t=mask;\n        F f(3,V(3));\n\
    \        for (auto& a:f) for (auto& x:a) {\n            x = t%3 == 0 ? X : t%3-2;\n\
    \            t/=3;\n        }\n        check(f);\n    }\n    std::mt19937 rng(39645);\n\
    \    for (int n=32; n<=180; ++n) {\n        V a(n);\n        for (auto& x:a) x\
    \ = rng()%3 ? int(rng()%20)-10 : X;\n        auto got = multi_min_plus_detail::sliding_min(a);\n\
    \        for (int i=0; i<=n-32; ++i)\n            assert(got[i]==*std::min_element(a.begin()+i,a.begin()+i+32));\n\
    \    }\n    rng.seed(39645);\n    for (int z=0; z<4000; ++z) {\n        F f(1+rng()%15);\n\
    \        for (auto& a : f) {\n            int n = 1+rng()%19;\n            a.resize(n,X);\n\
    \            if (rng()%3 == 0) {\n                int d = 1+rng()%5, step = -6,\
    \ val = int(rng()%10);\n                for (int i=rng()%n; i<n; i+=d) {\n   \
    \                 a[i]=val; step+=int(rng()%5); val+=step;\n                }\n\
    \            } else {\n                for (auto& x:a) if (rng()%4) x=int(rng()%23)-11;\n\
    \                a[rng()%n]=int(rng()%11)-5;\n            }\n        }\n     \
    \   check(f);\n    }\n    for (int z=0; z<70; ++z) {\n        F f(74,V(13,X));\n\
    \        for (int i=0; i<74; ++i) {\n            int d=1+int(rng()%6), step=-6,\
    \ v=int(rng()%10);\n            for (int j=0; j<13; j+=d) {\n                f[i][j]=v;\
    \ step+=int(rng()%5); v+=step;\n            }\n            if (i<9) f[i][3]=int(rng()%20)-10;\n\
    \        }\n        check(f);\n    }\n    for (int b : {5,9,17,31,45}) {\n   \
    \     F f(2*b-4,V(b+1));\n        for (int i=0; i<int(f.size()); ++i) {\n    \
    \        f[i][0]=0;\n            for (int j=1; j<=b; ++j)\n                f[i][j]=j==(i<b-3\
    \ ? b : b-2) ? i+1 : b*b*b;\n        }\n        check(f);\n        for (auto&\
    \ a:f) for (auto& x:a) if (x==b*b*b) x=X;\n        check(f);\n    }\n    for (int\
    \ z=0; z<12; ++z) {\n        F f(100+z,V(9));\n        for (auto& a:f) {\n   \
    \         for (auto& x:a) x=rng()%4 ? int(rng()%31)-15 : X;\n            a[0]=0;\
    \ a[8]=1;\n        }\n        check(f);\n    }\n    // Many ties and holes.\n\
    \    for (int z=0; z<2; ++z) {\n        F f(240,V(33));\n        for (auto& a:f)\
    \ {\n            for (auto& x:a) x=z && rng()%3 ? X : int(rng()%11)-5;\n     \
    \       a[0]=0; a[32]=1; a[7]=4;\n        }\n        check(f);\n    }\n    //\
    \ B=96, 384 factors: the randomized radius is strictly below B^2.\n    // With\
    \ costs [0,1,...,1,0], each nonmultiple only needs one interior term.\n    {\n\
    \        F f(384,V(97,1));\n        for (auto& a:f) a.front()=a.back()=0;\n  \
    \      auto got=multi_min_plus(f,M::Randomized,731);\n        assert(got.size()==384*96+1);\n\
    \        for (int i=0; i<int(got.size()); ++i) assert(got[i]==int(i%96!=0));\n\
    \    }\n    // Explicit sparse traversal with a moving window and unreachable\
    \ outputs.\n    F sparse(130,V(7,X));\n    for (auto& a:sparse) a[0]=0, a[6]=int(rng()%31);\n\
    \    sparse[0][1]=2;\n    check(sparse);\n    std::cout << checked << \" inputs\
    \ passed in all four modes\\n\";\n}\n"
  dependsOn:
  - fast/convolution/MultiMinPlus.hpp
  isVerificationFile: false
  path: tests/multi_min_plus.cpp
  requiredBy: []
  timestamp: '2026-12-22 11:34:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multi_min_plus.cpp
layout: document
redirect_from:
- /library/tests/multi_min_plus.cpp
- /library/tests/multi_min_plus.cpp.html
title: tests/multi_min_plus.cpp
---
