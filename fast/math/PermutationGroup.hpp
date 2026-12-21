#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/PermutationGroup.hpp
// https://28q.github.io/eezCPLibrary/fast/math/PermutationGroup.hpp.html
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Deterministic stabilizer chain for permutations on [0,n).
// Composition p*q acts as p[q[i]]. Digits refer to the current group,
// in lexicographic order of actual images, not transversal discovery order.
class PermutationGroup {
public:
    using Permutation = std::vector<int>;
private:
    struct Level {
        std::vector<Permutation> rep, inverse, generators;
        std::vector<int> orbit;
    };
    int n_;
    bool alternating_ = false;
    Permutation identity_;
    std::vector<Level> levels_;

    void validate(const Permutation& p,bool prefix = false) const {
        if (p.size() > identity_.size() || (!prefix && p.size() != identity_.size()))
            throw std::invalid_argument("permutation length");
        std::vector<char> used(n_,0);
        for (int x : p) {
            if (x < 0 || x >= n_ || used[x]) throw std::invalid_argument("permutation image");
            used[x] = 1;
        }
    }
    static Permutation inverse(const Permutation& a) {
        Permutation v(a.size());
        for (int i = 0; i < int(a.size()); ++i) v[a[i]] = i;
        return v;
    }
    Permutation product(const Permutation& a,const Permutation& b) const {
        Permutation v(n_);
        for (int j = 0; j < n_; ++j) v[j] = a[b[j]];
        return v;
    }
    static bool odd(const Permutation& p) {
        std::vector<char> used(p.size());
        bool parity = false;
        for (int j = 0; j < int(p.size()); ++j) if (!used[j]) {
            used[j] = true;
            for (int x = p[j]; x != j; x = p[x]) {
                used[x] = true;
                parity = !parity;
            }
        }
        return parity;
    }
    // Try a bounded number of Schreier generators per level. Only accept
    // a complete symmetric (or even-only alternating) certificate. Otherwise
    // discard the scratch chain and use exhaustive closure as usual.
    bool dense(const Permutation& g) {
        auto generators = levels_[0].generators;
        generators.push_back(g);
        bool even = true;
        for (const auto& a : generators) if (odd(a)) even = false;
        PermutationGroup trial(n_);
        unsigned state = 713;
        for (int i = 0; i < n_-2; ++i) {
            auto& level = trial.levels_[i];
            std::vector<Permutation> next;
            unsigned seen = 0;
            for (int j = 0; j < int(level.orbit.size()); ++j) {
                int x = level.orbit[j];
                for (const auto& h : generators) {
                    int y = h[x];
                    if (level.rep[y].empty()) {
                        level.orbit.push_back(y);
                        level.rep[y] = product(h,level.rep[x]);
                        level.inverse[y] = inverse(level.rep[y]);
                    } else {
                        unsigned slot = unsigned(next.size());
                        ++seen;
                        if (slot >= 16) {
                            state = 1664525U*state+1013904223U;
                            slot = (state >> 8)%seen;
                            if (slot >= 16) continue;
                        }
                        auto a = product(h,level.rep[x]);
                        if (a == level.rep[y]) continue;
                        for (int t = i; t < n_; ++t) a[t] = level.inverse[y][a[t]];
                        if (slot == next.size()) next.push_back(std::move(a));
                        else next[slot] = std::move(a);
                    }
                }
            }
            if (int(level.orbit.size()) != n_-i) return false;
            generators.swap(next);
        }
        levels_.swap(trial.levels_);
        // Distinct products of representatives certify at least n!/2
        // elements. The only index-two subgroup is A_n: transpositions
        // are conjugate and generate S_n. An odd generator thus certifies
        // all of S_n, including the final transposition.
        alternating_ = true;
        if (!even) make_symmetric();
        return true;
    }
    void make_symmetric() {
        auto& row = levels_[n_-2];
        Permutation t = identity_;
        std::swap(t[n_-2],t[n_-1]);
        row.orbit.push_back(n_-1);
        row.rep[n_-1] = row.inverse[n_-1] = std::move(t);
        alternating_ = false;
    }
    bool sift(int i,Permutation p) const {
        for (; i < n_; ++i) {
            if (p[i] == i) continue;
            const auto& q = levels_[i].inverse[p[i]];
            if (q.empty()) return false;
            for (int j = i; j < n_; ++j) p[j] = q[p[j]];
        }
        return true;
    }
    // Incrementally close the i-th transversal under all generators.
    // New orbit points need all old generators, old points only the new one.
    bool extend(int i,const Permutation& p) {
        if (sift(i,p)) return false;
        auto& level = levels_[i];
        const int old = int(level.orbit.size());
        level.generators.push_back(p);
        for (int j = 0; j < int(level.orbit.size()); ++j) {
            int x = level.orbit[j];
            int last = int(level.generators.size())-1;
            for (int k = j < old ? last : 0; k <= last; ++k) {
                auto a = product(level.generators[k],level.rep[x]);
                int y = a[i];
                if (level.rep[y].empty()) {
                    level.orbit.push_back(y);
                    level.inverse[y] = inverse(a);
                    level.rep[y] = std::move(a);
                } else {
                    // rep[y]^{-1} * a fixes all positions through i.
                    const auto& q = level.inverse[y];
                    for (int t = i; t < n_; ++t) a[t] = q[a[t]];
                    extend(i+1,a);
                }
            }
        }
        return true;
    }

