#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/AssignmentSensitivity.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/AssignmentSensitivity.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::fast {
// A rectangular assignment covers every row with distinct columns.
// Sensitivity queries change just one entry of the original feasible instance.
class AssignmentSensitivity {
public:
    using Cost = __int128_t;
    using Entry = std::optional<long long>;
    using Matrix = std::vector<std::vector<Entry>>;
    using Matching = std::vector<int>;

private:
    static constexpr Cost inf = Cost(1) << 120;
    int rows, n;
    Matrix cost;
    Matching match, owner;
    std::optional<Cost> total;
    struct Plan { Cost value; int next; };
    std::vector<Plan> alternate;
    std::vector<std::vector<Cost>> dist;
    std::vector<Matching> hop;

    // Zero-weight dummy rows form a square problem. Use Hungarian search
    // over allowed edges only; a failed augmentation implies infeasibility.
    Entry at(int i, int j) const { return i < rows ? cost[i][j] : Entry{0}; }
    bool assign() {
        std::vector<Cost> u(n+1), v(n+1), slack(n+1);
        Matching mate(n+1), prev(n+1);
        std::vector<unsigned char> seen(n+1);
        for (int i = 1; i <= n; ++i) {
            std::fill(slack.begin(),slack.end(),inf);
            std::fill(seen.begin(),seen.end(),0);
            mate[0] = i;
            int j = 0;
            do {
                seen[j] = 1;
                const int a = mate[j];
                Cost delta = inf;
                int b = 0;
                for (int y = 1; y <= n; ++y) if (!seen[y]) {
                    if (const auto edge = at(a-1,y-1)) {
                        const Cost gap = Cost(*edge)-u[a]-v[y];
                        if (gap < slack[y]) {
                            slack[y] = gap;
                            prev[y] = j;
                        }
                    }
                    if (slack[y] < delta) {
                        delta = slack[y];
                        b = y;
                    }
                }
                if (!b) return false;
                for (int y = 0; y <= n; ++y) {
                    if (seen[y]) { u[mate[y]] += delta; v[y] -= delta; }
                    else if (slack[y] != inf) slack[y] -= delta;
                }
                j = b;
            } while (mate[j]);
            do {
                const int h = prev[j];
                mate[j] = mate[h];
                j = h;
            } while (j);
        }
        match.resize(n);
        owner.resize(n);
        total = 0;
        for (int j = 0; j < n; ++j) {
            const int i = owner[j] = mate[j+1]-1;
            match[i] = j;
            *total += *at(i,j);
        }
        return true;
    }

    void prepare() {
        dist.assign(n,std::vector<Cost>(n,inf));
        hop.assign(n,Matching(n,-1));
        std::vector<Matching> count(n,Matching(n));
        // Arc i->j means that i takes j's original column. Its length
        // is the change from i's original cost.
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
            if (auto x = at(i,match[j])) {
                dist[i][j] = Cost(*x) - *at(i,match[i]);
                hop[i][j] = j;
                count[i][j] = i != j;
            }
        }
        // No negative exchange cycle exists. Minimizing the number of arcs
        // second makes a shortest path simple even with zero-cost cycles.
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) {
            if (dist[i][k] == inf || i == k) continue;
            for (int j = 0; j < n; ++j) if (dist[k][j] != inf) {
                const Cost x = dist[i][k]+dist[k][j];
                const auto c = std::int64_t(count[i][k])+count[k][j];
                if (x < dist[i][j] || (x == dist[i][j] && c < count[i][j])) {
                    dist[i][j] = x;
                    // An improving (cost, arc count) path has no detour
                    // cycle and at most n-1 arcs.
                    count[i][j] = static_cast<int>(c);
                    hop[i][j] = hop[i][k];
                }
            }
        }
        alternate.assign(rows,{inf,-1});
        for (int i = 0; i < rows; ++i) for (int j = 0; j < n; ++j) if (i != j) {
            auto x = include(i,match[j],cost[i][match[j]]);
            if (x.value < alternate[i].value) alternate[i] = x;
        }
    }

    void check(int i, int j) const {
        if (i < 0 || i >= rows || j < 0 || j >= n)
            throw std::out_of_range("invalid assignment edge");
    }
    Plan include(int i, int j, Entry w) const {
        if (!total || !w) return {inf,-1};
        const int h = owner[j];
        if (dist[h][i] == inf) return {inf,-1};
        return {*total+Cost(*w)-*cost[i][match[i]]+dist[h][i], h == i ? -1 : h};
    }
    Plan exclude(int i, int j) const {
        if (!total) return {inf,-1};
        return j == match[i] ? alternate[i] : Plan{*total,-1};
    }
    Plan change(int i, int j, long long w) const {
        const auto yes = include(i,j,w);
        const auto no = exclude(i,j);
        return yes.value < no.value ? yes : no;
    }
    static std::optional<Cost> value(Plan p) {
        if (p.value == inf) return std::nullopt;
        return p.value;
    }
    std::optional<Matching> reconstruct(int i, Plan p) const {
        if (p.value == inf) return std::nullopt;
        Matching result(match.begin(),match.begin()+rows);
        if (p.next < 0) return result;
        result[i] = match[p.next];
        for (int j = p.next; j != i; j = hop[j][i])
            if (j < rows) result[j] = match[hop[j][i]];
        return result;
    }

public:
    explicit AssignmentSensitivity(const Matrix& costs) {
        const auto limit = std::size_t(std::numeric_limits<int>::max());
        if (costs.size() >= limit || (!costs.empty() && costs.front().size() >= limit))
            throw std::length_error("assignment dimensions too large");
        rows = static_cast<int>(costs.size());
        n = rows ? static_cast<int>(costs.front().size()) : 0;
        if (rows > n) throw std::invalid_argument("more rows than columns");
        for (const auto& row : costs)
            if (row.size() != std::size_t(n)) throw std::invalid_argument("ragged cost matrix");
        cost = costs;
        if (assign()) prepare();
    }

    std::optional<Cost> optimum() const { return total; }
    std::optional<Matching> assignment() const {
        if (!total) return std::nullopt;
        return Matching(match.begin(),match.begin()+rows);
    }
    std::optional<Cost> force(int i, int j) const {
        check(i,j);
        return value(include(i,j,cost[i][j]));
    }
    std::optional<Cost> forbid(int i, int j) const {
        check(i,j);
        return value(exclude(i,j));
    }
    std::optional<Cost> replace(int i, int j, long long w) const {
        check(i,j);
        return value(change(i,j,w));
    }
    std::optional<Matching> force_assignment(int i, int j) const {
        check(i,j);
        return reconstruct(i,include(i,j,cost[i][j]));
    }
    std::optional<Matching> forbid_assignment(int i, int j) const {
        check(i,j);
        return reconstruct(i,exclude(i,j));
    }
    std::optional<Matching> replace_assignment(int i, int j, long long w) const {
        check(i,j);
        return reconstruct(i,change(i,j,w));
    }
};
} // namespace eez::fast
