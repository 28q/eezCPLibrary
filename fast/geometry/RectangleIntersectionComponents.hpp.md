---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/geometry/RectangleIntersectionPairs.hpp
    title: "\u4EA4\u308F\u308B\u9577\u65B9\u5F62\u306E\u7D44\u306E\u5217\u6319"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/rectangle_intersection_components.cpp
    title: benchmarks/rectangle_intersection_components.cpp
  - icon: ':warning:'
    path: tests/rectangle_intersection_components.cpp
    title: tests/rectangle_intersection_components.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/RectangleIntersectionComponents.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RectangleIntersectionComponents.hpp
  bundledCode: "#line 2 \"fast/geometry/RectangleIntersectionComponents.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/fast/geometry/RectangleIntersectionComponents.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleIntersectionPairs.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t leaves(std::size_t\
    \ n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <span>\n#line 11 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <type_traits>\n#line 14 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct IntersectionRectangle { std::int64_t xl,xr,yl,yr;\
    \ };\nenum class RectangleIntersectionMode { closed, positive_area };\n\n// emit(i,j)\
    \ with i<j. Stop with a false return from emit; void always continues.\ntemplate<class\
    \ Emit>\nbool enumerate_rectangle_intersections(std::span<const IntersectionRectangle>\
    \ boxes,Emit&& emit,\n        RectangleIntersectionMode mode=RectangleIntersectionMode::closed)\
    \ {\n    using Z=std::size_t;\n    using I=std::int64_t;\n    const bool strict=mode==RectangleIntersectionMode::positive_area;\n\
    \    std::vector<Z> by_x,by_y,pos(boxes.size());\n    by_x.reserve(boxes.size());\n\
    \    for (Z i=0;i<boxes.size();++i) {\n        auto b=boxes[i];\n        if (b.xl>b.xr\
    \ || b.yl>b.yr) throw std::invalid_argument(\"inverted rectangle\");\n       \
    \ if (!strict || (b.xl!=b.xr && b.yl!=b.yr)) by_x.push_back(i);\n    }\n    by_y=by_x;\n\
    \    std::sort(by_x.begin(),by_x.end(),[&](Z a,Z b) { return boxes[a].xl<boxes[b].xl;\
    \ });\n    std::sort(by_y.begin(),by_y.end(),[&](Z a,Z b) { return boxes[a].yl<boxes[b].yl;\
    \ });\n    for (Z i=0;i<by_y.size();++i) pos[by_y[i]]=i;\n\n    struct End { bool\
    \ active=false; I value=0; };\n    auto max=[](End a,End b) {\n        return\
    \ !a.active || (b.active && b.value>a.value)?b:a;\n    };\n    SegmentTree<End,decltype(max)>\
    \ active(by_y.size(),End{},max);\n    using Event=std::pair<I,Z>; // x-right,\
    \ y-rank\n    std::priority_queue<Event,std::vector<Event>,std::greater<>> expires;\n\
    \    auto beyond=[strict](I lo,I hi) { return strict?lo>=hi:lo>hi; };\n    for\
    \ (auto i:by_x) {\n        const auto b=boxes[i];\n        while (!expires.empty()\
    \ && beyond(b.xl,expires.top().first)) {\n            active.set(expires.top().second,End{});\n\
    \            expires.pop();\n        }\n        auto below=[&](End end) { return\
    \ !end.active || beyond(b.yl,end.value); };\n        for (Z y=0;;++y) {\n    \
    \        y=active.max_right(y,below);\n            if (y==by_y.size()) break;\n\
    \            const Z j=by_y[y];\n            if (beyond(boxes[j].yl,b.yr)) break;\n\
    \            const auto a=std::min(i,j), c=std::max(i,j);\n            if constexpr\
    \ (std::is_void_v<std::invoke_result_t<Emit&,Z,Z>>) std::invoke(emit,a,c);\n \
    \           else if (!std::invoke(emit,a,c)) return false;\n        }\n      \
    \  active.set(pos[i],End{true,b.yr});\n        expires.emplace(b.xr,pos[i]);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n#line 9 \"fast/geometry/RectangleIntersectionComponents.hpp\"\
    \n#include <numeric>\n#line 14 \"fast/geometry/RectangleIntersectionComponents.hpp\"\
    \n\nnamespace eez::fast {\n\nenum class RectangleComponentsBackend { automatic,\
    \ interval_tree, report_pairs };\n\nstruct RectangleIntersectionComponents {\n\
    \    std::vector<int> component_of; // least original index in the component\n\
    \    std::vector<std::pair<int, int>> forest_edges; // actual original intersecting\
    \ pairs\n    std::size_t component_count = 0;\n    RectangleComponentsBackend\
    \ backend = RectangleComponentsBackend::report_pairs;\n};\n\nnamespace rectangle_components_detail\
    \ {\n\nstruct Successor {\n    explicit Successor(int n) : d(std::uint32_t(n)),\
    \ last(n) {\n        std::iota(last.begin(), last.end(), 0);\n    }\n    int first(int\
    \ i) { return last[d.leader(i)]; }\n    void erase(int i) {\n        const int\
    \ b = first(i + 1);\n        d.merge(i, b);\n        last[d.leader(i)] = b;\n\
    \    }\n    eez::daily::UnionFind d;\n    std::vector<int> last;\n};\n\nstruct\
    \ Node {\n    int lo, hi;\n    std::vector<int> left_order, right_order;\n};\n\
    struct Cluster {\n    std::int64_t lo, hi;\n    int first, reaches;\n};\n\ntemplate<class\
    \ Link, class Done>\nvoid intervals(std::span<const eez::daily::IntersectionRectangle>\
    \ rect,\n               std::vector<int> live, bool strict, Link& link, Done&\
    \ done) {\n    using I = std::int64_t;\n    if (live.empty() || done()) return;\n\
    \    std::vector<I> ys;\n    ys.reserve(live.size() * 2);\n    for (int i : live)\
    \ {\n        ys.push_back(rect[i].yl);\n        ys.push_back(rect[i].yr);\n  \
    \  }\n    std::sort(ys.begin(), ys.end());\n    ys.erase(std::unique(ys.begin(),\
    \ ys.end()), ys.end());\n    std::vector<std::pair<int, int>> yr(rect.size());\n\
    \    for (int i : live) {\n        yr[i] = {\n            int(std::lower_bound(ys.begin(),\
    \ ys.end(), rect[i].yl) - ys.begin()),\n            int(std::lower_bound(ys.begin(),\
    \ ys.end(), rect[i].yr) - ys.begin()) + int(!strict)\n        };\n    }\n    auto\
    \ low_order = [&](int a, int b) {\n        return std::pair{rect[a].xl, a} < std::pair{rect[b].xl,\
    \ b};\n    };\n    auto high_order = [&](int a, int b) {\n        return std::pair{rect[a].xr,\
    \ a} < std::pair{rect[b].xr, b};\n    };\n    auto before_end = [strict](I a,\
    \ I b) { return strict ? a < b : a <= b; };\n    auto by_right = live;\n    std::sort(live.begin(),\
    \ live.end(), low_order);\n    std::sort(by_right.begin(), by_right.end(), high_order);\n\
    \    std::vector<Node> current, next;\n    current.push_back({0, int(ys.size())\
    \ - int(strict), std::move(live), std::move(by_right)});\n    std::vector<int>\
    \ last_cluster(rect.size());\n    std::vector<int> full;\n    std::vector<Cluster>\
    \ clusters;\n    for (; !current.empty() && !done(); current.swap(next), next.clear())\
    \ {\n        for (const auto& node : current) {\n            const auto full_here\
    \ = [&](int i) {\n                return yr[i].first <= node.lo && node.hi <=\
    \ yr[i].second;\n            };\n            full.clear();\n            clusters.clear();\n\
    \            for (int i : node.left_order) if (full_here(i)) {\n             \
    \   const auto& b = rect[i];\n                full.push_back(i);\n           \
    \     if (clusters.empty() || !before_end(b.xl, clusters.back().hi)) {\n     \
    \               clusters.push_back({b.xl, b.xr, i, i});\n                } else\
    \ {\n                    auto& c = clusters.back();\n                    link(c.reaches,\
    \ i);\n                    if (c.hi < b.xr) {\n                        c.hi =\
    \ b.xr;\n                        c.reaches = i;\n                    }\n     \
    \           }\n            }\n            if (!clusters.empty() && full.size()\
    \ < node.left_order.size()) {\n                int last = -1;\n              \
    \  for (int i : node.right_order) if (!full_here(i)) {\n                    while\
    \ (last + 1 < int(clusters.size())\n                           && before_end(clusters[last\
    \ + 1].lo, rect[i].xr)) ++last;\n                    last_cluster[i] = last;\n\
    \                }\n                int first = 0, p = 0, witness = -1;\n    \
    \            Successor skip(int(clusters.size()));\n                for (int i\
    \ : node.left_order) if (!full_here(i)) {\n                    const auto lo =\
    \ rect[i].xl;\n                    while (first < int(clusters.size()) && !before_end(lo,\
    \ clusters[first].hi))\n                        ++first;\n                   \
    \ while (p < int(full.size()) && rect[full[p]].xl <= lo) {\n                 \
    \       int j = full[p++];\n                        if (witness == -1 || rect[witness].xr\
    \ < rect[j].xr) witness = j;\n                    }\n                    const\
    \ int end = last_cluster[i];\n                    if (first > end) continue;\n\
    \                    link(i, witness >= 0 && before_end(lo, rect[witness].xr)\n\
    \                                ? witness : clusters[first].first);\n       \
    \             // Gaps already consumed by another partial rectangle connect\n\
    \                    // the same adjacent full clusters; no redundant edges needed.\n\
    \                    for (int j = skip.first(first); j < end; j = skip.first(j))\
    \ {\n                        link(i, clusters[j + 1].first);\n               \
    \         skip.erase(j);\n                    }\n                }\n         \
    \   }\n            if (done()) return;\n            if (node.hi - node.lo <= 1\
    \ || full.size() == node.left_order.size()) continue;\n            const int mid\
    \ = node.lo + (node.hi - node.lo) / 2;\n            Node a{node.lo, mid, {}, {}},\
    \ b{mid, node.hi, {}, {}};\n            auto distribute = [&](const std::vector<int>&\
    \ order, auto& left, auto& right) {\n                for (int i : order) if (!full_here(i))\
    \ {\n                    if (yr[i].first < mid) left.push_back(i);\n         \
    \           if (mid < yr[i].second) right.push_back(i);\n                }\n \
    \           };\n            distribute(node.left_order, a.left_order, b.left_order);\n\
    \            distribute(node.right_order, a.right_order, b.right_order);\n   \
    \         if (!a.left_order.empty()) next.push_back(std::move(a));\n         \
    \   if (!b.left_order.empty()) next.push_back(std::move(b));\n        }\n    }\n\
    }\n\n} // namespace rectangle_components_detail\n\n// Components of the implicit\
    \ intersection graph. The bounded reporting path\n// never stores all edges. In\
    \ automatic mode, 0 means the standard linear budget.\ninline RectangleIntersectionComponents\
    \ rectangle_intersection_components(\n    std::span<const eez::daily::IntersectionRectangle>\
    \ rect,\n    eez::daily::RectangleIntersectionMode mode = eez::daily::RectangleIntersectionMode::closed,\n\
    \    RectangleComponentsBackend backend = RectangleComponentsBackend::automatic,\n\
    \    std::size_t report_budget = 0\n) {\n    using Mode = eez::daily::RectangleIntersectionMode;\n\
    \    using Backend = RectangleComponentsBackend;\n    if (mode != Mode::closed\
    \ && mode != Mode::positive_area)\n        throw std::invalid_argument(\"invalid\
    \ rectangle intersection mode\");\n    if (backend != Backend::automatic && backend\
    \ != Backend::interval_tree\n                                      && backend\
    \ != Backend::report_pairs)\n        throw std::invalid_argument(\"invalid rectangle\
    \ components backend\");\n    if (rect.size() > std::size_t(std::numeric_limits<std::int32_t>::max())\
    \ / 2)\n        throw std::length_error(\"too many rectangle endpoints\");\n \
    \   const bool strict = mode == Mode::positive_area;\n    std::vector<int> live;\n\
    \    for (int i = 0; i < int(rect.size()); ++i) {\n        const auto& b = rect[i];\n\
    \        if (b.xl > b.xr || b.yl > b.yr) throw std::invalid_argument(\"inverted\
    \ rectangle\");\n        if (!strict || (b.xl < b.xr && b.yl < b.yr)) live.push_back(i);\n\
    \    }\n    RectangleIntersectionComponents out;\n    eez::daily::UnionFind d(std::uint32_t(rect.size()));\n\
    \    auto link = [&](int a, int b) {\n        if (d.merge(a, b)) out.forest_edges.emplace_back(std::min(a,\
    \ b), std::max(a, b));\n    };\n    const std::size_t needed = live.empty() ?\
    \ 0 : live.size() - 1;\n    auto done = [&] { return out.forest_edges.size() ==\
    \ needed; };\n    bool clipped = false;\n    if (!done() && backend != Backend::interval_tree)\
    \ {\n        if (report_budget == 0) {\n            constexpr auto lim = std::numeric_limits<std::size_t>::max();\n\
    \            report_budget = std::max(std::size_t(1024),\n                live.size()\
    \ > lim / 8 ? lim : live.size() * 8);\n        }\n        std::size_t seen = 0;\n\
    \        eez::daily::enumerate_rectangle_intersections(rect, [&](std::size_t a,\
    \ std::size_t b) {\n            if (backend == Backend::automatic && seen == report_budget)\
    \ {\n                clipped = true;\n                return false;\n        \
    \    }\n            if (backend == Backend::automatic) ++seen;\n            link(int(a),\
    \ int(b));\n            return !done();\n        }, mode);\n    }\n    if (clipped\
    \ || backend == Backend::interval_tree) {\n        out.backend = Backend::interval_tree;\n\
    \        rectangle_components_detail::intervals(rect, std::move(live), strict,\
    \ link, done);\n    }\n    out.component_count = d.component_count();\n    out.component_of.resize(rect.size());\n\
    \    std::vector<int> least(rect.size(), -1);\n    for (int i = 0; i < int(rect.size());\
    \ ++i) {\n        const int r = d.leader(i);\n        if (least[r] == -1) least[r]\
    \ = i;\n        out.component_of[i] = least[r];\n    }\n    return out;\n}\n\n\
    } // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RectangleIntersectionComponents.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/RectangleIntersectionComponents.hpp.html\n\
    #include \"../../daily/data-structure/UnionFind.hpp\"\n#include \"../../daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nenum class RectangleComponentsBackend\
    \ { automatic, interval_tree, report_pairs };\n\nstruct RectangleIntersectionComponents\
    \ {\n    std::vector<int> component_of; // least original index in the component\n\
    \    std::vector<std::pair<int, int>> forest_edges; // actual original intersecting\
    \ pairs\n    std::size_t component_count = 0;\n    RectangleComponentsBackend\
    \ backend = RectangleComponentsBackend::report_pairs;\n};\n\nnamespace rectangle_components_detail\
    \ {\n\nstruct Successor {\n    explicit Successor(int n) : d(std::uint32_t(n)),\
    \ last(n) {\n        std::iota(last.begin(), last.end(), 0);\n    }\n    int first(int\
    \ i) { return last[d.leader(i)]; }\n    void erase(int i) {\n        const int\
    \ b = first(i + 1);\n        d.merge(i, b);\n        last[d.leader(i)] = b;\n\
    \    }\n    eez::daily::UnionFind d;\n    std::vector<int> last;\n};\n\nstruct\
    \ Node {\n    int lo, hi;\n    std::vector<int> left_order, right_order;\n};\n\
    struct Cluster {\n    std::int64_t lo, hi;\n    int first, reaches;\n};\n\ntemplate<class\
    \ Link, class Done>\nvoid intervals(std::span<const eez::daily::IntersectionRectangle>\
    \ rect,\n               std::vector<int> live, bool strict, Link& link, Done&\
    \ done) {\n    using I = std::int64_t;\n    if (live.empty() || done()) return;\n\
    \    std::vector<I> ys;\n    ys.reserve(live.size() * 2);\n    for (int i : live)\
    \ {\n        ys.push_back(rect[i].yl);\n        ys.push_back(rect[i].yr);\n  \
    \  }\n    std::sort(ys.begin(), ys.end());\n    ys.erase(std::unique(ys.begin(),\
    \ ys.end()), ys.end());\n    std::vector<std::pair<int, int>> yr(rect.size());\n\
    \    for (int i : live) {\n        yr[i] = {\n            int(std::lower_bound(ys.begin(),\
    \ ys.end(), rect[i].yl) - ys.begin()),\n            int(std::lower_bound(ys.begin(),\
    \ ys.end(), rect[i].yr) - ys.begin()) + int(!strict)\n        };\n    }\n    auto\
    \ low_order = [&](int a, int b) {\n        return std::pair{rect[a].xl, a} < std::pair{rect[b].xl,\
    \ b};\n    };\n    auto high_order = [&](int a, int b) {\n        return std::pair{rect[a].xr,\
    \ a} < std::pair{rect[b].xr, b};\n    };\n    auto before_end = [strict](I a,\
    \ I b) { return strict ? a < b : a <= b; };\n    auto by_right = live;\n    std::sort(live.begin(),\
    \ live.end(), low_order);\n    std::sort(by_right.begin(), by_right.end(), high_order);\n\
    \    std::vector<Node> current, next;\n    current.push_back({0, int(ys.size())\
    \ - int(strict), std::move(live), std::move(by_right)});\n    std::vector<int>\
    \ last_cluster(rect.size());\n    std::vector<int> full;\n    std::vector<Cluster>\
    \ clusters;\n    for (; !current.empty() && !done(); current.swap(next), next.clear())\
    \ {\n        for (const auto& node : current) {\n            const auto full_here\
    \ = [&](int i) {\n                return yr[i].first <= node.lo && node.hi <=\
    \ yr[i].second;\n            };\n            full.clear();\n            clusters.clear();\n\
    \            for (int i : node.left_order) if (full_here(i)) {\n             \
    \   const auto& b = rect[i];\n                full.push_back(i);\n           \
    \     if (clusters.empty() || !before_end(b.xl, clusters.back().hi)) {\n     \
    \               clusters.push_back({b.xl, b.xr, i, i});\n                } else\
    \ {\n                    auto& c = clusters.back();\n                    link(c.reaches,\
    \ i);\n                    if (c.hi < b.xr) {\n                        c.hi =\
    \ b.xr;\n                        c.reaches = i;\n                    }\n     \
    \           }\n            }\n            if (!clusters.empty() && full.size()\
    \ < node.left_order.size()) {\n                int last = -1;\n              \
    \  for (int i : node.right_order) if (!full_here(i)) {\n                    while\
    \ (last + 1 < int(clusters.size())\n                           && before_end(clusters[last\
    \ + 1].lo, rect[i].xr)) ++last;\n                    last_cluster[i] = last;\n\
    \                }\n                int first = 0, p = 0, witness = -1;\n    \
    \            Successor skip(int(clusters.size()));\n                for (int i\
    \ : node.left_order) if (!full_here(i)) {\n                    const auto lo =\
    \ rect[i].xl;\n                    while (first < int(clusters.size()) && !before_end(lo,\
    \ clusters[first].hi))\n                        ++first;\n                   \
    \ while (p < int(full.size()) && rect[full[p]].xl <= lo) {\n                 \
    \       int j = full[p++];\n                        if (witness == -1 || rect[witness].xr\
    \ < rect[j].xr) witness = j;\n                    }\n                    const\
    \ int end = last_cluster[i];\n                    if (first > end) continue;\n\
    \                    link(i, witness >= 0 && before_end(lo, rect[witness].xr)\n\
    \                                ? witness : clusters[first].first);\n       \
    \             // Gaps already consumed by another partial rectangle connect\n\
    \                    // the same adjacent full clusters; no redundant edges needed.\n\
    \                    for (int j = skip.first(first); j < end; j = skip.first(j))\
    \ {\n                        link(i, clusters[j + 1].first);\n               \
    \         skip.erase(j);\n                    }\n                }\n         \
    \   }\n            if (done()) return;\n            if (node.hi - node.lo <= 1\
    \ || full.size() == node.left_order.size()) continue;\n            const int mid\
    \ = node.lo + (node.hi - node.lo) / 2;\n            Node a{node.lo, mid, {}, {}},\
    \ b{mid, node.hi, {}, {}};\n            auto distribute = [&](const std::vector<int>&\
    \ order, auto& left, auto& right) {\n                for (int i : order) if (!full_here(i))\
    \ {\n                    if (yr[i].first < mid) left.push_back(i);\n         \
    \           if (mid < yr[i].second) right.push_back(i);\n                }\n \
    \           };\n            distribute(node.left_order, a.left_order, b.left_order);\n\
    \            distribute(node.right_order, a.right_order, b.right_order);\n   \
    \         if (!a.left_order.empty()) next.push_back(std::move(a));\n         \
    \   if (!b.left_order.empty()) next.push_back(std::move(b));\n        }\n    }\n\
    }\n\n} // namespace rectangle_components_detail\n\n// Components of the implicit\
    \ intersection graph. The bounded reporting path\n// never stores all edges. In\
    \ automatic mode, 0 means the standard linear budget.\ninline RectangleIntersectionComponents\
    \ rectangle_intersection_components(\n    std::span<const eez::daily::IntersectionRectangle>\
    \ rect,\n    eez::daily::RectangleIntersectionMode mode = eez::daily::RectangleIntersectionMode::closed,\n\
    \    RectangleComponentsBackend backend = RectangleComponentsBackend::automatic,\n\
    \    std::size_t report_budget = 0\n) {\n    using Mode = eez::daily::RectangleIntersectionMode;\n\
    \    using Backend = RectangleComponentsBackend;\n    if (mode != Mode::closed\
    \ && mode != Mode::positive_area)\n        throw std::invalid_argument(\"invalid\
    \ rectangle intersection mode\");\n    if (backend != Backend::automatic && backend\
    \ != Backend::interval_tree\n                                      && backend\
    \ != Backend::report_pairs)\n        throw std::invalid_argument(\"invalid rectangle\
    \ components backend\");\n    if (rect.size() > std::size_t(std::numeric_limits<std::int32_t>::max())\
    \ / 2)\n        throw std::length_error(\"too many rectangle endpoints\");\n \
    \   const bool strict = mode == Mode::positive_area;\n    std::vector<int> live;\n\
    \    for (int i = 0; i < int(rect.size()); ++i) {\n        const auto& b = rect[i];\n\
    \        if (b.xl > b.xr || b.yl > b.yr) throw std::invalid_argument(\"inverted\
    \ rectangle\");\n        if (!strict || (b.xl < b.xr && b.yl < b.yr)) live.push_back(i);\n\
    \    }\n    RectangleIntersectionComponents out;\n    eez::daily::UnionFind d(std::uint32_t(rect.size()));\n\
    \    auto link = [&](int a, int b) {\n        if (d.merge(a, b)) out.forest_edges.emplace_back(std::min(a,\
    \ b), std::max(a, b));\n    };\n    const std::size_t needed = live.empty() ?\
    \ 0 : live.size() - 1;\n    auto done = [&] { return out.forest_edges.size() ==\
    \ needed; };\n    bool clipped = false;\n    if (!done() && backend != Backend::interval_tree)\
    \ {\n        if (report_budget == 0) {\n            constexpr auto lim = std::numeric_limits<std::size_t>::max();\n\
    \            report_budget = std::max(std::size_t(1024),\n                live.size()\
    \ > lim / 8 ? lim : live.size() * 8);\n        }\n        std::size_t seen = 0;\n\
    \        eez::daily::enumerate_rectangle_intersections(rect, [&](std::size_t a,\
    \ std::size_t b) {\n            if (backend == Backend::automatic && seen == report_budget)\
    \ {\n                clipped = true;\n                return false;\n        \
    \    }\n            if (backend == Backend::automatic) ++seen;\n            link(int(a),\
    \ int(b));\n            return !done();\n        }, mode);\n    }\n    if (clipped\
    \ || backend == Backend::interval_tree) {\n        out.backend = Backend::interval_tree;\n\
    \        rectangle_components_detail::intervals(rect, std::move(live), strict,\
    \ link, done);\n    }\n    out.component_count = d.component_count();\n    out.component_of.resize(rect.size());\n\
    \    std::vector<int> least(rect.size(), -1);\n    for (int i = 0; i < int(rect.size());\
    \ ++i) {\n        const int r = d.leader(i);\n        if (least[r] == -1) least[r]\
    \ = i;\n        out.component_of[i] = least[r];\n    }\n    return out;\n}\n\n\
    } // namespace eez::fast\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  - daily/geometry/RectangleIntersectionPairs.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: fast/geometry/RectangleIntersectionComponents.hpp
  requiredBy:
  - tests/rectangle_intersection_components.cpp
  - benchmarks/rectangle_intersection_components.cpp
  timestamp: '2026-12-22 14:09:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/RectangleIntersectionComponents.hpp
