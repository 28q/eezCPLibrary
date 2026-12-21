#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubsetSumMex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubsetSumMex.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Multiset of positive items: first unachievable subset sum, dynamically.
class DynamicSubsetSumMex {
public:
    using UInt=std::uint64_t;
    struct Frontier {
        std::optional<UInt> mex;
        std::optional<UInt> blocking_key;
        bool operator==(const Frontier&) const=default;
    };
private:
    static constexpr UInt cap=std::numeric_limits<UInt>::max();
    struct Summary {
        UInt need=0,sum=0;
        bool overflow=false;
    };
    static Summary combine(Summary a,Summary b) {
        // A saturated sum already meets every possible uint64 requirement.
        const auto need=std::max(a.need,b.need-std::min(a.sum,b.need));
        const bool over=a.overflow || b.overflow || b.sum>cap-a.sum;
        return {need,over?cap:a.sum+b.sum,over};
    }
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        UInt key,bit,count;
        Summary info{};
        std::size_t distinct=1;
        Ptr left,right;
        Node(UInt k,UInt n):key(k),bit(0),count(n) { pull(); }
        Node(UInt b,Ptr l,Ptr r):key(0),bit(b),count(0),left(std::move(l)),right(std::move(r)) { pull(); }
        void pull() {
            if (!bit) {
                const bool over=count>cap/key;
                info={key,over?cap:count*key,over};
            } else {
                key=left->key;
                distinct=left->distinct+right->distinct;
                info=combine(left->info,right->info);
            }
        }
    };
    Ptr root_;

    static void write(Ptr& p,UInt key,UInt count) {
        if (!p) {
            if (count) p=std::make_unique<Node>(key,count);
            return;
        }
        const auto bit=std::bit_floor(p->key^key);
        if (bit>p->bit) {
            if (!count) return;
            auto leaf=std::make_unique<Node>(key,count);
            if (key&bit) p=std::make_unique<Node>(bit,std::move(p),std::move(leaf));
            else p=std::make_unique<Node>(bit,std::move(leaf),std::move(p));
        } else if (!p->bit) {
            if (!count) p.reset();
            else { p->count=count; p->pull(); }
        } else {
            write((key&p->bit)?p->right:p->left,key,count);
            if (!p->left || !p->right) {
                auto child=std::move(p->left?p->left:p->right);
                p=std::move(child);
            } else p->pull();
        }
    }
    static void walk(const Ptr& p,Frontier& out) {
        if (!p || !out.mex || out.blocking_key) return;
        const auto m=*out.mex;
        if (m>=p->info.need) {
            if (p->info.overflow || p->info.sum>cap-m) out.mex.reset();
            else out.mex=m+p->info.sum;
        } else if (!p->bit) out.blocking_key=p->key;
        else { walk(p->left,out); walk(p->right,out); }
    }
    static void check(UInt key) {
        if (!key) throw std::invalid_argument("subset sum mex requires positive items");
    }
public:
    std::size_t distinct() const { return root_?root_->distinct:0; }
    UInt count(UInt key) const {
        const auto* p=root_.get();
        while(p) {
            if (!p->bit) return p->key==key?p->count:0;
            if (std::bit_floor(p->key^key)>p->bit) return 0;
            p=(key&p->bit)?p->right.get():p->left.get();
        }
        return 0;
    }
    void set_count(UInt key,UInt amount) { check(key); write(root_,key,amount); }
    void insert(UInt key,UInt amount=1) {
        check(key);
        const auto old=count(key);
        if (amount>cap-old) throw std::overflow_error("subset sum multiplicity");
        write(root_,key,old+amount);
    }
    bool erase(UInt key,UInt amount=1) {
        check(key);
        const auto old=count(key);
        if (old<amount) return false;
        write(root_,key,old-amount);
        return true;
    }
    // An input seed s is the guaranteed initial sum set [0,s).
    // Overflowing the uint64 domain yields an empty mex, never a wrapped one.
    Frontier frontier(UInt seed=1) const {
        if (!seed) throw std::invalid_argument("subset sum mex seed");
        Frontier out{seed,std::nullopt};
        walk(root_,out);
        return out;
    }
    std::optional<UInt> mex(UInt seed=1) const { return frontier(seed).mex; }
    UInt minimum_seed() const { return root_?root_->info.need:1; }
};

} // namespace eez::daily
