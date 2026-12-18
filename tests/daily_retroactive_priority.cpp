#include "../daily/data-structure/RetroactivePriorityQueue.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <random>
#include <set>
#include <utility>
#include <vector>

using eez::daily::RetroactivePriorityQueue;
struct Event { int kind=0,value=0; };
struct Replay { std::vector<bool> alive; int best=-1; std::size_t size=0; };
template<class Less>
std::optional<Replay> replay(const std::vector<Event>& a,Less less) {
    auto order=[&](int i,int j) {
        if (less(a[i].value,a[j].value)) return true;
        if (less(a[j].value,a[i].value)) return false;
        return i<j;
    };
    std::set<int,decltype(order)> heap(order);
    for (int i=0;i<static_cast<int>(a.size());++i) {
        if (a[i].kind==1) heap.insert(i);
        if (a[i].kind==2) {
            if (heap.empty()) return std::nullopt;
            heap.erase(heap.begin());
        }
    }
    Replay out{std::vector<bool>(a.size()),heap.empty()?-1:*heap.begin(),heap.size()};
    for(int i:heap) out.alive[i]=true;
    return out;
}
template<class Less>
void check(const RetroactivePriorityQueue<int,Less>& ds,const std::vector<Event>& a,Less less) {
    const auto ref=replay(a,less);
    assert(ref && ds.size()==ref->size && ds.empty()==(ref->size==0) && ds.slots()==a.size());
    const auto x=ds.top();
    if (ref->best<0) assert(!x);
    else assert(x && x->slot==ref->best && x->value==a[ref->best].value);
    for (int i=0;i<static_cast<int>(a.size());++i) {
        assert(ds.survives(i)==ref->alive[i]);
        assert(ds.occupied(i)==(a[i].kind!=0));
    }
}
template<class Less>
void edit(RetroactivePriorityQueue<int,Less>& ds,std::vector<Event>& a,int i,Event next,Less less) {
    auto b=a;
    b[i]=next;
    bool allowed=false,actual=false;
    if (next.kind==1) {
        allowed=!a[i].kind;
        actual=ds.insert_push(i,next.value);
    } else if (next.kind==2) {
        allowed=!a[i].kind && replay(b,less).has_value();
        actual=ds.insert_pop(i);
    } else {
        allowed=a[i].kind && replay(b,less).has_value();
        actual=ds.erase(i);
    }
    assert(allowed==actual);
    if (actual) a=std::move(b);
    check(ds,a,less);
}
void exhaustive() {
    constexpr int n=6;
    std::less<int> less;
    for (int code=0;code<(1<<(2*n));++code) {
        std::vector<Event> history(n);
        for (int i=0;i<n;++i) {
            auto k=(code>>(i*2))&3;
            history[i]=k<=2?Event{k,0}:Event{1,1};
        }
        if (!replay(history,less)) continue;
        for (int i=0;i<n;++i) for (Event e : {Event{},Event{1,-1},Event{1,0},Event{1,1},Event{2,0}}) {
            RetroactivePriorityQueue<int> ds(n);
            for (int j=0;j<n;++j)
                if (history[j].kind==1) assert(ds.insert_push(j,history[j].value));
                else if (history[j].kind==2) assert(ds.insert_pop(j));
            auto a=history;
            check(ds,history,less);
            edit(ds,a,i,e,less);
        }
    }
}
std::mt19937_64 rng(605687);
int pick(int n) { return static_cast<int>(rng()%n); }
void random_edits() {
    for (int t=0;t<330;++t) {
        int n=1+pick(145);
        auto less=[&](int a,int b){return t%2?a<b:a>b;};
        RetroactivePriorityQueue<int,decltype(less)> ds(n,less);
        std::vector<Event> a(n);
        for(int q=0;q<1100;++q) {
            int i=pick(n);
            int k=pick(8);
            const int v=q%31==0?std::numeric_limits<int>::min():
                        q%23==0?std::numeric_limits<int>::max():pick(30)-15;
            if (k<3) edit(ds,a,i,{1,v},less);
            else if (k<5) edit(ds,a,i,{2,0},less);
            else edit(ds,a,i,{0,0},less);
        }
    }
}
void stress() {
    constexpr int n=90000;
    RetroactivePriorityQueue<int> ds(2*n+1);
    for (int i=1;i<=n;++i) {
        assert(ds.insert_push(2*i-1,i));
        assert(ds.insert_pop(2*i));
    }
    assert(ds.empty() && !ds.top());
    assert(ds.insert_push(0,0));
    assert(ds.top()->value==n && ds.survives(2*n-1) && !ds.survives(0));
    assert(ds.erase(2*n) && ds.size()==2 && ds.top()->value==n-1);
    assert(ds.erase(0) && ds.size()==1 && ds.top()->value==n);
    assert(!ds.erase(1) && ds.occupied(1));
    assert(!ds.insert_push(2,123));
    auto moved=std::move(ds);
    assert(moved.top()->value==n && moved.insert_pop(2*n) && moved.empty());
    RetroactivePriorityQueue<int> empty(0);
    bool bad=false;
    try { (void)empty.insert_pop(0); } catch (const std::out_of_range&) { bad=true; }
    assert(bad);
}
int main(){ exhaustive(); random_edits(); stress(); }
