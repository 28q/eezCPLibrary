#include "../daily/data-structure/DynamicBitset.hpp"

#include <cassert>
#include <random>
#include <utility>

using Bits = eez::daily::DynamicBitset;
using Size = std::size_t;
using Model = std::vector<int>;

static void check(const Bits& b, const Model& a) {
    const Size n = a.size();
    assert(b.size() == n && b.empty() == a.empty());
    Size ones = 0, last = n;
    for (Size i = 0; i < n; ++i) {
        assert(b.test(i) == a[i] && b[i] == a[i]);
        assert(b.find_prev(i) == last);
        if (a[i]) ++ones, last = i;
    }
    assert(b.find_last() == last && b.find_prev(n) == last);
    Size next = n;
    for (Size i = n; i > 0; --i) {
        assert(b.find_next(i - 1) == next);
        if (a[i - 1]) next = i - 1;
    }
    assert(b.find_first() == next && b.find_next(n) == n);
    assert(b.count() == ones && b.count(0, n) == ones);
    assert(b.all() == (ones == n) && b.none() == !ones && b.any() == (ones != 0));
    assert(Bits(b.to_string()) == b);
}

template<class Exception, class F>
static void rejects(F f) {
    try { f(); } catch (const Exception&) { return; }
    assert(false);
}

int main() {
    Bits x("10010");
    assert(x[1] && !x[0] && x.to_string() == "10010");
    x[0] = x[1];
    x[1] = x[2];
    x[3].flip();
    assert(x.to_string() == "11001");
    assert(x != Bits(6));
    rejects<std::invalid_argument>([] { Bits bad("10a"); });
    rejects<std::invalid_argument>([&] { x |= Bits(6); });
    rejects<std::invalid_argument>([&] { x &= Bits(); });
    rejects<std::invalid_argument>([&] { x ^= Bits(1); });
    rejects<std::invalid_argument>([&] { x.count_and(Bits(4)); });
    rejects<std::out_of_range>([&] { x.set(5); });
    rejects<std::out_of_range>([&] { x.test(5); });
    rejects<std::out_of_range>([&] { x.count(2, 1); });
    rejects<std::out_of_range>([&] { x.count(0, 6); });

    std::mt19937 rng(777);
    for (Size n : {0, 1, 2, 63, 64, 65, 127, 128, 129, 191, 257}) {
        Bits b(n), c(n);
        Model a(n), d(n);
        check(b, a);
        check(b.set(), Model(n, 1));
        check(b.flip(), a);
        for (Size i = 0; i < n; ++i) {
            a[i] = rng() % 2;
            d[i] = rng() % 2;
            b.set(i, a[i]);
            c[i] = d[i];
        }
        check(b, a);
        Model tmp(n);
        for (Size i = 0; i < n; ++i) tmp[i] = a[i] & d[i];
        check(b & c, tmp);
        assert(b.count_and(c) == (b & c).count());
        for (Size i = 0; i < n; ++i) tmp[i] = a[i] | d[i];
        check(b | c, tmp);
        for (Size i = 0; i < n; ++i) tmp[i] = a[i] ^ d[i];
        check(b ^ c, tmp);
        for (Size i = 0; i < n; ++i) tmp[i] = !a[i];
        check(~b, tmp);
        for (Size l = 0; l <= n; ++l) {
            Size cnt = 0;
            for (Size r = l; r <= n; ++r) {
                assert(b.count(l, r) == cnt);
                if (r < n) cnt += a[r];
            }
        }
        for (Size k = 0; k <= n + 65; ++k) {
            Model left(n), right(n);
            for (Size i = k; i < n; ++i) left[i] = a[i - k], right[i - k] = a[i];
            check(b << k, left);
            check(b >> k, right);
            for (Size i = 0; i < n; ++i) left[i] |= a[i], right[i] |= a[i];
            check(Bits(b).or_shift_left(k), left);
            check(Bits(b).or_shift_right(k), right);
        }
        assert((b << Size(-1)).none() && (b >> Size(-1)).none());
        check(c ^= c, Model(n));
        check(b.reset(), Model(n));
    }

    Bits b;
    Model a;
    for (int t = 0; t < 5000; ++t) {
        const Size n = rng() % 301;
        const bool value = rng() % 2;
        b.resize(n, value);
        a.resize(n, value);
        if (n) {
            const Size i = rng() % n, j = rng() % n;
            b.flip(i).reset(j);
            a[i] ^= 1;
            a[j] = 0;
        }
        check(b, a);
    }
    Bits dp(257);
    dp[0] = true;
    for (int w : {3, 61, 64, 129}) dp.or_shift_left(w);
    assert(dp[128] && dp[193] && !dp[6] && dp.count() == 13);
}
