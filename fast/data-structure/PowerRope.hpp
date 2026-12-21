#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/PowerRope.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/PowerRope.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Immutable compressed words. M::op(a,b) means a followed by b.
// Every copy owns its root; the DAG can share both equal and reversed words.
template<class M>
class PowerRope {
    using U = std::uint64_t;
    using T = typename M::T;
    static constexpr U limit = std::numeric_limits<U>::max();
    struct Node;
    struct Ref {
        std::shared_ptr<const Node> ptr;
        bool rev = false;
        U size() const { return ptr ? ptr->n : 0; }
        int height() const { return ptr ? ptr->h : 0; }
        const T& value() const {
            return rev && ptr->h != 1 ? ptr->back : ptr->front;
        }
        const T& backward() const {
            return rev || ptr->h == 1 ? ptr->front : ptr->back;
        }
        Ref flip() const { return {ptr,!rev}; }
        Ref left() const { return rev ? Ref{ptr->b,!ptr->rb} : Ref{ptr->a,ptr->ra}; }
        Ref right() const { return rev ? Ref{ptr->a,!ptr->ra} : Ref{ptr->b,ptr->rb}; }
    };
    struct Node {
        std::shared_ptr<const Node> a, b;
        U n;
        int h;
        bool ra = false, rb = false;
        // Leaf back stores one symbol; its front stores the entire run.
        T front, back;
        Node(const T& x, U length) : n(length), h(1), front(power(x,n)), back(x) {}
        Node(const Ref& x, const Ref& y)
            : a(x.ptr), b(y.ptr), n(x.size()+y.size()), h(1+std::max(x.height(),y.height())),
              ra(x.rev), rb(y.rev),
              front(M::op(x.value(),y.value())), back(M::op(y.backward(),x.backward())) {}
    };
    Ref root_;
    explicit PowerRope(Ref root) : root_(std::move(root)) {}

    static T power(T x, U count) {
        if (count == 1) return x;
        T ans = M::id();
        while (count) {
            if (count & 1) ans = M::op(ans,x);
            count >>= 1;
            if (count) x = M::op(x,x);
        }
        return ans;
    }
    static Ref leaf(const T& x, U n) {
        if (!n) return {};
        return {std::make_shared<Node>(x,n)};
    }
    static Ref branch(const Ref& x, const Ref& y) {
        return {std::make_shared<Node>(x,y)};
    }
    static Ref build(const std::vector<T>& v, U l, U r) {
        if (r == l) return {};
        if (r-l == 1) return leaf(v[l],1);
        U mid = l + (r-l)/2;
        return branch(build(v,l,mid),build(v,mid,r));
    }

    // Inputs nonempty; the recursive join changed the taller spine by <=1.
    static Ref balance(const Ref& x, const Ref& y) {
        if (x.height() > y.height()+1) {
            Ref a = x.left(), b = x.right();
            if (a.height() >= b.height()) return branch(a,branch(b,y));
            return branch(branch(a,b.left()),branch(b.right(),y));
        }
        if (y.height() > x.height()+1) {
            Ref a = y.left(), b = y.right();
            if (b.height() >= a.height()) return branch(branch(x,a),b);
            return branch(branch(x,a.left()),branch(a.right(),b));
        }
        return branch(x,y);
    }
    static Ref join(const Ref& x, const Ref& y) {
        if (!x.ptr) return y;
        if (!y.ptr) return x;
        if (x.height() > y.height()+1) return balance(x.left(),join(x.right(),y));
        if (y.height() > x.height()+1) return balance(join(x,y.left()),y.right());
        return branch(x,y);
    }

    static Ref cut(const Ref& x, U l, U r) {
        if (l == r) return {};
        if (!l && r == x.size()) return x;
        if (x.height() == 1) return leaf(x.ptr->back, r-l);
        Ref a = x.left(), b = x.right();
        U k = a.size();
        if (r <= k) return cut(a,l,r);
        if (l >= k) return cut(b,l-k,r-k);
        return join(cut(a,l,k),cut(b,0,r-k));
    }
    // Single descent through the common prefix of the two boundary paths.
    static Ref splice(const Ref& x, U l, U r, const Ref& word) {
        if (!l && r == x.size()) return word;
        if (!l && !r) return join(word,x);
        if (l == x.size()) return join(x,word);
        if (x.height() == 1)
            return join(join(leaf(x.ptr->back,l),word),leaf(x.ptr->back,x.size()-r));
        Ref a = x.left(), b = x.right();
        U k = a.size();
        if (r <= k) return join(splice(a,l,r,word),b);
        if (l >= k) return join(a,splice(b,l-k,r-k,word));
        return join(join(cut(a,0,l),word),cut(b,r-k,b.size()));
    }

    // Borrow the nodes for reads: no reference counting on the search path.
    static T product(const Node* x, bool rev, U l, U r) {
        if (l == r) return M::id();
        if (!l && r == x->n) return rev && x->h != 1 ? x->back : x->front;
        if (x->h == 1) return power(x->back,r-l);
        const Node* a = (rev ? x->b : x->a).get();
        const Node* b = (rev ? x->a : x->b).get();
        bool ra = rev ? !x->rb : x->ra, rb = rev ? !x->ra : x->rb;
        U k = a->n;
        if (r <= k) return product(a,ra,l,r);
        if (l >= k) return product(b,rb,l-k,r-k);
        return M::op(product(a,ra,l,k),product(b,rb,0,r-k));
    }
    void check(U l, U r) const {
        if (l > r || r > size()) throw std::out_of_range("PowerRope: interval");
    }
public:
    PowerRope() = default;
    explicit PowerRope(const std::vector<T>& v) : root_(build(v,0,v.size())) {}
    static PowerRope run(const T& x, U count) { return PowerRope(leaf(x,count)); }
    U size() const { return root_.size(); }
    T fold(U l, U r) const {
        check(l,r);
        return product(root_.ptr.get(),root_.rev,l,r);
    }
    PowerRope reversed() const { return PowerRope(root_.flip()); }
    PowerRope concat(const PowerRope& other) const {
        if (other.size() > limit - size()) throw std::length_error("PowerRope: concat");
        return PowerRope(join(root_,other.root_));
    }
    PowerRope slice(U l, U r) const {
        check(l,r);
        return PowerRope(cut(root_,l,r));
    }
    PowerRope repeat(U count) const {
        if (!count || !size()) return {};
        if (count > limit / size()) throw std::length_error("PowerRope: repeat");
        if (root_.height() == 1) return run(root_.ptr->back,count*size());
        Ref a = root_, ans;
        while (count) {
            if (count & 1) ans = join(ans,a);
            count >>= 1;
            if (count) a = branch(a,a);
        }
        return PowerRope(std::move(ans));
    }
    // Replace the half-open interval, allowing the result to change length.
    PowerRope replace(U l, U r, const PowerRope& other) const {
        check(l,r);
        if (other.size() > limit - (size()-(r-l)))
            throw std::length_error("PowerRope: replace");
        return PowerRope(splice(root_,l,r,other.root_));
    }
    PowerRope assign(U l, U r, const T& x) const {
        check(l,r);
        return replace(l,r,run(x,r-l));
    }
};
} // namespace eez::fast
