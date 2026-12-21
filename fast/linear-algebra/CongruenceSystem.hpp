#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/CongruenceSystem.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CongruenceSystem.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Integer linear systems A x = b modulo M, with arbitrary positive M.
// Keep U A V = D diagonal, not necessarily in Smith divisibility order.
// All row and column operations are unimodular; no factorization is needed.
class CongruenceSystem {
    using I = long long;
    using Wide = __int128_t;
    using Row = std::vector<I>;
    using Matrix = std::vector<Row>;
    struct Triple { I gcd,u,v; };
    struct Pivot { I g,inv; };
    I mod_, det_;
    int n_, m_;
    Matrix u_, vt_;
    std::vector<Pivot> diag_;

    static Triple bezout(I a,I b) {
        Wide s = 1, t = 0, u = 0, v = 1;
        while (b) {
            I q = a/b;
            a = std::exchange(b,a%b);
            s = std::exchange(u,s-q*u);
            t = std::exchange(v,t-q*v);
        }
        return {a,I(s),I(t)};
    }
    I reduce(Wide x) const {
        I r = mod_ <= std::numeric_limits<int>::max() ? I(x)%mod_ : I(x%mod_);
        return r < 0 ? r+mod_ : r;
    }
    Pivot info(I a) const {
        auto [g,u,v] = bezout(a,mod_);
        return {g,reduce(u)};
    }
    I quotient(I b,Pivot a) const {
        // gcd divides b; inv * pivot = gcd (mod M).
        return reduce(Wide(b/a.g)*a.inv);
    }
    void subtract(Row& target,const Row& pivot,I q,int start = 0) const {
        for (int j = start; j < int(target.size()); ++j)
            target[j] = reduce(target[j]-Wide(q)*pivot[j]);
    }
    struct PairOp { I u,v,s,t; };
    static PairOp gcd_op(I a,I b) {
        auto [d,u,v] = bezout(a,b);
        return {u,v,-b/d,a/d}; // determinant 1
    }
    void transform(I& a,I& b,PairOp f) const {
        I x = reduce(Wide(f.u)*a+Wide(f.v)*b);
        b = reduce(Wide(f.s)*a+Wide(f.t)*b);
        a = x;
    }
    void transform(Row& a,Row& b,PairOp f,int start = 0) const {
        for (int j = start; j < int(a.size()); ++j) transform(a[j],b[j],f);
    }
    void negate_det() {
        if (det_) det_ = mod_-det_;
    }

    void diagonalize(Matrix& a) {
        for (int k = 0; k < int(diag_.size()); ++k) {
            int x = k, y = k;
            while (x < n_) {
                for (y = k; y < m_ && !a[x][y]; ++y) {}
                if (y < m_) break;
                ++x;
            }
            if (x == n_) {
                det_ = 0;
                break;
            }
            if (x != k) {
                std::swap(a[k],a[x]);
                std::swap(u_[k],u_[x]);
                negate_det();
            }
            if (y != k) {
                for (int i = k; i < n_; ++i) std::swap(a[i][k],a[i][y]);
                std::swap(vt_[k],vt_[y]);
                negate_det();
            }
            Pivot p = info(a[k][k]);
            while (true) {
                for (int i = k+1; i < n_; ++i) {
                    I b = a[i][k];
                    if (!b) continue;
                    if (b%p.g == 0) {
                        I q = quotient(b,p);
                        subtract(a[i],a[k],q,k);
                        subtract(u_[i],u_[k],q);
                    } else {
                        auto f = gcd_op(a[k][k],b);
                        transform(a[k],a[i],f,k);
                        transform(u_[k],u_[i],f);
                        p = info(a[k][k]);
                    }
                }
                // The pivot column is clear. A nondivisible entry forces
                // another pass, but strictly decreases gcd(pivot,M).
                int j = k+1;
                while (j < m_ && a[k][j]%p.g == 0) ++j;
                if (j == m_) break;
                auto f = gcd_op(a[k][k],a[k][j]);
                for (int i = k; i < n_; ++i) transform(a[i][k],a[i][j],f);
                transform(vt_[k],vt_[j],f);
                p = info(a[k][k]);
            }
            // Only row k of A would change. Record the column operations
            // in V and omit updating the discarded part of A.
            for (int j = k+1; j < m_; ++j) if (a[k][j])
                subtract(vt_[j],vt_[k],quotient(a[k][j],p));
            diag_[k] = p;
            det_ = reduce(Wide(det_)*a[k][k]);
        }
    }
    I order(int i) const { return i < int(diag_.size()) ? diag_[i].g : mod_; }

public:
    struct Outcome {
        bool feasible;
        std::vector<long long> solution, obstruction;
    };
    struct Generator {
        long long order;
        std::vector<long long> direction;
    };

    CongruenceSystem(int variables,long long modulus,const Matrix& matrix)
        : mod_(modulus), det_(0), n_(0), m_(variables) {
        if (mod_ <= 0 || m_ < 0) throw std::invalid_argument("modulus or variables");
        if (matrix.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many rows");
        n_ = int(matrix.size());
        for (const auto& row : matrix) if (row.size() != std::size_t(m_))
            throw std::invalid_argument("row length");
        Matrix a = matrix;
        for (auto& row : a) for (auto& x : row) x = reduce(x);
        det_ = 1%mod_;
        u_.assign(n_,Row(n_));
        vt_.assign(m_,Row(m_));
        for (int i = 0; i < n_; ++i) u_[i][i] = det_;
        for (int j = 0; j < m_; ++j) vt_[j][j] = det_;
        diag_.assign(std::min(n_,m_),Pivot{mod_,0});
        diagonalize(a);
    }

    Outcome solve(const Row& rhs) const {
        if (rhs.size() != std::size_t(n_)) throw std::invalid_argument("rhs length");
        Row b = rhs, ans(m_);
        for (auto& x : b) x = reduce(x);
        for (int i = 0; i < n_; ++i) {
            I c = 0;
            for (int j = 0; j < n_; ++j) if (u_[i][j])
                c = reduce(c+Wide(u_[i][j])*b[j]);
            I g = order(i);
            if (c%g) {
                Row witness = u_[i];
                for (auto& x : witness) x = reduce(Wide(x)*(mod_/g));
                return {false,{},std::move(witness)};
            }
            if (!c) continue;
            I y = quotient(c,diag_[i]);
            for (int j = 0; j < m_; ++j)
                ans[j] = reduce(ans[j]+Wide(y)*vt_[i][j]);
        }
        return {true,std::move(ans),{}};
    }
    std::vector<Generator> kernel() const {
        std::vector<Generator> result;
        for (int j = 0; j < m_; ++j) {
            I g = order(j);
            if (g == 1) continue;
            Row dir = vt_[j];
            for (auto& x : dir) x = reduce(Wide(x)*(mod_/g));
            result.push_back({g,std::move(dir)});
        }
        return result;
    }
    long long kernel_size_mod(long long q) const {
        if (q <= 0) throw std::invalid_argument("count modulus");
        I ans = 1%q;
        for (int j = 0; j < m_; ++j) ans = I(Wide(ans)*order(j)%q);
        return ans;
    }
    long long determinant() const {
        if (n_ != m_) throw std::invalid_argument("nonsquare");
        return det_;
    }
};
} // namespace eez::fast
