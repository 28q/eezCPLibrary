#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedMinMaxQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedMinMaxQueue.hpp.html
#include <array>
#include <cstddef>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Key,class Less = std::less<>>
class IndexedMinMaxQueue {
public:
    using Id = std::size_t;

private:
    static constexpr Id missing_ = Id(-1);
    struct Heap {
        std::vector<Id> ids,pos;
    };
    std::vector<std::optional<Key>> keys_;
    [[no_unique_address]] Less less_;
    std::array<Heap,2> heaps_;

    bool earlier(Id a,Id b,int side) const {
        const auto& x = *keys_[a];
        const auto& y = *keys_[b];
        if (less_(x,y)) return side == 0;
        if (less_(y,x)) return side == 1;
        return a < b;
    }
    static void swap_at(Heap& h,std::size_t a,std::size_t b) {
        std::swap(h.ids[a],h.ids[b]);
        h.pos[h.ids[a]] = a;
        h.pos[h.ids[b]] = b;
    }
    void sink(Heap& h,std::size_t i,int side) {
        while (i < h.ids.size()/2) {
            auto c = 2*i+1;
            if (c+1 < h.ids.size() && earlier(h.ids[c+1],h.ids[c],side)) ++c;
            if (!earlier(h.ids[c],h.ids[i],side)) break;
            swap_at(h,c,i);
            i = c;
        }
    }
    void fix(Heap& h,std::size_t i,int side) {
        if (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side)) {
            do {
                const auto p = (i-1)/2;
                swap_at(h,i,p);
                i = p;
            } while (i != 0 && earlier(h.ids[i],h.ids[(i-1)/2],side));
        } else sink(h,i,side);
    }
    void initialize(bool build) {
        for (int side = 0; side < 2; ++side) {
            auto& h = heaps_[side];
            h.ids.reserve(keys_.size());
            h.pos.resize(keys_.size(),missing_);
            if (!build) continue;
            for (Id id = 0; id < keys_.size(); ++id) if (keys_[id]) {
                h.pos[id] = h.ids.size();
                h.ids.push_back(id);
            }
            for (auto i = h.ids.size()/2; i != 0;) sink(h,--i,side);
        }
    }
    void unlink(Id id) {
        for (int side = 0; side < 2; ++side) {
            auto& h = heaps_[side];
            const auto i = h.pos[id];
            swap_at(h,i,h.ids.size()-1);
            h.ids.pop_back();
            h.pos[id] = missing_;
            if (i < h.ids.size()) fix(h,i,side);
        }
    }
    std::optional<std::pair<Id,Key>> pop(int side) {
        if (empty()) return std::nullopt;
        const auto id = heaps_[side].ids.front();
        unlink(id);
        std::optional<std::pair<Id,Key>> result(std::in_place,id,std::move(*keys_[id]));
        keys_[id].reset();
        return result;
    }

public:
    explicit IndexedMinMaxQueue(std::size_t capacity,Less less = {})
        : keys_(capacity),less_(std::move(less)) { initialize(false); }
    explicit IndexedMinMaxQueue(std::vector<std::optional<Key>> items,Less less = {})
        : keys_(std::move(items)),less_(std::move(less)) { initialize(true); }

    std::size_t capacity() const { return keys_.size(); }
    std::size_t size() const { return heaps_[0].ids.size(); }
    bool empty() const { return size() == 0; }
    const std::optional<Key>& get(Id id) const { return keys_.at(id); }
    bool contains(Id id) const { return get(id).has_value(); }

    void set(Id id,Key key) {
        auto& old = keys_.at(id);
        const bool present = old.has_value();
        old = std::move(key);
        for (int side = 0; side < 2; ++side) {
            auto& h = heaps_[side];
            if (!present) {
                h.pos[id] = h.ids.size();
                h.ids.push_back(id);
            }
            fix(h,h.pos[id],side);
        }
    }
    bool erase(Id id) {
        if (!contains(id)) return false;
        unlink(id);
        keys_[id].reset();
        return true;
    }
    std::optional<Key> extract(Id id) {
        if (!contains(id)) return std::nullopt;
        unlink(id);
        auto key = std::move(keys_[id]);
        keys_[id].reset();
        return key;
    }
    std::optional<Id> min_id() const {
        if (empty()) return std::nullopt;
        return heaps_[0].ids.front();
    }
    std::optional<Id> max_id() const {
        if (empty()) return std::nullopt;
        return heaps_[1].ids.front();
    }
    std::optional<std::pair<Id,Key>> pop_min() { return pop(0); }
    std::optional<std::pair<Id,Key>> pop_max() { return pop(1); }
};

}  // namespace eez::daily
