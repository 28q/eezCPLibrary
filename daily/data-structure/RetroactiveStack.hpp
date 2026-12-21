#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactiveStack.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveStack.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// One push/pop/no-op per slot. A pop on an empty stack does nothing.
template<class T>
class RetroactiveStack {
    struct Summary { std::size_t pops=0,pushes=0; };
    std::size_t n_,base_=1;
    std::vector<std::optional<T>> value_;
    std::vector<Summary> tree_;
    static Summary join(Summary a,Summary b) {
        auto canceled=std::min(a.pushes,b.pops);
        return {a.pops+(b.pops-canceled),(a.pushes-canceled)+b.pushes};
    }
    void check_slot(std::size_t i) const {
        if (i>=n_) throw std::out_of_range("stack slot");
    }
    void check_prefix(std::size_t t) const {
        if (t>n_) throw std::out_of_range("stack prefix");
    }
    void edit(std::size_t i,Summary x) {
        auto p=base_+i;
        tree_[p]=x;
        while ((p/=2)!=0) tree_[p]=join(tree_[p*2],tree_[p*2+1]);
    }
    // Process right to left. 'need' is pops from already visited slots
    // still looking for a push; 'k' skips surviving pushes from the top.
    std::size_t find(std::size_t p,std::size_t l,std::size_t r,std::size_t t,
                     std::size_t& need,std::size_t& k) const {
        if (l>=t) return n_;
        if (r<=t) {
            const auto [pops,pushes]=tree_[p];
            const auto live=pushes-std::min(need,pushes);
            if (k>=live) {
                k-=live;
                need=pops+(need-std::min(need,pushes));
                return n_;
            }
            if (r-l==1) return l;
        }
        const auto m=l+(r-l)/2;
        const auto i=find(p*2+1,m,r,t,need,k);
        return i!=n_?i:find(p*2,l,m,t,need,k);
    }
public:
    explicit RetroactiveStack(std::size_t slots):n_(slots),value_(slots) {
        while (base_<n_) {
            if (base_>tree_.max_size()/2) throw std::length_error("stack slots");
            base_*=2;
        }
        if (base_>tree_.max_size()/2) throw std::length_error("stack slots");
        tree_.resize(base_*2);
    }
    void set_push(std::size_t i,const T& x) {
        check_slot(i);
        value_[i]=x;
        edit(i,{0,1});
    }
    void set_pop(std::size_t i) {
        check_slot(i);
        value_[i].reset();
        edit(i,{1,0});
    }
    void clear(std::size_t i) {
        check_slot(i);
        value_[i].reset();
        edit(i,{});
    }
    std::size_t size(std::size_t t) const {
        check_prefix(t);
        Summary left,right;
        for (auto l=base_,r=base_+t;l<r;l/=2,r/=2) {
            if (l%2) left=join(left,tree_[l++]);
            if (r%2) right=join(tree_[--r],right);
        }
        return join(left,right).pushes;
    }
    std::optional<std::size_t> kth_slot(std::size_t t,std::size_t k) const {
        check_prefix(t);
        std::size_t need=0;
        auto i=find(1,0,base_,t,need,k);
        if (i==n_) return std::nullopt;
        return i;
    }
    std::optional<T> kth(std::size_t t,std::size_t k=0) const {
        auto i=kth_slot(t,k);
        return i?value_[*i]:std::nullopt;
    }
};

} // namespace eez::daily
