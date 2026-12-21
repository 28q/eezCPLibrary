---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicClosestValuePair.hpp
    title: "\u591A\u91CD\u96C6\u5408\u306E\u6700\u5C0F XOR \u30DA\u30A2\u30FB\u6700\
      \u5C0F\u5DEE\u30DA\u30A2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicClosestValuePair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicClosestValuePair.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass DynamicClosestValuePair {\n    using U = std::uint64_t;\npublic:\n\
    \    struct Pair {\n        U cost, first, second;\n    };\n    struct Result\
    \ {\n        U count = 0;\n        std::optional<Pair> xor_pair, difference_pair;\n\
    \    };\n\n    DynamicClosestValuePair() = default;\n    DynamicClosestValuePair(DynamicClosestValuePair&&)\
    \ = default;\n    DynamicClosestValuePair& operator=(DynamicClosestValuePair&&)\
    \ = default;\n\n    U size() const { return root_ ? root_->sum.result.count :\
    \ 0; }\n    U count(U key) const {\n        const auto* p = root_.get();\n   \
    \     while (p && p->key != key) p = (key < p->key ? p->left : p->right).get();\n\
    \        return p ? p->frequency : 0;\n    }\n\n    void insert(U key, U frequency\
    \ = 1) {\n        if (!frequency) return;\n        if (frequency > std::numeric_limits<U>::max()\
    \ - size())\n            throw std::overflow_error(\"DynamicClosestValuePair count\"\
    );\n        insert_impl(root_, key, frequency);\n    }\n\n    bool erase(U key,\
    \ U frequency = 1) {\n        if (!frequency) return true;\n        return erase_impl(root_,\
    \ key, frequency);\n    }\n\n    Result all() const { return root_ ? root_->sum.result\
    \ : Result{}; }\n    Result query(U low, U high) const {\n        if (low > high)\
    \ return {};\n        return fold(root_.get(), low, high).result;\n    }\n\nprivate:\n\
    \    struct Summary {\n        Result result;\n        U low = 0, high = 0;\n\
    \    };\n\n    static Summary one(U key, U frequency) {\n        Summary out;\n\
    \        out.low = out.high = key;\n        out.result.count = frequency;\n  \
    \      if (frequency >= 2) out.result.xor_pair = out.result.difference_pair =\
    \ Pair{0, key, key};\n        return out;\n    }\n\n    static void relax(std::optional<Pair>&\
    \ out, const Pair& p) {\n        if (!out || p.cost < out->cost || (p.cost ==\
    \ out->cost &&\n            (p.first < out->first || (p.first == out->first &&\
    \ p.second < out->second)))) out = p;\n    }\n\n    static Summary join(Summary\
    \ left, const Summary& right) {\n        if (!left.result.count) return right;\n\
    \        if (!right.result.count) return left;\n        // The optimal pair uses\
    \ two adjacent values in sorted multiset order.\n        relax(left.result.xor_pair,\
    \ {left.high ^ right.low, left.high, right.low});\n        relax(left.result.difference_pair,\
    \ {right.low - left.high, left.high, right.low});\n        if (right.result.xor_pair)\
    \ relax(left.result.xor_pair, *right.result.xor_pair);\n        if (right.result.difference_pair)\
    \ relax(left.result.difference_pair, *right.result.difference_pair);\n       \
    \ left.high = right.high;\n        left.result.count += right.result.count;\n\
    \        return left;\n    }\n\n    struct Node {\n        Node(U k, U f) : key(k),\
    \ frequency(f), sum(one(k, f)) {}\n        U key, frequency;\n        int height\
    \ = 1;\n        Summary sum;\n        std::unique_ptr<Node> left, right;\n   \
    \ };\n    using Ptr = std::unique_ptr<Node>;\n    Ptr root_;\n\n    static int\
    \ height(const Ptr& p) { return p ? p->height : 0; }\n    static void pull(Node&\
    \ p) {\n        p.height = 1 + std::max(height(p.left), height(p.right));\n  \
    \      auto current = one(p.key, p.frequency);\n        if (p.left) current =\
    \ join(p.left->sum, current);\n        if (p.right) current = join(current, p.right->sum);\n\
    \        p.sum = current;\n    }\n    static void rotate_left(Ptr& p) {\n    \
    \    auto q = std::move(p->right);\n        p->right = std::move(q->left);\n \
    \       pull(*p);\n        q->left = std::move(p);\n        pull(*q);\n      \
    \  p = std::move(q);\n    }\n    static void rotate_right(Ptr& p) {\n        auto\
    \ q = std::move(p->left);\n        p->left = std::move(q->right);\n        pull(*p);\n\
    \        q->right = std::move(p);\n        pull(*q);\n        p = std::move(q);\n\
    \    }\n    static void balance(Ptr& p) {\n        pull(*p);\n        const int\
    \ delta = height(p->left) - height(p->right);\n        if (delta > 1) {\n    \
    \        if (height(p->left->right) > height(p->left->left)) rotate_left(p->left);\n\
    \            rotate_right(p);\n        } else if (delta < -1) {\n            if\
    \ (height(p->right->left) > height(p->right->right)) rotate_right(p->right);\n\
    \            rotate_left(p);\n        }\n    }\n\n    static void insert_impl(Ptr&\
    \ p, U key, U frequency) {\n        if (!p) {\n            p = std::make_unique<Node>(key,\
    \ frequency);\n            return;\n        }\n        if (key == p->key) p->frequency\
    \ += frequency;\n        else insert_impl(key < p->key ? p->left : p->right, key,\
    \ frequency);\n        balance(p);\n    }\n\n    static std::pair<U,U> take_min(Ptr&\
    \ p) {\n        if (!p->left) {\n            const auto answer = std::pair{p->key,\
    \ p->frequency};\n            auto rest = std::move(p->right);\n            p\
    \ = std::move(rest);\n            return answer;\n        }\n        const auto\
    \ answer = take_min(p->left);\n        balance(p);\n        return answer;\n \
    \   }\n    static bool erase_impl(Ptr& p, U key, U frequency) {\n        if (!p)\
    \ return false;\n        if (key != p->key) {\n            if (!erase_impl(key\
    \ < p->key ? p->left : p->right, key, frequency)) return false;\n        } else\
    \ {\n            if (frequency > p->frequency) return false;\n            if (frequency\
    \ < p->frequency) p->frequency -= frequency;\n            else if (p->left &&\
    \ p->right) {\n                const auto next = take_min(p->right);\n       \
    \         p->key = next.first;\n                p->frequency = next.second;\n\
    \            } else {\n                auto only = std::move(p->left ? p->left\
    \ : p->right);\n                p = std::move(only);\n                return true;\n\
    \            }\n        }\n        balance(p);\n        return true;\n    }\n\n\
    \    static Summary fold(const Node* p, U low, U high) {\n        if (!p || high\
    \ < p->sum.low || p->sum.high < low) return {};\n        if (low <= p->sum.low\
    \ && p->sum.high <= high) return p->sum;\n        auto result = fold(p->left.get(),\
    \ low, high);\n        if (low <= p->key && p->key <= high) result = join(result,\
    \ one(p->key, p->frequency));\n        return join(result, fold(p->right.get(),\
    \ low, high));\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_dynamic_closest_value_pair.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_dynamic_closest_value_pair.cpp\"\n\
    #include <map>\n#line 8 \"tests/daily_dynamic_closest_value_pair.cpp\"\n#include\
    \ <random>\n#include <tuple>\n#line 11 \"tests/daily_dynamic_closest_value_pair.cpp\"\
    \n#include <vector>\n\nusing eez::daily::DynamicClosestValuePair;\nusing D = DynamicClosestValuePair;\n\
    using U = std::uint64_t;\nusing P = std::tuple<U,U,U>;\nconstexpr U top = std::numeric_limits<U>::max();\n\
    \nvoid check(const D::Result& got, const std::map<U,U>& counts, U l, U r) {\n\
    \    std::vector<U> expanded;\n    if (l <= r) for (auto [x, f] : counts)\n  \
    \      if (l <= x && x <= r) for (U i = 0; i < f; ++i) expanded.push_back(x);\n\
    \    assert(got.count == expanded.size());\n    std::optional<P> a, b;\n    for\
    \ (std::size_t i = 0; i < expanded.size(); ++i)\n        for (std::size_t j =\
    \ i + 1; j < expanded.size(); ++j) {\n            U x = expanded[i], y = expanded[j];\n\
    \            P p{x ^ y, x, y}, q{y - x, x, y};\n            if (!a || p < *a)\
    \ a = p;\n            if (!b || q < *b) b = q;\n        }\n    assert(bool(a)\
    \ == bool(got.xor_pair));\n    assert(bool(b) == bool(got.difference_pair));\n\
    \    if (a) assert(*a == P(got.xor_pair->cost, got.xor_pair->first, got.xor_pair->second));\n\
    \    if (b) assert(*b == P(got.difference_pair->cost, got.difference_pair->first,\
    \ got.difference_pair->second));\n}\n\nint main() {\n    // Every multiset over\
    \ [0,6] with multiplicities 0/1/2, every value interval.\n    for (unsigned code\
    \ = 0; code < 2187; ++code) {\n        D ds;\n        std::map<U,U> counts;\n\
    \        auto num = code;\n        for (U k = 0; k < 7; ++k, num /= 3) {\n   \
    \         if (num % 3 != 0) counts[k] = num % 3;\n            ds.insert(k, num\
    \ % 3);\n        }\n        check(ds.all(), counts, 0, top);\n        for (U l\
    \ = 0; l <= 7; ++l) for (U r = l; r <= 7; ++r)\n            check(ds.query(l,r),\
    \ counts, l,r);\n    }\n\n    std::mt19937_64 gen(5363571);\n    for (unsigned\
    \ run = 0; run < 240; ++run) {\n        D ds;\n        std::map<U,U> counts;\n\
    \        for (unsigned i = 0; i < 110; ++i) {\n            const U key = (i %\
    \ 5 == 0) ? gen() : (i % 2 == 0 ? top - gen() % 24 : gen() % 24);\n          \
    \  const U f = gen() % 4;\n            if (i % 2 == 0 || gen() % 5 == 0) {\n \
    \               ds.insert(key, f);\n                if (f) counts[key] += f;\n\
    \            } else {\n                const auto it = counts.find(key);\n   \
    \             const bool can = f == 0 || (it != counts.end() && it->second >=\
    \ f);\n                assert(ds.erase(key, f) == can);\n                if (can\
    \ && f && !(it->second -= f)) counts.erase(it);\n            }\n            assert(ds.count(key)\
    \ == (counts.contains(key) ? counts.at(key) : 0));\n            if (i % 3 == 0)\
    \ check(ds.all(), counts, 0, top);\n            U l = (i % 2) ? gen() : gen()\
    \ % 25, r = (i % 3) ? gen() : top - gen() % 25;\n            if (i % 6 && r <\
    \ l) std::swap(l,r);\n            check(ds.query(l,r), counts, l,r);\n       \
    \     assert(ds.size() == ds.all().count);\n        }\n    }\n    D wide;\n  \
    \  wide.insert(0);\n    wide.insert(top);\n    assert(wide.all().xor_pair->cost\
    \ == top && wide.all().difference_pair->cost == top);\n    wide.insert(0, top\
    \ - 2);\n    assert(wide.size() == top);\n    assert(wide.query(0,0).count ==\
    \ top - 1 && wide.all().xor_pair->cost == 0);\n    try { wide.insert(27); assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    assert(wide.size() == top);\n\
    \    assert(wide.erase(0, top - 1));\n    assert(!wide.all().xor_pair);\n    assert(wide.erase(top)\
    \ && wide.size() == 0);\n    assert(wide.erase(top, 0));\n\n    D large;\n   \
    \ const U n = 120000;\n    for (U i = 0; i < n; ++i) large.insert(i);\n    for\
    \ (U i = 0; i < n; i += 2) assert(large.erase(i));\n    for (U i = 1; i + 2 <\
    \ n; i += 2) {\n        const auto result = large.query(i,i+2);\n        assert(result.count\
    \ == 2 && result.xor_pair->cost == (i ^ (i+2)));\n        assert(result.difference_pair->cost\
    \ == 2 && result.difference_pair->first == i);\n    }\n    for (U i = n-1; i >\
    \ 1; i -= 2) assert(large.erase(i));\n    assert(large.size() == 1 && large.count(1)\
    \ == 1);\n}\n"
  code: "#include \"../daily/data-structure/DynamicClosestValuePair.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#include <random>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nusing eez::daily::DynamicClosestValuePair;\nusing D = DynamicClosestValuePair;\n\
    using U = std::uint64_t;\nusing P = std::tuple<U,U,U>;\nconstexpr U top = std::numeric_limits<U>::max();\n\
    \nvoid check(const D::Result& got, const std::map<U,U>& counts, U l, U r) {\n\
    \    std::vector<U> expanded;\n    if (l <= r) for (auto [x, f] : counts)\n  \
    \      if (l <= x && x <= r) for (U i = 0; i < f; ++i) expanded.push_back(x);\n\
    \    assert(got.count == expanded.size());\n    std::optional<P> a, b;\n    for\
    \ (std::size_t i = 0; i < expanded.size(); ++i)\n        for (std::size_t j =\
    \ i + 1; j < expanded.size(); ++j) {\n            U x = expanded[i], y = expanded[j];\n\
    \            P p{x ^ y, x, y}, q{y - x, x, y};\n            if (!a || p < *a)\
    \ a = p;\n            if (!b || q < *b) b = q;\n        }\n    assert(bool(a)\
    \ == bool(got.xor_pair));\n    assert(bool(b) == bool(got.difference_pair));\n\
    \    if (a) assert(*a == P(got.xor_pair->cost, got.xor_pair->first, got.xor_pair->second));\n\
    \    if (b) assert(*b == P(got.difference_pair->cost, got.difference_pair->first,\
    \ got.difference_pair->second));\n}\n\nint main() {\n    // Every multiset over\
    \ [0,6] with multiplicities 0/1/2, every value interval.\n    for (unsigned code\
    \ = 0; code < 2187; ++code) {\n        D ds;\n        std::map<U,U> counts;\n\
    \        auto num = code;\n        for (U k = 0; k < 7; ++k, num /= 3) {\n   \
    \         if (num % 3 != 0) counts[k] = num % 3;\n            ds.insert(k, num\
    \ % 3);\n        }\n        check(ds.all(), counts, 0, top);\n        for (U l\
    \ = 0; l <= 7; ++l) for (U r = l; r <= 7; ++r)\n            check(ds.query(l,r),\
    \ counts, l,r);\n    }\n\n    std::mt19937_64 gen(5363571);\n    for (unsigned\
    \ run = 0; run < 240; ++run) {\n        D ds;\n        std::map<U,U> counts;\n\
    \        for (unsigned i = 0; i < 110; ++i) {\n            const U key = (i %\
    \ 5 == 0) ? gen() : (i % 2 == 0 ? top - gen() % 24 : gen() % 24);\n          \
    \  const U f = gen() % 4;\n            if (i % 2 == 0 || gen() % 5 == 0) {\n \
    \               ds.insert(key, f);\n                if (f) counts[key] += f;\n\
    \            } else {\n                const auto it = counts.find(key);\n   \
    \             const bool can = f == 0 || (it != counts.end() && it->second >=\
    \ f);\n                assert(ds.erase(key, f) == can);\n                if (can\
    \ && f && !(it->second -= f)) counts.erase(it);\n            }\n            assert(ds.count(key)\
    \ == (counts.contains(key) ? counts.at(key) : 0));\n            if (i % 3 == 0)\
    \ check(ds.all(), counts, 0, top);\n            U l = (i % 2) ? gen() : gen()\
    \ % 25, r = (i % 3) ? gen() : top - gen() % 25;\n            if (i % 6 && r <\
    \ l) std::swap(l,r);\n            check(ds.query(l,r), counts, l,r);\n       \
    \     assert(ds.size() == ds.all().count);\n        }\n    }\n    D wide;\n  \
    \  wide.insert(0);\n    wide.insert(top);\n    assert(wide.all().xor_pair->cost\
    \ == top && wide.all().difference_pair->cost == top);\n    wide.insert(0, top\
    \ - 2);\n    assert(wide.size() == top);\n    assert(wide.query(0,0).count ==\
    \ top - 1 && wide.all().xor_pair->cost == 0);\n    try { wide.insert(27); assert(false);\
    \ }\n    catch (const std::overflow_error&) {}\n    assert(wide.size() == top);\n\
    \    assert(wide.erase(0, top - 1));\n    assert(!wide.all().xor_pair);\n    assert(wide.erase(top)\
    \ && wide.size() == 0);\n    assert(wide.erase(top, 0));\n\n    D large;\n   \
    \ const U n = 120000;\n    for (U i = 0; i < n; ++i) large.insert(i);\n    for\
    \ (U i = 0; i < n; i += 2) assert(large.erase(i));\n    for (U i = 1; i + 2 <\
    \ n; i += 2) {\n        const auto result = large.query(i,i+2);\n        assert(result.count\
    \ == 2 && result.xor_pair->cost == (i ^ (i+2)));\n        assert(result.difference_pair->cost\
    \ == 2 && result.difference_pair->first == i);\n    }\n    for (U i = n-1; i >\
    \ 1; i -= 2) assert(large.erase(i));\n    assert(large.size() == 1 && large.count(1)\
    \ == 1);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicClosestValuePair.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_closest_value_pair.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_closest_value_pair.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_closest_value_pair.cpp
- /library/tests/daily_dynamic_closest_value_pair.cpp.html
title: tests/daily_dynamic_closest_value_pair.cpp
---
