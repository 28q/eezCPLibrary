#pragma once
// eez CP Library: https://github.com/28q/eezCPLibrary
#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {

class RegisteredRectanglePaint {
    using Coord = std::int64_t;
    using U = std::uint64_t;
    using Index = std::size_t;
public:
    struct Rect { Coord x0,x1,y0,y1; };
    struct Area {
        U high = 0,low = 0;
        auto operator<=>(const Area&) const = default;

        std::string decimal() const {
            constexpr U mask = 0xffffffffULL;
            std::array<U,4> a{high>>32,high&mask,low>>32,low&mask};
            std::string out;
            do {
                U carry = 0;
                for (auto& v : a) {
                    const U q = (carry<<32)|v;
                    v = q/10;
                    carry = q%10;
                }
                out.push_back(static_cast<char>('0'+carry));
            } while (a[0] || a[1] || a[2] || a[3]);
            std::reverse(out.begin(),out.end());
            return out;
        }
    };

    RegisteredRectanglePaint(std::vector<Coord> xs,std::vector<Coord> ys) {
        unique(xs); unique(ys);
        if (xs.size() < 2 || ys.size() < 2)
            throw std::invalid_argument("RegisteredRectanglePaint axes");
        transpose_ = xs.size() > ys.size();
        strips_ = transpose_ ? std::move(ys) : std::move(xs);
        across_ = transpose_ ? std::move(xs) : std::move(ys);
        parts_ = across_.size()-1;
        if (parts_ > std::numeric_limits<Index>::max()/2)
            throw std::length_error("RegisteredRectanglePaint axis length");
        pitch_ = 2*parts_-1;
        const Index limit = std::min(ones_.max_size(),lazy_.max_size());
        if (strips_.size()-1 > limit/pitch_)
            throw std::length_error("RegisteredRectanglePaint storage");
        const Index nodes = (strips_.size()-1)*pitch_;
        ones_.resize(nodes);
        lazy_.resize(nodes);
    }

    void paint(Rect box,bool bit) { change(box, bit ? Action::one : Action::zero); }
    void flip(Rect box) { change(box,Action::flip); }

    bool get(Coord x,Coord y) const {
        if (transpose_) std::swap(x,y);
        if (x < strips_.front() || x >= strips_.back() || y < across_.front() || y >= across_.back())
            return false;
        const auto a = static_cast<Index>(std::upper_bound(strips_.begin(),strips_.end(),x)-strips_.begin()-1);
        const auto b = static_cast<Index>(std::upper_bound(across_.begin(),across_.end(),y)-across_.begin()-1);
        return query(a*pitch_,0,parts_,b,b+1,Action::identity) != 0;
    }

    Area painted_area(Rect box) const {
        const auto [a,b,l,r] = indices(box);
        Area out;
        if (l == r) return out;
        for (auto i = a; i < b; ++i) {
            const auto width = distance(strips_[i],strips_[i+1]);
            const auto height = query(i*pitch_,0,parts_,l,r,Action::identity);
            const auto term = multiply(width,height);
            const U old = out.low;
            out.low += term.low;
            out.high += term.high+(out.low < old);
        }
        return out;
    }

    // Earliest painted point in x-major order; each cell is left-/bottom-closed.
    std::optional<std::pair<Coord,Coord>> first_painted(Rect box) const {
        const auto [a,b,l,r] = indices(box);
        std::optional<std::pair<Coord,Coord>> best;
        if (l == r) return best;
        for (auto i = a; i < b; ++i) {
            const auto j = first(i*pitch_,0,parts_,l,r,Action::identity);
            if (j == parts_) continue;
            const auto p = transpose_ ? std::pair{across_[j],strips_[i]}
                                      : std::pair{strips_[i],across_[j]};
            if (!transpose_) return p;
            if (!best || p < *best) best = p;
            if (p.first == across_[l]) break;
        }
        return best;
    }

private:
    enum class Action : std::uint8_t { identity,flip,zero,one };
    struct Indices { Index a,b,l,r; };
    std::vector<Coord> strips_,across_;
    std::vector<U> ones_;
    std::vector<Action> lazy_;
    Index parts_ = 0,pitch_ = 0;
    bool transpose_ = false;

