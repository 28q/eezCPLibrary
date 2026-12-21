#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicWeightedQuantile.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicWeightedQuantile.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <compare>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

namespace eez::daily {

// Arbitrary signed 64-bit keys, positive integer masses, exact L1 cost.
class DynamicWeightedQuantile {
public:
    using Key=std::int64_t;
    using Weight=std::uint64_t;
    struct Cost {
        std::uint64_t hi=0,lo=0;
        auto operator<=>(const Cost&) const=default;
        std::string decimal() const {
            std::array<std::uint32_t,4> words{std::uint32_t(lo),std::uint32_t(lo>>32),
                                             std::uint32_t(hi),std::uint32_t(hi>>32)};
            std::string out;
            bool nonzero;
            do {
                std::uint64_t carry=0;
                nonzero=false;
                for (auto i=words.size();i--;) {
                    const auto v=(carry<<32)|words[i];
                    words[i]=static_cast<std::uint32_t>(v/10);
                    carry=v%10;
                    nonzero=nonzero || words[i]!=0;
                }
                out.push_back(static_cast<char>('0'+carry));
            } while (nonzero);
            std::reverse(out.begin(),out.end());
            return out;
        }
    };
private:
    using U=std::uint64_t;
    static constexpr U cap=std::numeric_limits<U>::max(),sign=U{1}<<63;
    static U encode(Key x) { return U(x)^sign; }
    static Key decode(U x) {
        return x<sign?std::numeric_limits<Key>::min()+static_cast<Key>(x):static_cast<Key>(x-sign);
    }
    static Cost plus(Cost a,Cost b) {
        const auto lo=a.lo+b.lo;
        return {a.hi+b.hi+(lo<a.lo),lo};
    }
    static Cost minus(Cost a,Cost b) {
        return {a.hi-b.hi-(a.lo<b.lo),a.lo-b.lo};
    }
    static Cost multiply(U a,U b) {
        constexpr U mask=(U{1}<<32)-1;
        const U u=a&mask,v=a>>32,x=b&mask,y=b>>32;
        const U p=u*x,q=u*y,r=v*x,s=v*y;
        const U m=(p>>32)+(q&mask)+(r&mask);
        return {s+(q>>32)+(r>>32)+(m>>32),(m<<32)|(p&mask)};
    }
    struct Summary {
        Weight mass=0;
        Cost area{};
    };
    static Summary merge(Summary a,Summary b) { return {a.mass+b.mass,plus(a.area,b.area)}; }
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        U key,bit;
        Summary info{};
        Ptr left,right;
        Node(U k,Weight w):key(k),bit(0),info{w,multiply(k,w)} {}
        Node(U b,Ptr l,Ptr r):key(0),bit(b),left(std::move(l)),right(std::move(r)) { pull(); }
        void pull() {
            key=left->key;
            info=merge(left->info,right->info);
        }
    };
    Ptr root_;
    static void write(Ptr& p,U key,Weight w) {
        if (!p) { if(w) p=std::make_unique<Node>(key,w); return; }
        const auto diff=std::bit_floor(p->key^key);
        if (diff>p->bit) {
            if (!w) return;
            auto leaf=std::make_unique<Node>(key,w);
            if (key&diff) p=std::make_unique<Node>(diff,std::move(p),std::move(leaf));
            else p=std::make_unique<Node>(diff,std::move(leaf),std::move(p));
        } else if (!p->bit) {
            if (!w) p.reset();
            else p->info={w,multiply(key,w)};
        } else {
            write(key&p->bit?p->right:p->left,key,w);
            if (!p->left || !p->right) {
                auto child=std::move(p->left?p->left:p->right);
                p=std::move(child);
            } else p->pull();
        }
    }
    Summary prefix(U key) const {
        const auto* p=root_.get();
        Summary out;
        while (p) {
            if (key<=p->key) break;
            if (!p->bit || std::bit_floor(p->key^key)>p->bit) return merge(out,p->info);
            if (key&p->bit) { out=merge(out,p->left->info); p=p->right.get(); }
            else p=p->left.get();
        }
        return out;
    }
public:
    Weight total_weight() const { return root_?root_->info.mass:0; }
    Weight weight(Key value) const {
        auto key=encode(value);
        const auto* p=root_.get();
        while (p) {
            if (!p->bit) return p->key==key?p->info.mass:0;
            if (std::bit_floor(p->key^key)>p->bit) return 0;
            p=(key&p->bit)?p->right.get():p->left.get();
        }
        return 0;
    }
    void set_weight(Key x,Weight w) {
        if (w>cap-(total_weight()-weight(x))) throw std::overflow_error("total quantile weight");
        write(root_,encode(x),w);
    }
    void add_weight(Key x,Weight w=1) {
        if (w>cap-total_weight()) throw std::overflow_error("total quantile weight");
        write(root_,encode(x),weight(x)+w);
    }
    bool erase_weight(Key x,Weight w=1) {
        const auto old=weight(x);
        if (old<w) return false;
        write(root_,encode(x),old-w);
        return true;
    }
    Weight weight_below(Key x) const { return prefix(encode(x)).mass; }
    Weight weight_at_most(Key x) const { return weight_below(x)+weight(x); }
    std::optional<Key> kth(Weight k) const {
        if (k>=total_weight()) return std::nullopt;
        const auto* p=root_.get();
        while(p->bit) {
            const auto w=p->left->info.mass;
            if (k<w) p=p->left.get();
            else { k-=w; p=p->right.get(); }
        }
        return decode(p->key);
    }
    std::optional<std::pair<Key,Key>> median_interval() const {
        const auto w=total_weight();
        if (!w) return std::nullopt;
        return std::pair{*kth((w-1)/2),*kth(w/2)};
    }
    Cost absolute_cost(Key x) const {
        if (!root_) return {};
        const auto key=encode(x);
        const auto all=root_->info,before=prefix(key);
        const auto left=minus(multiply(before.mass,key),before.area);
        const auto right=minus(minus(all.area,before.area),multiply(all.mass-before.mass,key));
        return plus(left,right);
    }
    Cost minimum_cost() const {
        const auto m=median_interval();
        return m?absolute_cost(m->first):Cost{};
    }
};

} // namespace eez::daily
