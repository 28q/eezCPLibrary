#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/RankOneMatrix.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/RankOneMatrix.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {
// Over a commutative field F. The characteristic may be two.
// Invariants: L A R^T = diag(I_rank, 0), factor = 1 / (det L det R).
template<class F>
class RankOneMatrix {
    static_assert(!std::is_same_v<F, bool>, "use an exact field type, not bool");
public:
    using Row = std::vector<F>;
    using Matrix = std::vector<Row>;

private:
    int n, r = 0;
    Matrix L, R;
    F factor = F(1);

    static int checked(std::size_t z) {
        if (z > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("matrix dimension too large");
        return static_cast<int>(z);
    }
    void check(int i) const {
        if (i < 0 || i >= n) throw std::out_of_range("matrix index");
    }
    void check(const Row& v) const {
        if (v.size() != std::size_t(n)) throw std::invalid_argument("matrix dimension mismatch");
    }
    static void scale(Row& a, F c) {
        for (auto& v : a) v = v*c;
    }
    void subtract(Row& a, const Row& b, F c) const {
        if (c == F(0)) return;
        for (int i = 0; i < n; ++i) a[i] = a[i]-c*b[i];
    }
    Row times(const Matrix& a, const Row& b) const {
        Row x(n,F(0));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) x[i] = x[i]+a[i][j]*b[j];
        return x;
    }
    int nonzero(const Row& a, int i) const {
        while (i < n && a[i] == F(0)) ++i;
        return i;
    }
    void swap_pivot(Matrix& A, int t) {
        if (t == r) return;
        std::swap(A[r],A[t]);
        factor = F(0)-factor;
    }
    // Given x[t] != 0 in the zero tail, isolate x*y^T on row t.
    void isolate(Matrix& A, const Row& x, int t, int start) {
        factor = factor*x[t];
        scale(A[t],x[t].inv());
        for (int i = start; i < n; ++i) if (i != t) subtract(A[i],A[t],x[i]);
    }
    void update(const Row& x, const Row& y) {
        const int a = nonzero(x,r), b = nonzero(y,r);
        if (a < n) {
            isolate(L,x,a,0);
            for (int i = 0; i < r; ++i) subtract(L[a],L[i],y[i]);
            if (b < n) {
                isolate(R,y,b,r);
                swap_pivot(L,a);
                swap_pivot(R,b);
                ++r;
            }
            return;
        }
        if (b < n) {
            isolate(R,y,b,0);
            for (int i = 0; i < r; ++i) subtract(R[b],R[i],x[i]);
            return;
        }
        // Both vectors are supported on the leading identity block.
        const int h = nonzero(x,0);
        if (h == n) return;
        F d(1);
        for (int i = 0; i < r; ++i) d = d+y[i]*x[i];
        if (!(d == F(0))) {
            // Left multiplication by I - x*y^T / d restores the identity.
            Row z(n,F(0));
            for (int i = 0; i < r; ++i) subtract(z,L[i],F(0)-y[i]);
            const F inv = d.inv();
            for (int i = 0; i < r; ++i) subtract(L[i],z,x[i]*inv);
            factor = factor*d;
            return;
        }
        // Singular transition. Conjugate the head so x becomes e_h.
        // The modified diagonal entry is then 1 + y^T*x = 0.
        scale(L[h],x[h].inv());
        scale(R[h],x[h]);
        for (int i = 0; i < r; ++i) if (i != h) {
            subtract(L[i],L[h],x[i]);
            subtract(R[h],R[i],F(0)-x[i]);
        }
        for (int i = 0; i < r; ++i) if (i != h) subtract(L[h],L[i],y[i]);
        --r;
        swap_pivot(L,h);
        swap_pivot(R,h);
    }

public:
    explicit RankOneMatrix(int size) : n(size) {
        if (n < 0) throw std::invalid_argument("negative dimension");
        L.assign(n,Row(n,F(0)));
        for (int i = 0; i < n; ++i) L[i][i] = F(1);
        R = L;
    }
    explicit RankOneMatrix(const Matrix& A) : RankOneMatrix(checked(A.size())) {
        for (const auto& row : A) check(row);
        for (int i = 0; i < n; ++i) {
            Row x(n,F(0));
            for (int t = 0; t < n; ++t) x[t] = L[t][i];
            update(x,times(R,A[i]));
        }
    }
    int rank() const { return r; }
    F determinant() const { return r == n ? factor : F(0); }
    void add(int i, int j, F delta) {
        check(i);
        check(j);
        if (delta == F(0)) return;
        Row x(n,F(0)), y(n,F(0));
        for (int t = 0; t < n; ++t) {
            x[t] = L[t][i]*delta;
            y[t] = R[t][j];
        }
        update(x,y);
    }
    void add_outer(const Row& u, const Row& v) {
        check(u);
        check(v);
        update(times(L,u),times(R,v));
    }
    std::optional<Row> solve(const Row& b) const {
        check(b);
        const auto y = times(L,b);
        if (nonzero(y,r) != n) return std::nullopt;
        Row x(n,F(0));
        for (int i = 0; i < r; ++i) subtract(x,R[i],F(0)-y[i]);
        return x;
    }
    std::optional<Row> kernel_vector() const {
        if (r == n) return std::nullopt;
        return R[r];
    }
    std::optional<F> inverse_entry(int i, int j) const {
        check(i);
        check(j);
        if (r != n) return std::nullopt;
        F value(0);
        for (int t = 0; t < n; ++t) value = value+R[t][i]*L[t][j];
        return value;
    }
};
} // namespace eez::fast
