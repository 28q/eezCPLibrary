#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RetroactivePriorityQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactivePriorityQueue.hpp.html
#include "SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Partially retroactive: edit fixed historical slots, query only Q_now.
// Bridge method of Demaine, Iacono and Langerman (TALG 2007, §5.4).
template<class T,class Less=std::less<T>>
class RetroactivePriorityQueue {
    enum class Mark { empty,alive,dead,pop };
    struct Item { std::optional<T> value; Mark mark=Mark::empty; };
    struct Storage {
        std::vector<Item> data;
        [[no_unique_address]] Less less;
        Storage(std::size_t n,Less cmp):data(n),less(std::move(cmp)) {}
        bool before(int i,int j) const {
            const auto& a=*data[i].value;
            const auto& b=*data[j].value;
            if (less(a,b)) return true;
            if (less(b,a)) return false;
            return i<j;
        }
    };
    struct Summary {
        // h: deleted pushes minus pops. raw: all pushes minus pops.
        // Prefix/suffix extrema include the empty range.
        int h=0,hmin=0,hsuf=0,raw=0,rawmin=0;
        int alive=-1,dead=-1;
    };
    struct Join {
        const Storage* storage;
        Summary operator()(const Summary& a,const Summary& b) const {
            int alive=a.alive,dead=a.dead;
            if (b.alive!=-1 && (alive==-1 || storage->before(b.alive,alive))) alive=b.alive;
            if (b.dead!=-1 && (dead==-1 || storage->before(dead,b.dead))) dead=b.dead;
            return {a.h+b.h,std::min(a.hmin,a.h+b.hmin),std::max(b.hsuf,b.h+a.hsuf),
                    a.raw+b.raw,std::min(a.rawmin,a.raw+b.rawmin),alive,dead};
        }
    };
    std::unique_ptr<Storage> data_;
    SegmentTree<Summary,Join> tree_;
    static std::size_t capacity(std::size_t slots) {
        if (slots>static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("retroactive priority queue slots");
        return slots;
    }
    void check(int i) const {
        if (i<0 || static_cast<std::size_t>(i)>=slots()) throw std::out_of_range("priority queue slot");
    }
    void mark(int i,Mark kind) {
        auto& item=data_->data[i];
        item.mark=kind;
        Summary s;
        if (kind==Mark::alive) { s.raw=1; s.alive=i; }
        if (kind==Mark::dead) { s.raw=s.h=s.hsuf=1; s.dead=i; }
        if (kind==Mark::pop) { s.raw=s.rawmin=s.h=s.hmin=-1; }
        tree_.set(i,s);
        if (kind==Mark::empty || kind==Mark::pop) item.value.reset();
    }
    int previous_bridge(int t) const {
        const int h=tree_.fold(0,t).h;
        if (!h) return t;
        const auto l=tree_.min_left(t,[&](const Summary& b){ return b.hsuf<h; });
        if (!l) throw std::logic_error("missing previous bridge");
        return static_cast<int>(l-1);
    }
    int next_bridge(std::size_t t) const {
        const int h=tree_.fold(0,t).h;
        if (!h) return static_cast<int>(t);
        const auto r=tree_.max_right(t,[&](const Summary& b){ return b.hmin>-h; });
        if (r==slots()) throw std::logic_error("missing next bridge");
        return static_cast<int>(r+1);
    }
    bool can_subtract_one(int i) const {
        const auto t=static_cast<std::size_t>(i)+1;
        return tree_.fold(0,t).raw+tree_.fold(t,slots()).rawmin>0;
    }
    int first_survivor_before_next_bridge(int i) const {
        const auto r=next_bridge(static_cast<std::size_t>(i)+1);
        const auto j=tree_.fold(0,r).alive;
        if (j<0) throw std::logic_error("missing replacement survivor");
        return j;
    }
public:
    struct Entry { int slot; T value; };
    explicit RetroactivePriorityQueue(std::size_t n,Less less=Less{})
        :data_(std::make_unique<Storage>(capacity(n),std::move(less))),
         tree_(n,Summary{},Join{data_.get()}) {}
    std::size_t slots() const { return tree_.size(); }
    std::size_t size() const { return static_cast<std::size_t>(tree_.all_fold().raw); }
    bool empty() const { return size()==0; }
    std::optional<Entry> top() const {
        const int i=tree_.all_fold().alive;
        if (i<0) return std::nullopt;
        return Entry{i,*data_->data[i].value};
    }
    bool survives(int i) const { check(i); return data_->data[i].mark==Mark::alive; }
    bool occupied(int i) const { check(i); return data_->data[i].mark!=Mark::empty; }

    bool insert_push(int i,const T& value) {
        check(i);
        auto& item=data_->data[i];
        if (item.mark!=Mark::empty) return false;
        const int deleted=tree_.fold(previous_bridge(i),slots()).dead;
        item.value.emplace(value);
        if (deleted<0 || data_->before(deleted,i)) mark(i,Mark::alive);
        else { mark(i,Mark::dead); mark(deleted,Mark::alive); }
        return true;
    }
    bool insert_pop(int i) {
        check(i);
        if (data_->data[i].mark!=Mark::empty || !can_subtract_one(i)) return false;
        mark(first_survivor_before_next_bridge(i),Mark::dead);
        mark(i,Mark::pop);
        return true;
    }
    bool erase(int i) {
        check(i);
        const auto kind=data_->data[i].mark;
        if (kind==Mark::empty || (kind!=Mark::pop && !can_subtract_one(i))) return false;
        if (kind==Mark::pop) {
            const int deleted=tree_.fold(previous_bridge(i),slots()).dead;
            if (deleted<0) throw std::logic_error("missing replacement deletion");
            mark(deleted,Mark::alive);
        } else if (kind==Mark::dead) mark(first_survivor_before_next_bridge(i),Mark::dead);
        mark(i,Mark::empty);
        return true;
    }
};

} // namespace eez::daily
