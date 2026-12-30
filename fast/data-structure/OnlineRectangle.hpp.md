---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/online_rectangle.cpp
    title: tests/online_rectangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OnlineRectangle.hpp
  bundledCode: "#line 2 \"fast/data-structure/OnlineRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineRectangle.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\nnamespace online_rectangle_detail\
    \ {\nusing Id = std::uint32_t;\n\ntemplate<class Cell>\nclass Pool {\n    // Power-of-two\
    \ pages preserve references across growth without doubling\n    // the entire\
    \ pool. Index zero is reserved for null.\n    static constexpr unsigned bits =\
    \ 12;\n    static constexpr Id page = Id(1) << bits;\n    std::vector<std::vector<Cell>>\
    \ pages_;\n    Cell empty_;\n    Id next_ = 1, free_ = 0, unused_ = 0;\n\npublic:\n\
    \    explicit Pool(Cell empty) : empty_(std::move(empty)) {}\n    Cell& operator[](Id\
    \ i) { return pages_[i >> bits][i & (page - 1)]; }\n    const Cell& operator[](Id\
    \ i) const { return pages_[i >> bits][i & (page - 1)]; }\n\n    void prepare(Id\
    \ count) {\n        if (count <= unused_) return;\n        const Id add = count\
    \ - unused_;\n        if (add > std::numeric_limits<Id>::max() - next_)\n    \
    \        throw std::length_error(\"online rectangle pool index exhausted\");\n\
    \        const std::size_t last = (next_ + add - 1) >> bits;\n        while (pages_.size()\
    \ <= last) pages_.emplace_back(page, empty_);\n    }\n\n    Id make(Cell value)\
    \ {\n        Id i;\n        if (free_) {\n            i = free_;\n           \
    \ free_ = (*this)[i].free_link();\n            --unused_;\n        } else i =\
    \ next_++;\n        (*this)[i] = std::move(value);\n        return i;\n    }\n\
    \n    void drop(Id i) {\n        (*this)[i] = empty_;\n        (*this)[i].free_link()\
    \ = free_;\n        free_ = i;\n        ++unused_;\n    }\n};\n} // namespace\
    \ online_rectangle_detail\n\n// Point assignments and closed rectangle folds over\
    \ a commutative monoid.\n// Coordinates need no registration, compression, or\
    \ arithmetic increments.\ntemplate<class Monoid>\nclass OnlineRectangle {\npublic:\n\
    \    using value_type = typename Monoid::value_type;\n    using coordinate_type\
    \ = std::int64_t;\n\nprivate:\n    using T = value_type;\n    using I = coordinate_type;\n\
    \    using U = std::uint64_t;\n    using Id = online_rectangle_detail::Id;\n \
    \   // Split the upper 16 bits into 8 radix-4 digits, and the rest into\n    //\
    \ 12 radix-16 digits. This trades a few cells for fewer query fragments.\n   \
    \ static constexpr int depth = 20;\n    struct Point {\n        U x;\n       \
    \ I y;\n        T value;\n        U priority;\n        Id free = 0;\n        Id&\
    \ free_link() { return free; }\n    };\n    struct Inner {\n        T aggregate;\n\
    \        Id point, left = 0, right = 0;\n        Id& free_link() { return left;\
    \ }\n    };\n    struct Outer {\n        Id child = 0, sibling = 0, tree = 0;\n\
    \        unsigned char digit = 0;\n        Id& free_link() { return child; }\n\
    \    };\n    struct Prefixes {\n        std::array<Id, depth + 1> node{};\n  \
    \      std::array<Id, depth> previous{};\n        int last = 0;\n    };\n    enum\
    \ class Edit { insert, replace, erase };\n    static constexpr bool prune = []\
    \ {\n        if constexpr (requires { Monoid::idempotent; }) return bool(Monoid::idempotent);\n\
    \        else return false;\n    }();\n\n    Monoid op_;\n    T identity_;\n \
    \   U random_;\n    online_rectangle_detail::Pool<Point> points_;\n    online_rectangle_detail::Pool<Inner>\
    \ inner_;\n    online_rectangle_detail::Pool<Outer> outer_;\n    Id root_;\n \
    \   std::size_t count_ = 0;\n\n    static U encode(I x) { return static_cast<U>(x)\
    \ ^ (U(1) << 63); }\n    static int width(int bits) { return bits > 48 ? 2 : 4;\
    \ }\n\n    static U random_seed() {\n        std::random_device entropy;\n   \
    \     return (U(entropy()) << 32) ^ entropy();\n    }\n\n    U next_priority()\
    \ {\n        U z = (random_ += 0x9e3779b97f4a7c15ULL);\n        z = (z ^ (z >>\
    \ 30)) * 0xbf58476d1ce4e5b9ULL;\n        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \        return z ^ (z >> 31);\n    }\n\n    static bool before(U x, I y, const\
    \ Point& q) {\n        return y != q.y ? y < q.y : x < q.x;\n    }\n\n    bool\
    \ higher(Id i, Id j) const {\n        return points_[inner_[i].point].priority\
    \ > points_[inner_[j].point].priority;\n    }\n\n    const T& aggregate(Id i)\
    \ const { return i ? inner_[i].aggregate : identity_; }\n\n    void pull(Id i)\
    \ {\n        auto& z = inner_[i];\n        z.aggregate = op_.combine(op_.combine(aggregate(z.left),\
    \ points_[z.point].value),\n                                  aggregate(z.right));\n\
    \    }\n\n    Id join(Id a, Id b) {\n        if (!a || !b) return a ? a : b;\n\
    \        if (higher(a, b)) {\n            inner_[a].right = join(inner_[a].right,\
    \ b);\n            pull(a);\n            return a;\n        }\n        inner_[b].left\
    \ = join(a, inner_[b].left);\n        pull(b);\n        return b;\n    }\n\n \
    \   Id edit(Id i, Id k, Edit mode) {\n        if (!i) return inner_.make({points_[k].value,\
    \ k});\n        auto& z = inner_[i];\n        if (z.point == k) {\n          \
    \  if (mode == Edit::erase) {\n                const Id replacement = join(z.left,\
    \ z.right);\n                inner_.drop(i);\n                return replacement;\n\
    \            }\n            pull(i);\n            return i;\n        }\n     \
    \   const auto& p = points_[k];\n        if (before(p.x, p.y, points_[z.point]))\
    \ {\n            const Id h = z.left = edit(z.left, k, mode);\n            if\
    \ (h && higher(h, i)) {\n                z.left = inner_[h].right;\n         \
    \       inner_[h].right = i;\n                pull(i);\n                pull(h);\n\
    \                return h;\n            }\n        } else {\n            const\
    \ Id h = z.right = edit(z.right, k, mode);\n            if (h && higher(h, i))\
    \ {\n                z.right = inner_[h].left;\n                inner_[h].left\
    \ = i;\n                pull(i);\n                pull(h);\n                return\
    \ h;\n            }\n        }\n        pull(i);\n        return i;\n    }\n\n\
    \    Id find(Id i, U x, I y) const {\n        while (i) {\n            const auto&\
    \ z = inner_[i];\n            const auto& p = points_[z.point];\n            if\
    \ (p.x == x && p.y == y) return z.point;\n            i = before(x, y, p) ? z.left\
    \ : z.right;\n        }\n        return 0;\n    }\n\n    T bound(Id i, I limit,\
    \ bool upper) const {\n        T result = identity_;\n        while (i) {\n  \
    \          const auto& z = inner_[i];\n            const auto& p = points_[z.point];\n\
    \            if (upper ? p.y > limit : p.y < limit) i = upper ? z.left : z.right;\n\
    \            else {\n                result = op_.combine(result, op_.combine(p.value,\
    \ aggregate(upper ? z.left : z.right)));\n                i = upper ? z.right\
    \ : z.left;\n            }\n        }\n        return result;\n    }\n\n    T\
    \ by_y(Id i, I lo, I hi) const {\n        while (i) {\n            const auto&\
    \ z = inner_[i];\n            const auto& p = points_[z.point];\n            if\
    \ (p.y < lo) i = z.right;\n            else if (p.y > hi) i = z.left;\n      \
    \      else return op_.combine(p.value, op_.combine(bound(z.left, lo, false),\n\
    \                                                          bound(z.right, hi,\
    \ true)));\n        }\n        return identity_;\n    }\n\n    Prefixes locate(U\
    \ x) const {\n        Prefixes path;\n        path.node[0] = root_;\n        int\
    \ bits = 64;\n        for (int d = 0; d < depth; ++d) {\n            const int\
    \ w = width(bits);\n            bits -= w;\n            const auto digit = static_cast<unsigned\
    \ char>((x >> bits) & ((U(1) << w) - 1));\n            Id at = outer_[path.node[d]].child,\
    \ prev = 0;\n            while (at && outer_[at].digit < digit) {\n          \
    \      prev = at;\n                at = outer_[at].sibling;\n            }\n \
    \           path.previous[d] = prev;\n            if (!at || outer_[at].digit\
    \ != digit) break;\n            path.node[++path.last] = at;\n        }\n    \
    \    return path;\n    }\n\n    void complete(Prefixes& path, U x) {\n       \
    \ for (int d = path.last; d < depth; ++d) {\n            const int w = d < 8 ?\
    \ 2 : 4;\n            const int remaining = d < 8 ? 62 - 2*d : 44 - 4*(d-8);\n\
    \            const auto digit = static_cast<unsigned char>((x >> remaining) &\
    \ ((U(1) << w) - 1));\n            // Only the first missing digit can have existing\
    \ siblings.\n            const Id prev = d == path.last ? path.previous[d] : 0;\n\
    \            Id& link = prev ? outer_[prev].sibling : outer_[path.node[d]].child;\n\
    \            const Id fresh = outer_.make({0, link, 0, digit});\n            link\
    \ = fresh;\n            path.node[d+1] = fresh;\n        }\n    }\n\n    void\
    \ rect(Id i, U from, int bits, U lo, U hi, I yl, I yr, T& result) const {\n  \
    \      const U to = from | (bits == 64 ? ~U(0) : (U(1) << bits) - 1);\n      \
    \  if (to < lo || hi < from) return;\n        const Id tree = outer_[i].tree;\n\
    \        if (!tree) return;\n        // In a commutative idempotent monoid every\
    \ subset aggregate is\n        // absorbed whenever the full aggregate is absorbed.\n\
    \        if constexpr (prune) if (op_.combine(result, aggregate(tree)) == result)\
    \ return;\n        if (lo <= from && to <= hi) {\n            result = op_.combine(result,\
    \ by_y(tree, yl, yr));\n            return;\n        }\n        const int below\
    \ = bits - width(bits);\n        for (Id c = outer_[i].child; c; c = outer_[c].sibling)\
    \ {\n            const U first = from | (U(outer_[c].digit) << below);\n     \
    \       if (first > hi) break;\n            rect(c, first, below, lo, hi, yl,\
    \ yr, result);\n        }\n    }\n\npublic:\n    explicit OnlineRectangle(Monoid\
    \ op) : OnlineRectangle(std::move(op), random_seed()) {}\n\n    // Explicit seeds\
    \ allow reproducible runs. Use an unknown seed for inputs\n    // that could intentionally\
    \ try to make treaps skew.\n    OnlineRectangle(Monoid op, std::uint64_t seed)\n\
    \        : op_(std::move(op)), identity_(op_.identity()), random_(seed),\n   \
    \       points_(Point{0, 0, identity_, 0}), inner_(Inner{identity_, 0}), outer_(Outer{})\
    \ {\n        outer_.prepare(1);\n        root_ = outer_.make({});\n    }\n\n \
    \   std::size_t size() const { return count_; }\n\n    std::optional<T> get(I\
    \ x, I y) const {\n        const auto path = locate(encode(x));\n        if (path.last\
    \ != depth) return std::nullopt;\n        const Id point = find(outer_[path.node.back()].tree,\
    \ encode(x), y);\n        if (!point) return std::nullopt;\n        return points_[point].value;\n\
    \    }\n\n    void assign(I x, I y, T value) {\n        const U key = encode(x);\n\
    \        auto path = locate(key);\n        Id point = path.last == depth ? find(outer_[path.node.back()].tree,\
    \ key, y) : 0;\n        Edit mode = Edit::replace;\n        if (point) points_[point].value\
    \ = std::move(value);\n        else {\n            // Grow all cell pools before\
    \ changing the data structure.\n            points_.prepare(1);\n            inner_.prepare(depth\
    \ + 1);\n            outer_.prepare(depth - path.last);\n            complete(path,\
    \ key);\n            point = points_.make({key, y, std::move(value), next_priority()});\n\
    \            mode = Edit::insert;\n            ++count_;\n        }\n        for\
    \ (Id i : path.node) outer_[i].tree = edit(outer_[i].tree, point, mode);\n   \
    \ }\n\n    bool erase(I x, I y) {\n        const U key = encode(x);\n        const\
    \ auto path = locate(key);\n        if (path.last != depth) return false;\n  \
    \      const Id point = find(outer_[path.node.back()].tree, key, y);\n       \
    \ if (!point) return false;\n        for (Id i : path.node) outer_[i].tree = edit(outer_[i].tree,\
    \ point, Edit::erase);\n        points_.drop(point);\n        --count_;\n    \
    \    for (int d = depth; d > 0 && !outer_[path.node[d]].tree; --d) {\n       \
    \     const Id i = path.node[d], prev = path.previous[d - 1];\n            Id&\
    \ link = prev ? outer_[prev].sibling : outer_[path.node[d - 1]].child;\n     \
    \       link = outer_[i].sibling;\n            outer_.drop(i);\n        }\n  \
    \      return true;\n    }\n\n    // Both endpoints are inclusive. Reversed ranges\
    \ return identity.\n    T fold(I xl, I xr, I yl, I yr) const {\n        T result\
    \ = identity_;\n        if (xl <= xr && yl <= yr) rect(root_, 0, 64, encode(xl),\
    \ encode(xr), yl, yr, result);\n        return result;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OnlineRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineRectangle.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\nnamespace online_rectangle_detail\
    \ {\nusing Id = std::uint32_t;\n\ntemplate<class Cell>\nclass Pool {\n    // Power-of-two\
    \ pages preserve references across growth without doubling\n    // the entire\
    \ pool. Index zero is reserved for null.\n    static constexpr unsigned bits =\
    \ 12;\n    static constexpr Id page = Id(1) << bits;\n    std::vector<std::vector<Cell>>\
    \ pages_;\n    Cell empty_;\n    Id next_ = 1, free_ = 0, unused_ = 0;\n\npublic:\n\
    \    explicit Pool(Cell empty) : empty_(std::move(empty)) {}\n    Cell& operator[](Id\
    \ i) { return pages_[i >> bits][i & (page - 1)]; }\n    const Cell& operator[](Id\
    \ i) const { return pages_[i >> bits][i & (page - 1)]; }\n\n    void prepare(Id\
    \ count) {\n        if (count <= unused_) return;\n        const Id add = count\
    \ - unused_;\n        if (add > std::numeric_limits<Id>::max() - next_)\n    \
    \        throw std::length_error(\"online rectangle pool index exhausted\");\n\
    \        const std::size_t last = (next_ + add - 1) >> bits;\n        while (pages_.size()\
    \ <= last) pages_.emplace_back(page, empty_);\n    }\n\n    Id make(Cell value)\
    \ {\n        Id i;\n        if (free_) {\n            i = free_;\n           \
    \ free_ = (*this)[i].free_link();\n            --unused_;\n        } else i =\
    \ next_++;\n        (*this)[i] = std::move(value);\n        return i;\n    }\n\
    \n    void drop(Id i) {\n        (*this)[i] = empty_;\n        (*this)[i].free_link()\
    \ = free_;\n        free_ = i;\n        ++unused_;\n    }\n};\n} // namespace\
    \ online_rectangle_detail\n\n// Point assignments and closed rectangle folds over\
    \ a commutative monoid.\n// Coordinates need no registration, compression, or\
    \ arithmetic increments.\ntemplate<class Monoid>\nclass OnlineRectangle {\npublic:\n\
    \    using value_type = typename Monoid::value_type;\n    using coordinate_type\
    \ = std::int64_t;\n\nprivate:\n    using T = value_type;\n    using I = coordinate_type;\n\
    \    using U = std::uint64_t;\n    using Id = online_rectangle_detail::Id;\n \
    \   // Split the upper 16 bits into 8 radix-4 digits, and the rest into\n    //\
    \ 12 radix-16 digits. This trades a few cells for fewer query fragments.\n   \
    \ static constexpr int depth = 20;\n    struct Point {\n        U x;\n       \
    \ I y;\n        T value;\n        U priority;\n        Id free = 0;\n        Id&\
    \ free_link() { return free; }\n    };\n    struct Inner {\n        T aggregate;\n\
    \        Id point, left = 0, right = 0;\n        Id& free_link() { return left;\
    \ }\n    };\n    struct Outer {\n        Id child = 0, sibling = 0, tree = 0;\n\
    \        unsigned char digit = 0;\n        Id& free_link() { return child; }\n\
    \    };\n    struct Prefixes {\n        std::array<Id, depth + 1> node{};\n  \
    \      std::array<Id, depth> previous{};\n        int last = 0;\n    };\n    enum\
    \ class Edit { insert, replace, erase };\n    static constexpr bool prune = []\
    \ {\n        if constexpr (requires { Monoid::idempotent; }) return bool(Monoid::idempotent);\n\
    \        else return false;\n    }();\n\n    Monoid op_;\n    T identity_;\n \
    \   U random_;\n    online_rectangle_detail::Pool<Point> points_;\n    online_rectangle_detail::Pool<Inner>\
    \ inner_;\n    online_rectangle_detail::Pool<Outer> outer_;\n    Id root_;\n \
    \   std::size_t count_ = 0;\n\n    static U encode(I x) { return static_cast<U>(x)\
    \ ^ (U(1) << 63); }\n    static int width(int bits) { return bits > 48 ? 2 : 4;\
    \ }\n\n    static U random_seed() {\n        std::random_device entropy;\n   \
    \     return (U(entropy()) << 32) ^ entropy();\n    }\n\n    U next_priority()\
    \ {\n        U z = (random_ += 0x9e3779b97f4a7c15ULL);\n        z = (z ^ (z >>\
    \ 30)) * 0xbf58476d1ce4e5b9ULL;\n        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \        return z ^ (z >> 31);\n    }\n\n    static bool before(U x, I y, const\
    \ Point& q) {\n        return y != q.y ? y < q.y : x < q.x;\n    }\n\n    bool\
    \ higher(Id i, Id j) const {\n        return points_[inner_[i].point].priority\
    \ > points_[inner_[j].point].priority;\n    }\n\n    const T& aggregate(Id i)\
    \ const { return i ? inner_[i].aggregate : identity_; }\n\n    void pull(Id i)\
    \ {\n        auto& z = inner_[i];\n        z.aggregate = op_.combine(op_.combine(aggregate(z.left),\
    \ points_[z.point].value),\n                                  aggregate(z.right));\n\
    \    }\n\n    Id join(Id a, Id b) {\n        if (!a || !b) return a ? a : b;\n\
    \        if (higher(a, b)) {\n            inner_[a].right = join(inner_[a].right,\
    \ b);\n            pull(a);\n            return a;\n        }\n        inner_[b].left\
    \ = join(a, inner_[b].left);\n        pull(b);\n        return b;\n    }\n\n \
    \   Id edit(Id i, Id k, Edit mode) {\n        if (!i) return inner_.make({points_[k].value,\
    \ k});\n        auto& z = inner_[i];\n        if (z.point == k) {\n          \
    \  if (mode == Edit::erase) {\n                const Id replacement = join(z.left,\
    \ z.right);\n                inner_.drop(i);\n                return replacement;\n\
    \            }\n            pull(i);\n            return i;\n        }\n     \
    \   const auto& p = points_[k];\n        if (before(p.x, p.y, points_[z.point]))\
    \ {\n            const Id h = z.left = edit(z.left, k, mode);\n            if\
    \ (h && higher(h, i)) {\n                z.left = inner_[h].right;\n         \
    \       inner_[h].right = i;\n                pull(i);\n                pull(h);\n\
    \                return h;\n            }\n        } else {\n            const\
    \ Id h = z.right = edit(z.right, k, mode);\n            if (h && higher(h, i))\
    \ {\n                z.right = inner_[h].left;\n                inner_[h].left\
    \ = i;\n                pull(i);\n                pull(h);\n                return\
    \ h;\n            }\n        }\n        pull(i);\n        return i;\n    }\n\n\
    \    Id find(Id i, U x, I y) const {\n        while (i) {\n            const auto&\
    \ z = inner_[i];\n            const auto& p = points_[z.point];\n            if\
    \ (p.x == x && p.y == y) return z.point;\n            i = before(x, y, p) ? z.left\
    \ : z.right;\n        }\n        return 0;\n    }\n\n    T bound(Id i, I limit,\
    \ bool upper) const {\n        T result = identity_;\n        while (i) {\n  \
    \          const auto& z = inner_[i];\n            const auto& p = points_[z.point];\n\
    \            if (upper ? p.y > limit : p.y < limit) i = upper ? z.left : z.right;\n\
    \            else {\n                result = op_.combine(result, op_.combine(p.value,\
    \ aggregate(upper ? z.left : z.right)));\n                i = upper ? z.right\
    \ : z.left;\n            }\n        }\n        return result;\n    }\n\n    T\
    \ by_y(Id i, I lo, I hi) const {\n        while (i) {\n            const auto&\
    \ z = inner_[i];\n            const auto& p = points_[z.point];\n            if\
    \ (p.y < lo) i = z.right;\n            else if (p.y > hi) i = z.left;\n      \
    \      else return op_.combine(p.value, op_.combine(bound(z.left, lo, false),\n\
    \                                                          bound(z.right, hi,\
    \ true)));\n        }\n        return identity_;\n    }\n\n    Prefixes locate(U\
    \ x) const {\n        Prefixes path;\n        path.node[0] = root_;\n        int\
    \ bits = 64;\n        for (int d = 0; d < depth; ++d) {\n            const int\
    \ w = width(bits);\n            bits -= w;\n            const auto digit = static_cast<unsigned\
    \ char>((x >> bits) & ((U(1) << w) - 1));\n            Id at = outer_[path.node[d]].child,\
    \ prev = 0;\n            while (at && outer_[at].digit < digit) {\n          \
    \      prev = at;\n                at = outer_[at].sibling;\n            }\n \
    \           path.previous[d] = prev;\n            if (!at || outer_[at].digit\
    \ != digit) break;\n            path.node[++path.last] = at;\n        }\n    \
    \    return path;\n    }\n\n    void complete(Prefixes& path, U x) {\n       \
    \ for (int d = path.last; d < depth; ++d) {\n            const int w = d < 8 ?\
    \ 2 : 4;\n            const int remaining = d < 8 ? 62 - 2*d : 44 - 4*(d-8);\n\
    \            const auto digit = static_cast<unsigned char>((x >> remaining) &\
    \ ((U(1) << w) - 1));\n            // Only the first missing digit can have existing\
    \ siblings.\n            const Id prev = d == path.last ? path.previous[d] : 0;\n\
    \            Id& link = prev ? outer_[prev].sibling : outer_[path.node[d]].child;\n\
    \            const Id fresh = outer_.make({0, link, 0, digit});\n            link\
    \ = fresh;\n            path.node[d+1] = fresh;\n        }\n    }\n\n    void\
    \ rect(Id i, U from, int bits, U lo, U hi, I yl, I yr, T& result) const {\n  \
    \      const U to = from | (bits == 64 ? ~U(0) : (U(1) << bits) - 1);\n      \
    \  if (to < lo || hi < from) return;\n        const Id tree = outer_[i].tree;\n\
    \        if (!tree) return;\n        // In a commutative idempotent monoid every\
    \ subset aggregate is\n        // absorbed whenever the full aggregate is absorbed.\n\
    \        if constexpr (prune) if (op_.combine(result, aggregate(tree)) == result)\
    \ return;\n        if (lo <= from && to <= hi) {\n            result = op_.combine(result,\
    \ by_y(tree, yl, yr));\n            return;\n        }\n        const int below\
    \ = bits - width(bits);\n        for (Id c = outer_[i].child; c; c = outer_[c].sibling)\
    \ {\n            const U first = from | (U(outer_[c].digit) << below);\n     \
    \       if (first > hi) break;\n            rect(c, first, below, lo, hi, yl,\
    \ yr, result);\n        }\n    }\n\npublic:\n    explicit OnlineRectangle(Monoid\
    \ op) : OnlineRectangle(std::move(op), random_seed()) {}\n\n    // Explicit seeds\
    \ allow reproducible runs. Use an unknown seed for inputs\n    // that could intentionally\
    \ try to make treaps skew.\n    OnlineRectangle(Monoid op, std::uint64_t seed)\n\
    \        : op_(std::move(op)), identity_(op_.identity()), random_(seed),\n   \
    \       points_(Point{0, 0, identity_, 0}), inner_(Inner{identity_, 0}), outer_(Outer{})\
    \ {\n        outer_.prepare(1);\n        root_ = outer_.make({});\n    }\n\n \
    \   std::size_t size() const { return count_; }\n\n    std::optional<T> get(I\
    \ x, I y) const {\n        const auto path = locate(encode(x));\n        if (path.last\
    \ != depth) return std::nullopt;\n        const Id point = find(outer_[path.node.back()].tree,\
    \ encode(x), y);\n        if (!point) return std::nullopt;\n        return points_[point].value;\n\
    \    }\n\n    void assign(I x, I y, T value) {\n        const U key = encode(x);\n\
    \        auto path = locate(key);\n        Id point = path.last == depth ? find(outer_[path.node.back()].tree,\
    \ key, y) : 0;\n        Edit mode = Edit::replace;\n        if (point) points_[point].value\
    \ = std::move(value);\n        else {\n            // Grow all cell pools before\
    \ changing the data structure.\n            points_.prepare(1);\n            inner_.prepare(depth\
    \ + 1);\n            outer_.prepare(depth - path.last);\n            complete(path,\
    \ key);\n            point = points_.make({key, y, std::move(value), next_priority()});\n\
    \            mode = Edit::insert;\n            ++count_;\n        }\n        for\
    \ (Id i : path.node) outer_[i].tree = edit(outer_[i].tree, point, mode);\n   \
    \ }\n\n    bool erase(I x, I y) {\n        const U key = encode(x);\n        const\
    \ auto path = locate(key);\n        if (path.last != depth) return false;\n  \
    \      const Id point = find(outer_[path.node.back()].tree, key, y);\n       \
    \ if (!point) return false;\n        for (Id i : path.node) outer_[i].tree = edit(outer_[i].tree,\
    \ point, Edit::erase);\n        points_.drop(point);\n        --count_;\n    \
    \    for (int d = depth; d > 0 && !outer_[path.node[d]].tree; --d) {\n       \
    \     const Id i = path.node[d], prev = path.previous[d - 1];\n            Id&\
    \ link = prev ? outer_[prev].sibling : outer_[path.node[d - 1]].child;\n     \
    \       link = outer_[i].sibling;\n            outer_.drop(i);\n        }\n  \
    \      return true;\n    }\n\n    // Both endpoints are inclusive. Reversed ranges\
    \ return identity.\n    T fold(I xl, I xr, I yl, I yr) const {\n        T result\
    \ = identity_;\n        if (xl <= xr && yl <= yr) rect(root_, 0, 64, encode(xl),\
    \ encode(xr), yl, yr, result);\n        return result;\n    }\n};\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OnlineRectangle.hpp
  requiredBy:
  - tests/online_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OnlineRectangle.hpp
