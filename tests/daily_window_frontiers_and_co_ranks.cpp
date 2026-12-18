#include "../daily/algorithm/MonotoneWindowFrontiers.hpp"
#include "../daily/algorithm/SortedMergeView.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <deque>
#include <functional>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

using namespace eez::daily;
std::mt19937_64 rng(249813);
int pick(int n) { return static_cast<int>(rng()%n); }
struct Scan {
    const std::vector<int>& a;
    int threshold,sum=0,distinct=0;
    std::array<int,8> count{};
    std::deque<std::size_t> active;
    void push_right(std::size_t i) {
        if (!active.empty()) assert(active.back()+1==i);
        active.push_back(i);
        sum+=a[i];
        distinct+=(count[a[i]]++==0);
    }
    bool try_push_right(std::size_t i) {
        if (sum+a[i]>threshold) return false;
        push_right(i);
        return true;
    }
    bool accepts(std::size_t l,std::size_t r) const {
        assert(active.size()==r-l);
        if(!active.empty()) assert(active.front()==l && active.back()+1==r);
        return distinct>=threshold;
    }
    void pop_left(std::size_t i) {
        assert(active.front()==i);
        active.pop_front();
        sum-=a[i]; distinct-=(--count[a[i]]==0);
    }
};
MonotoneWindowFrontiers brute(const std::vector<int>& a,int k,bool maximum) {
    MonotoneWindowFrontiers out;
    for(std::size_t l=0;l<a.size();++l) {
        auto endpoint=maximum?l:a.size()+1;
        int sum=0,distinct=0;
        std::array<int,8> count{};
        for(std::size_t r=l;r<=a.size();++r) {
            if(r!=l) { sum+=a[r-1]; distinct+=(count[a[r-1]]++==0); }
            if(maximum?sum>k:distinct<k) continue;
            if(maximum) endpoint=r; else endpoint=std::min(endpoint,r);
            if(r==l) continue;
            ++out.nonempty_count;
            if(!out.shortest || r-l<out.shortest->r-out.shortest->l) out.shortest=MonotoneWindowInterval{l,r};
            if(!out.longest || r-l>out.longest->r-out.longest->l) out.longest=MonotoneWindowInterval{l,r};
        }
        out.right.push_back(endpoint);
    }
    return out;
}
void windows() {
    for(int t=0;t<2900;++t) {
        std::vector<int> a(pick(220));
        for(auto& x:a) x=pick(8);
        const int k=pick(35),d=pick(11);
        Scan upper{a,k,0,0,{},{}};
        Scan lower{a,d,0,0,{},{}};
        auto check=[](const auto& a,const auto& b) {
            assert(a.right==b.right && a.nonempty_count==b.nonempty_count);
            assert(a.shortest==b.shortest && a.longest==b.longest);
        };
        check(monotone_max_right(a.size(),upper),brute(a,k,true));
        check(monotone_min_right(a.size(),lower),brute(a,d,false));
        assert(lower.active.empty() && lower.sum==0 && upper.active.empty() && upper.sum==0);
    }
    const std::vector<int> all(200000,2);
    Scan s{all,0,0,0,{},{}};
    const auto out=monotone_min_right(all.size(),s);
    assert(out.nonempty_count==std::uint64_t{200000}*200001/2 && out.right.back()==199999);
    Scan none{all,1,0,0,{},{}};
    const auto no=monotone_max_right(all.size(),none);
    assert(!no.shortest && !no.longest && no.right.back()==199999 && no.nonempty_count==0);
}
void merge_ranks() {
    struct Item { int key,label; bool operator==(const Item&) const=default; };
    for (int t=0;t<1500;++t) {
        auto less=[&](const Item& a,const Item& b){return t%3?a.key<b.key:a.key>b.key;};
        std::vector<Item> a(pick(160)),b(pick(160));
        for(std::size_t i=0;i<a.size();++i) a[i]={pick(20),static_cast<int>(i)};
        for(std::size_t i=0;i<b.size();++i) b[i]={pick(20),1000+static_cast<int>(i)};
        std::stable_sort(a.begin(),a.end(),less);
        std::stable_sort(b.begin(),b.end(),less);
        using View=SortedMergeView<Item,decltype(less)>;
        using Loc=View::Location;
        const View view(a,b,less);
        std::vector<std::pair<Loc,Item>> ref;
        for(std::size_t i=0;i<a.size();++i) ref.emplace_back(Loc{false,i},a[i]);
        for(std::size_t j=0;j<b.size();++j) ref.emplace_back(Loc{true,j},b[j]);
        std::stable_sort(ref.begin(),ref.end(),[&](const auto& x,const auto& y){return less(x.second,y.second);});
        std::size_t m=0,n=0;
        assert(view.size()==ref.size());
        for(std::size_t k=0;k<=ref.size();++k) {
            assert((view.split(k)==std::pair{m,n}));
            if(k==ref.size()) break;
            const auto [loc,x]=ref[k];
            assert(loc==view.location(k) && view.at(k)==x);
            if(loc.second) ++n; else ++m;
        }
        for(int q=0;q<40;++q) {
            int l=pick(ref.size()+1),r=pick(ref.size()+1);
            if(l>r) std::swap(l,r);
            std::vector<std::pair<Loc,Item>> got;
            view.visit(l,r,[&](auto loc,auto x){got.emplace_back(loc,x);});
            assert(std::equal(got.begin(),got.end(),ref.begin()+l,ref.begin()+r));
            const Item x{pick(24)-2,0};
            std::size_t before=0,through=0;
            for(const auto& [loc,y]:ref) { before+=less(y,x); through+=!less(x,y); }
            assert(view.count_before(x)==before && view.count_through(x)==through);
        }
    }
    std::vector<int> a(700000),b{399999};
    std::iota(a.begin(),a.end(),0);
    SortedMergeView<int> view(a,b);
    assert(!view.location(399999).second && view.location(400000).second && view.at(400001)==400000);
    bool bad=false;
    try { (void)view.split(view.size()+1); } catch (const std::out_of_range&) { bad=true; }
    assert(bad);
}
int main() { windows(); merge_ranks(); }
