#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OnlineRectangle.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineRectangle.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
namespace online_rectangle_detail {
using Id = std::uint32_t;

template<class Cell>
class Pool {
    // Power-of-two pages preserve references across growth without doubling
    // the entire pool. Index zero is reserved for null.
    static constexpr unsigned bits = 12;
    static constexpr Id page = Id(1) << bits;
    std::vector<std::vector<Cell>> pages_;
    Cell empty_;
    Id next_ = 1, free_ = 0, unused_ = 0;

public:
    explicit Pool(Cell empty) : empty_(std::move(empty)) {}
    Cell& operator[](Id i) { return pages_[i >> bits][i & (page - 1)]; }
    const Cell& operator[](Id i) const { return pages_[i >> bits][i & (page - 1)]; }

    void prepare(Id count) {
        if (count <= unused_) return;
        const Id add = count - unused_;
        if (add > std::numeric_limits<Id>::max() - next_)
            throw std::length_error("online rectangle pool index exhausted");
        const std::size_t last = (next_ + add - 1) >> bits;
        while (pages_.size() <= last) pages_.emplace_back(page, empty_);
    }

    Id make(Cell value) {
        Id i;
        if (free_) {
            i = free_;
            free_ = (*this)[i].free_link();
            --unused_;
        } else i = next_++;
        (*this)[i] = std::move(value);
        return i;
    }

    void drop(Id i) {
        (*this)[i] = empty_;
        (*this)[i].free_link() = free_;
        free_ = i;
        ++unused_;
    }
};
} // namespace online_rectangle_detail

// Point assignments and closed rectangle folds over a commutative monoid.
// Coordinates need no registration, compression, or arithmetic increments.
template<class Monoid>
class OnlineRectangle {
public:
    using value_type = typename Monoid::value_type;
    using coordinate_type = std::int64_t;

private:
    using T = value_type;
    using I = coordinate_type;
    using U = std::uint64_t;
    using Id = online_rectangle_detail::Id;
    // Split the upper 16 bits into 8 radix-4 digits, and the rest into
    // 12 radix-16 digits. This trades a few cells for fewer query fragments.
    static constexpr int depth = 20;
    struct Point {
        U x;
        I y;
        T value;
        U priority;
        Id free = 0;
        Id& free_link() { return free; }
    };
    struct Inner {
        T aggregate;
        Id point, left = 0, right = 0;
        Id& free_link() { return left; }
    };
    struct Outer {
        Id child = 0, sibling = 0, tree = 0;
        unsigned char digit = 0;
        Id& free_link() { return child; }
    };
    struct Prefixes {
        std::array<Id, depth + 1> node{};
        std::array<Id, depth> previous{};
        int last = 0;
    };
    enum class Edit { insert, replace, erase };
    static constexpr bool prune = [] {
        if constexpr (requires { Monoid::idempotent; }) return bool(Monoid::idempotent);
        else return false;
    }();

    Monoid op_;
    T identity_;
    U random_;
    online_rectangle_detail::Pool<Point> points_;
    online_rectangle_detail::Pool<Inner> inner_;
    online_rectangle_detail::Pool<Outer> outer_;
    Id root_;
    std::size_t count_ = 0;

    static U encode(I x) { return static_cast<U>(x) ^ (U(1) << 63); }
    static int width(int bits) { return bits > 48 ? 2 : 4; }

    static U random_seed() {
        std::random_device entropy;
        return (U(entropy()) << 32) ^ entropy();
    }

    U next_priority() {
        U z = (random_ += 0x9e3779b97f4a7c15ULL);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }

    static bool before(U x, I y, const Point& q) {
        return y != q.y ? y < q.y : x < q.x;
    }

    bool higher(Id i, Id j) const {
        return points_[inner_[i].point].priority > points_[inner_[j].point].priority;
    }

    const T& aggregate(Id i) const { return i ? inner_[i].aggregate : identity_; }

    void pull(Id i) {
        auto& z = inner_[i];
        z.aggregate = op_.combine(op_.combine(aggregate(z.left), points_[z.point].value),
                                  aggregate(z.right));
    }

    Id join(Id a, Id b) {
        if (!a || !b) return a ? a : b;
        if (higher(a, b)) {
            inner_[a].right = join(inner_[a].right, b);
            pull(a);
            return a;
        }
        inner_[b].left = join(a, inner_[b].left);
        pull(b);
        return b;
    }

    Id edit(Id i, Id k, Edit mode) {
        if (!i) return inner_.make({points_[k].value, k});
        auto& z = inner_[i];
        if (z.point == k) {
            if (mode == Edit::erase) {
                const Id replacement = join(z.left, z.right);
                inner_.drop(i);
                return replacement;
            }
            pull(i);
            return i;
        }
        const auto& p = points_[k];
        if (before(p.x, p.y, points_[z.point])) {
            const Id h = z.left = edit(z.left, k, mode);
            if (h && higher(h, i)) {
                z.left = inner_[h].right;
                inner_[h].right = i;
                pull(i);
                pull(h);
                return h;
            }
        } else {
            const Id h = z.right = edit(z.right, k, mode);
            if (h && higher(h, i)) {
                z.right = inner_[h].left;
                inner_[h].left = i;
                pull(i);
                pull(h);
                return h;
            }
        }
        pull(i);
        return i;
    }

    Id find(Id i, U x, I y) const {
        while (i) {
            const auto& z = inner_[i];
            const auto& p = points_[z.point];
            if (p.x == x && p.y == y) return z.point;
            i = before(x, y, p) ? z.left : z.right;
        }
        return 0;
    }