layout: document
title: "\u9577\u65B9\u5F62\u306E\u4EA4\u5DEE\u30B0\u30E9\u30D5\u306E\u9023\u7D50\u6210\
  \u5206\u3068\u5168\u57DF\u68EE"
---

## 問題

軸に平行な長方形が $N$ 個与えられる。各長方形を頂点とし、交差する2つの長方形を辺で結ぶ。このグラフの連結成分を求め、実際に交差するペアだけからなる全域森を返す。

交差の定義は選択できる。閉区間モードでは辺・角での接触も含み、点や線分に退化した長方形も頂点として扱う。正の面積モードでは、重なりの面積が正のときだけ辺を張り、退化入力は孤立頂点にする。

## API

`R = eez::daily::IntersectionRectangle`、`M = eez::daily::RectangleIntersectionMode`、`B = eez::fast::RectangleComponentsBackend` とする。

| 項目 | 意味 |
| --- | --- |
| `R{xl,xr,yl,yr}` | 横・縦それぞれの符号付き64ビット端点。 |
| `rectangle_intersection_components(rect,mode,backend,report_budget)` | `eez::fast` 内の関数。既定値は `M::closed, B::automatic, 0`。 |
| `M::closed / M::positive_area` | 接触を含む / 正の面積の重なりだけ。 |
| `result.component_of[i]` | 頂点 `i` が属する連結成分の、最も小さい元の入力番号。 |
| `result.component_count` | 連結成分の個数。 |
| `result.forest_edges` | 全域森の辺。各ペアは、実際に重なる元の入力番号2つ。 |
| `result.backend` | 選ばれた方式（`report_pairs` または `interval_tree`）。 |

