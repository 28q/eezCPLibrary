---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/Smawk.hpp
    title: "SMAWK \u306B\u3088\u308B\u5168\u5358\u8ABF\u884C\u5217\u306E\u884C\u6700\
      \u9069\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ConvexKernelMin.hpp
    title: "\u975E\u7B49\u9593\u9694\u5EA7\u6A19\u3067\u306E\u51F8\u30AB\u30FC\u30CD\
      \u30EB\u6700\u5C0F\u5316\u3068 min-plus \u7573\u307F\u8FBC\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary
    links:
    - https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary
  bundledCode: "#line 1 \"verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary\"\
    \n#line 2 \"daily/convolution/ConvexKernelMin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ConvexKernelMin.hpp.html\n\
    #line 2 \"daily/algorithm/Smawk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/Smawk.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// better(row, candidate, incumbent)\
    \ is strict; equal columns favor the earliest.\n// For i<j and a<b, better(i,b,a)\
    \ must imply better(j,b,a).\ntemplate<class Better>\nstd::vector<std::size_t>\
    \ smawk(std::size_t rows, std::size_t cols, Better better) {\n    using Size =\
    \ std::size_t;\n    using List = std::vector<Size>;\n    if (!rows) return {};\n\
    \    if (!cols) throw std::invalid_argument(\"SMAWK needs a column for every row\"\
    );\n    List ans(rows), row_ids(rows), col_ids(cols);\n    std::iota(row_ids.begin(),\
    \ row_ids.end(), Size(0));\n    std::iota(col_ids.begin(), col_ids.end(), Size(0));\n\
    \    const auto solve = [&](const auto& self, const List& rr, const List& cc)\
    \ -> void {\n        if (rr.empty()) return;\n        List keep, odd;\n      \
    \  keep.reserve(std::min(rr.size(), cc.size()));\n        for (Size c : cc) {\n\
    \            while (!keep.empty() && better(rr[keep.size() - 1], c, keep.back()))\
    \ keep.pop_back();\n            if (keep.size() < rr.size()) keep.push_back(c);\n\
    \        }\n        odd.reserve(rr.size() / 2);\n        for (Size i = 1; i <\
    \ rr.size(); i += 2) odd.push_back(rr[i]);\n        self(self, odd, keep);\n \
    \       Size l = 0;\n        for (Size i = 0; i < rr.size(); i += 2) {\n     \
    \       Size r = keep.size() - 1;\n            if (i + 1 < rr.size()) {\n    \
    \            r = l;\n                while (r < keep.size() && keep[r] != ans[rr[i\
    \ + 1]]) ++r;\n                if (r == keep.size()) throw std::logic_error(\"\
    inconsistent SMAWK comparator\");\n            }\n            Size best = l;\n\
    \            for (Size j = l + 1; j <= r; ++j) if (better(rr[i], keep[j], keep[best]))\
    \ best = j;\n            ans[rr[i]] = keep[best];\n            l = r;\n      \
    \  }\n    };\n    solve(solve, row_ids, col_ids);\n    return ans;\n}\n\n} //\
    \ namespace eez::daily\n#line 6 \"daily/convolution/ConvexKernelMin.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#line 12\
    \ \"daily/convolution/ConvexKernelMin.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ ConvexKernelMinimum {\n    __int128_t value;\n    std::size_t source;\n    friend\
    \ bool operator==(const ConvexKernelMinimum&, const ConvexKernelMinimum&) = default;\n\
    };\n\nnamespace convex_kernel_detail {\nusing I = __int128_t;\nusing Size = std::size_t;\n\
    using Span = std::span<const std::int64_t>;\n\ninline void convex(Span kernel)\
    \ {\n    for (Size i = 2; i < kernel.size(); ++i)\n        if (I(kernel[i]) -\
    \ kernel[i - 1] < I(kernel[i - 1]) - kernel[i - 2])\n            throw std::invalid_argument(\"\
    convex kernel differences must be nondecreasing\");\n}\n\ntemplate<class Source,\
    \ class Target, class Output>\nvoid search(Span costs, Span kernel, Size rows,\
    \ I first, Source source, Target target, Output output) {\n    if (!rows || kernel.empty()\
    \ || costs.empty()) return;\n    const auto offset = [&](Size i, Size j) { return\
    \ I(target(i)) - I(source(j)) - first; };\n    const auto category = [&](I v)\
    \ {\n        if (v < 0) return 1;                   // Right of the valid interval.\n\
    \        return v < I(kernel.size()) ? 2 : 0;    // Valid, or left of that interval.\n\
    \    };\n    const auto value = [&](Size j, I v) { return I(costs[j]) + kernel[static_cast<Size>(v)];\
    \ };\n    const auto minima = smawk(rows, costs.size(), [&](Size row, Size a,\
    \ Size b) {\n        const I x = offset(row, a), y = offset(row, b);\n       \
    \ const int xa = category(x), ya = category(y);\n        if (xa != ya) return\
    \ xa > ya;\n        if (xa == 2) return value(a, x) < value(b, y);\n        //\
    \ A rightward preference among left-padding columns survives later rows.\n   \
    \     return xa == 0 && a > b;\n    });\n    for (Size row = 0; row < rows; ++row)\
    \ {\n        const Size j = minima[row];\n        const I x = offset(row, j);\n\
    \        if (category(x) == 2) output(row, ConvexKernelMinimum{value(j, x), j});\n\
    \    }\n}\n} // namespace convex_kernel_detail\n\ninline std::vector<std::optional<ConvexKernelMinimum>>\
    \ convex_kernel_min(\n    std::span<const std::int64_t> sources, std::span<const\
    \ std::int64_t> costs,\n    std::span<const std::int64_t> targets, std::span<const\
    \ std::int64_t> kernel,\n    std::int64_t first_offset) {\n    using namespace\
    \ convex_kernel_detail;\n    if (sources.size() != costs.size()) throw std::invalid_argument(\"\
    source and cost counts differ\");\n    if (!std::is_sorted(sources.begin(), sources.end())\
    \ ||\n        !std::is_sorted(targets.begin(), targets.end()))\n        throw\
    \ std::invalid_argument(\"convex kernel coordinates must be sorted\");\n    convex(kernel);\n\
    \    std::vector<std::optional<ConvexKernelMinimum>> result(targets.size());\n\
    \    search(costs, kernel, targets.size(), first_offset,\n           [&](Size\
    \ j) { return sources[j]; }, [&](Size i) { return targets[i]; },\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x; });\n    return result;\n}\n\ninline\
    \ std::vector<__int128_t> minplus_convex_arbitrary(\n    std::span<const std::int64_t>\
    \ convex_kernel, std::span<const std::int64_t> arbitrary) {\n    using namespace\
    \ convex_kernel_detail;\n    if (convex_kernel.empty() || arbitrary.empty()) return\
    \ {};\n    convex(convex_kernel);\n    if (convex_kernel.size() > std::numeric_limits<Size>::max()\
    \ - (arbitrary.size() - 1))\n        throw std::length_error(\"min-plus result\
    \ is too large\");\n    std::vector<I> result(convex_kernel.size() + (arbitrary.size()\
    \ - 1));\n    const auto coordinate = [](Size i) { return i; };\n    search(arbitrary,\
    \ convex_kernel, result.size(), 0, coordinate, coordinate,\n           [&](Size\
    \ i, ConvexKernelMinimum x) { result[i] = x.value; });\n    return result;\n}\n\
    \n} // namespace eez::daily\n#line 4 \"verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n, m;\n    if (!(std::cin >> n >> m)) return 0;\n    std::vector<std::int64_t>\
    \ a(n), b(m);\n    for (auto& x : a) std::cin >> x;\n    for (auto& x : b) std::cin\
    \ >> x;\n    const auto result = eez::daily::minplus_convex_arbitrary(a, b);\n\
    \    // This judge's input bound makes every sum fit in int64_t.\n    for (std::size_t\
    \ i = 0; i < result.size(); ++i)\n        std::cout << static_cast<std::int64_t>(result[i])\
    \ << (i + 1 == result.size() ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary\"\
    \n#include \"../../daily/convolution/ConvexKernelMin.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, m;\n    if (!(std::cin >> n >> m)) return\
    \ 0;\n    std::vector<std::int64_t> a(n), b(m);\n    for (auto& x : a) std::cin\
    \ >> x;\n    for (auto& x : b) std::cin >> x;\n    const auto result = eez::daily::minplus_convex_arbitrary(a,\
    \ b);\n    // This judge's input bound makes every sum fit in int64_t.\n    for\
    \ (std::size_t i = 0; i < result.size(); ++i)\n        std::cout << static_cast<std::int64_t>(result[i])\
    \ << (i + 1 == result.size() ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/convolution/ConvexKernelMin.hpp
  - daily/algorithm/Smawk.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
- /verify/verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp.html
title: verify/verify-yosupo-convolution/yosupo-min-plus-convolution-convex-arbitrary.test.cpp
---
