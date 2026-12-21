#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RankedIntervalSet.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RankedIntervalSet.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Dynamic set of integer cells in [0,n); coordinates and counts are exact.
class RankedIntervalSet {
public:
    using Index=std::uint64_t;
private:
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        Index l,r,priority,total;
        Ptr left,right;
        Node(Index a,Index b,Index p):l(a),r(b),priority(p),total(b-a) {}
    };
    Index n_,rng_;
    Ptr root_;
    static Index weight(const Ptr& p) { return p?p->total:0; }
    static void pull(Node& p) { p.total=(p.r-p.l)+weight(p.left)+weight(p.right); }
    Index random() {
        auto x=(rng_+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    static const Node* last(const Ptr& p) {
        const auto* x=p.get();
        if (x) while (x->right) x=x->right.get();
        return x;
    }
    static std::pair<Ptr,Ptr> split(Ptr p,Index x) {
        if (!p) return {};
        if (p->l<x) {
            auto [a,b]=split(std::move(p->right),x);
            p->right=std::move(a); pull(*p);
            return {std::move(p),std::move(b)};
        }
        auto [a,b]=split(std::move(p->left),x);
        p->left=std::move(b); pull(*p);
        return {std::move(a),std::move(p)};
    }
    static Ptr join(Ptr a,Ptr b) {
        if (!a || !b) return a?std::move(a):std::move(b);
        if (a->priority>b->priority) {
            a->right=join(std::move(a->right),std::move(b));
            pull(*a);
            return a;
        }
        b->left=join(std::move(a),std::move(b->left));
        pull(*b);
        return b;
    }
    Ptr node(Index a,Index b) { return std::make_unique<Node>(a,b,random()); }
    void check(Index l,Index r) const {
        if (l>r || r>n_) throw std::out_of_range("RankedIntervalSet range");
    }
public:
    explicit RankedIntervalSet(Index n,Index seed=0x757110cd22f9356aULL):n_(n),rng_(seed) {}
    void add(Index l,Index r) {
        check(l,r);
        if (l==r) return;
        auto [a,b]=split(std::move(root_),l);
        const auto* p=last(a);
        if (p && p->r>=l) {
            l=p->l; r=std::max(r,p->r);
            a=split(std::move(a),l).first;
        }
        const Index u=r==std::numeric_limits<Index>::max()?r:r+1;
        auto [middle,c]=split(std::move(b),u);
        if (const auto* q=last(middle)) r=std::max(r,q->r);
        root_=join(join(std::move(a),node(l,r)),std::move(c));
    }
    void erase(Index l,Index r) {
        check(l,r);
        if (l==r) return;
        auto [a,b]=split(std::move(root_),l);
        Index tail=r;
        const auto* p=last(a);
        if (p && p->r>l) {
            const auto left=p->l;
            tail=std::max(tail,p->r);
            a=split(std::move(a),left).first;
            a=join(std::move(a),node(left,l));
        }
        auto [middle,c]=split(std::move(b),r);
        if (const auto* q=last(middle)) tail=std::max(tail,q->r);
        if (tail>r) c=join(node(r,tail),std::move(c));
        root_=join(std::move(a),std::move(c));
    }
    Index size() const { return weight(root_); }
    Index rank(Index x) const {
        check(x,x);
        Index result=0;
        const auto* p=root_.get();
        while (p) {
            if (x<=p->l) p=p->left.get();
            else {
                result+=weight(p->left)+(std::min(x,p->r)-p->l);
                if (x<=p->r) break;
                p=p->right.get();
            }
        }
        return result;
    }
    Index count(Index l,Index r) const { check(l,r); return rank(r)-rank(l); }
    std::optional<Index> kth(Index k) const {
        if (k>=size()) return std::nullopt;
        const auto* p=root_.get();
        while (p) {
            if (k<weight(p->left)) { p=p->left.get(); continue; }
            k-=weight(p->left);
            if (k<p->r-p->l) return p->l+k;
            k-=p->r-p->l;
            p=p->right.get();
        }
        return std::nullopt;
    }
};

} // namespace eez::daily