    static void unique(std::vector<Coord>& x) {
        std::sort(x.begin(),x.end());
        x.erase(std::unique(x.begin(),x.end()),x.end());
    }
    static Index boundary(const std::vector<Coord>& x,Coord v) {
        const auto it = std::lower_bound(x.begin(),x.end(),v);
        if (it == x.end() || *it != v) throw std::out_of_range("RegisteredRectanglePaint unregistered boundary");
        return static_cast<Index>(it-x.begin());
    }
    Indices indices(Rect x) const {
        if (x.x0 > x.x1 || x.y0 > x.y1) throw std::invalid_argument("RegisteredRectanglePaint rectangle");
        if (transpose_) { std::swap(x.x0,x.y0); std::swap(x.x1,x.y1); }
        return {boundary(strips_,x.x0),boundary(strips_,x.x1),
                boundary(across_,x.y0),boundary(across_,x.y1)};
    }

    static U distance(Coord a,Coord b) { return static_cast<U>(b)-static_cast<U>(a); }

    static Area multiply(U a,U b) {
        constexpr U mask = 0xffffffffULL;
        const U ll = (a&mask)*(b&mask),lh = (a&mask)*(b>>32),hl = (a>>32)*(b&mask);
        const U hh = (a>>32)*(b>>32),mid = (ll>>32)+(lh&mask)+(hl&mask);
        return {hh+(lh>>32)+(hl>>32)+(mid>>32),(mid<<32)|(ll&mask)};
    }

    static Action after(Action outer,Action inner) {
        if (outer == Action::identity) return inner;
        if (outer != Action::flip) return outer;
        if (inner == Action::identity) return Action::flip;
        if (inner == Action::flip) return Action::identity;
        return inner == Action::zero ? Action::one : Action::zero;
    }
    static U apply(Action a,U current,U span) {
        if (a == Action::zero) return 0;
        if (a == Action::one) return span;
        return a == Action::flip ? span-current : current;
    }
    void cover(Index p,Index a,Index b,Action action) {
        ones_[p] = apply(action,ones_[p],distance(across_[a],across_[b]));
        lazy_[p] = after(action,lazy_[p]);
    }

    void change(Rect box,Action action) {
        const auto [a,b,l,r] = indices(box);
        if (l == r) return;
        for (auto i = a; i < b; ++i) edit(i*pitch_,0,parts_,l,r,action);
    }

    // Preorder storage: a subtree of d cells has exactly 2d-1 nodes.
    void edit(Index p,Index a,Index b,Index l,Index r,Action action) {
        if (r <= a || b <= l) return;
        if (l <= a && b <= r) { cover(p,a,b,action); return; }
        const auto m = a+(b-a)/2, c = p+2*(m-a);
        if (lazy_[p] != Action::identity) {
            cover(p+1,a,m,lazy_[p]);
            cover(c,m,b,lazy_[p]);
            lazy_[p] = Action::identity;
        }
        edit(p+1,a,m,l,r,action);
        edit(c,m,b,l,r,action);
        ones_[p] = ones_[p+1]+ones_[c];
    }

    U query(Index p,Index a,Index b,Index l,Index r,Action inherited) const {
        if (r <= a || b <= l) return 0;
        const U span = distance(across_[a],across_[b]), current = apply(inherited,ones_[p],span);
        if (!current || (l <= a && b <= r)) return current;
        if (current == span) return distance(across_[std::max(a,l)],across_[std::min(b,r)]);
        const auto m = a+(b-a)/2, c = p+2*(m-a);
        const auto action = after(inherited,lazy_[p]);
        return query(p+1,a,m,l,r,action)+query(c,m,b,l,r,action);
    }

    Index first(Index p,Index a,Index b,Index l,Index r,Action inherited) const {
        if (r <= a || b <= l) return parts_;
        const U span = distance(across_[a],across_[b]), current = apply(inherited,ones_[p],span);
        if (!current) return parts_;
        if (current == span) return std::max(a,l);
        const auto m = a+(b-a)/2, c = p+2*(m-a);
        const auto action = after(inherited,lazy_[p]);
        const auto left = first(p+1,a,m,l,r,action);
        return left == parts_ ? first(c,m,b,l,r,action) : left;
    }
};

} // namespace eez::daily
