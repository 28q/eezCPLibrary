#include "../daily/convolution/subset_convolution.hpp"
#include <array>
#include <cassert>
#include <random>

using eez::daily::subset_convolution;

template<class F>
std::vector<F> naive(const std::vector<F>& a, const std::vector<F>& b) {
    std::vector<F> expected(a.size(), F(0));
    for (std::size_t s = 0; s < a.size(); ++s) {
        std::size_t t = s;
        while (true) {
            expected[s] += a[t] * b[s ^ t];
            if (!t) break;
            t = (t - 1) & s;
        }
    }
    return expected;
}

struct Mat {
    std::array<int, 4> a;
    Mat(int x) : a{x, 0, 0, x} {}
    Mat(std::array<int, 4> q) : a(q) {}
    Mat& operator+=(const Mat& b) {
        for (int i = 0; i < 4; ++i) a[i] = (a[i] + b.a[i]) % 5;
        return *this;
    }
    Mat& operator-=(const Mat& b) {
        for (int i = 0; i < 4; ++i) a[i] = (a[i] - b.a[i] + 5) % 5;
        return *this;
    }
    friend Mat operator*(const Mat& a, const Mat& b) {
        Mat c(0);
        for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j)
            for (int k = 0; k < 2; ++k)
                c.a[2*i+j] = (c.a[2*i+j] + a.a[2*i+k] * b.a[2*k+j]) % 5;
        return c;
    }
    friend bool operator==(const Mat&, const Mat&) = default;
};

int main() {
    assert(subset_convolution<int>({}, {}).empty());
    assert(subset_convolution<long long>({-7}, {3}) == std::vector<long long>{-21});
    auto rejects = [](auto f) {
        try { f(); } catch (const std::invalid_argument&) { return; }
        assert(false);
    };
    rejects([] { subset_convolution<int>({0, 0}, {0}); });
    rejects([] { subset_convolution<int>({}, {0}); });
    rejects([] { subset_convolution<int>({0, 0, 0}, {0, 0, 0}); });

    // This directly detects multiplication order reversal.
    Mat x(std::array<int, 4>{0, 1, 0, 0}), y(std::array<int, 4>{0, 0, 1, 0});
    assert(x*y != y*x);
    assert(subset_convolution<Mat>({x}, {y}) == std::vector<Mat>{x*y});

    std::mt19937 rng(297);
    for (int t = 0; t < 1600; ++t) {
        const int m = 1 << (rng() % 9);
        std::vector<long long> a(m), b(m);
        for (auto& v : a) v = int(rng() % 31) - 15;
        for (auto& v : b) v = int(rng() % 31) - 15;
        assert(subset_convolution(a, b) == naive(a, b));
        if (t % 10 == 0) assert(subset_convolution(a, a) == naive(a, a));
    }
    for (int t = 0; t < 700; ++t) {
        const int m = 1 << (rng() % 7);
        std::vector<Mat> a(m, 0), b(m, 0);
        for (auto& v : a) for (auto& z : v.a) z = rng() % 5;
        for (auto& v : b) for (auto& z : v.a) z = rng() % 5;
        assert(subset_convolution(a, b) == naive(a, b));
    }
}