    // After the prefix, all possibilities are m * H_i. Thus legal images
    // at i are m[x] for x in the current orbit. Missing positions take the
    // smallest such image. Optional output records the image's rank.
    std::optional<Permutation> match(const Permutation& prefix,Permutation* out) const {
        Permutation m = identity_;
        for (int i = 0; i < n_; ++i) {
            const auto& row = levels_[i];
            int target = i < int(prefix.size()) ? prefix[i] : n_;
            if (target == n_)
                for (int x : row.orbit) target = std::min(target,m[x]);
            int y = -1, digit = 0;
            for (int x : row.orbit) {
                if (m[x] == target) y = x;
                digit += m[x] < target;
            }
            if (y < 0) return std::nullopt;
            if (out) out->push_back(digit);
            m = product(m,row.rep[y]);
        }
        return m;
    }

public:
    explicit PermutationGroup(int n,const std::vector<Permutation>& generators = {})
        : n_(n) {
        if (n < 0) throw std::invalid_argument("negative degree");
        if (n > 256) throw std::length_error("degree exceeds 256");
        identity_.resize(n_);
        std::iota(identity_.begin(),identity_.end(),0);
        levels_.resize(n_);
        for (int i = 0; i < n_; ++i) {
            auto& row = levels_[i];
            row.rep.resize(n_);
            row.inverse.resize(n_);
            row.rep[i] = row.inverse[i] = identity_;
            row.orbit.push_back(i);
        }
        for (const auto& g : generators) insert(g);
    }

    bool insert(const Permutation& g) {
        validate(g);
        if (sift(0,g)) return false;
        if (alternating_) {
            // One odd permutation together with A_n generates S_n.
            make_symmetric();
            return true;
        }
        if (n_ >= 16 && !levels_[0].generators.empty() &&
            levels_[0].generators.size() <= 6 && dense(g)) return true;
        return extend(0,g);
    }
    bool contains(const Permutation& p) const {
        validate(p);
        return sift(0,p);
    }
    std::vector<int> radices() const {
        std::vector<int> r;
        for (const auto& row : levels_) r.push_back(int(row.orbit.size()));
        return r;
    }
    long long order_mod(long long q) const {
        if (q <= 0) throw std::invalid_argument("order modulus");
        long long ans = 1%q;
        for (const auto& row : levels_) ans = static_cast<long long>(
            __int128_t(ans)*int(row.orbit.size())%q);
        return ans;
    }
    std::optional<Permutation> complete(const Permutation& prefix) const {
        validate(prefix,true);
        return match(prefix,nullptr);
    }
    std::optional<Permutation> digits(const Permutation& p) const {
        validate(p);
        Permutation out;
        if (!match(p,&out)) return std::nullopt;
        return out;
    }
    Permutation at(const std::vector<int>& digits) const {
        if (digits.size() != identity_.size()) throw std::invalid_argument("digit length");
        Permutation m = identity_;
        std::vector<int> by_image(n_);
        for (int i = 0; i < n_; ++i) {
            const auto& row = levels_[i];
            int d = digits[i];
            if (d < 0 || d >= int(row.orbit.size())) throw std::invalid_argument("digit");
            std::fill(by_image.begin(),by_image.end(),-1);
            for (int x : row.orbit) by_image[m[x]] = x;
            for (int y : by_image) if (y >= 0 && d-- == 0) {
                m = product(m,row.rep[y]);
                break;
            }
        }
        return m;
    }
};
} // namespace eez::fast
