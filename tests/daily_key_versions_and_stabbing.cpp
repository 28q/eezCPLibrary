#include "../daily/data-structure/PersistentRadixMap.hpp"
#include "../daily/data-structure/StaticIntervalStabbingIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <random>
#include <string>
#include <tuple>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using S=std::int64_t;
std::mt19937_64 rng(459181);
int pick(int n) { return static_cast<int>(rng()%n); }
using Tuple=std::tuple<U,std::optional<std::string>,std::optional<std::string>>;
std::vector<Tuple> ref_diff(const std::map<U,std::string>& a,const std::map<U,std::string>& b) {
    auto i=a.begin(),j=b.begin();
    std::vector<Tuple> out;
    while (i!=a.end() || j!=b.end()) {
        if (j==b.end() || (i!=a.end() && i->first<j->first)) {
            out.emplace_back(i->first,i->second,std::nullopt);
            ++i;
        } else if (i==a.end() || j->first<i->first) {
            out.emplace_back(j->first,std::nullopt,j->second);
            ++j;
        } else {
            if (i->second!=j->second) out.emplace_back(i->first,i->second,j->second);
            ++i; ++j;
        }
    }
    return out;
}
void maps() {
    using Map=PersistentRadixMap<U,std::string>;
    for (int t=0;t<210;++t) {
        std::vector<Map> versions(2);
        std::vector<std::map<U,std::string>> ref(2);
        std::vector<U> keys{0,1,~U{0},U{1}<<63};
        for(int i=0;i<75;++i) keys.push_back(i<32?U{1}<<i:rng());
        for(int q=0;q<620;++q) {
            int i=pick(versions.size());
            U key=keys[pick(keys.size())];
            if (q%5<2) {
                auto want=ref[i];
                auto value=std::to_string(pick(20));
                versions.push_back(versions[i].set(key,value));
                want[key]=value;
                ref.push_back(std::move(want));
            } else if (q%5==2) {
                auto want=ref[i];
                auto previous=versions[i].allocated_nodes();
                versions.push_back(versions[i].erase(key));
                if (!want.erase(key)) assert(versions[i].allocated_nodes()==previous);
                ref.push_back(std::move(want));
            } else {
                const auto& m=versions[i];
                auto it=ref[i].find(key);
                assert(m.size()==ref[i].size() && m.contains(key)==(it!=ref[i].end()));
                if (it==ref[i].end()) assert(!m.get(key)); else assert(m.get(key)==it->second);
                assert(m.order_of_key(key)==static_cast<U>(std::distance(ref[i].begin(),ref[i].lower_bound(key))));
                U rank=0;
                for (const auto& [k,v]:ref[i]) {
                    auto x=m.kth(rank++);
                    assert(x && x->key==k && x->value==v);
                }
                assert(!m.kth(rank));
                const auto j=pick(versions.size());
                std::vector<Tuple> out;
                m.differences(versions[j],[&](auto k,const auto& a,const auto& b){out.emplace_back(k,a,b);});
                assert(out==ref_diff(ref[i],ref[j]));
            }
        }
    }
    using Tiny=PersistentRadixMap<unsigned char,int>;
    Tiny tiny,other;
    for(int i=0;i<256;++i) tiny=tiny.set(static_cast<unsigned char>(i),i);
    for(int i=255;i>=0;--i) other=other.set(static_cast<unsigned char>(i),i);
    assert(tiny.size()==256 && tiny.order_of_key(255)==255);
    tiny.differences(other,[](auto,const auto&,const auto&){ assert(false); });
    auto next=tiny.set(240,10).erase(0).erase(255);
    int seen=0;
    tiny.differences(next,[&](auto k,const auto& a,const auto& b){
        assert(a==k);
        if(!seen) assert(k==0 && !b);
        if(seen==1) assert(k==240 && b==10);
        if(seen==2) assert(k==255 && !b);
        ++seen;
    });
    assert(seen==3);
    PersistentRadixMap<U,int> stress;
    for(U i=0;i<150000;++i) stress=stress.set(i,i^1);
    auto less=stress.erase(8).set(~U{0},2);
    seen=0;
    stress.differences(less,[&](auto k,const auto& old,const auto& now){
        // Edits to a handle during emission must not change the traversal.
        less=less.set(9,123);
        if(!seen) assert(k==8 && old==9 && !now);
        else assert(k==~U{0} && !old && now==2);
        ++seen;
    });
    assert(seen==2 && stress.get(9)==8 && less.get(9)==123);
}
void stabbing() {
    using Index=StaticIntervalStabbingIndex<S,int>;
    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
    for (int t=0;t<370;++t) {
        int n=pick(160);
        std::vector<Index::Interval> a;
        auto coord=[&]() -> S {
            int x=pick(120);
            return x==0?lo:x==1?hi:x-60;
        };
        for(int i=0;i<n;++i) {
            auto l=coord(),r=coord();
            if(l>r) std::swap(l,r);
            a.push_back({l,r,pick(12)-6});
        }
        const Index ds(a);
        assert(ds.size()==a.size());
        for(int q=0;q<350;++q) {
            auto x=coord();
            auto y=pick(18)-9;
            std::vector<std::size_t> want;
            for(std::size_t i=0;i<a.size();++i)
                if(a[i].l<=x && x<a[i].r) want.push_back(i);
            std::sort(want.begin(),want.end(),[&](auto i,auto j){
                return std::tie(a[i].priority,i)<std::tie(a[j].priority,j);
            });
            assert(ds.count(x)==want.size() && !ds.kth(x,want.size()));
            std::size_t better=0;
            for(std::size_t k=0;k<want.size();++k) {
                auto i=want[k];
                assert(ds.kth(x,k)==i && ds.active_rank(x,i)==k);
                better+=a[i].priority<y;
            }
            assert(ds.count_better(x,y)==better);
            if(n) {
                auto i=pick(n);
                if (!(a[i].l<=x && x<a[i].r)) assert(!ds.active_rank(x,i));
                assert(ds.interval(i).priority==a[i].priority);
            }
        }
    }
    using Desc=StaticIntervalStabbingIndex<std::string,int,std::greater<std::string>,std::greater<int>>;
    Desc a({{"z","a",5},{"m","a",10},{"q","q",20}});
    assert(a.count("m")==2 && a.kth("m",0)==1 && a.count_better("m",5)==1);
    assert(!a.active_rank("m",2) && a.count("a")==0 && a.count("z")==1);
}
int main(){ maps(); stabbing(); }
