#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
// Check that the categorized headers and former include paths coexist.
#include "../daily/convolution/ntt998.hpp"
#include "../daily/data-structure/UnionFind.hpp"
#include "../daily/io/fastio.hpp"
#include "../daily/fastio.hpp"
#include "../daily/fps998.hpp"
#include "../daily/ntt998.hpp"
#include "../data-structure/UnionFind.hpp"
#include "../daily/fps/fps998.hpp"

namespace nt = eez::daily::ntt998;
namespace fps = eez::daily::fps998;
using nt::mint;
using nt::usize;

static fps::poly naive(std::span<const mint> a, std::span<const mint> b) {
    if (a.empty() || b.empty()) return {};
    fps::poly r(a.size() + b.size() - 1);
    for (usize i = 0; i < a.size(); ++i)
        for (usize j = 0; j < b.size(); ++j) r[i+j] += a[i] * b[j];
    return r;
}

int main() {
    UnionFind dsu(3);
    assert(dsu.merge(0,1) && dsu.same(0,1) && !dsu.same(0,2));
    assert(mint{-1}.val() == nt::mod - 1);
    assert(mint{std::numeric_limits<std::int64_t>::min()} == mint{532218398});
    assert((nt::convolution_mod(std::vector<int>{-1, 2}, std::vector<unsigned>{3, 5})
            == std::vector<int>{int(nt::mod - 3), 1, 10}));
    std::mt19937_64 rng(42);
    for (usize n : {0, 1, 2, 31, 32, 33, 63, 64, 65, 129, 257}) {
        for (usize m : {0, 1, 32, 33, 65, 137}) {
            fps::poly a(n), b(m);
            for (auto& x : a) x = rng();
            for (auto& x : b) x = rng();
            assert(nt::convolution(a, b) == naive(a, b));
            assert(nt::square(a) == naive(a, a));
        }
    }
    for (usize n : {1, 3, 31, 63, 64, 65, 129, 257, 1000}) {
        fps::poly f(n/2+1);
        f[0] = 7;
        for (usize i = 1; i < f.size(); ++i) f[i] = rng();
        auto product = naive(f, fps::inv(f, n));
        assert(product[0] == 1);
        for (usize i = 1; i < n; ++i) assert(product[i] == 0);
    }
    assert(fps::inv({}, 0).empty());
    try { (void)fps::inv({}, 1); assert(false); } catch (const std::invalid_argument&) {}
    for (usize d : {1, 2, 7, 33, 74}) {
        fps::poly a(d+200), c(d);
        for (usize i = 0; i < d; ++i) a[i] = rng(), c[i] = rng();
        for (usize i = d; i < a.size(); ++i)
            for (usize j = 0; j < d; ++j) a[i] += c[j] * a[i-1-j];
        for (usize k : {usize{0}, d-1, d, d+1, d+17, d+199})
            assert(fps::linear_recurrence(std::span{a}.first(d), c, k) == a[k]);
    }
    constexpr auto k = std::numeric_limits<std::uint64_t>::max();
    assert(fps::linear_recurrence(fps::poly{7}, fps::poly{2}, k) == mint{7} * mint{2}.pow(k));

    auto* in = std::tmpfile();
    auto* out = std::tmpfile();
    assert(in && out);
    const std::string large(40000, 'x');
    std::fprintf(in, "%s -9223372036854775808 18446744073709551615 +17 2147483648 --1 bad 8", large.c_str());
    std::rewind(in);
    {
        eez::daily::fastio io(in, out);
        std::string word;
        long long lo;
        unsigned long long hi;
        int v;
        assert(io.read(word, lo, hi, v));
        assert(word == large && lo == std::numeric_limits<long long>::min()
               && hi == std::numeric_limits<unsigned long long>::max() && v == 17);
        for (int i = 0; i < 3; ++i) assert(!io.read(v) && v == 17);
        assert(io.read(v) && v == 8 && !io.read(v));
        assert(io.print(word, "ok", lo, hi, v) && io.flush());
    }
    std::rewind(out);
    const std::string expected = large + " ok -9223372036854775808 18446744073709551615 8\n";
    std::string actual(expected.size(), '\0');
    assert(std::fread(actual.data(), 1, actual.size(), out) == actual.size());
    assert(actual == expected && std::fgetc(out) == EOF);
    std::fclose(in);
    std::fclose(out);
}
