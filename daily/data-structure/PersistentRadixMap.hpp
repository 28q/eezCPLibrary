#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRadixMap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRadixMap.hpp.html
#include <algorithm>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// Branching snapshots of an unregistered unsigned-key map. Patricia
// paths are compressed; internal nodes carry only key metadata.
template<std::unsigned_integral Key,class T>
requires (!std::same_as<Key,bool> && std::numeric_limits<Key>::digits<=64)
class PersistentRadixMap {
    using Id=std::uint32_t;
    struct Node { Key key,bit; Id first,second,count; };
    struct Arena {
        std::deque<Node> nodes;
        std::deque<T> values;
        Node get(Id i) const { return nodes[i-1]; }
        Id size(Id i) const { return i?get(i).count:0; }
        Id add(Node p) {
            if (nodes.size()==std::numeric_limits<Id>::max()) throw std::length_error("radix map nodes");
            nodes.push_back(p);
            return static_cast<Id>(nodes.size());
        }
        Id leaf(Key key,const T& value) {
            if (values.size()==std::numeric_limits<Id>::max()) throw std::length_error("radix map values");
            const auto i=static_cast<Id>(values.size());
            values.push_back(value);
            return add({key,0,i,0,1});
        }
        Id branch(Key bit,Id a,Id b) {
            if (!a || !b) return a?a:b;
            return add({get(a).key,bit,a,b,static_cast<Id>(size(a)+size(b))});
        }
    };
    std::shared_ptr<Arena> arena_;
    Id root_=0;

    PersistentRadixMap(std::shared_ptr<Arena> a,Id p):arena_(std::move(a)),root_(p) {}
    static Key differing_bit(Key a,Key b) { return std::bit_floor(static_cast<Key>(a^b)); }
    Id insert(Id p,Id v,Key x) const {
        if (!p) return v;
        const auto n=arena_->get(p);
        const auto bit=differing_bit(n.key,x);
        if (!n.bit && !bit) return v;
        if (bit>n.bit)
            return (x&bit)?arena_->branch(bit,p,v):arena_->branch(bit,v,p);
        if (x&n.bit) return arena_->branch(n.bit,n.first,insert(n.second,v,x));
        return arena_->branch(n.bit,insert(n.first,v,x),n.second);
    }
    Id remove(Id p,Key x) const {
        if (!p) return 0;
        const auto n=arena_->get(p);
        if (!n.bit) return n.key==x?0:p;
        if (differing_bit(n.key,x)>n.bit) return p;
        if (x&n.bit) {
            const auto t=remove(n.second,x);
            return t==n.second?p:arena_->branch(n.bit,n.first,t);
        }
        const auto t=remove(n.first,x);
        return t==n.first?p:arena_->branch(n.bit,t,n.second);
    }
    Id find(Key x) const {
        auto p=root_;
        while (p) {
            const auto n=arena_->get(p);
            if (!n.bit) return n.key==x?p:0;
            if (differing_bit(n.key,x)>n.bit) return 0;
            p=(x&n.bit)?n.second:n.first;
        }
        return 0;
    }
    template<class Emit>
    static void one_side(const Arena& a,Id p,bool before,Emit& emit) {
        if (!p) return;
        const auto n=a.get(p);
        if (n.bit) {
            one_side(a,n.first,before,emit);
            one_side(a,n.second,before,emit);
        } else {
            const std::optional<T> v(a.values[n.first]),empty;
            if (before) emit(n.key,v,empty);
            else emit(n.key,empty,v);
        }
    }
    template<class Emit,class Equal>
    static void diff(const Arena& a,Id i,const Arena& b,Id j,Emit& emit,Equal& eq) {
        if (&a==&b && i==j) return;
        if (!i) { one_side(b,j,false,emit); return; }
        if (!j) { one_side(a,i,true,emit); return; }
        const auto x=a.get(i),y=b.get(j);
        if (differing_bit(x.key,y.key)>std::max(x.bit,y.bit)) {
            if (x.key<y.key) { one_side(a,i,true,emit); one_side(b,j,false,emit); }
            else { one_side(b,j,false,emit); one_side(a,i,true,emit); }
        } else if (x.bit>y.bit) {
            if (y.key&x.bit) { one_side(a,x.first,true,emit); diff(a,x.second,b,j,emit,eq); }
            else { diff(a,x.first,b,j,emit,eq); one_side(a,x.second,true,emit); }
        } else if (y.bit>x.bit) {
            if (x.key&y.bit) { one_side(b,y.first,false,emit); diff(a,i,b,y.second,emit,eq); }
            else { diff(a,i,b,y.first,emit,eq); one_side(b,y.second,false,emit); }
        } else if (x.bit) {
            diff(a,x.first,b,y.first,emit,eq);
            diff(a,x.second,b,y.second,emit,eq);
        } else {
            const std::optional<T> u(a.values[x.first]),v(b.values[y.first]);
            if (!eq(*u,*v)) emit(x.key,u,v);
        }
    }
public:
    struct Entry { Key key; T value; };
    PersistentRadixMap():arena_(std::make_shared<Arena>()) {}
    std::uint32_t size() const { return arena_->size(root_); }
    bool empty() const { return !root_; }
    std::size_t allocated_nodes() const { return arena_->nodes.size(); }
    std::size_t allocated_values() const { return arena_->values.size(); }
    bool contains(Key x) const { return find(x)!=0; }
    std::optional<T> get(Key x) const {
        const auto p=find(x);
        return p?std::optional<T>(arena_->values[arena_->get(p).first]):std::nullopt;
    }
    PersistentRadixMap set(Key x,const T& value) const {
        return PersistentRadixMap(arena_,insert(root_,arena_->leaf(x,value),x));
    }
    PersistentRadixMap erase(Key x) const { return PersistentRadixMap(arena_,remove(root_,x)); }
    std::uint32_t order_of_key(Key x) const {
        auto p=root_;
        Id count=0;
        while (p) {
            const auto n=arena_->get(p);
            if (x<=n.key) break;
            if (!n.bit || differing_bit(x,n.key)>n.bit) return count+n.count;
            if (x&n.bit) { count+=arena_->size(n.first); p=n.second; }
            else p=n.first;
        }
        return count;
    }
    std::optional<Entry> kth(std::uint32_t k) const {
        if (k>=size()) return std::nullopt;
        auto p=root_;
        for (;;) {
            const auto n=arena_->get(p);
            if (!n.bit) return Entry{n.key,arena_->values[n.first]};
            const auto a=arena_->size(n.first);
            if (k<a) p=n.first;
            else { k-=a; p=n.second; }
        }
    }
    template<class Emit,class Equal=std::equal_to<T>>
    void differences(const PersistentRadixMap& other,Emit emit,Equal eq=Equal{}) const {
        // Hold both arenas alive for the entire traversal, even if the
        // callback updates an external handle to the old versions.
        const auto a=arena_,b=other.arena_;
        diff(*a,root_,*b,other.root_,emit,eq);
    }
};

} // namespace eez::daily