`B::automatic` では、まず交差ペアを逐次列挙し、予算を超えた場合だけ区間木方式へ切り替える。途中で見つかった全域森は保持する。予算は成功した併合の回数ではなく、調べた交差ペアの数。0なら、有効な長方形数を $V$ として $\max(1024,8V)$。密だと分かっていれば `B::interval_tree` で列挙を省略できる。少数と分かっていれば `B::report_pairs` で列挙だけを行う。固定方式では予算を使わない。

端点が逆順なら `std::invalid_argument`。長方形数は `INT32_MAX / 2` 以下。座標そのものの加減算は使わない。全域森は一意とは限らないが、成分の代表番号は変わらない。

## 計算量と仕組み

長方形数 $N\ge2$、実際の交差ペア数 $X$ とする。長方形が高々1個なら時間・領域は定数。交差の列挙だけを使う場合、時間は $O((N+X)\log N)$。ペアを全て保存せず、見つけた順に Union-Find に渡す。

区間木方式の時間は $O(N\log N\alpha(N))$、追加領域は $O(N)$。$\alpha$ は Union-Find の逆 Ackermann 関数。自動選択では設定した予算を $B$ として、切り替え前に $O((N+\min(X,B))\log N)$ の時間を使う。既定予算は $O(N)$。

縦座標の区間木の各節点で、その区間を全部覆う長方形と、区間の一部だけに入る長方形を分ける。全部覆う長方形同士や、全部覆う長方形と一部に入る長方形の交差は、横座標だけで判定できる。交差する2つの長方形には、必ず両方が訪れ、片方が全部を覆う節点がある。