layout: document
title: "\u30AA\u30F3\u30E9\u30A4\u30F3\u4E8C\u6B21\u5143\u70B9\u4EE3\u5165\u30FB\u70B9\
  \u524A\u9664\u30FB\u9577\u65B9\u5F62\u96C6\u7D04"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 最初は点がありません。点 (x,y) に値を代入する操作と、点を削除する操作が与えられます。

### 求めるもの

- 照会ごとに、閉長方形 [xl,xr] × [yl,yr] 内に存在する点の値を集約します。たとえば総和を求めます。

## 制約（適用条件）

- 座標は符号付き 64 ビット。x・y とも事前登録は不要です。
- 集約は可換モノイド（和・最小値など）。空なら単位元を返します。
- 計算量は内部乱数への非適応を仮定した期待値です。最悪時の高速性は保証しません。

## API

- ヘッダー: `fast/data-structure/OnlineRectangle.hpp`
- 型: `eez::fast::OnlineRectangle<Monoid>`
- `OnlineRectangle(monoid)`: 空の集合を作ります。優先度生成のシードを内部で選びます。
  `OnlineRectangle(monoid, seed)` とすると `std::uint64_t` の固定シードで再現できます。
- `assign(x, y, value)`: 点を追加、または既存の点の値を置換します。
  単位元を代入しても点は存在し続けます。
