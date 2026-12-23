#include "../daily/algorithm/SingleStableSortIntervals.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using eez::daily::single_stable_sort_intervals;
using Region = eez::daily::StableSortIntervalRegion;
static std::size_t pairs = 0, intervals = 0;
template<class Comp>
static void check(const std::string& p, const std::string& q, Comp comp) {
    const auto n = p.size();
    auto v = single_stable_sort_intervals(p,q,comp);
    if (p != q) assert(v.size() <= 1);
    for (auto box : v) {
        assert(box.l_first <= box.l_last && box.l_last <= n);
        assert(box.r_first <= box.r_last && box.r_last <= n);
        assert(!box.contains(n+1,0) && !box.contains(0,n+1));
    }
    for (std::size_t l = 0; l <= n; ++l) for (std::size_t r = l; r <= n; ++r) {
        auto t = p;
        std::stable_sort(t.begin()+l,t.begin()+r,comp);
        const int got = std::count_if(v.begin(),v.end(),[=](Region box){return box.contains(l,r);});
        assert(got == (t == q)); // Includes exact coverage and absence of duplicates.
        ++intervals;
    }
    ++pairs;
}
static std::string word(int n, int i, int base) {
    std::string s(n,'a');
    for (auto& c:s) { c = static_cast<char>('a' + i%base); i/=base; }
    return s;
}
struct Record {
    int key, label;
    Record(int k, int v): key(k), label(v) {}
    Record(Record&&) = default;
    Record(const Record&) = delete;
    bool operator==(const Record&) const = default;
};
int main() {
    for (int n=0,num=1; n<=5; ++n,num*=3)
        for (int i=0; i<num; ++i) for (int j=0; j<num; ++j) {
            auto p=word(n,i,3), q=word(n,j,3);
            check(p,q,std::less<>{}); check(p,q,std::greater<>{});
        }
    // a/b are distinct payloads of one key; c/d are another key.
    for (int n=0,num=1; n<=4; ++n,num*=4)
        for (int i=0; i<num; ++i) for (int j=0; j<num; ++j) {
            auto p=word(n,i,4), q=word(n,j,4);
            check(p,q,[](int x,int y){return (x-'a')/2 < (y-'a')/2;});
            check(p,q,[](int x,int y){return (x-'a')/2 > (y-'a')/2;});
        }
    assert(single_stable_sort_intervals(std::string("a"),std::string("aa")).empty());
    // No equality/lexicographic order on payloads is synthesized from the comparator.
    // The records are not copyable and do not implement operator<.
    std::vector<Record> p,q;
    const int n = 200000;
    p.reserve(n); q.reserve(n);
    for (int i=0; i<n; ++i) p.emplace_back(i%2,i);
    for (int k=0; k<2; ++k) for (int i=k; i<n; i+=2) q.emplace_back(k,i);
    std::size_t comparisons=0;
    auto comp=[&](const Record& x,const Record& y){++comparisons;return x.key<y.key;};
    auto v=single_stable_sort_intervals(p,q,comp);
    assert(v.size()==1 && v.front().contains(0,n));
    assert(comparisons < 8u * static_cast<std::size_t>(n)); // two keys, not log N.
    assert(single_stable_sort_intervals(q,q,comp).size()==1);
    std::swap(q[0].label,q[1].label);
    assert(single_stable_sort_intervals(p,q,comp).empty());
    std::cout<<pairs<<" source/target/comparator cases; "<<intervals<<" intervals\n";
}
