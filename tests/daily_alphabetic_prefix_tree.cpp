#include "../daily/string/AlphabeticPrefixTree.hpp"
#include "alphabetic_prefix_tree_vector_reference.hpp"
#include <cassert>
#include <random>
#include <string_view>

using namespace eez::daily;
using U=std::uint64_t;
using Id=std::size_t;
using Weights=std::vector<U>;

static U brute(const Weights& w) {
    const auto n=w.size();
    if (!n) return 0;
    std::vector<U> pref(n+1);
    for (Id i=0;i<n;++i) pref[i+1]=pref[i]+w[i];
    std::vector<std::vector<U>> dp(n,std::vector<U>(n+1));
    for (Id len=2;len<=n;++len)
        for (Id l=0;l+len<=n;++l) {
            const Id r=l+len;
            U best=~U(0);
            for (Id m=l+1;m<r;++m) best=std::min(best,dp[l][m]+dp[m][r]);
            dp[l][r]=best+pref[r]-pref[l];
        }
    return dp.front().back();
}

static void check(const Weights& w,U cost) {
    const AlphabeticPrefixTree tree(w);
    assert(tree.cost()==cost);
    if (w.empty()) {
        assert(tree.root()==tree.npos && tree.depths().empty() && !tree.decode_code({}));
        return;
    }
    assert(tree.root()<tree.nodes().size() && tree.nodes().size()==2*w.size()-1);
    std::vector<Id> stack{tree.root()},leaf;
    while (!stack.empty()) {
        const auto v=stack.back();
        stack.pop_back();
        const auto n=tree.nodes()[v];
        if (v<w.size()) {
            leaf.push_back(v);
            assert(n.left==tree.npos && n.right==tree.npos);
        } else {
            assert(tree.nodes()[n.left].parent==v && tree.nodes()[n.right].parent==v);
            stack.push_back(n.right);
            stack.push_back(n.left);
        }
    }
    assert(leaf.size()==w.size());
    U got=0;
    std::vector<std::uint8_t> prev;
    for (Id i=0;i<w.size();++i) {
        assert(leaf[i]==i);
        const auto code=tree.code(i);
        assert(code.size()==tree.depths()[i] && tree.decode_code(code)==i);
        if (i) {
            assert(std::lexicographical_compare(prev.begin(),prev.end(),code.begin(),code.end()));
            assert(prev.size()>code.size() || !std::equal(prev.begin(),prev.end(),code.begin()));
        }
        prev=code;
        got+=w[i]*code.size();
        auto over=code;
        over.push_back(0);
        assert(!tree.decode_code(over));
    }
    assert(got==cost && tree.nodes()[tree.root()].parent==tree.npos);
}

using Reference=eez::alphabetic_prefix_test_reference::AlphabeticPrefixTree;
static void identical(const Weights& w) {
    const AlphabeticPrefixTree a(w);
    const Reference b(w);
    assert(a.cost()==b.cost() && a.root()==b.root() && a.depths()==b.depths());
    assert(a.nodes().size()==b.nodes().size());
    for(Id i=0;i<a.nodes().size();++i){
        auto x=a.nodes()[i];auto y=b.nodes()[i];
        assert(x.left==y.left && x.right==y.right && x.parent==y.parent);
    }
    for(Id i=0;i<w.size();i+=31){
        auto x=a.code(i);
        assert(x==b.code(i) && a.decode_code(x)==b.decode_code(x) && a.decode_code(x)==i);
        if(!x.empty()){x.pop_back();assert(!a.decode_code(x) && !b.decode_code(x));}
        x.assign(1,2);assert(!a.decode_code(x) && !b.decode_code(x));
    }
}
static void same_overflow(const Weights& w) {
    bool a=false,b=false;
    try{(void)AlphabeticPrefixTree(w);}catch(const std::overflow_error& e){
        a=true;assert(std::string_view(e.what())=="alphabetic prefix tree cost overflow");
    }
    try{(void)Reference(w);}catch(const std::overflow_error& e){
        b=true;assert(std::string_view(e.what())=="alphabetic prefix tree cost overflow");
    }
    assert(a==b);
    if(!a)identical(w);
}
static void large_reference() {
    std::mt19937_64 gen(20261222);
    for(int n:{4095,4096,4097,5500,12000})for(int kind=0;kind<7;++kind){
        Weights w(n);
        for(int i=0;i<n;++i){
            if(kind==0)w[i]=gen()%10000000;
            if(kind==1)w[i]=U(i);
            if(kind==2)w[i]=U(n-i);
            if(kind==3)w[i]=1;
            if(kind==4)w[i]=i%101?0:U(1)<<45;
            if(kind==5)w[i]=gen()%9;
        }
        identical(w);
    }
    for(int n:{4095,4096,4097}){
        Weights w(n);w.front()=~U(0);same_overflow(w);
        w.back()=1;same_overflow(w); // input sum overflow
        w.front()=0;w[n/2]=~U(0);w.back()=0;same_overflow(w); // merge cost overflow with total exactly UINT64_MAX
        w[n/2]=0;w.back()=~U(0);same_overflow(w);
    }
    Weights zeros(200000);
    const AlphabeticPrefixTree z(zeros);
    assert(z.cost()==0 && z.nodes().size()==2*zeros.size()-1);
    std::vector<std::pair<Id,Id>> stack{{z.root(),0}};
    Id leaf=0;
    while(!stack.empty()){
        auto [v,depth]=stack.back();stack.pop_back();
        if(v<zeros.size()){assert(v==leaf++ && z.depths()[v]==depth);continue;}
        auto x=z.nodes()[v];assert(z.nodes()[x.left].parent==v && z.nodes()[x.right].parent==v);
        stack.emplace_back(x.right,depth+1);stack.emplace_back(x.left,depth+1);
    }
    assert(leaf==zeros.size());
}

int main() {
    check({},0);
    constexpr U max=~U(0);
    check({max},0);
    check({max-1,1},max);
    check({max,0,0},max);
    check({max-10,1,1},max-6);
    bool caught=false;
    try { (void) AlphabeticPrefixTree(Weights{max,1}); } catch (const std::overflow_error&) {caught=true;}
    assert(caught);
    caught=false;
    try { (void) AlphabeticPrefixTree(Weights{max-1,0,1}); } catch (const std::overflow_error&) {caught=true;}
    assert(caught);
    check({10,20,30,40},190);
    check({10,10,10,10,10},120);
    check({1000000000,1000000000,1000000000},5000000000ULL);
    check({7,6,8,6,1,1},68);

    for (unsigned n=1,pow3=3;n<=8;++n,pow3*=3)
        for (unsigned m=0;m<pow3;++m) {
            auto x=m;
            Weights w(n);
            for (auto& v:w) {v=x%3;x/=3;}
            check(w,brute(w));
        }
    std::mt19937 rng(69277);
    for (int t=0;t<11900;++t) {
        Weights w(rng()%39);
        for (auto& a:w) a=t%3==0 ? rng()%10 : rng()%1000000001;
        check(w,brute(w));
    }
    check(Weights(4096,1),4096*12);
    large_reference();
}