- `erase(x, y) -> bool`: 点を削除します。存在しなければ `false` です。
- `get(x, y) -> std::optional<T>`: 現在の値を返します。存在しない点は `nullopt` です。
- `fold(xl, xr, yl, yr) -> T`: **閉区間** `[xl,xr] × [yl,yr]` 内の点を集約します。
  条件を満たす点がない場合や端点が逆順の場合は単位元です。
- `size() -> std::size_t`: 存在する点の数を返します。

`Monoid` は `value_type`、const で呼べる `identity()` と
`combine(const T&, const T&)` を提供してください。演算は結合的かつ可換で、
`identity()` は両側単位元です。逆元は必要ありません。
単位元・演算結果を含むすべての値は取り扱う型で正確に表現できるものとします。
値はコピー・ムーブ構築および代入ができる必要があります。
更新中の `combine` と値のコピー・ムーブ・代入は例外を送出しない前提です。
プールのページは新規挿入の変更前に確保しますが、値や演算が例外を送出した後に
壊れた更新状態から復帰する保証はありません。

最小値など、`combine(a,a)==a` を満たす場合だけ
`static constexpr bool idempotent = true` を指定できます。
この場合に限り `==` が必要で、現在の結果が部分木全体の集約を吸収するなら、
その部分集合を加えても結果が変わらないため、部分木を飛ばせます。
和などではこの指定をしないでください。

