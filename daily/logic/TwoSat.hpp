#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/logic/TwoSat.hpp
// https://28q.github.io/eezCPLibrary/daily/logic/TwoSat.hpp.html
#include "../graph/StronglyConnectedComponents.hpp"
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Literal 2*i is !x[i], 2*i+1 is x[i]. Negation toggles the low bit.
class TwoSat {
    std::vector<std::vector<int>> g_;
    void check(int a) const {
        if (a < 0 || static_cast<std::size_t>(a) >= g_.size()) throw std::out_of_range("literal");
    }
public:
    explicit TwoSat(int n) {
        if (n < 0 || n > std::numeric_limits<int>::max()/2) throw std::invalid_argument("variables");
        g_.resize(2*n);
    }
    static int literal(int i, bool positive = true) {
        if (i < 0 || i > std::numeric_limits<int>::max()/2) throw std::out_of_range("variable");
        return 2*i + positive;
    }
    void either(int a, int b) {
        check(a); check(b);
        g_[a^1].push_back(b); g_[b^1].push_back(a);
    }
    void force(int a) { either(a,a); }
    void implies(int a, int b) { either(a^1,b); }
    void exclusive_or(int a, int b) { either(a,b); either(a^1,b^1); }
    std::optional<std::vector<bool>> solve() const {
        auto ids = scc_ids(g_);
        std::vector<bool> result(g_.size()/2);
        for (int i = 0; i < static_cast<int>(result.size()); ++i) {
            if (ids.id[2*i] == ids.id[2*i+1]) return std::nullopt;
            result[i] = ids.id[2*i] < ids.id[2*i+1];
        }
        return result;
    }
};
} // namespace eez::daily
