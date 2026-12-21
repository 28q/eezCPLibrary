#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/MinorIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/MinorIndex.hpp.html
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

// Static rectangular matrix over an exact field. Deletes and additive edits
// describe independent queries in ORIGINAL coordinates, not accumulated edits.
template<class F>
class MinorIndex {
    static_assert(!std::is_same_v<F,bool>, "use a field type, not bool");
public:
    using Row = std::vector<F>;
    using Matrix = std::vector<Row>;
    struct Edit { int row, col; F delta; };

private:
    // P A C = [ I B ; 0 0 ], with C gathering pivot columns then free columns.
    // Q = C [ I -B ; 0 I ]. factor = 1/(det(P) det(Q)).
    int n_, m_, r_ = 0;
    Matrix p_, reduced_;
    std::vector<int> pivot_, free_;
    F factor_ = F(1);

    static int size_of(std::size_t n) {
        if (n > INT_MAX/4) throw std::length_error("MinorIndex dimension");
        return int(n);
    }
    static void check(int x, int n) {
        if (x < 0 || x >= n) throw std::out_of_range("MinorIndex coordinate");
    }
    static int parity(const std::vector<int>& ids, int n) {
        int last = -1, odd = 0;
        for (int x : ids) {
            check(x,n);
            if (x <= last) throw std::invalid_argument("MinorIndex order");
            odd ^= x & 1;
            last = x;
        }
        return odd ^ ((int(ids.size()) >> 1) & 1); // sum(ids) + binomial(size,2)
    }
    F tail(int i, int h) const {
        int row = pivot_[i], col = free_[h];
        return row < 0 ? F(i == col ? 1 : 0) : F(0)-reduced_[row][col];
    }
    static F determinant(Matrix& a) {
        F value(1);
        int n = int(a.size());
        for (int j=0; j<n; ++j) {
            int p = j;
            while (p<n && a[p][j] == F(0)) ++p;
            if (p == n) return F(0);
            if (p != j) {
                std::swap(a[j],a[p]);
                value = F(0)-value;
            }
            value = value*a[j][j];
            F inv = a[j][j].inv();
            for (int i=j+1; i<n; ++i) if (!(a[i][j] == F(0))) {
                F t = a[i][j]*inv;
                for (int k=j+1; k<n; ++k) a[i][k] = a[i][k]-t*a[j][k];
            }
        }
        return value;
    }

public:
    MinorIndex(int cols, Matrix a)
        : n_(size_of(a.size())), m_(cols), reduced_(std::move(a)) {
        if (m_ < 0) throw std::invalid_argument("MinorIndex columns");
        size_of(m_);
        for (const auto& row : reduced_)
            if (row.size() != std::size_t(m_)) throw std::invalid_argument("MinorIndex shape");
        pivot_.assign(m_,-1);
        p_.resize(n_);
        for (int i=0; i<n_; ++i) {
            p_[i].assign(n_,F(0));
            p_[i][i] = F(1);
        }
        for (int j=0; j<m_; ++j) {
            int r = r_, u = r;
            while (u<n_ && reduced_[u][j] == F(0)) ++u;
            if (u == n_) {
                free_.push_back(j);
                continue;
            }
            // The new pivot passes j-r free columns when brought to position r.
            if (((j-r)&1) != (u!=r)) factor_ = F(0)-factor_;
            if (u != r) {
                std::swap(reduced_[r],reduced_[u]);
                std::swap(p_[r],p_[u]);
            }
            auto& w = reduced_[r];
            factor_ = factor_*w[j];
            F inv = w[j].inv();
            for (int k=j; k<m_; ++k) w[k] = w[k]*inv;
            for (auto& x : p_[r]) x = x*inv;
            for (int i=0; i<n_; ++i) if (i!=r) {
                auto& v = reduced_[i];
                F t = v[j];
                if (t == F(0)) continue;
                for (int k=j; k<m_; ++k) v[k] = v[k]-t*w[k];
                for (int k=0; k<n_; ++k) p_[i][k] = p_[i][k]-t*p_[r][k];
            }
            pivot_[j] = r_++;
        }
    }

    int rows() const { return n_; }
    int cols() const { return m_; }
    int rank() const { return r_; }

    // Entry of the adjugate (= cofactor of row j, column i).
    F adjugate(int i, int j) const {
        if (n_ != m_) throw std::invalid_argument("MinorIndex not square");
        check(i,n_);
        check(j,n_);
        if (r_ == n_) return factor_*p_[pivot_[i]][j];
        if (r_ == n_-1) return factor_*tail(i,0)*p_[r_][j];
        return F(0);
    }

    // Delete strictly increasing X and Y, keeping the remaining index order.
    F minor(const std::vector<int>& X, const std::vector<int>& Y,
            const std::vector<Edit>& edits = {}) const {
        int odd = parity(X,n_) ^ parity(Y,m_);
        int a = int(X.size()), b = int(Y.size()), k = size_of(edits.size());
        if (n_-a != m_-b) throw std::invalid_argument("MinorIndex not square");
        for (const auto& e : edits) {
            check(e.row,n_);
            check(e.col,m_);
        }
        odd ^= (a+b) & m_ & 1;
        if (n_-r_ > a+k) return F(0);
        // Border [ A E_X U ; -E_Y^T 0 0 ; -V 0 I ] with U*V the sparse edits.
        // The first r identity pivots leave a small Schur complement.
        int h = n_-r_, w = m_-r_, s = h+b+k;
        Matrix z(s,Row(s,F(0)));
        for (int i=0; i<b+k; ++i) {
            int y = i<b ? Y[i] : edits[i-b].col;
            for (int j=0; j<w; ++j) z[h+i][j] = F(0)-tail(y,j);
        }
        for (int j=0; j<a+k; ++j) {
            int x = j<a ? X[j] : edits[j-a].row;
            F d = j<a ? F(1) : edits[j-a].delta;
            for (int i=0; i<h; ++i) z[i][w+j] = p_[r_+i][x]*d;
            for (int i=0; i<b+k; ++i) {
                int y = i<b ? Y[i] : edits[i-b].col;
                if (pivot_[y] >= 0) z[h+i][w+j] = p_[pivot_[y]][x]*d;
            }
            if (j>=a) z[h+b+j-a][w+j] = z[h+b+j-a][w+j]+F(1);
        }
        F result = factor_*determinant(z);
        return odd ? F(0)-result : result;
    }
};

} // namespace eez::fast
