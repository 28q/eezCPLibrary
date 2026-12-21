#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FirstFitIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/FirstFitIntervals.hpp.html
#include <algorithm>
#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Initially free universe [0,n). Free components are maximal half-open ranges.
class FirstFitIntervals {
public:
    using Index=std::uint64_t;
private:
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        Index l,r,priority,longest;
        Ptr left,right;
        Node(Index a,Index b,Index p):l(a),r(b),priority(p),longest(b-a) {}
    };
    Index n_,seed_;
    Ptr root_;
    static Index best(const Ptr& p) { return p?p->longest:0; }
    static void pull(Node& p) { p.longest=std::max({p.r-p.l,best(p.left),best(p.right)}); }
    Index random() {
        auto x=(seed_+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    static std::pair<Ptr,Ptr> split(Ptr p,Index key) {
        if (!p) return {};
        if (p->l<key) {
            auto [a,b]=split(std::move(p->right),key);
            p->right=std::move(a); pull(*p);
            return {std::move(p),std::move(b)};
        }
        auto [a,b]=split(std::move(p->left),key);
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
    static void erase(Ptr& p,Index l) {
        if (p->l==l) { p=join(std::move(p->left),std::move(p->right)); return; }
        erase(l<p->l?p->left:p->right,l);
        pull(*p);
    }
    void insert(Index l,Index r) {
        if (l>=r) return;
        auto next=std::make_unique<Node>(l,r,random());
        auto [a,b]=split(std::move(root_),l);
        root_=join(join(std::move(a),std::move(next)),std::move(b));
    }
    const Node* before(Index l) const {
        const Node* p=root_.get();
        const Node* ans=nullptr;
        while (p) {
            if (p->l<l) { ans=p; p=p->right.get(); }
            else p=p->left.get();
        }
        return ans;
    }
    const Node* at_or_after(Index l) const {
        const Node* p=root_.get();
        const Node* ans=nullptr;
        while (p) {
            if (p->l>=l) { ans=p; p=p->left.get(); }
            else p=p->right.get();
        }
        return ans;
    }
    static const Node* fit(const Ptr& p,Index l,Index len) {
        if (best(p)<len) return nullptr;
        if (p->l<l) return fit(p->right,l,len);
        if (const auto* x=fit(p->left,l,len)) return x;
        if (p->r-p->l>=len) return p.get();
        return fit(p->right,l,len);
    }
    void check(Index l,Index r) const {
        if (l>r || r>n_) throw std::out_of_range("FirstFitIntervals range");
    }
public:
    explicit FirstFitIntervals(Index n,Index seed=0x7618a702635e8af2ULL):n_(n),seed_(seed) { insert(0,n); }
    Index longest_free() const { return best(root_); }
    std::optional<Index> first_fit(Index l,Index len) const {
        check(l,l);
        if (!len) throw std::invalid_argument("first fit requires positive length");
        const auto* prev=before(l);
        if (prev && l<prev->r && prev->r-l>=len) return l;
        if (const auto* p=fit(root_,l,len)) return p->l;
        return std::nullopt;
    }
    bool reserve(Index l,Index r) {
        check(l,r);
        if (l==r) return true;
        const auto* p=at_or_after(l);
        if (!p || p->l!=l) p=before(l);
        if (!p || r>p->r) return false;
        auto a=p->l,b=p->r;
        erase(root_,a);
        insert(a,l); insert(r,b);
        return true;
    }
    bool release(Index l,Index r) {
        check(l,r);
        if (l==r) return true;
        const auto* prev=before(l);
        const auto* next=at_or_after(l);
        if ((prev && prev->r>l) || (next && next->l<r)) return false;
        const bool join_left=prev && prev->r==l,join_right=next && next->l==r;
        if (join_left) { l=prev->l; erase(root_,l); }
        if (join_right) { auto a=next->l; r=next->r; erase(root_,a); }
        insert(l,r);
        return true;
    }
    std::optional<Index> allocate(Index l,Index len) {
        auto a=first_fit(l,len);
        if (a) reserve(*a,*a+len);
        return a;
    }
};

} // namespace eez::daily
