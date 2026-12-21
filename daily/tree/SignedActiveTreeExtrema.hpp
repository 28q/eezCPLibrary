#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/SignedActiveTreeExtrema.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/SignedActiveTreeExtrema.hpp.html
#include "CentroidDecomposition.hpp"
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct SignedActiveTreeEdge { int u,v; long long weight; };
struct SignedActiveTreeHit { int vertex; long long weight; };
struct SignedActiveExtrema { SignedActiveTreeHit minimum,maximum; };

class SignedActiveTreeExtrema {
    using I = long long;
    using U = unsigned long long;
    using Id = std::size_t;
    using Pick = std::tuple<I,int,Id>;
    using Two = std::array<std::optional<Pick>,2>;
    struct Step { int centroid; Id branch; I weight; };
    struct Center { std::set<Pick> low,high; Two low_two{},high_two{}; };
    std::vector<std::vector<Step>> steps;
    std::vector<std::set<std::pair<I,int>>> branches;
    std::vector<Center> centers;
    std::vector<bool> active_;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative signed active forest size");
        return n;
    }
    void check(int v) const {
        if (v < 0 || static_cast<Id>(v) >= active_.size())
            throw std::out_of_range("signed active forest vertex");
    }
    template<class It>
    static Two two(It first,It last) {
        Two answer{};
        for (int i = 0; i < 2 && first != last; ++i,++first) answer[i] = *first;
        return answer;
    }
    void change(const Step& s,int v,bool enabled) {
        auto& branch = branches[s.branch];
        auto& center = centers[s.centroid];
        auto low = [&] { return Pick{branch.begin()->first,branch.begin()->second,s.branch}; };
        auto high = [&] { return Pick{branch.rbegin()->first,branch.rbegin()->second,s.branch}; };
        if (!branch.empty()) { center.low.erase(low()); center.high.erase(high()); }
        if (enabled) branch.insert({s.weight,v});
        else branch.erase({s.weight,v});
        if (!branch.empty()) { center.low.insert(low()); center.high.insert(high()); }
        center.low_two = two(center.low.begin(),center.low.end());
        center.high_two = two(center.high.rbegin(),center.high.rend());
    }

public:
    SignedActiveTreeExtrema(int n,std::span<const SignedActiveTreeEdge> edges)
        : steps(checked(n)),centers(n),active_(n) {
        constexpr U bound = static_cast<U>(std::numeric_limits<I>::max());
        U absolute = 0;
        std::vector<std::pair<int,int>> pairs;
        std::vector<std::vector<std::pair<int,I>>> adj(n);
        pairs.reserve(edges.size());
        for (auto [u,v,w] : edges) {
            check(u); check(v);
            const U mag = w < 0 ? U{0}-static_cast<U>(w) : static_cast<U>(w);
            if (mag > bound-absolute) throw std::overflow_error("sum of absolute forest edge weights");
            absolute += mag;
            pairs.emplace_back(u,v);
            adj[u].emplace_back(v,w); adj[v].emplace_back(u,w);
        }
        const CentroidDecomposition tree(n,pairs);
        if (edges.size() > branches.max_size() || steps.size() > branches.max_size()-edges.size())
            throw std::length_error("too many signed active forest branches");
        branches.reserve(steps.size()+edges.size());
        struct Visit { int v,parent; I w; };
        std::vector<Visit> queue;
        for (int c = 0; c < n; ++c) {
            steps[c].push_back({c,branches.size(),0});
            branches.emplace_back();
            for (auto [first,edge] : adj[c]) if (tree.level[first] > tree.level[c]) {
                const Id branch = branches.size();
                branches.emplace_back();
                queue.assign(1,Visit{first,c,edge});
                for (Id i = 0; i < queue.size(); ++i) {
                    const auto [u,p,w] = queue[i];
                    steps[u].push_back({c,branch,w});
                    for (auto [v,x] : adj[u]) if (v != p && tree.level[v] > tree.level[c])
                        queue.push_back({v,u,w+x});
                }
            }
        }
    }
    bool active(int v) const { check(v); return active_[v]; }
    bool set_active(int v,bool enabled = true) {
        if (active(v) == enabled) return false;
        for (const auto& s : steps[v]) change(s,v,enabled);
        active_[v] = enabled;
        return true;
    }
    std::optional<SignedActiveExtrema> query(int v,bool exclude_self = false) const {
        check(v);
        std::optional<SignedActiveExtrema> result;
        for (const auto& s : steps[v]) {
            const auto& center = centers[s.centroid];
            const auto pick = [&](const Two& a) -> const std::optional<Pick>& {
                const bool exclude = s.centroid != v || exclude_self;
                return a[exclude && a[0] && std::get<2>(*a[0]) == s.branch];
            };
            const auto& a = pick(center.low_two);
            const auto& b = pick(center.high_two);
            if (!a || !b) continue;
            const SignedActiveTreeHit lo{std::get<1>(*a),s.weight+std::get<0>(*a)};
            const SignedActiveTreeHit hi{std::get<1>(*b),s.weight+std::get<0>(*b)};
            if (!result) result = SignedActiveExtrema{lo,hi};
            else {
                if (lo.weight < result->minimum.weight) result->minimum = lo;
                if (hi.weight > result->maximum.weight) result->maximum = hi;
            }
        }
        return result;
    }
};

} // namespace eez::daily
