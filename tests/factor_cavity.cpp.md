---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/FactorCavity.hpp
    title: "\u56E0\u5B50\u30B0\u30E9\u30D5\u306E\u5909\u6570\u6D88\u53BB\u30FB\u5468\
      \u8FBA\u5024\u30FB\u4E00\u56E0\u5B50\u7F6E\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/FactorCavity.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <vector>\n\nnamespace eez::fast::factor {\ntemplate<class\
    \ T>\nstruct Factor {\n    std::vector<int> scope;\n    std::vector<T> values;\
    \ // row-major in the supplied order, last axis fastest\n};\n\ntemplate<class\
    \ T>\nstruct Evaluation {\n    T total;\n    std::vector<std::vector<T>> marginal;\
    \ // [variable][value], unnormalized\n    std::vector<std::vector<T>> context;\
    \  // [factor][cell], excluding that factor\n};\n\n// Bucket elimination and its\
    \ division-free reverse pass. Both operations\n// of the semiring must be commutative.\
    \ Order is earliest variable first.\ntemplate<class Semiring>\nEvaluation<typename\
    \ Semiring::value_type> evaluate(\n    const std::vector<int>& arity,\n    const\
    \ std::vector<Factor<typename Semiring::value_type>>& factors,\n    const std::vector<int>&\
    \ order, Semiring ops, std::size_t cell_limit = 1u << 24) {\n    using T = typename\
    \ Semiring::value_type;\n    using Row = std::vector<T>;\n    using Size = std::size_t;\n\
    \    static_assert(!std::is_same_v<T,bool>, \"use an integer or wrapper for Boolean\
    \ values\");\n    const Size max = std::numeric_limits<int>::max();\n    if (arity.size()\
    \ >= max || factors.size() >= max-arity.size())\n        throw std::length_error(\"\
    too many variables or factors\");\n    int n = int(arity.size()), m = int(factors.size());\n\
    \    if (order.size() != arity.size()) throw std::invalid_argument(\"invalid order\"\
    );\n    auto charge = [cell_limit](Size& used,Size count) {\n        if (count\
    \ > cell_limit-used) throw std::length_error(\"cell limit exceeded\");\n     \
    \   used += count;\n    };\n\n    Size unary = 0, input = 0, messages = 0, axes\
    \ = 0;\n    std::vector<int> rank(n,-1), seen(n,-1);\n    for (int i = 0; i <\
    \ n; ++i) {\n        int v = order[i];\n        if (v < 0 || v >= n || rank[v]\
    \ != -1) throw std::invalid_argument(\"invalid order\");\n        rank[v] = i;\n\
    \        if (arity[v] <= 0) throw std::invalid_argument(\"invalid arity\");\n\
    \        charge(unary,arity[v]);\n    }\n    std::vector<std::vector<int>> buckets(n+1);\n\
    \    for (int i = 0; i < m; ++i) {\n        int first = n;\n        Size cells\
    \ = 1;\n        for (int v : factors[i].scope) {\n            if (v < 0 || v >=\
    \ n) throw std::out_of_range(\"invalid factor variable\");\n            if (seen[v]\
    \ == i) throw std::invalid_argument(\"duplicate factor variable\");\n        \
    \    seen[v] = i;\n            first = std::min(first,rank[v]);\n            if\
    \ (cells > cell_limit/arity[v]) throw std::length_error(\"factor too large\");\n\
    \            cells *= arity[v];\n        }\n        if (cells != factors[i].values.size())\
    \ throw std::invalid_argument(\"invalid table size\");\n        charge(input,cells);\n\
    \        buckets[first].push_back(i);\n    }\n\n    const T zero = ops.zero(),\
    \ one = ops.one();\n    Evaluation<T> out{zero,std::vector<Row>(n),std::vector<Row>(m)};\n\
    \    std::vector<Factor<T>> msg(n+1);\n    std::vector<Row> outside(n+1);\n  \
    \  auto table = [&](int f)->const Factor<T>& { return f < m ? factors[f] : msg[f-m];\
    \ };\n    auto adjoint = [&](int f)->Row& { return f < m ? out.context[f] : outside[f-m];\
    \ };\n    std::fill(seen.begin(),seen.end(),-1);\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int v = order[i];\n        seen[v] = i;\n        int next =\
    \ n;\n        Size area = 1;\n        for (int f : buckets[i]) for (int x : table(f).scope)\
    \ if (seen[x] != i) {\n            seen[x] = i;\n            if (area > cell_limit/arity[x])\
    \ throw std::length_error(\"separator too large\");\n            area *= arity[x];\n\
    \            next = std::min(next,rank[x]);\n            msg[i].scope.push_back(x);\n\
    \        }\n        if (area > cell_limit/arity[v]) throw std::length_error(\"\
    bag too large\");\n        charge(axes,msg[i].scope.size());\n        charge(messages,area);\n\
    \        msg[i].values.assign(area,zero);\n        outside[i].assign(area,zero);\n\
    \        out.marginal[v].assign(arity[v],zero);\n        buckets[next].push_back(m+i);\n\
    \    }\n    // Constant factors and disconnected components meet at one scalar\
    \ root.\n    msg[n].values.push_back(zero);\n    outside[n].push_back(one);\n\
    \    for (int f = 0; f < m; ++f) out.context[f].assign(factors[f].values.size(),zero);\n\
    \    std::vector<int> digit(n);\n    Row prefix;\n    std::vector<Size> index;\n\
    \    auto visit = [&](int i,bool reverse) {\n        const auto& list = buckets[i];\n\
    \        const auto& scope = msg[i].scope;\n        auto& values = msg[i].values;\n\
    \        const int v = i < n ? order[i] : -1;\n        const int count = v < 0\
    \ ? 1 : arity[v];\n        const Size degree = list.size();\n        prefix.assign(degree+1,one);\n\
    \        index.resize(degree);\n        for (int d = 0; d < count; ++d) {\n  \
    \          if (v >= 0) digit[v] = d;\n            for (Size j = 0; j < values.size();\
    \ ++j) {\n                // Project the same assignment into each factor's own\
    \ layout.\n                for (Size r = 0; r < degree; ++r) {\n             \
    \       const auto& a = table(list[r]);\n                    Size cell = 0;\n\
    \                    for (int x : a.scope) cell = cell*arity[x]+digit[x];\n  \
    \                  index[r] = cell;\n                    prefix[r+1] = ops.mul(prefix[r],a.values[cell]);\n\
    \                }\n                if (!reverse) values[j] = ops.add(values[j],prefix.back());\n\
    \                else {\n                    T suffix = outside[i][j];\n     \
    \               if (v >= 0) {\n                        auto& z = out.marginal[v][d];\n\
    \                        z = ops.add(z,ops.mul(prefix.back(),suffix));\n     \
    \               }\n                    for (Size r = degree; r-- > 0;) {\n   \
    \                     int f = list[r];\n                        auto& z = adjoint(f)[index[r]];\n\
    \                        z = ops.add(z,ops.mul(prefix[r],suffix));\n         \
    \               suffix = ops.mul(suffix,table(f).values[index[r]]);\n        \
    \            }\n                }\n                for (Size a = scope.size();\
    \ a-- > 0;) {\n                    int x = scope[a];\n                    if (++digit[x]\
    \ < arity[x]) break;\n                    digit[x] = 0;\n                }\n \
    \           }\n        }\n        if (v >= 0) digit[v] = 0;\n    };\n    for (int\
    \ i = 0; i <= n; ++i) visit(i,false);\n    out.total = msg[n].values.front();\n\
    \    for (int i = n; i >= 0; --i) visit(i,true);\n    return out;\n}\n} // namespace\
    \ eez::fast::factor\n#line 3 \"tests/factor_cavity.cpp\"\n#include <cassert>\n\
    #include <functional>\n#include <numeric>\n#include <random>\n#line 8 \"tests/factor_cavity.cpp\"\
    \n\nusing namespace eez::fast::factor;\nstruct Mod {\n    using value_type = int;\n\
    \    int zero() const { return 0; }\n    int one() const { return 1; }\n    int\
    \ add(int a,int b) const { return (a+b)%7; }\n    int mul(int a,int b) const {\
    \ return a*b%7; }\n};\n\ntemplate<class Ops> static void check(const std::vector<int>&\
    \ dims,\n    const std::vector<Factor<typename Ops::value_type>>& f,const std::vector<int>&\
    \ p, Ops ops) {\n    using T = typename Ops::value_type;\n    const auto a = evaluate(dims,f,p,ops);\n\
    \    T z = ops.zero();\n    std::vector<std::vector<T>> m,c;\n    for (int d :\
    \ dims) m.emplace_back(d,ops.zero());\n    for (const auto& g : f) c.emplace_back(g.values.size(),ops.zero());\n\
    \    auto count = std::accumulate(dims.begin(),dims.end(),1,std::multiplies<int>{});\n\
    \    for (int mask = 0; mask < count; ++mask) {\n        auto code = mask;\n \
    \       std::vector<int> x(dims.size());\n        for (std::size_t i = 0; i <\
    \ dims.size(); ++i) {\n            x[i] = code%dims[i];\n            code /= dims[i];\n\
    \        }\n        std::vector<std::size_t> index;\n        for (const auto&\
    \ g : f) {\n            std::size_t id = 0;\n            for (int v : g.scope)\
    \ id = id*dims[v]+x[v];\n            index.push_back(id);\n        }\n       \
    \ for (std::size_t omit = 0; omit <= f.size(); ++omit) {\n            T s = ops.one();\n\
    \            for (std::size_t j = 0; j < f.size(); ++j)\n                if (omit\
    \ != j) s = ops.mul(s,f[j].values[index[j]]);\n            if (omit < f.size())\
    \ {\n                auto& q = c[omit][index[omit]];\n                q = ops.add(q,s);\n\
    \            } else {\n                z = ops.add(z,s);\n                for\
    \ (std::size_t j = 0; j < dims.size(); ++j) m[j][x[j]] = ops.add(m[j][x[j]],s);\n\
    \            }\n        }\n    }\n    assert(z == a.total && m == a.marginal &&\
    \ c == a.context);\n}\n\ntemplate<class Error,class F> static void rejects(F f)\
    \ {\n    try { f(); } catch (const Error&) { return; }\n    assert(false);\n}\n\
    \nint main() {\n    Mod mod;\n    check({},std::vector<Factor<int>>{}, {},mod);\n\
    \    check({3,2,1},std::vector<Factor<int>>{{{}, {0}}, {{},{6}}, {{1,0},{1,2,3,4,5,6}}},\
    \ {2,0,1},mod);\n    std::mt19937 rng(30963);\n    for (int t = 0; t < 1900; ++t)\
    \ {\n        const int n = int(rng()%7), m = int(rng()%10);\n        std::vector<int>\
    \ a(n),p(n);\n        for (int& x : a) x = 1+int(rng()%3);\n        std::iota(p.begin(),p.end(),0);\n\
    \        std::shuffle(p.begin(),p.end(),rng);\n        std::vector<Factor<int>>\
    \ f(m);\n        for (auto& g : f) {\n            int count = 1;\n           \
    \ for (int v = 0; v < n; ++v) if (rng()%3 == 0) {\n                g.scope.push_back(v);\n\
    \                count *= a[v];\n            }\n            std::shuffle(g.scope.begin(),g.scope.end(),rng);\n\
    \            g.values.resize(count);\n            for (int& x : g.values) x =\
    \ int(rng()%7);\n        }\n        check(a,f,p,mod);\n        if (!f.empty())\
    \ {\n            const auto a0 = evaluate(a,f,p,mod);\n            const auto\
    \ i = rng()%f.size();\n            int expected = 0;\n            for (std::size_t\
    \ j = 0; j < f[i].values.size(); ++j) {\n                f[i].values[j] = int(rng()%7);\n\
    \                expected = mod.add(expected,mod.mul(f[i].values[j],a0.context[i][j]));\n\
    \            }\n            assert(evaluate(a,f,p,mod).total == expected);\n \
    \       }\n    }\n    struct MinPlus {\n        using value_type = long long;\n\
    \        static long long zero() { return 1000000; }\n        static long long\
    \ one() { return 0; }\n        static long long add(long long a,long long b) {\
    \ return std::min(a,b); }\n        static long long mul(long long a,long long\
    \ b) { return a == zero() || b == zero() ? zero() : a+b; }\n    };\n    check({2,3,2},std::vector<Factor<long\
    \ long>>{{{0,2},{5,MinPlus::zero(),-2,6}},{{1},{4,-5,7}}},\n        {2,1,0},MinPlus{});\n\
    \    assert(evaluate({}, {}, {}, mod,0).total == 1);\n    rejects<std::invalid_argument>([&]{evaluate({0},\
    \ {}, {0},mod);});\n    rejects<std::invalid_argument>([&]{evaluate({2,2}, {},\
    \ {0,0},mod);});\n    rejects<std::invalid_argument>([&]{evaluate({2}, {{{0,0},{1,2,3,4}}},\
    \ {0},mod);});\n    rejects<std::invalid_argument>([&]{evaluate({2}, {{{0},{1}}},\
    \ {0},mod);});\n    rejects<std::out_of_range>([&]{evaluate({2}, {{{1},{1,2}}},\
    \ {0},mod);});\n    rejects<std::length_error>([&]{evaluate({2,2}, {}, {0,1},mod,3);});\n\
    \    rejects<std::length_error>([&]{evaluate({}, {{{},{1}},{{},{2}}}, {},mod,1);});\n\
    \    rejects<std::length_error>([&]{evaluate({3,3,3}, {{{0,1},std::vector<int>(9,1)},{{0,2},std::vector<int>(9,1)}},\
    \ {0,1,2},mod,20);});\n    const int n = 50000;\n    std::vector<int> dims(n,2),p(n);\n\
    \    std::iota(p.begin(),p.end(),0);\n    std::vector<Factor<int>> f;\n    for\
    \ (int i = 1; i < n; ++i) f.push_back({{i-1,i},{1,0,0,1}});\n    auto a = evaluate(dims,f,p,mod);\n\
    \    assert(a.total == 2 && a.marginal[n-1] == std::vector<int>({1,1}));\n   \
    \ assert(a.context[n/2] == std::vector<int>({1,1,1,1}));\n}\n"
  code: "#include \"../fast/dp/FactorCavity.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <functional>\n#include <numeric>\n#include <random>\n#include\
    \ <vector>\n\nusing namespace eez::fast::factor;\nstruct Mod {\n    using value_type\
    \ = int;\n    int zero() const { return 0; }\n    int one() const { return 1;\
    \ }\n    int add(int a,int b) const { return (a+b)%7; }\n    int mul(int a,int\
    \ b) const { return a*b%7; }\n};\n\ntemplate<class Ops> static void check(const\
    \ std::vector<int>& dims,\n    const std::vector<Factor<typename Ops::value_type>>&\
    \ f,const std::vector<int>& p, Ops ops) {\n    using T = typename Ops::value_type;\n\
    \    const auto a = evaluate(dims,f,p,ops);\n    T z = ops.zero();\n    std::vector<std::vector<T>>\
    \ m,c;\n    for (int d : dims) m.emplace_back(d,ops.zero());\n    for (const auto&\
    \ g : f) c.emplace_back(g.values.size(),ops.zero());\n    auto count = std::accumulate(dims.begin(),dims.end(),1,std::multiplies<int>{});\n\
    \    for (int mask = 0; mask < count; ++mask) {\n        auto code = mask;\n \
    \       std::vector<int> x(dims.size());\n        for (std::size_t i = 0; i <\
    \ dims.size(); ++i) {\n            x[i] = code%dims[i];\n            code /= dims[i];\n\
    \        }\n        std::vector<std::size_t> index;\n        for (const auto&\
    \ g : f) {\n            std::size_t id = 0;\n            for (int v : g.scope)\
    \ id = id*dims[v]+x[v];\n            index.push_back(id);\n        }\n       \
    \ for (std::size_t omit = 0; omit <= f.size(); ++omit) {\n            T s = ops.one();\n\
    \            for (std::size_t j = 0; j < f.size(); ++j)\n                if (omit\
    \ != j) s = ops.mul(s,f[j].values[index[j]]);\n            if (omit < f.size())\
    \ {\n                auto& q = c[omit][index[omit]];\n                q = ops.add(q,s);\n\
    \            } else {\n                z = ops.add(z,s);\n                for\
    \ (std::size_t j = 0; j < dims.size(); ++j) m[j][x[j]] = ops.add(m[j][x[j]],s);\n\
    \            }\n        }\n    }\n    assert(z == a.total && m == a.marginal &&\
    \ c == a.context);\n}\n\ntemplate<class Error,class F> static void rejects(F f)\
    \ {\n    try { f(); } catch (const Error&) { return; }\n    assert(false);\n}\n\
    \nint main() {\n    Mod mod;\n    check({},std::vector<Factor<int>>{}, {},mod);\n\
    \    check({3,2,1},std::vector<Factor<int>>{{{}, {0}}, {{},{6}}, {{1,0},{1,2,3,4,5,6}}},\
    \ {2,0,1},mod);\n    std::mt19937 rng(30963);\n    for (int t = 0; t < 1900; ++t)\
    \ {\n        const int n = int(rng()%7), m = int(rng()%10);\n        std::vector<int>\
    \ a(n),p(n);\n        for (int& x : a) x = 1+int(rng()%3);\n        std::iota(p.begin(),p.end(),0);\n\
    \        std::shuffle(p.begin(),p.end(),rng);\n        std::vector<Factor<int>>\
    \ f(m);\n        for (auto& g : f) {\n            int count = 1;\n           \
    \ for (int v = 0; v < n; ++v) if (rng()%3 == 0) {\n                g.scope.push_back(v);\n\
    \                count *= a[v];\n            }\n            std::shuffle(g.scope.begin(),g.scope.end(),rng);\n\
    \            g.values.resize(count);\n            for (int& x : g.values) x =\
    \ int(rng()%7);\n        }\n        check(a,f,p,mod);\n        if (!f.empty())\
    \ {\n            const auto a0 = evaluate(a,f,p,mod);\n            const auto\
    \ i = rng()%f.size();\n            int expected = 0;\n            for (std::size_t\
    \ j = 0; j < f[i].values.size(); ++j) {\n                f[i].values[j] = int(rng()%7);\n\
    \                expected = mod.add(expected,mod.mul(f[i].values[j],a0.context[i][j]));\n\
    \            }\n            assert(evaluate(a,f,p,mod).total == expected);\n \
    \       }\n    }\n    struct MinPlus {\n        using value_type = long long;\n\
    \        static long long zero() { return 1000000; }\n        static long long\
    \ one() { return 0; }\n        static long long add(long long a,long long b) {\
    \ return std::min(a,b); }\n        static long long mul(long long a,long long\
    \ b) { return a == zero() || b == zero() ? zero() : a+b; }\n    };\n    check({2,3,2},std::vector<Factor<long\
    \ long>>{{{0,2},{5,MinPlus::zero(),-2,6}},{{1},{4,-5,7}}},\n        {2,1,0},MinPlus{});\n\
    \    assert(evaluate({}, {}, {}, mod,0).total == 1);\n    rejects<std::invalid_argument>([&]{evaluate({0},\
    \ {}, {0},mod);});\n    rejects<std::invalid_argument>([&]{evaluate({2,2}, {},\
    \ {0,0},mod);});\n    rejects<std::invalid_argument>([&]{evaluate({2}, {{{0,0},{1,2,3,4}}},\
    \ {0},mod);});\n    rejects<std::invalid_argument>([&]{evaluate({2}, {{{0},{1}}},\
    \ {0},mod);});\n    rejects<std::out_of_range>([&]{evaluate({2}, {{{1},{1,2}}},\
    \ {0},mod);});\n    rejects<std::length_error>([&]{evaluate({2,2}, {}, {0,1},mod,3);});\n\
    \    rejects<std::length_error>([&]{evaluate({}, {{{},{1}},{{},{2}}}, {},mod,1);});\n\
    \    rejects<std::length_error>([&]{evaluate({3,3,3}, {{{0,1},std::vector<int>(9,1)},{{0,2},std::vector<int>(9,1)}},\
    \ {0,1,2},mod,20);});\n    const int n = 50000;\n    std::vector<int> dims(n,2),p(n);\n\
    \    std::iota(p.begin(),p.end(),0);\n    std::vector<Factor<int>> f;\n    for\
    \ (int i = 1; i < n; ++i) f.push_back({{i-1,i},{1,0,0,1}});\n    auto a = evaluate(dims,f,p,mod);\n\
    \    assert(a.total == 2 && a.marginal[n-1] == std::vector<int>({1,1}));\n   \
    \ assert(a.context[n/2] == std::vector<int>({1,1,1,1}));\n}\n"
  dependsOn:
  - fast/dp/FactorCavity.hpp
  isVerificationFile: false
  path: tests/factor_cavity.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/factor_cavity.cpp
layout: document
redirect_from:
- /library/tests/factor_cavity.cpp
- /library/tests/factor_cavity.cpp.html
title: tests/factor_cavity.cpp
---
