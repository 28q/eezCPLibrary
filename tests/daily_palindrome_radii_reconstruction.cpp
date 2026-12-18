#include "../daily/string/PalindromeRadiiReconstruction.hpp"
#include <cassert>
#include <random>
#include <utility>

using namespace eez::daily;
using I = std::size_t;
using Radius = std::vector<I>;
using Word = std::vector<std::int32_t>;

static std::pair<Radius,Radius> naive(const Word& w) {
    const I n = w.size();
    Radius a(n, 1), b(n);
    for (I i = 0; i < n; ++i) {
        while (a[i] <= i && a[i] < n - i && w[i - a[i]] == w[i + a[i]]) ++a[i];
        while (b[i] < i && b[i] < n - i && w[i - b[i] - 1] == w[i + b[i]]) ++b[i];
    }
    return {a, b};
}

// Direct all equal-pair constraints and boolean transitive closure; no mirroring or DSU.
static bool valid(const Radius& a, const Radius& b) {
    const I n = a.size();
    std::vector<std::uint64_t> same(n);
    for (I i = 0; i < n; ++i) same[i] = 1ULL << i;
    for (I i = 0; i < n; ++i) {
        if (!a[i] || a[i] > std::min(i + 1, n - i) || b[i] > std::min(i, n - i))
            return false;
        for (I k = 1; k < a[i]; ++k) {
            same[i-k] |= 1ULL << (i+k);
            same[i+k] |= 1ULL << (i-k);
        }
        for (I k = 0; k < b[i]; ++k) {
            same[i-k-1] |= 1ULL << (i+k);
            same[i+k] |= 1ULL << (i-k-1);
        }
    }
    for (I k = 0; k < n; ++k)
        for (I i = 0; i < n; ++i)
            if ((same[i] >> k) & 1ULL) same[i] |= same[k];
    for (I i = 0; i < n; ++i) {
        const I x = a[i], y = b[i];
        if (x <= i && x < n-i && ((same[i-x] >> (i+x)) & 1ULL)) return false;
        if (y < i && y < n-i && ((same[i-y-1] >> (i+y)) & 1ULL)) return false;
    }
    return true;
}

static void compare(const Radius& a, const Radius& b) {
    const auto got = reconstruct_palindrome_radii(a,b);
    assert(got.has_value() == valid(a,b));
    if (got) {
        auto [x,y] = naive(*got);
        assert(x == a && y == b);
    }
}

int main() {
    assert(reconstruct_palindrome_radii({}, {}) == Word{});
    assert(!reconstruct_palindrome_radii(Radius{1}, {}));
    assert(!reconstruct_palindrome_radii(Radius{0}, Radius{0}));
    assert(!reconstruct_palindrome_radii(Radius{1,2,1}, Radius{0,1,0}));
    for (I n = 1; n <= 7; ++n) {
        Radius a(n), b(n);
        const auto go = [&](auto&& self, I i) -> void {
            if (i == n) { compare(a,b); return; }
            for (a[i] = 1; a[i] <= std::min(i+1, n-i); ++a[i])
                for (b[i] = 0; b[i] <= std::min(i, n-i); ++b[i])
                    self(self, i+1);
        };
        go(go, 0);
    }

    std::mt19937 rng(450067);
    for (int t = 0; t < 13500; ++t) {
        const I n = rng() % 42 + 1;
        Word w(n);
        const unsigned alphabet = 1 + rng() % 10;
        for (auto& x : w) x = rng() % alphabet;
        auto [a,b] = naive(w);
        compare(a,b);
        for (unsigned mutations = 1 + rng() % 5; mutations > 0; --mutations) {
            const I i = rng() % n;
            if (rng() & 1) a[i] = 1 + rng() % std::min(i+1,n-i);
            else b[i] = rng() % (1 + std::min(i,n-i));
        }
        compare(a,b);
    }

    const I n = 500000;
    Word flat(n);
    const Manacher m(flat);
    assert(reconstruct_palindrome_radii(m.odd(), m.even()) == flat);
    for (I i = 0; i < n; ++i) flat[i] = i % 2;
    const Manacher alt(flat);
    assert(reconstruct_palindrome_radii(alt.odd(), alt.even()) == flat);
}
