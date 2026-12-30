#include "../fast/fps/MatrixSeries.hpp"
#include <cassert>
#include <random>
using namespace eez::fps998;

static std::mt19937 rng(37037);
static SeriesMatrix random_matrix(usize h, usize w, usize n) {
    SeriesMatrix a(h, std::vector<poly>(w));
    for (auto& row : a) for (auto& f : row) {
        f.resize(rng() % (n+5));
        for (auto& x : f) x = rng();
    }
    return a;
}
static poly mul(const poly& a, const poly& b, usize n) {
    poly c(n);
    for (usize i = 0; i < std::min(a.size(), n); ++i)
        for (usize j = 0; j < std::min(b.size(), n-i); ++j) c[i+j] += a[i]*b[j];
    return c;
}
static SeriesMatrix naive(const SeriesMatrix& a, const SeriesMatrix& b, usize n) {
    SeriesMatrix c(a.size(), std::vector<poly>(b[0].size(), poly(n)));
    for (usize i = 0; i < a.size(); ++i) for (usize j = 0; j < b[0].size(); ++j)
        for (usize k = 0; k < b.size(); ++k) {
            auto p = mul(a[i][k], b[k][j], n);
            for (usize t = 0; t < n; ++t) c[i][j][t] += p[t];
        }
    return c;
}
// Leibniz formula via subset DP. No division or pivot assumptions.
static poly determinant(const SeriesMatrix& a, usize n) {
    unsigned d = a.size();
    std::vector<poly> dp(1u<<d, poly(n));
    dp[0] = {1};
    for (unsigned s = 1; s < dp.size(); ++s)
        for (unsigned j = 0; j < d; ++j) if ((s>>j)&1) {
            auto p = mul(dp[s^(1u<<j)], a[std::popcount(s)-1][j], n);
            mint sign = std::popcount(s>>(j+1))%2 ? -1 : 1;
            for (usize i = 0; i < n; ++i) dp[s][i] += sign*p[i];
        }
    return dp.back();
}
template<class E, class F> void throws(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    SeriesMatrix a{{{1},{0,-1}},{{0,-1},{1}}};
    assert(matrix_det(a,5) == poly({1,0,-1,0,0}));
    assert(matrix_inv(a,5)[0][1] == poly({0,1,0,1,0}));
    assert(matrix_det({{{},{0,1}},{{1},{}}},4) == poly({0,-1,0,0}));
    assert(matrix_inv({{{}}},0) == SeriesMatrix({{{}}}));
    assert(matrix_det(a) == poly({1,0,-1}));
    assert(matrix_det({{{1,1},{1}},{{1},{1,-1}}}) == poly({0,0,-1}));
    assert(matrix_det({{{},{0,1,0}},{{1},{}}}) == poly({0,-1}));
    for (usize d = 1; d <= 6; ++d) for (int rep = 0; rep < 15; ++rep) {
        auto b = random_matrix(d,d,18);
        for (auto& row : b) row[0].insert(row[0].begin(), 3, mint{});
        auto full = matrix_det(b);
        assert(full.size() <= 1+24*d);
        full.resize(1+24*d);
        assert(full == determinant(b,full.size()));
    }
    throws<std::domain_error>([]{ matrix_inv({{{0,1}}},3); });
    throws<std::invalid_argument>([]{ matrix_det({},0); });
    throws<std::invalid_argument>([]{ matrix_inv({{{},{}}},3); });
    throws<std::invalid_argument>([]{ matrix_det({{{}},{{},{}}},3); });
    throws<std::invalid_argument>([&]{ matrix_mul(a,{{{}}},0); });
    throws<std::length_error>([&]{ matrix_det(a,(1u<<22)+1); });

    for (usize n : {0,1,2,3,4,5,7,8,9,16,17,31,32,33,63,64,65,97,127,128,129,257,513}) {
        for (usize d = 1; d <= (n > 129 ? 3u : 6u); ++d) {
            auto b = random_matrix(d,d+1,n), c = random_matrix(d+1,2,n);
            assert(matrix_mul(b,c,n) == naive(b,c,n));
            auto m = random_matrix(d,d,n);
            for (usize i = 0; i < d; ++i) for (usize j = 0; j < d; ++j) {
                if (m[i][j].empty()) m[i][j].resize(1);
                m[i][j][0] = i == (j+1)%d ? j+1 : 0;
            }
            auto g = matrix_inv(m,n);
            SeriesMatrix id(d, std::vector<poly>(d,poly(n)));
            if (n) for (usize i = 0; i < d; ++i) id[i][i][0] = 1;
            assert(naive(m,g,n) == id && naive(g,m,n) == id);
            assert(matrix_mul(m,m,n) == naive(m,m,n));
            assert(matrix_det(m,n) == determinant(m,n));
            for (auto& f : m.back()) f.insert(f.begin(), 2, mint{});
            assert(matrix_det(m,n) == determinant(m,n));
            if (d > 1) {
                m.back() = m[0];
                assert(matrix_det(m,n) == poly(n));
            }
        }
    }
    for (int rep = 0; rep < 500; ++rep) {
        usize d = 1+rng()%8, n = 1+rng()%24;
        auto b = random_matrix(d,d,n);
        for (auto& row : b) for (auto& f : row) f.insert(f.begin(),rng()%5,mint{});
        assert(matrix_det(b,n) == determinant(b,n));
    }
    std::cout << "fast matrix series OK\n";
}
