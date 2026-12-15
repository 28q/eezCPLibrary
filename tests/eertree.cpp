#include "../daily/string/Eertree.hpp"

#include <cassert>
#include <map>
#include <random>
#include <string>

using eez::daily::Eertree;
static bool palindrome(std::string x) {
    auto y=x;
    std::reverse(y.begin(),y.end());
    return x==y;
}
static void check(const std::string& s) {
    Eertree tree(s.size());
    std::map<std::string,int> ids;
    std::vector<std::vector<bool>> dp(s.size()+1,std::vector<bool>(s.size()+1,false));
    dp[0][0]=true;
    assert(tree.longest_suffix()==Eertree::even_root);
    assert(tree.min_parts(0,0)==0 && !tree.min_parts(0,1));
    assert(tree.factorable(0,0) && !tree.factorable(0,1));
    for (int r=1;r<=int(s.size());++r) {
        int id=tree.append(s[r-1]);
        std::vector<std::string> chain;
        for (int l=0;l<r;++l) {
            auto x=s.substr(l,r-l);
            if (!palindrome(x)) continue;
            chain.push_back(x);
            for (int k=0;k<=l;++k) if(dp[l][k]) dp[r][k+1]=true;
        }
        for (int i=0;i<int(chain.size());++i) {
            auto x=chain[i];
            auto [it,fresh]=ids.emplace(x,int(ids.size())+2);
            int v=it->second, l=int(x.size());
            if (i==0) assert(id==v);
            assert(tree.length(v)==l);
            if (fresh) assert(i==0);
        }
        for (int i=0;i<int(chain.size());++i) {
            auto x=chain[i];
            int v=ids.at(x), len=int(x.size());
            int p=len==1?Eertree::odd_root:len==2?Eertree::even_root:ids.at(x.substr(1,len-2));
            assert(tree.parent(v)==p);
            assert(tree.suffix_link(v)==(i+1<int(chain.size())?ids.at(chain[i+1]):Eertree::even_root));
        }
        assert(tree.distinct_count()==int(ids.size()));
        for(int k=0;k<=r;++k) assert(tree.factorable(r,k)==dp[r][k]);
        for(int p=0;p<2;++p) {
            std::optional<int> want;
            for(int k=p;k<=r;k+=2) if(dp[r][k]) {want=k;break;}
            assert(tree.min_parts(r,p)==want);
        }
    }
}
int main() {
    for(int n=0;n<=11;++n) for(int m=0;m<(1<<n);++m) {
        std::string s(n,'a');
        for(int i=0;i<n;++i) if((m>>i)&1) s[i]='b';
        check(s);
    }
    std::mt19937 rng(860713);
    for(int t=0;t<750;++t) {
        auto n=rng()%40;
        std::string s(n,'a');
        for(auto& c:s)c=char(c+rng()%5);
        check(s);
    }
    Eertree tree(1000000);
    for(int i=0;i<1000000;++i) tree.append('x');
    assert(tree.distinct_count()==1000000 && tree.min_parts(1000000,1)==1);
    assert(tree.min_parts(1000000,0)==2 && tree.factorable(999999,999999));
    Eertree periodic(250000);
    for(int i=0;i<250000;++i) periodic.append(i%2?'a':'b');
    assert(periodic.min_parts(249999,1)==1 && !periodic.min_parts(249999,0));
    assert(periodic.min_parts(250000,0)==2 && !periodic.min_parts(250000,1));
    bool rejected=false;
    try { periodic.append('A'); } catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected && periodic.size()==250000);
}
