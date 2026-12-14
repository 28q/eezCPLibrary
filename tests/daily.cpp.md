---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fastio.hpp
    title: daily/fastio.hpp
  - icon: ':warning:'
    path: daily/fps998.hpp
    title: daily/fps998.hpp
  - icon: ':warning:'
    path: daily/ntt998.hpp
    title: daily/ntt998.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/fastio.hpp: line 2: #pragma once found in a non-first line\n"
  code: "#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include \"../daily/fastio.hpp\"\n#include \"../daily/fps998.hpp\"\n\nnamespace\
    \ nt = eez::daily::ntt998;\nnamespace fps = eez::daily::fps998;\nusing nt::mint;\n\
    using nt::usize;\n\nstatic fps::poly naive(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    fps::poly r(a.size()\
    \ + b.size() - 1);\n    for (usize i = 0; i < a.size(); ++i)\n        for (usize\
    \ j = 0; j < b.size(); ++j) r[i+j] += a[i] * b[j];\n    return r;\n}\n\nint main()\
    \ {\n    assert(mint{-1}.val() == nt::mod - 1);\n    assert(mint{std::numeric_limits<std::int64_t>::min()}\
    \ == mint{532218398});\n    assert((nt::convolution_mod(std::vector<int>{-1, 2},\
    \ std::vector<unsigned>{3, 5})\n            == std::vector<int>{int(nt::mod -\
    \ 3), 1, 10}));\n    std::mt19937_64 rng(42);\n    for (usize n : {0, 1, 2, 31,\
    \ 32, 33, 63, 64, 65, 129, 257}) {\n        for (usize m : {0, 1, 32, 33, 65,\
    \ 137}) {\n            fps::poly a(n), b(m);\n            for (auto& x : a) x\
    \ = rng();\n            for (auto& x : b) x = rng();\n            assert(nt::convolution(a,\
    \ b) == naive(a, b));\n            assert(nt::square(a) == naive(a, a));\n   \
    \     }\n    }\n    for (usize n : {1, 3, 31, 63, 64, 65, 129, 257, 1000}) {\n\
    \        fps::poly f(n/2+1);\n        f[0] = 7;\n        for (usize i = 1; i <\
    \ f.size(); ++i) f[i] = rng();\n        auto product = naive(f, fps::inv(f, n));\n\
    \        assert(product[0] == 1);\n        for (usize i = 1; i < n; ++i) assert(product[i]\
    \ == 0);\n    }\n    assert(fps::inv({}, 0).empty());\n    try { (void)fps::inv({},\
    \ 1); assert(false); } catch (const std::invalid_argument&) {}\n    for (usize\
    \ d : {1, 2, 7, 33, 74}) {\n        fps::poly a(d+200), c(d);\n        for (usize\
    \ i = 0; i < d; ++i) a[i] = rng(), c[i] = rng();\n        for (usize i = d; i\
    \ < a.size(); ++i)\n            for (usize j = 0; j < d; ++j) a[i] += c[j] * a[i-1-j];\n\
    \        for (usize k : {usize{0}, d-1, d, d+1, d+17, d+199})\n            assert(fps::linear_recurrence(std::span{a}.first(d),\
    \ c, k) == a[k]);\n    }\n    constexpr auto k = std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(fps::linear_recurrence(fps::poly{7}, fps::poly{2}, k) == mint{7} *\
    \ mint{2}.pow(k));\n\n    auto* in = std::tmpfile();\n    auto* out = std::tmpfile();\n\
    \    assert(in && out);\n    const std::string large(40000, 'x');\n    std::fprintf(in,\
    \ \"%s -9223372036854775808 18446744073709551615 +17 2147483648 --1 bad 8\", large.c_str());\n\
    \    std::rewind(in);\n    {\n        eez::daily::fastio io(in, out);\n      \
    \  std::string word;\n        long long lo;\n        unsigned long long hi;\n\
    \        int v;\n        assert(io.read(word, lo, hi, v));\n        assert(word\
    \ == large && lo == std::numeric_limits<long long>::min()\n               && hi\
    \ == std::numeric_limits<unsigned long long>::max() && v == 17);\n        for\
    \ (int i = 0; i < 3; ++i) assert(!io.read(v) && v == 17);\n        assert(io.read(v)\
    \ && v == 8 && !io.read(v));\n        assert(io.print(word, \"ok\", lo, hi, v)\
    \ && io.flush());\n    }\n    std::rewind(out);\n    const std::string expected\
    \ = large + \" ok -9223372036854775808 18446744073709551615 8\\n\";\n    std::string\
    \ actual(expected.size(), '\\0');\n    assert(std::fread(actual.data(), 1, actual.size(),\
    \ out) == actual.size());\n    assert(actual == expected && std::fgetc(out) ==\
    \ EOF);\n    std::fclose(in);\n    std::fclose(out);\n}\n"
  dependsOn:
  - daily/fastio.hpp
  - daily/fps998.hpp
  - daily/ntt998.hpp
  isVerificationFile: false
  path: tests/daily.cpp
  requiredBy: []
  timestamp: '2026-12-14 18:36:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily.cpp
layout: document
redirect_from:
- /library/tests/daily.cpp
- /library/tests/daily.cpp.html
title: tests/daily.cpp
---
