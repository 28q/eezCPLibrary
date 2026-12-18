#include "../daily/data-structure/GlobalRelabelArray.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

using eez::daily::GlobalRelabelArray;
using S=std::int64_t;
std::mt19937_64 rng(962791);
int pick(int n) { return static_cast<int>(rng()%n); }

void reference() {
    for(int t=0;t<390;++t) {
        int n=pick(160);
        std::vector<S> a(n);
        for(auto& x:a) x=pick(11)-5;
        GlobalRelabelArray<S> ds(a);
        auto val=[&]() -> S {
            int x=pick(30);
            if (x==0) return std::numeric_limits<S>::min();
            if (x==1) return std::numeric_limits<S>::max();
            if (x<=4) return static_cast<S>(rng());
            return x-18;
        };
        for(int q=0;q<1000;++q) {
            S x=val(),y=val();
            int k=pick(5);
            if(k==0) {
                const auto expected=x==y?0:std::count(a.begin(),a.end(),x);
                assert(ds.replace_all(x,y)==static_cast<std::size_t>(expected));
                std::replace(a.begin(),a.end(),x,y);
            } else if(k==1) {
                ds.swap_labels(x,y);
                for(auto& v:a) { if(v==x) v=y; else if(v==y) v=x; }
            } else if(k==2 && n) {
                int i=pick(n);
                assert(ds.set(i,x)==(a[i]!=x));
                a[i]=x;
            } else {
                assert(ds.count(x)==static_cast<std::size_t>(std::count(a.begin(),a.end(),x)));
                if(n) {
                    int i=pick(n);
                    assert(ds.get(i)==a[i]);
                }
            }
            assert(ds.size()==a.size());
            if(q%7==0) {
                assert(ds.materialize()==a);
                std::map<S,std::size_t> hist,got;
                for(auto i:a) ++hist[i];
                ds.for_each_label([&](auto c,auto f){assert(got.emplace(c,f).second);});
                assert(got==hist && ds.distinct()==hist.size());
            }
        }
        assert(ds.materialize()==a);
    }
}
void compare_only() {
    struct Label { std::string text; };
    auto less=[](const Label& a,const Label& b){ return a.text.size()<b.text.size(); };
    const std::vector<Label> a{{"a"},{"long"},{"b"},{"qq"}};
    GlobalRelabelArray<Label,decltype(less)> ds(a,less);
    assert(ds.distinct()==3 && ds.get(2).text=="a");
    assert(!ds.set(2,{"c"}));
    assert(ds.replace_all({"z"},{"xxxx"})==2);
    assert(ds.get(0).text=="long" && ds.count({"yyyy"})==3);
    assert(ds.set(1,{"mmm"}) && ds.count({"aaa"})==1);
    ds.swap_labels({"cc"},{"xxxxx"});
    assert(ds.get(3).text=="xxxxx");
    ds.swap_labels({"xxxxx"},{"abcd"});
    assert(ds.get(3).text=="long" && ds.get(0).text=="xxxxx");
    auto copy=ds;
    copy.replace_all({"xxxxx"},{"long"});
    assert(ds.get(0).text=="xxxxx" && copy.get(0).text=="long");
}
void chains() {
    constexpr int n=220000;
    std::vector<int> a(n);
    for(int i=0;i<n;++i) a[i]=i;
    GlobalRelabelArray<int> ds(a);
    for(int i=0;i<n-1;++i)
        assert(ds.replace_all(i,i+1)==static_cast<std::size_t>(i+1));
    assert(ds.distinct()==1 && ds.count(n-1)==n && ds.get(0)==n-1);
    const auto before=ds.allocated_groups();
    assert(ds.set(0,-1) && ds.allocated_groups()==before+1);
    for(int i=-2;i>-50002;--i) assert(ds.set(0,i));
    assert(ds.allocated_groups()==before+1 && ds.count(-50001)==1);
    ds.swap_labels(-50001,n-1);
    assert(ds.get(0)==n-1 && ds.get(1)==-50001 && ds.count(-50001)==n-1);
    assert(ds.replace_all(n-1,-50001)==1);
    const auto out=ds.materialize();
    assert(std::all_of(out.begin(),out.end(),[](int x){return x==-50001;}));
    bool bad=false;
    try { (void)ds.get(n); } catch(const std::out_of_range&) { bad=true; }
    assert(bad);
}
int main() { reference(); compare_only(); chains(); }
