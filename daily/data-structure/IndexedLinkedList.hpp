#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedLinkedList.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedLinkedList.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// One doubly linked order over reusable integer handles. Links use a
// circular sentinel, and reversing the logical direction is constant time.
class IndexedLinkedList {
public:
    using Id=std::uint32_t;
private:
    struct Link { Id prev,next; };
    Id head_;
    std::vector<Link> links_;
    std::size_t size_=0;
    bool reversed_=false;

    static Id check_capacity(std::size_t n) {
        if (n>=std::numeric_limits<Id>::max()) throw std::length_error("indexed list capacity");
        return static_cast<Id>(n);
    }
    void check(Id i) const {
        if (i>=head_) throw std::out_of_range("indexed list handle");
    }
    bool linked(Id i) const { return links_[i].next!=i; }
    Id forward(Id i) const { return reversed_?links_[i].prev:links_[i].next; }
    Id backward(Id i) const { return reversed_?links_[i].next:links_[i].prev; }
    void connect(Id a,Id b) {
        if (reversed_) { links_[a].prev=b; links_[b].next=a; }
        else { links_[a].next=b; links_[b].prev=a; }
    }
    void unlink(Id i) {
        connect(backward(i),forward(i));
        links_[i]={i,i};
    }
    void link_after(Id pos,Id i) {
        const auto next=forward(pos);
        connect(pos,i);
        connect(i,next);
    }
    bool add_after(Id pos,Id i) {
        if (linked(i)) return false;
        link_after(pos,i);
        ++size_;
        return true;
    }
    std::optional<Id> item(Id i) const { return i==head_?std::nullopt:std::optional<Id>(i); }
public:
    explicit IndexedLinkedList(std::size_t capacity,std::span<const Id> initial={})
        :head_(check_capacity(capacity)),links_(capacity+1) {
        for(Id i=0;i<=head_;++i) links_[i]={i,i};
        for(Id i:initial)
            if(!push_back(i)) throw std::invalid_argument("repeated indexed list handle");
    }
    std::size_t capacity() const { return head_; }
    std::size_t size() const { return size_; }
    bool empty() const { return size_==0; }
    bool contains(Id i) const { check(i); return linked(i); }
    std::optional<Id> first() const { return item(forward(head_)); }
    std::optional<Id> last() const { return item(backward(head_)); }
    std::optional<Id> next(Id i) const { check(i); return linked(i)?item(forward(i)):std::nullopt; }
    std::optional<Id> previous(Id i) const { check(i); return linked(i)?item(backward(i)):std::nullopt; }
    bool push_front(Id i) { check(i); return add_after(head_,i); }
    bool push_back(Id i) { check(i); return add_after(backward(head_),i); }
    bool insert_after(Id pos,Id i) {
        check(pos); check(i);
        return linked(pos) && add_after(pos,i);
    }
    bool insert_before(Id pos,Id i) {
        check(pos); check(i);
        return linked(pos) && add_after(backward(pos),i);
    }
    bool erase(Id i) {
        check(i);
        if (!linked(i)) return false;
        unlink(i);
        --size_;
        return true;
    }
    bool move_after(Id pos,Id i) {
        check(pos); check(i);
        if (pos==i || !linked(pos) || !linked(i) || forward(pos)==i) return false;
        unlink(i);
        link_after(pos,i);
        return true;
    }
    bool move_before(Id pos,Id i) {
        check(pos); check(i);
        if (pos==i || !linked(pos) || !linked(i) || backward(pos)==i) return false;
        unlink(i);
        link_after(backward(pos),i);
        return true;
    }
    void reverse() { reversed_=!reversed_; }
    bool rotate_to(Id i) {
        check(i);
        if (!linked(i) || forward(head_)==i) return false;
        unlink(head_);
        link_after(backward(i),head_);
        return true;
    }
    std::vector<Id> materialize() const {
        std::vector<Id> a;
        a.reserve(size_);
        for(auto i=forward(head_);i!=head_;i=forward(i)) a.push_back(i);
        return a;
    }
};

} // namespace eez::daily