節点ごとに、全部覆う長方形の横区間を一掃して、横方向の連結成分を求める。一部に入る長方形が交差するのは、その連続した列。列内の隣接成分を初めて結ぶときだけ辺を追加し、削除可能な後続要素検索で済んだ箇所を飛ばす。実際に重なる長方形を辺の端点に選ぶため、Union-Find の代表点が離れていても誤った辺を返さない。区間木は深さごとに処理し、前の深さの配列を保持しない。

## 使用例

~~~cpp
#include "fast/geometry/RectangleIntersectionComponents.hpp"
#include <cassert>
#include <vector>
int main() {
    using R = eez::daily::IntersectionRectangle;
    using M = eez::daily::RectangleIntersectionMode;
    std::vector<R> rects{ {0, 2, 0, 2}, {2, 4, 1, 3}, {7, 8, 0, 1}};
    auto closed = eez::fast::rectangle_intersection_components(rects, M::closed);
    auto area = eez::fast::rectangle_intersection_components(rects, M::positive_area);
    assert(closed.component_count == 2 && closed.component_of[1] == 0);
    assert(closed.forest_edges.size() == 1);
    assert(area.component_count == 3 && area.forest_edges.empty());
}
~~~

## 実測

`benchmarks/rectangle_intersection_components.cpp` で、既存の出力依存の交差列挙と Union-Find の組合せを比較した。GCC 14、`-O3 -mno-avx -mno-avx2`、全て前処理込みの交互5回の中央値。各方式で全成分ラベルが一致することを確認した。

| 入力 | 逐次列挙 | 自動選択 | 区間木固定 |
| --- | ---: | ---: | ---: |
| 12,000長方形、互いに別の密な2群（1,800万交差） | 385.76 ms | 13.53 ms | 8.75 ms |
| 19,000長方形、端点をずらした密な2群 | 2,292.85 ms | 91.69 ms | 79.61 ms |
| 48,000長方形、横方向に互いに離れている | 22.68 ms | 20.57 ms | 63.44 ms |
| 48,000長方形、隣同士だけが交差する鎖 | 29.12 ms | 30.54 ms | 53.19 ms |

疎な入力では区間木の構築が割高になる。列挙の試行は密な入力で多少の負担になるが、自動選択なら疎な入力でその構築を避けられる。

## 参考文献

- [Imai–Asano, Finding the connected components and a maximum clique of an intersection graph of rectangles in the plane (1983)](https://doi.org/10.1016/0196-6774(83)90012-3)。長方形の連結成分には $O(N\log N)$ の既知アルゴリズムがある。ここでは全域森の実辺を生成する区間木方式を使う。
