#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/RectangleCoverage.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/RectangleCoverage.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::coverage {

struct Rectangle { std::int64_t xl, yl, xr, yr; };
struct Measure { __uint128_t area = 0, perimeter = 0; };
struct Profile {
    std::vector<Measure> at_least; // entry i means depth >= i+1
    int peak = 0;
    std::optional<std::pair<std::int64_t, std::int64_t>> witness;
};

namespace detail {
inline std::uint64_t gap(std::int64_t a, std::int64_t b) {
    return std::uint64_t(b) - std::uint64_t(a); // a <= b
}
struct Cell {
    std::uint64_t length = 0;
    int runs = 0;
    bool left = false, right = false;
};
struct Node { int low = 0, high = 0, add = 0; };

// Compact preorder tree of elementary y-intervals. At each node store
// superlevel sets for low+1,...,low+k, never absolute levels.
// A uniform shift then needs no change to those k cells.
class Sweep {
    const std::vector<std::int64_t>& y_;
    int k_, count_;
    std::vector<Node> node_;
    std::vector<Cell> cell_;

    Cell read(int i, int l, int r, int t) const {
        const int j = t - node_[i].low;
        if (j <= 0) return {gap(y_[l], y_[r]), 1, true, true};
        return cell_[std::size_t(i)*k_+j-1];
    }
    void shift(int i, int d) {
        node_[i].low += d;
        node_[i].high += d;
        node_[i].add += d;
    }
    void change(int i, int l, int r, int a, int b, int d) {
        if (a <= l && r <= b) { shift(i, d); return; }
        int m = (l+r)/2, x = i+1, z = i+2*(m-l);
        auto& n = node_[i];
        if (n.add) {
            shift(x, n.add); shift(z, n.add); n.add = 0;
        }
        if (a < m) change(x, l, m, a, b, d);
        if (m < b) change(z, m, r, a, b, d);
        n.low = std::min(node_[x].low, node_[z].low);
        n.high = std::max(node_[x].high, node_[z].high);
        for (int j = 0; j < k_; ++j) {
            int t = n.low+1+j;
            Cell p = read(x, l, m, t), q = read(z, m, r, t);
            cell_[std::size_t(i)*k_+j] = {
                p.length+q.length, p.runs+q.runs-int(p.right && q.left), p.left, q.right
            };
        }
    }

public:
    Sweep(const std::vector<std::int64_t>& y, int k)
        : y_(y), k_(k), count_(int(y.size())-1), node_(2*count_-1),
          cell_(node_.size()*k) {}

    Cell get(int j) const { return read(0, 0, count_, j+1); }
    void change(int a, int b, int d) { change(0, 0, count_, a, b, d); }
    int peak() const { return node_[0].high; }
    std::int64_t first_peak() const {
        int i = 0, l = 0, r = count_;
        while (r-l > 1) {
            int m = (l+r)/2, x = i+1, z = i+2*(m-l);
            // Ancestor and current shifts are common to both children.
            if (node_[x].high >= node_[z].high) { i = x; r = m; }
            else { i = z; l = m; }
        }
        return y_[l];
    }
};
} // namespace detail

// Half-open rectangles. The budget counts result entries and stored
// superlevel cells; it is not a byte limit for the whole sweep.
inline Profile analyze(const std::vector<Rectangle>& rect, int levels = 1,
                       std::size_t budget = 8'000'000) {
    if (levels < 0) throw std::invalid_argument("negative threshold count");
    if (rect.size() > INT_MAX/4 || std::size_t(levels) > budget)
        throw std::length_error("rectangle coverage limit");
    std::vector<std::int64_t> y;
    y.reserve(2*rect.size());
    for (auto [a,b,c,d] : rect) {
        if (a > c || b > d) throw std::invalid_argument("inverted rectangle");
        if (a < c && b < d) { y.push_back(b); y.push_back(d); }
    }
    const int k = std::min(levels, int(y.size()/2));
    std::sort(y.begin(), y.end());
    y.erase(std::unique(y.begin(), y.end()), y.end());
    if (k && (2*y.size()-3) > (budget-std::size_t(levels))/k)
        throw std::length_error("rectangle coverage budget");
    Profile ans;
    ans.at_least.resize(levels);
    if (y.empty()) return ans;

    struct Corner { std::int64_t x; int j, delta; };
    std::vector<Corner> event;
    event.reserve(4*rect.size());
    for (auto [a,b,c,d] : rect) if (a < c && b < d) {
        int l = int(std::lower_bound(y.begin(), y.end(), b)-y.begin());
        int r = int(std::lower_bound(y.begin(), y.end(), d)-y.begin());
        event.push_back({a,l,1}); event.push_back({a,r,-1});
        event.push_back({c,l,-1}); event.push_back({c,r,1});
    }
    std::sort(event.begin(), event.end(), [](Corner a, Corner b) {
        return a.x < b.x || (a.x == b.x && a.j < b.j);
    });

    detail::Sweep s(y,k);
    std::vector<std::uint64_t> before(k);
    for (std::size_t i = 0; i < event.size();) {
        const auto x = event[i].x;
        int delta = 0;
        // Apply each nonempty y-span's NET change once. At t>1, adding
        // starts before removing ends would introduce phantom boundaries.
        do {
            const int l = event[i].j;
            do { delta += event[i++].delta; }
            while (i < event.size() && event[i].x == x && event[i].j == l);
            if (!delta) continue;
            for (int j = 0; j < k; ++j) before[j] = s.get(j).length;
            s.change(l, event[i].j, delta);
            for (int j = 0; j < k; ++j) {
                const auto now = s.get(j).length;
                ans.at_least[j].perimeter += now > before[j] ? now-before[j] : before[j]-now;
            }
        } while (i < event.size() && event[i].x == x);
        if (i == event.size()) break;
        if (s.peak() > ans.peak) {
            ans.peak = s.peak();
            ans.witness = {x, s.first_peak()};
        }
        const __uint128_t w = detail::gap(x, event[i].x);
        for (int j = 0; j < k; ++j) {
            const auto f = s.get(j);
            ans.at_least[j].area += w * f.length;
            ans.at_least[j].perimeter += w * 2 * f.runs;
        }
    }
    return ans;
}
} // namespace eez::fast::coverage
