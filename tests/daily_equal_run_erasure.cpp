#include "../daily/algorithm/EqualRunErasure.hpp"
#include <cassert>
#include <cctype>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>
using namespace eez::daily;

static std::vector<std::string> words(int n,int alphabet) {
    std::vector<std::string> out{""}; std::size_t a=0,b=1;
    for(int k=0;k<n;++k) {
        for(std::size_t i=a;i<b;++i) for(int c=0;c<alphabet;++c)
            out.push_back(out[i]+static_cast<char>('a'+c));
        a=b; b=out.size();
    }
    return out;
}
// Independent literal BFS: remove any nonempty uniform substring from the current whole word.
static std::map<std::string,int> distances(const std::string& source) {
    std::map<std::string,int> d{{source,0}}; std::vector<std::string> queue{source};
    for(std::size_t i=0;i<queue.size();++i) {
        const std::string p=queue[i]; const int nxt=d.at(p)+1;
        for(std::size_t l=0;l<p.size();++l)
            for(std::size_t r=l;r<p.size() && p[r]==p[l];++r) {
                auto q=p.substr(0,l)+p.substr(r+1);
                if(d.emplace(q,nxt).second) queue.push_back(std::move(q));
            }
    }
    return d;
}
template<class P,class Q,class Eq=std::equal_to<>>
static void replay(const P& p,const Q& q,const EqualRunErasurePlan& plan,Eq eq={}) {
    std::set<std::size_t> live;
    for(std::size_t i=0;i<p.size();++i) live.insert(live.end(),i);
    assert(plan.minimum==plan.moves.size() && plan.kept.size()==q.size());
    for(const auto [l,r]:plan.moves) {
        assert(l<r && r<=p.size());
        auto it=live.lower_bound(l); assert(it!=live.end() && *it<r);
        const auto first=*it;
        while(it!=live.end() && *it<r) { assert(eq(p[first],p[*it])); it=live.erase(it); }
    }
    assert(std::vector<std::size_t>(live.begin(),live.end())==plan.kept);
    for(std::size_t i=0;i<q.size();++i) assert(eq(p[plan.kept[i]],q[i]));
}
static std::pair<std::size_t,std::size_t> exhaustive(int n,int alphabet) {
    auto s=words(n,alphabet);std::size_t total=0,reachable=0;
    for(const auto& p:s) {
        auto d=distances(p);
        for(const auto& q:s) {
            ++total;
            const auto it=d.find(q);
            auto c=minimum_equal_run_erasures(p,q); auto x=equal_run_erasure_plan(p,q);
            assert(static_cast<bool>(x)==(it!=d.end()) && static_cast<bool>(x)==static_cast<bool>(c));
            if(x) {
                assert(*c==static_cast<std::size_t>(it->second) && x->minimum==*c);
                replay(p,q,*x); ++reachable;
            }
        }
    }
    return {total,reachable};
}
// Uncompressed cubic DP before the binary optimization, independently instantiated.
static std::size_t reference_clear(const std::string& p) {
    const auto n=p.size();
    std::vector<std::vector<std::size_t>> dp(n+1,std::vector<std::size_t>(n+1));
    for(std::size_t len=1;len<=n;++len) for(std::size_t l=0;l+len<=n;++l) {
        const auto r=l+len; dp[l][r]=1+dp[l+1][r];
        for(auto k=l+1;k<r;++k) if(p[l]==p[k])
            dp[l][r]=std::min(dp[l][r],dp[l+1][k]+dp[k][r]);
    }
    return dp[0][n];
}
// Fast dispatch intervals start at a live position; each cell is visited and spliced once.
static void large_binary_replay(const std::string& p) {
    auto a=equal_run_erasure_plan(p,std::string{}); assert(a && a->kept.empty());
    assert(a->minimum==p.size()/2+1 && a->moves.size()==a->minimum);
    assert(minimum_equal_run_erasures(p,std::string{})==a->minimum);
    const auto n=p.size();
    std::vector<std::size_t> next(n+1), prev(n+1);
    std::vector<bool> alive(n,true);
    for(std::size_t i=0;i<=n;++i) { next[i]=i<n?i+1:n; prev[i]=i?i-1:n; }
    std::size_t deleted=0;
    for(auto [l,r]:a->moves) {
        assert(l<r && r<=n && alive[l]); const auto before=prev[l];
        std::size_t i=l;
        while(i<r) { assert(alive[i] && p[i]==p[l]);alive[i]=false;++deleted;i=next[i]; }
        if(before<n) next[before]=i;
        prev[i]=before;
    }
    assert(deleted==n);
}
int main() {
    const auto a=exhaustive(7,2),b=exhaustive(5,3);
    for(const auto& w:words(12,2)) {
        auto bplan=equal_run_erasure_plan(w,std::string{});
        assert(bplan && bplan->minimum==reference_clear(w));
        replay(w,std::string{},*bplan);
    }
    for(const std::string& w:std::vector<std::string>{"abc","abacacb","ababababababababc","caabccbdabcc"}) {
        auto cplan=equal_run_erasure_plan(w,std::string{});
        assert(cplan && cplan->minimum==reference_clear(w)); replay(w,std::string{},*cplan);
    }
    std::string alternating(200000,'a');
    for(std::size_t i=1;i<alternating.size();i+=2) alternating[i]='b';
    large_binary_replay(alternating);
    alternating.pop_back();large_binary_replay(alternating);
    const auto check=[](const std::string& p,const std::string& q,std::size_t d) {
        auto x=equal_run_erasure_plan(p,q);assert(x&&x->minimum==d);
        assert(minimum_equal_run_erasures(p,q)==d);replay(p,q,*x);return *x;
    };
    check("aaaa","aa",1); // impossible under maximal-run-only rules
    auto opt=check("abab","b",2); assert(opt.kept[0]==3); // earliest embedding costs 3
    check("abbba","",2);
    check("abaca","",3); check("abcddcba","",4); // Codeforces 1132F official samples
    std::string prefix(100000,'a'),middle(100000,'b');
    check(prefix+middle+prefix,"",2); // 300,000 keys, only 3 compressed runs
    std::vector<long long> p(200004),q;
    for(std::size_t i=0;i<p.size();++i) p[i]=static_cast<long long>(i);
    p.front()=std::numeric_limits<long long>::min();p.back()=std::numeric_limits<long long>::max();
    for(std::size_t i=0;i<p.size();++i) if(i!=7 && i!=993 && i!=994 && i!=135004) q.push_back(p[i]);
    auto longplan=equal_run_erasure_plan(p,q);
    assert(longplan && longplan->minimum==4);replay(p,q,*longplan);
    struct Key{int id;}; // no ordering, hashing, or native == required
    std::vector<Key> pp{{1},{10},{1},{20},{2}},qq{{3},{15}};
    auto parity=[](const Key& x,const Key& y){return (x.id&1)==(y.id&1);};
    auto eqplan=equal_run_erasure_plan(pp,qq,parity);assert(eqplan&&eqplan->minimum==2);
    replay(pp,qq,*eqplan,parity);
    std::cout<<a.first+b.first<<" whole-word BFS comparisons; "<<a.second+b.second<<" shortest witnesses replayed\n";
}