## 使用例

閉矩形内の点の値の和です。単位元と、点が存在しないことを区別できます。

```cpp
#include "fast/data-structure/OnlineRectangle.hpp"
#include <cassert>
#include <cstdint>

struct Sum {
    using value_type = std::int64_t;
    value_type identity() const { return 0; }
    value_type combine(value_type a, value_type b) const { return a + b; }
};

int main() {
    eez::fast::OnlineRectangle rect(Sum(), 42);
    rect.assign(-3, 8, 5);
    rect.assign(4, -2, 7);
    rect.assign(4, 8, 0);
    assert(rect.fold(-3, 4, -2, 8) == 12);
    assert(rect.get(4, 8) == 0 && !rect.get(0, 0));

    const bool removed = rect.erase(-3, 8);
    assert(removed && rect.fold(-3, 4, 8, 8) == 0);
    assert(rect.size() == 2);
}
```

## 仕組みと計算量

符号付き x を順序を保つビット表現に変換し、上位 16 bit は 4 分木、残りは 16 分木で管理します。
疎な子・兄弟リンクを使い、各 x 接頭辞の内部は `(y,x)` 順の treap です。
1 点は 21 個の内部セルに登録しますが、座標・値・優先度は 1 個の点レコードに共有します。
矩形分解で得た互いに素な x 区間ごとに y 範囲の集約を取り、`combine` でまとめます。
問い合わせは構造自体のセルを確保・変更しません。

