#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/EulerEquation.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/EulerEquation.hpp.html
#include <algorithm>
#include <climits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// E=x*d/dx. Solve sum x^d P_d(E)y=f modulo x^n over an exact field,
// optionally fixing individual coefficients of y (repeated pins allowed).
template<class F>
class EulerEquation {
    using Vec = std::vector<F>;
public:
    struct Term { int shift; Vec polynomial; }; // low coefficient first
    struct Pin { int index; F value; };
    struct Result {
        bool feasible;
        Vec particular;
        std::vector<Vec> kernel;
        Vec obstruction; // left null-vector, equations first then pins
    };
private:
    static F eval(const Vec& p, int j) {
        if (p.empty()) return F(0);
        F y = p.back();
        for (auto it = p.rbegin()+1; it != p.rend(); ++it) y = y*F(j)+*it;
        return y;
    }
public:
    // limit bounds the number of zero diagonal entries with no pin.
    static Result solve(const std::vector<Term>& terms, const Vec& rhs,
                        const std::vector<Pin>& pins = {}, int limit = 128) {
        if (limit < 0) throw std::invalid_argument("EulerEquation: limit");
        if (rhs.size() > INT_MAX || pins.size() > INT_MAX-rhs.size())
            throw std::length_error("EulerEquation: size");
        const int n = int(rhs.size()), p = int(pins.size());
        std::vector<int> fixed(n,-1), free_id(n,-1), singular;
        for (int j = 0; j < p; ++j) {
            int i = pins[j].index;
            if (i < 0 || i >= n) throw std::out_of_range("EulerEquation: pin");
            if (fixed[i] < 0) fixed[i] = j;
        }

        Vec inv(n,F(0));
        std::vector<const Term*> lower;
        for (const auto& t : terms) {
            if (t.shift < 0) throw std::invalid_argument("EulerEquation: negative shift");
            if (t.shift == 0) {
                for (int i = 0; i < n; ++i) inv[i] = inv[i]+eval(t.polynomial,i);
            } else if (t.shift < n && !t.polynomial.empty()) lower.push_back(&t);
        }
        int r = 0;
        // Batch invert nonzero diagonal entries.
        F product(1);
        Vec prefix(n,F(1));
        for (int i = 0; i < n; ++i) {
            if (inv[i] == F(0)) {
                singular.push_back(i);
                if (fixed[i] < 0) free_id[i] = r++;
            } else {
                prefix[i] = product;
                product = product*inv[i];
            }
        }
        const int s = int(singular.size()), m = s+p;
        if (r > limit || r >= INT_MAX-m) throw std::length_error("EulerEquation: parameters");
        product = product.inv();
        for (int i = n; i-- > 0;) if (!(inv[i] == F(0))) {
            F value = prefix[i]*product;
            product = product*inv[i];
            inv[i] = value;
        }

        Vec y(n,F(0));
        // The column holds the residual on singular equations and pins,
        // followed by coordinates at unpinned singular indices.
        auto sweep = [&](Vec& column, bool affine) {
            int row = 0;
            for (int i = 0; i < n; ++i) {
                F v = affine ? rhs[i] : F(0);
                for (auto t : lower) if (t->shift <= i) {
                    int j = i-t->shift;
                    v = v-eval(t->polynomial,j)*y[j];
                }
                if (inv[i] == F(0)) {
                    column[row++] = v;
                    y[i] = fixed[i] < 0 ? column[m+free_id[i]]
                         : (affine ? pins[fixed[i]].value : F(0));
                } else y[i] = inv[i]*v;
            }
            for (int j = 0; j < p; ++j)
                column[s+j] = (affine ? pins[j].value : F(0))-y[pins[j].index];
        };

        Vec base(m+r,F(0));
        sweep(base,true);
        std::vector<Vec> cols;
        std::vector<int> pivots;
        // Column Gauss-Jordan: the chosen residual rows form an identity
        // on pivot columns; all other columns have zero residual.
        for (int k = 0; k < r; ++k) {
            Vec c(m+r,F(0));
            c[m+k] = F(1);
            sweep(c,false);
            auto remove = [&](Vec& a, const Vec& b, int row) {
                F z = a[row];
                if (!(z == F(0))) for (int j = 0; j < m+r; ++j) a[j] = a[j]-z*b[j];
            };
            int rank = int(pivots.size());
            for (int j = 0; j < rank; ++j) remove(c,cols[j],pivots[j]);
            int i = 0;
            while (i < m && c[i] == F(0)) ++i;
            if (i < m) {
                F z = c[i].inv();
                for (auto& a : c) a = a*z;
                remove(base,c,i);
                for (int j = 0; j < rank; ++j) remove(cols[j],c,i);
                pivots.push_back(i);
            }
            cols.push_back(std::move(c));
            if (i < m) cols[rank].swap(cols.back());
        }

        const int rank = int(pivots.size());
        for (int i = 0; i < m; ++i) if (!(base[i] == F(0))) {
            // Undo pivot rows, then transpose the triangular forward
            // sweep. This lifts the failed constraint to all n+p rows.
            Vec w(n+p,F(0)), adj(n,F(0));
            auto original = [&](int row) { return row < s ? singular[row] : n+(row-s); };
            w[original(i)] = F(1);
            for (int j = 0; j < rank; ++j)
                w[original(pivots[j])] = F(0)-cols[j][i];
            for (int j = 0; j < p; ++j) {
                int a = pins[j].index;
                adj[a] = adj[a]-w[n+j];
            }
            for (int a = n; a-- > 0;) {
                if (!(inv[a] == F(0))) w[a] = adj[a]*inv[a];
                else if (fixed[a] >= 0) w[n+fixed[a]] = w[n+fixed[a]]+adj[a];
                for (auto t : lower) if (t->shift <= a) {
                    int b = a-t->shift;
                    adj[b] = adj[b]-w[a]*eval(t->polynomial,b);
                }
            }
            return {false,{},{},std::move(w)};
        }

        if (r) sweep(base,true);
        Result ans{true,y,{},{}};
        for (int j = rank; j < r; ++j) {
            sweep(cols[j],false);
            ans.kernel.push_back(y);
        }
        return ans;
    }
};
} // namespace eez::fast
