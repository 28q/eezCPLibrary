---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DistinctApprovalBallotEligibility.hpp
    title: "\u5404\u5BE9\u67FB\u54E1\u304C\u7570\u306A\u308B\u5B9A\u6570\u500B\u306B\
      \u52A0\u70B9\u3059\u308B\u3068\u304D\u3001\u5165\u9078\u3067\u304D\u308B\u5019\
      \u88DC\u3092\u5224\u5B9A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DoubleIntervalConsensusSplit.hpp
    title: "\u5168\u533A\u9593\u3092\u4E8C\u7FA4\u306B\u5206\u3051\u3001\u7FA4\u5185\
      \u306E\u5171\u901A\u6574\u6570\u70B9\u6570\u306E\u548C\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExpeditedCyclicServiceQueue.hpp
    title: "\u9577\u5927\u306A\u5FAA\u74B0\u5F85\u3061\u884C\u5217\u3067\u3001\u6025\
      \u304E\u5BA2\u3092\u5148\u982D\u3078\u79FB\u3057\u306A\u304C\u3089\u5FDC\u5BFE\
      \u9806\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/LossyTwoAccountMaxFloor.hpp
    title: "\u4E8C\u53E3\u9593\u3067\u7570\u306A\u308B\u5358\u4F4D\u3092\u79FB\u3057\
      \u3001\u6700\u5C0F\u6B8B\u9AD8\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumColorContactRing.hpp
    title: "\u5168\u8272\u5728\u5EAB\u3092\u5186\u306B\u4E26\u3079\u3001\u96A3\u308A\
      \u5408\u3046\u7570\u8272\u306E\u7D44\u306E\u7A2E\u985E\u6570\u3092\u6700\u5C0F\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MissingMarkedUpPriceRank.hpp
    title: "\u4E00\u5B9A\u5272\u5408\u3092\u4E0A\u4E57\u305B\u3057\u3066\u5207\u308A\
      \u6368\u3066\u305F\u4FA1\u683C\u306B\u73FE\u308C\u306A\u3044\u7B2C $k$ \u306E\
      \u6B63\u6574\u6570\u3092\u6C42\u3081\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/DoubleIntervalConsensusSplit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleIntervalConsensusSplit.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::int64_t double_interval_consensus_split(std::vector<std::pair<std::int32_t,\
    \ std::int32_t>> a) {\n    using T = std::pair<std::int32_t, std::int32_t>;\n\
    \    using I = std::int64_t;\n    auto n = a.size();\n    if (n < 2)\n       \
    \ throw std::invalid_argument(\"two nonempty groups\");\n    for (auto [l, r]\
    \ : a)\n        if (l > r)\n            throw std::invalid_argument(\"empty interval\"\
    );\n    std::sort(a.begin(), a.end());\n    auto meet = [](T u, T v) { return\
    \ T{std::max(u.first, v.first), std::min(u.second, v.second)}; };\n    auto len\
    \ = [](T u) { return std::max<I>(0, I(u.second) - u.first + 1); };\n    T all{std::numeric_limits<std::int32_t>::min(),\
    \ std::numeric_limits<std::int32_t>::max()};\n    std::vector<T> s(n + 1, all);\n\
    \    for (auto i = n; i--;)\n        s[i] = meet(a[i], s[i + 1]);\n    T pre =\
    \ all;\n    I best = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n        best\
    \ = std::max(best, len(a[i]) + len(meet(pre, s[i + 1])));\n        if (i)\n  \
    \          best = std::max(best, len(pre) + len(s[i]));\n        pre = meet(pre,\
    \ a[i]);\n    }\n    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DistinctApprovalBallotEligibility.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctApprovalBallotEligibility.hpp.html\n\
    #line 6 \"daily/algorithm/DistinctApprovalBallotEligibility.hpp\"\n#include <numeric>\n\
    #include <span>\n#line 10 \"daily/algorithm/DistinctApprovalBallotEligibility.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<bool> distinct_approval_ballot_eligibility(std::span<const\
    \ std::uint32_t> a,\n                                                        \
    \      std::uint32_t judges, unsigned v,\n                                   \
    \                           unsigned p) {\n    using U = std::uint64_t;\n    std::size_t\
    \ n = a.size();\n    if (n > 1000000 || v > n || p > n)\n        throw std::invalid_argument(\"\
    ballot size or quota\");\n    std::vector<bool> z(n);\n    if (!p)\n        return\
    \ z;\n    std::vector<std::size_t> o(n);\n    std::iota(o.begin(), o.end(), 0);\n\
    \    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i] > a[j]; });\n\
    \    std::vector<U> s(n + 1);\n    for (std::size_t i = 0; i < n; ++i)\n     \
    \   s[i + 1] = s[i] + a[o[i]];\n    for (std::size_t i = 0; i < n; ++i) {\n  \
    \      if (i < p) {\n            z[o[i]] = true;\n            continue;\n    \
    \    }\n        U top = U(a[o[i]]) + (v ? judges : 0);\n        if (top < a[o[p\
    \ - 1]])\n            continue;\n        U cap = U(judges) * (n - i + p - 1) +\
    \ top * (i - p + 1) - (s[i] - s[p - 1]);\n        z[o[i]] = cap >= U(judges) *\
    \ v;\n    }\n    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MissingMarkedUpPriceRank.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MissingMarkedUpPriceRank.hpp.html\n\
    #line 6 \"daily/algorithm/MissingMarkedUpPriceRank.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t missing_marked_up_price_rank(std::uint32_t d, std::uint32_t\
    \ t, std::uint64_t k) {\n    using U = std::uint64_t;\n    U p = U(d) + t;\n \
    \   if (!k || !d || !t || p > std::numeric_limits<std::uint32_t>::max())\n   \
    \     throw std::invalid_argument(\"positive bounded scale\");\n    auto q = (k\
    \ - 1) / t, r = (k - 1) % t + 1, tail = (p * r - 1) / t;\n    if (q > (std::numeric_limits<U>::max()\
    \ - tail) / p)\n        throw std::overflow_error(\"rank\");\n    return q * p\
    \ + tail;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LossyTwoAccountMaxFloor.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LossyTwoAccountMaxFloor.hpp.html\n\
    #line 7 \"daily/algorithm/LossyTwoAccountMaxFloor.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t lossy_two_account_max_floor(std::span<const std::uint32_t>\
    \ x, std::uint32_t a,\n                                                 std::uint32_t\
    \ b) {\n    using U = std::uint64_t;\n    if (x.empty() || x.size() > 1000000\
    \ || !a || a > b)\n        throw std::invalid_argument(\"accounts or transfer\"\
    );\n    U lo = *std::min_element(x.begin(), x.end()), hi = *std::max_element(x.begin(),\
    \ x.end());\n    while (lo < hi) {\n        U mid = lo + (hi - lo + 1) / 2, need\
    \ = 0, give = 0;\n        for (auto v : x)\n            if (v < mid)\n       \
    \         need += (mid - v + a - 1) / a;\n            else\n                give\
    \ += (v - mid) / b;\n        if (need <= give)\n            lo = mid;\n      \
    \  else\n            hi = mid - 1;\n    }\n    return static_cast<std::uint32_t>(lo);\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MinimumColorContactRing.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumColorContactRing.hpp.html\n\
    #line 4 \"daily/algorithm/MinimumColorContactRing.hpp\"\n#include <map>\n#line\
    \ 9 \"daily/algorithm/MinimumColorContactRing.hpp\"\n\nnamespace eez::daily {\n\
    inline std::pair<unsigned, std::vector<int>> minimum_color_contact_ring(std::span<const\
    \ int> a) {\n    if (a.size() > 1000000)\n        throw std::length_error(\"balls\"\
    );\n    std::map<int, unsigned> m;\n    for (int c : a)\n        ++m[c];\n   \
    \ std::vector<int> name;\n    std::vector<unsigned> cnt;\n    for (auto [c, k]\
    \ : m) {\n        name.push_back(c);\n        cnt.push_back(k);\n    }\n    unsigned\
    \ d = static_cast<unsigned>(cnt.size());\n    if (d < 2)\n        return {0, std::vector<int>(a.begin(),\
    \ a.end())};\n    std::vector<int> z;\n    z.reserve(a.size());\n    if (a.size()\
    \ < 2 * d - 2) {\n        for (unsigned i = 0; i < d; ++i)\n            z.insert(z.end(),\
    \ cnt[i], name[i]);\n        return {d, std::move(z)};\n    }\n    unsigned left\
    \ = d - 2;\n    std::vector<unsigned> deg(d, 1), code, leaf;\n    for (unsigned\
    \ i = 0; i < d; ++i) {\n        auto t = std::min(left, cnt[i] - 1);\n       \
    \ left -= t;\n        deg[i] += t;\n        cnt[i] -= deg[i];\n        code.insert(code.end(),\
    \ t, i);\n    }\n    for (unsigned i = 0; i < d; ++i)\n        if (deg[i] == 1)\n\
    \            leaf.push_back(i);\n    std::vector<std::vector<unsigned>> g(d);\n\
    \    auto edge = [&](unsigned i, unsigned j) {\n        g[i].push_back(j);\n \
    \       g[j].push_back(i);\n    };\n    for (unsigned i : code) {\n        auto\
    \ j = leaf.back();\n        leaf.pop_back();\n        edge(i, j);\n        if\
    \ (--deg[i] == 1)\n            leaf.push_back(i);\n    }\n    edge(leaf[0], leaf[1]);\n\
    \    std::vector<std::pair<unsigned, unsigned>> st{{0, d}};\n    std::vector<unsigned>\
    \ pos(d);\n    auto emit = [&](unsigned u) {\n        z.insert(z.end(), cnt[u]\
    \ + 1, name[u]);\n        cnt[u] = 0;\n    };\n    while (!st.empty()) {\n   \
    \     auto [u, p] = st.back();\n        if (pos[u] == g[u].size()) {\n       \
    \     st.pop_back();\n            if (!st.empty())\n                emit(u);\n\
    \            continue;\n        }\n        auto v = g[u][pos[u]++];\n        if\
    \ (v == p)\n            continue;\n        emit(u);\n        st.emplace_back(v,\
    \ u);\n    }\n    return {d - 1, std::move(z)};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ExpeditedCyclicServiceQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpeditedCyclicServiceQueue.hpp.html\n\
    #line 5 \"daily/algorithm/ExpeditedCyclicServiceQueue.hpp\"\n#include <list>\n\
    #line 10 \"daily/algorithm/ExpeditedCyclicServiceQueue.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> expedited_cyclic_service_queue(std::uint64_t\
    \ population,\n                                                              \
    \   std::span<const std::uint64_t> commands) {\n    using U = std::uint64_t;\n\
    \    std::list<U> q;\n    std::map<U, std::list<U>::iterator> pos;\n    for (U\
    \ i = 0; i < std::min<U>(population, commands.size()); ++i)\n        pos.emplace(i\
    \ + 1, q.insert(q.end(), i + 1));\n    std::vector<U> z;\n    for (auto id : commands)\
    \ {\n        if (id > population || !population)\n            throw std::invalid_argument(\"\
    customer\");\n        if (!id) {\n            z.push_back(q.front());\n      \
    \      q.splice(q.end(), q, q.begin());\n        } else {\n            auto it\
    \ = pos.find(id);\n            if (it == pos.end())\n                pos.emplace(id,\
    \ q.insert(q.begin(), id));\n            else\n                q.splice(q.begin(),\
    \ q, it->second);\n        }\n    }\n    return z;\n}\n} // namespace eez::daily\n\
    #line 8 \"tests/multiset_expansion_36_samples.cpp\"\n#include <array>\n#include\
    \ <bit>\n#include <cassert>\n#include <cmath>\n#line 14 \"tests/multiset_expansion_36_samples.cpp\"\
    \n#include <deque>\n#include <functional>\n#include <iomanip>\n#include <iostream>\n\
    #line 22 \"tests/multiset_expansion_36_samples.cpp\"\n#include <optional>\n#include\
    \ <queue>\n#include <random>\n#include <set>\n#line 28 \"tests/multiset_expansion_36_samples.cpp\"\
    \n#include <string>\n#include <tuple>\n#line 32 \"tests/multiset_expansion_36_samples.cpp\"\
    \nusing namespace std;\nusing namespace eez::daily;\nusing U = uint64_t;\nusing\
    \ W = uint32_t;\nint main(int argc, char **argv) {\n    if (argc != 2)\n     \
    \   return 1;\n    string id = argv[1];\n    cout << setprecision(16);\n    if\
    \ (id == \"agc040_b\") {\n        unsigned n;\n        cin >> n;\n        vector<pair<int32_t,\
    \ int32_t>> a(n);\n        for (auto &[l, r] : a)\n            cin >> l >> r;\n\
    \        cout << double_interval_consensus_split(a);\n        return 0;\n    }\n\
    \    if (id == \"agc041_b\") {\n        unsigned n, m, v, p;\n        cin >> n\
    \ >> m >> v >> p;\n        vector<W> a(n);\n        for (auto &x : a)\n      \
    \      cin >> x;\n        auto z = distinct_approval_ballot_eligibility(a, m,\
    \ v, p);\n        cout << count(z.begin(), z.end(), true);\n        return 0;\n\
    \    }\n    if (id == \"arc118_a\") {\n        unsigned t;\n        U k;\n   \
    \     cin >> t >> k;\n        cout << missing_marked_up_price_rank(100, t, k);\n\
    \        return 0;\n    }\n    if (id == \"arc144_b\") {\n        unsigned n,\
    \ a, b;\n        cin >> n >> a >> b;\n        vector<W> x(n);\n        for (auto\
    \ &v : x)\n            cin >> v;\n        cout << lossy_two_account_max_floor(x,\
    \ a, b);\n        return 0;\n    }\n    if (id == \"agc059_b\") {\n        int\
    \ t;\n        cin >> t;\n        while (t--) {\n            unsigned n;\n    \
    \        cin >> n;\n            vector<int> a(n);\n            for (auto &v :\
    \ a)\n                cin >> v;\n            auto z = minimum_color_contact_ring(a);\n\
    \            set<pair<int, int>> s;\n            for (unsigned i = 0; i < n; ++i)\
    \ {\n                auto u = z.second.at(i), v = z.second.at((i + 1) % n);\n\
    \                if (u != v)\n                    s.insert(minmax(u, v));\n  \
    \          }\n            sort(a.begin(), a.end());\n            sort(z.second.begin(),\
    \ z.second.end());\n            if (z.second != a || z.first != s.size())\n  \
    \              return 3;\n            cout << s.size() << \" \";\n        }\n\
    \        return 0;\n    }\n    if (id == \"uva12207\") {\n        U n;\n     \
    \   unsigned c, i = 0;\n        while (cin >> n >> c && n) {\n            vector<U>\
    \ q(c);\n            for (auto &x : q) {\n                char b;\n          \
    \      cin >> b;\n                if (b == 'E')\n                    cin >> x;\n\
    \            }\n            cout << \"Case \" << ++i << \": \";\n            for\
    \ (auto x : expedited_cyclic_service_queue(n, q))\n                cout << x <<\
    \ \" \";\n        }\n        return 0;\n    }\n    return 2;\n}\n"
  code: "#include \"daily/algorithm/DoubleIntervalConsensusSplit.hpp\"\n#include \"\
    daily/algorithm/DistinctApprovalBallotEligibility.hpp\"\n#include \"daily/algorithm/MissingMarkedUpPriceRank.hpp\"\
    \n#include \"daily/algorithm/LossyTwoAccountMaxFloor.hpp\"\n#include \"daily/algorithm/MinimumColorContactRing.hpp\"\
    \n#include \"daily/algorithm/ExpeditedCyclicServiceQueue.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <functional>\n#include\
    \ <iomanip>\n#include <iostream>\n#include <limits>\n#include <list>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <random>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nint main(int\
    \ argc, char **argv) {\n    if (argc != 2)\n        return 1;\n    string id =\
    \ argv[1];\n    cout << setprecision(16);\n    if (id == \"agc040_b\") {\n   \
    \     unsigned n;\n        cin >> n;\n        vector<pair<int32_t, int32_t>> a(n);\n\
    \        for (auto &[l, r] : a)\n            cin >> l >> r;\n        cout << double_interval_consensus_split(a);\n\
    \        return 0;\n    }\n    if (id == \"agc041_b\") {\n        unsigned n,\
    \ m, v, p;\n        cin >> n >> m >> v >> p;\n        vector<W> a(n);\n      \
    \  for (auto &x : a)\n            cin >> x;\n        auto z = distinct_approval_ballot_eligibility(a,\
    \ m, v, p);\n        cout << count(z.begin(), z.end(), true);\n        return\
    \ 0;\n    }\n    if (id == \"arc118_a\") {\n        unsigned t;\n        U k;\n\
    \        cin >> t >> k;\n        cout << missing_marked_up_price_rank(100, t,\
    \ k);\n        return 0;\n    }\n    if (id == \"arc144_b\") {\n        unsigned\
    \ n, a, b;\n        cin >> n >> a >> b;\n        vector<W> x(n);\n        for\
    \ (auto &v : x)\n            cin >> v;\n        cout << lossy_two_account_max_floor(x,\
    \ a, b);\n        return 0;\n    }\n    if (id == \"agc059_b\") {\n        int\
    \ t;\n        cin >> t;\n        while (t--) {\n            unsigned n;\n    \
    \        cin >> n;\n            vector<int> a(n);\n            for (auto &v :\
    \ a)\n                cin >> v;\n            auto z = minimum_color_contact_ring(a);\n\
    \            set<pair<int, int>> s;\n            for (unsigned i = 0; i < n; ++i)\
    \ {\n                auto u = z.second.at(i), v = z.second.at((i + 1) % n);\n\
    \                if (u != v)\n                    s.insert(minmax(u, v));\n  \
    \          }\n            sort(a.begin(), a.end());\n            sort(z.second.begin(),\
    \ z.second.end());\n            if (z.second != a || z.first != s.size())\n  \
    \              return 3;\n            cout << s.size() << \" \";\n        }\n\
    \        return 0;\n    }\n    if (id == \"uva12207\") {\n        U n;\n     \
    \   unsigned c, i = 0;\n        while (cin >> n >> c && n) {\n            vector<U>\
    \ q(c);\n            for (auto &x : q) {\n                char b;\n          \
    \      cin >> b;\n                if (b == 'E')\n                    cin >> x;\n\
    \            }\n            cout << \"Case \" << ++i << \": \";\n            for\
    \ (auto x : expedited_cyclic_service_queue(n, q))\n                cout << x <<\
    \ \" \";\n        }\n        return 0;\n    }\n    return 2;\n}\n"
  dependsOn:
  - daily/algorithm/DoubleIntervalConsensusSplit.hpp
  - daily/algorithm/DistinctApprovalBallotEligibility.hpp
  - daily/algorithm/MissingMarkedUpPriceRank.hpp
  - daily/algorithm/LossyTwoAccountMaxFloor.hpp
  - daily/algorithm/MinimumColorContactRing.hpp
  - daily/algorithm/ExpeditedCyclicServiceQueue.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_36_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_36_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_36_samples.cpp
- /library/tests/multiset_expansion_36_samples.cpp.html
title: tests/multiset_expansion_36_samples.cpp
---