接頭辞の深さを D（ここでは 20）、最大の分岐数を R（同 16）、点数を P とします。
優先度に対して入力が非適応的であるとき、代入・削除は期待 `O(DR + D log P)`、
点取得は期待 `O(DR + log P)`、矩形集約は期待 `O(DR log P)` です。
偏った treap では対数部分が線形になり、再帰の深さも線形になり得ます。
優先度は乱数で選ぶため、利用者が選べる固定シードに対して最悪時間を保証しません。

点レコードと内部セル、不要になった接頭辞はプール内で再利用します。
使用中セルは `O(PD)` ですが、ページは以前に必要になった容量を保持し、削除時に
OS へ返しません。セル番号が表現範囲を超える場合は `std::length_error` です。

両座標を事前に登録できる和の集約なら、登録座標を使う疎な二次元 Fenwick 木のほうが
実用的な場合があります。この型を採用する理由は、未知の座標と逆元不要の集約にあります。

## ローカル計測

20 万点を維持し、座標ペアの移動 2.5 万回（削除と挿入）、代入 2.5 万回、
広い x 範囲・狭い x 範囲の矩形問い合わせを各 2.5 万回実行しました。
値は符号付き 64 bit の最小値で、Linux の GCC C++20、`-O3 -mno-avx -mno-avx2` です。
枝刈りありは 3 シードの中央値、枝刈りなしは 1 回の実測です。

| 点・問い合わせの分布 | 枝刈り | ピーク RSS | 混合操作の合計 | 広い x の p50 / p95 |
| --- | --- | ---: | ---: | ---: |
| ランダムな x,y を移動 | あり | 約 151 MiB | 約 2.85 秒 | 32 / 63 µs |
| ランダムな x,y を移動 | なし | 約 151 MiB | 約 4.44 秒 | 72 / 153 µs |
| 対角線付近、y 範囲は細い | あり | 約 146 MiB | 約 1.61 秒 | 20 / 33 µs |
| 対角線付近、y 範囲は細い | なし | 約 146 MiB | 約 1.80 秒 | 21 / 36 µs |

枝刈りの効果は点・値・問い合わせの分布に依存します。
競技サイトの制限時間や最悪時の速度を保証するものではありません。

## 検証

自作テストでは単位元の代入・削除・再挿入、64 bit の端点、
枝刈りの有無を含む集約結果を確認しています。
別途 [Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum)
の公式生成データ 18 ケースを、加算を `get` と `assign` に置き換えて
ローカルで照合し、すべての出力が一致しました。
ただし、汎用の和で 9 秒を超えるケースもあり、問題の 5 秒制限内での通過は確認していません。
