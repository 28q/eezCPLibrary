#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MinMaxHeap.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/MinMaxHeap.hpp.html
#include <bit>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Less = std::less<T>>
class MinMaxHeap {
    using S = std::size_t;
    std::vector<T> a_;
    [[no_unique_address]] Less less_;

    static S parent(S i) { return (i-1)/2; }
    static bool min_level(S i) { return (std::bit_width(i+1)%2) != 0; }
    bool better(S i,S j,bool min) const { return min ? less_(a_[i],a_[j]) : less_(a_[j],a_[i]); }
    void exchange(S i,S j) {
        // vector<bool>'s proxy references are not necessarily lvalues.
        using std::swap;
        if constexpr (std::is_same_v<T,bool>) {
            T v = a_[i]; a_[i] = a_[j]; a_[j] = v;
        } else swap(a_[i],a_[j]);
    }
    void rise(S i,bool min) {
        while (i >= 3) {
            S p = parent(parent(i));
            if (!better(i,p,min)) break;
            exchange(i,p); i = p;
        }
    }
    void sink(S i,bool min) {
        const S n = a_.size();
        while (i < n/2) {
            S j = i*2+1;
            auto visit = [&](S v){ if (v<n && better(v,j,min)) j=v; };
            for (S c=i*2+1; c<n && c<=i*2+2; ++c) {
                visit(c);
                if (c < n/2) { visit(c*2+1); visit(c*2+2); }
            }
            if (!better(j,i,min)) return;
            bool grand = parent(j) != i;
            exchange(j,i);
            if (!grand) return;
            S p = parent(j);
            if (better(j,p,!min)) exchange(j,p);
            i = j;
        }
    }
    S max_index() const {
        if (a_.empty()) throw std::out_of_range("MinMaxHeap empty");
        if (a_.size() == 1) return 0;
        return a_.size() < 3 || !less_(a_[1],a_[2]) ? 1 : 2;
    }
    T pop(S i) {
        T out = std::move(a_[i]);
        if (i == a_.size()-1) { a_.pop_back(); return out; }
        a_[i] = std::move(a_.back()); a_.pop_back(); sink(i,min_level(i));
        return out;
    }

public:
    explicit MinMaxHeap(Less less = {}) : less_(std::move(less)) {}
    explicit MinMaxHeap(std::vector<T> values, Less less = {})
        : a_(std::move(values)), less_(std::move(less)) {
        for (S i=a_.size()/2; i-- > 0;) sink(i,min_level(i));
    }
    S size() const { return a_.size(); }
    bool empty() const { return a_.empty(); }
    typename std::vector<T>::const_reference min() const {
        if (a_.empty()) throw std::out_of_range("MinMaxHeap empty");
        return a_.front();
    }
    typename std::vector<T>::const_reference max() const { return a_[max_index()]; }
    void push(T value) {
        S i = a_.size();
        a_.push_back(std::move(value));
        if (!i) return;
        bool min = min_level(i);
        S p = parent(i);
        if (better(i,p,!min)) { exchange(i,p); i=p; min=!min; }
        rise(i,min);
    }
    T pop_min() {
        if (a_.empty()) throw std::out_of_range("MinMaxHeap empty");
        return pop(0);
    }
    T pop_max() { return pop(max_index()); }
};

} // namespace eez::daily