    T bound(Id i, I limit, bool upper) const {
        T result = identity_;
        while (i) {
            const auto& z = inner_[i];
            const auto& p = points_[z.point];
            if (upper ? p.y > limit : p.y < limit) i = upper ? z.left : z.right;
            else {
                result = op_.combine(result, op_.combine(p.value, aggregate(upper ? z.left : z.right)));
                i = upper ? z.right : z.left;
            }
        }
        return result;
    }

    T by_y(Id i, I lo, I hi) const {
        while (i) {
            const auto& z = inner_[i];
            const auto& p = points_[z.point];
            if (p.y < lo) i = z.right;
            else if (p.y > hi) i = z.left;
            else return op_.combine(p.value, op_.combine(bound(z.left, lo, false),
                                                          bound(z.right, hi, true)));
        }
        return identity_;
    }

    Prefixes locate(U x) const {
        Prefixes path;
        path.node[0] = root_;
        int bits = 64;
        for (int d = 0; d < depth; ++d) {
            const int w = width(bits);
            bits -= w;
            const auto digit = static_cast<unsigned char>((x >> bits) & ((U(1) << w) - 1));
            Id at = outer_[path.node[d]].child, prev = 0;
            while (at && outer_[at].digit < digit) {
                prev = at;
                at = outer_[at].sibling;
            }
            path.previous[d] = prev;
            if (!at || outer_[at].digit != digit) break;
            path.node[++path.last] = at;
        }
        return path;
    }

    void complete(Prefixes& path, U x) {
        for (int d = path.last; d < depth; ++d) {
            const int w = d < 8 ? 2 : 4;
            const int remaining = d < 8 ? 62 - 2*d : 44 - 4*(d-8);
            const auto digit = static_cast<unsigned char>((x >> remaining) & ((U(1) << w) - 1));
            // Only the first missing digit can have existing siblings.
            const Id prev = d == path.last ? path.previous[d] : 0;
            Id& link = prev ? outer_[prev].sibling : outer_[path.node[d]].child;
            const Id fresh = outer_.make({0, link, 0, digit});
            link = fresh;
            path.node[d+1] = fresh;
        }
    }

    void rect(Id i, U from, int bits, U lo, U hi, I yl, I yr, T& result) const {
        const U to = from | (bits == 64 ? ~U(0) : (U(1) << bits) - 1);
        if (to < lo || hi < from) return;
        const Id tree = outer_[i].tree;
        if (!tree) return;
        // In a commutative idempotent monoid every subset aggregate is
        // absorbed whenever the full aggregate is absorbed.
        if constexpr (prune) if (op_.combine(result, aggregate(tree)) == result) return;
        if (lo <= from && to <= hi) {
            result = op_.combine(result, by_y(tree, yl, yr));
            return;
        }
        const int below = bits - width(bits);
        for (Id c = outer_[i].child; c; c = outer_[c].sibling) {
            const U first = from | (U(outer_[c].digit) << below);
            if (first > hi) break;
            rect(c, first, below, lo, hi, yl, yr, result);
        }
    }

public:
    explicit OnlineRectangle(Monoid op) : OnlineRectangle(std::move(op), random_seed()) {}

    // Explicit seeds allow reproducible runs. Use an unknown seed for inputs
    // that could intentionally try to make treaps skew.
    OnlineRectangle(Monoid op, std::uint64_t seed)
        : op_(std::move(op)), identity_(op_.identity()), random_(seed),
          points_(Point{0, 0, identity_, 0}), inner_(Inner{identity_, 0}), outer_(Outer{}) {
        outer_.prepare(1);
        root_ = outer_.make({});
    }

    std::size_t size() const { return count_; }

    std::optional<T> get(I x, I y) const {
        const auto path = locate(encode(x));
        if (path.last != depth) return std::nullopt;
        const Id point = find(outer_[path.node.back()].tree, encode(x), y);
        if (!point) return std::nullopt;
        return points_[point].value;
    }

    void assign(I x, I y, T value) {
        const U key = encode(x);
        auto path = locate(key);
        Id point = path.last == depth ? find(outer_[path.node.back()].tree, key, y) : 0;
        Edit mode = Edit::replace;
        if (point) points_[point].value = std::move(value);
        else {
            // Grow all cell pools before changing the data structure.
            points_.prepare(1);
            inner_.prepare(depth + 1);
            outer_.prepare(depth - path.last);
            complete(path, key);
            point = points_.make({key, y, std::move(value), next_priority()});
            mode = Edit::insert;
            ++count_;
        }
        for (Id i : path.node) outer_[i].tree = edit(outer_[i].tree, point, mode);
    }

    bool erase(I x, I y) {
        const U key = encode(x);
        const auto path = locate(key);
        if (path.last != depth) return false;
        const Id point = find(outer_[path.node.back()].tree, key, y);
        if (!point) return false;
        for (Id i : path.node) outer_[i].tree = edit(outer_[i].tree, point, Edit::erase);
        points_.drop(point);
        --count_;
        for (int d = depth; d > 0 && !outer_[path.node[d]].tree; --d) {
            const Id i = path.node[d], prev = path.previous[d - 1];
            Id& link = prev ? outer_[prev].sibling : outer_[path.node[d - 1]].child;
            link = outer_[i].sibling;
            outer_.drop(i);
        }
        return true;
    }

    // Both endpoints are inclusive. Reversed ranges return identity.
    T fold(I xl, I xr, I yl, I yr) const {
        T result = identity_;
        if (xl <= xr && yl <= yr) rect(root_, 0, 64, encode(xl), encode(xr), yl, yr, result);
        return result;
    }
};
} // namespace eez::fast
