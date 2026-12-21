#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/HafnianMinors.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/HafnianMinors.hpp.html
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::fast {
template<class T>
struct HafnianResult {
    T value;
    std::vector<std::vector<T>> minors; // [i][j] = hafnian without i,j, or 0 if i=j
};

namespace hafnian_detail {
template<class T,bool Differentiate>
class Solver {
    using Row = std::vector<T>;
    struct Level { Row edge, adjoint; };
    const int n, stride; // highest needed degree n/2-1
    std::vector<Level> stack;

    // Slot 0 is the prefactor. Deleting the last pair leaves a prefix.
    static int id(int i,int j) { return 1 + j*(j-1)/2 + i; } // i < j
    static int slots(int r) { return 1 + r*(r-1)/2; }

    T recurse(int depth) {
        Level& cur = stack[depth];
        T* a = cur.edge.data();
        T* grad = cur.adjoint.data();
        const int r = n-2*depth;
        if constexpr (Differentiate) std::fill(cur.adjoint.begin(),cur.adjoint.end(),T(0));
        if (r == 2) {
            T answer(0);
            for (int j = 0; j <= depth; ++j) {
                int k = stride+depth-j;
                answer = answer+a[j]*a[k];
                if constexpr (Differentiate) {
                    grad[j] = a[k];
                    grad[k] = a[j];
                }
            }
            return answer;
        }

        const int x = r-2, y = r-1;
        Level& child = stack[depth+1];
        T* b = child.edge.data();
        const int kept = slots(x)*stride;
        auto reset = [&]() { std::copy_n(a,kept,b); };
        reset();
        // Positive branch: mark this pair with t. Multiply the prefactor
        // by (1+t*Axy) and add t*(Aix*Ajy+Aiy*Ajx) to each remaining edge.
        // Only coefficients through depth+1 can survive later cancellation.
        auto product = [&](int out,int u,int v) {
            T* dst = b+out*stride;
            const T* l = a+u*stride;
            const T* h = a+v*stride;
            for (int i = 0; i <= depth; ++i)
                for (int j = 0; j <= depth-i; ++j)
                    dst[i+j+1] = dst[i+j+1]+l[i]*h[j];
        };
        auto visit_products = [&](auto&& f) {
            f(0,0,id(x,y));
            for (int j = 1; j < x; ++j) for (int i = 0; i < j; ++i) {
                f(id(i,j),id(i,x),id(j,y));
                f(id(i,j),id(i,y),id(j,x));
            }
        };
        visit_products(product);
        T positive = recurse(depth+1);
        if constexpr (Differentiate) {
            const T* db = child.adjoint.data();
            std::copy_n(db,kept,grad);
            // Transpose the same truncated products, before reusing the child.
            visit_products([&](int out,int u,int v) {
                const T* dq = db+out*stride;
                const T* l = a+u*stride;
                const T* h = a+v*stride;
                T* dl = grad+u*stride;
                T* dh = grad+v*stride;
                for (int i = 0; i <= depth; ++i) {
                    T t = dl[i];
                    for (int j = 0; j <= depth-i; ++j) {
                        t = t+dq[i+j+1]*h[j];
                        dh[j] = dh[j]+dq[i+j+1]*l[i];
                    }
                    dl[i] = t;
                }
            });
        }

        reset(); // Negative branch: suppress this marking variable.
        T negative = recurse(depth+1);
        if constexpr (Differentiate)
            for (int i = 0; i < kept; ++i) grad[i] = grad[i]-child.adjoint[i];
        return positive-negative;
    }

public:
    explicit Solver(const std::vector<Row>& a) : n(int(a.size())), stride(n/2), stack(stride) {
        static_assert(!std::is_same_v<T,bool>, "use a ring value type");
        if (n%2) throw std::invalid_argument("odd matrix size");
        for (int i = 0; i < n; ++i) {
            if (a[i].size() != a.size() || !(a[i][i] == T(0)))
                throw std::invalid_argument("expected zero-diagonal square matrix");
            for (int j = 0; j < i; ++j) if (!(a[i][j] == a[j][i]))
                throw std::invalid_argument("matrix not symmetric");
        }
        if (!n) return;
        for (int d = 0; d < stride; ++d) {
            stack[d].edge.assign(slots(n-2*d)*stride,T(0));
            if constexpr (Differentiate) stack[d].adjoint.assign(stack[d].edge.size(),T(0));
        }
        stack[0].edge[0] = T(1);
        for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i)
            stack[0].edge[id(i,j)*stride] = a[i][j];
    }
    auto run() {
        const T value = n ? recurse(0) : T(1);
        if constexpr (!Differentiate) return value;
        else {
            HafnianResult<T> result{value,std::vector<Row>(n,Row(n,T(0)))};
            for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i)
                result.minors[i][j] = result.minors[j][i] = stack[0].adjoint[id(i,j)*stride];
            return result;
        }
    }
};
} // namespace hafnian_detail

template<class T>
T hafnian(const std::vector<std::vector<T>>& a) {
    if (a.size() > 60) throw std::length_error("matrix too large");
    return hafnian_detail::Solver<T,false>(a).run();
}

template<class T>
HafnianResult<T> hafnian_minors(const std::vector<std::vector<T>>& a) {
    if (a.size() > 60) throw std::length_error("matrix too large");
    return hafnian_detail::Solver<T,true>(a).run();
}
} // namespace eez::fast
