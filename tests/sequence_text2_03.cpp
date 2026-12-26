#include "../daily/string/WordSplicesAndFactors.hpp"
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily;using S=std::string;using V=std::vector<std::size_t>;
static std::size_t checks;
template<class F>static void words(const S&a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool sub(const S&s,const S&t){std::size_t i=0;for(char c:s)if(i<t.size()&&c==t[i])++i;return i==t.size();}
static void splice(){
    words("ab",12,[](const S&s){
        bool yes=false;const auto n=s.size()/2;
        if(s.size()%2==0)for(std::size_t p=0;p<=n;++p){S w=s.substr(0,p)+s.substr(p+n);yes|=s==s.substr(0,p)+S(w.rbegin(),w.rend())+s.substr(p+n);}
        auto got=undo_reverse_word_insert(s);assert(bool(got)==yes);if(got){auto [w,p]=*got;assert(p<=w.size()&&w.substr(0,p)+S(w.rbegin(),w.rend())+w.substr(p)==s);}++checks;
    });
    words("ab?",5,[](const S&s){words("ab?",4,[&](const S&t){
        V want;if(t.size()<=s.size())for(std::size_t i=0;i<=t.size();++i){auto x=s.substr(0,i)+s.substr(s.size()-(t.size()-i));bool ok=true;
            for(std::size_t j=0;j<t.size();++j)ok&=x[j]=='?'||t[j]=='?'||x[j]==t[j];
            if(ok)want.push_back(i);}
        assert(wildcard_end_splice_cuts(s,t)==want);++checks;
    });});
    std::vector<S> choices{"","a","b","aa","aba","ba"};
    auto visit=[&](auto&& f,std::vector<S> w)->void{
        words("ab",4,[&](const S&t){std::uint64_t n=0;for(auto& x:w)for(auto& y:w)n+=sub(x+y,t);
            assert(n==ordered_join_subsequence_pairs(w,t));++checks;});
        if(w.size()<4)for(auto& x:choices){auto v=w;v.push_back(x);f(f,std::move(v));}
    };visit(visit,{});
    for(S a:{"a","ab","abc"})words(a,4,[&](const S&s){
        for(int k=0;k<=3;++k){std::uint32_t n=0;words(a,int(s.size())+k,[&](const S&t){if(t.size()==s.size()+k)n+=sub(t,s);});
            assert(n==distinct_insertion_superwords(s.size(),k,static_cast<unsigned>(a.size())));++checks;}
    });
}
static void cut(){
    words("abc",7,[](const S&s){
        std::size_t max_n=0,min_n=s.size();
        if(!s.empty())for(unsigned m=0;m<1u<<(s.size()-1);++m){
            std::vector<S> a;std::size_t p=0;bool unique=true;
            for(std::size_t i=1;i<=s.size();++i)if(i==s.size()||(m>>(i-1)&1u)){
                auto piece=s.substr(p,i-p);unique&=std::set<char>(piece.begin(),piece.end()).size()==piece.size(); a.push_back(piece);p=i;
            }
            if(std::equal(a.begin(),a.end(),a.rbegin()))max_n=std::max(max_n,a.size());
            if(unique)min_n=std::min(min_n,a.size());
        }
        for(bool mirrored:{true,false}){
            auto ends=mirrored?mirrored_chunk_partition(s):unique_bytes_per_factor(s);
            assert(ends.size()==(mirrored?max_n:min_n));std::size_t p=0;std::vector<S> pieces;
            for(auto i:ends){assert(p<i&&i<=s.size());auto piece=s.substr(p,i-p);pieces.push_back(piece);
                if(!mirrored)assert(std::set<char>(piece.begin(),piece.end()).size()==piece.size());
                p=i;}
            assert(p==s.size()&&(!mirrored||std::equal(pieces.begin(),pieces.end(),pieces.rbegin())));++checks;
        }
    });
    words("()ab",7,[](const S&s){
        auto w=s;std::size_t p=0;
        while(p<w.size()){
            auto l=w.find('(',p);
            if(l==S::npos)break;
            auto x=l+1;int d=1;for(;x<w.size()&&d;++x)d+=(w[x]=='(')-(w[x]==')');
            if(!d)w.erase(l,x-l);else p=l+1;
        }assert(w==erase_matched_parenthetical_blocks(s));++checks;
    });
    words("ab",5,[](const S&s){if(s.empty())return;words("ab",4,[&](const S&t){if(t.empty())return;
        std::size_t best=0;bool inf=false;
        std::vector<std::size_t> lengths;
        for(std::size_t i=0;i<s.size();++i){std::size_t k=0;for(;k<=s.size();++k){
            bool ok=true;for(std::size_t j=0;j<t.size();++j)ok&=s[(i+k*t.size()+j)%s.size()]==t[j];
            if(!ok)break;}
            lengths.push_back(k);inf|=k>s.size();best=std::max(best,k);
        }
        auto g=longest_periodic_word_run(s,t);assert(g.unbounded==inf&&g.start<s.size());assert(inf?lengths[g.start]>s.size():g.copies==best&&lengths[g.start]==best);++checks;
    });});
}
static void more(){
    words("01",9,[](const S&s){
        for(unsigned k=0;k<=24;++k){std::size_t best=0;
            for(unsigned m=0;m<1u<<s.size();++m){unsigned value=0;std::size_t len=0;
                for(std::size_t i=0;i<s.size();++i)if(m>>i&1u){value=2*value+(s[i]-'0');++len;}
                if(value<=k)best=std::max(best,len);}
            auto indices=bounded_binary_subsequence(s,k);unsigned value=0;for(auto j:indices)value=2*value+(s[j]-'0');
            assert(value<=k&&indices.size()==best&&std::is_sorted(indices.begin(),indices.end()));++checks;
        }
    });
    std::vector<unsigned> add;
    for(unsigned x=1;x<1000;++x)if(std::to_string(x).find_first_not_of("01")==S::npos)add.push_back(x);
    std::vector<unsigned> dp(1000,1001);dp[0]=0;
    for(unsigned x=1;x<1000;++x){for(auto a:add)if(a<=x)dp[x]=std::min(dp[x],dp[x-a]+1);
        auto layers=decibinary_layers("00"+std::to_string(x));assert(layers.size()==dp[x]);unsigned sum=0;
        for(auto& t:layers){assert(t.front()=='1'&&t.find_first_not_of("01")==S::npos);sum+=std::stoul(t);}assert(sum==x);++checks;}
    std::vector<S> names{"","x","x(1)","x(2)","x(1)(1)"};
    auto go=[&](auto&& f,std::vector<S> w)->void{
        std::set<S> used; std::vector<S> expected;
        for(auto s:w){auto name=s;for(std::size_t i=1;used.contains(name);++i)name=s+"("+std::to_string(i)+")";used.insert(name);expected.push_back(name);}
        assert(unique_suffix_names(w)==expected);++checks;
        if(w.size()<6)for(const auto& x:names){auto v=w;v.push_back(x);f(f,std::move(v));}
    };go(go,{});
    words("acdz",6,[](const S&s){for(unsigned lim:{0,1,2,3,25,99}){std::size_t best=0;
        for(unsigned mask=0;mask<(1u<<s.size());++mask){S seq;for(std::size_t i=0;i<s.size();++i)if(mask>>i&1u)seq+=s[i];
            bool ok=true;for(std::size_t j=1;j<seq.size();++j)ok&=unsigned(std::abs(seq[j]-seq[j-1]))<=lim;
            if(ok)best=std::max(best,seq.size());}
        auto want=bounded_letter_steps(s,lim);assert(want.size()==best);for(std::size_t j=1;j<want.size();++j)assert(want[j-1]<want[j]&&unsigned(std::abs(s[want[j-1]]-s[want[j]]))<=lim);++checks;
    }});
}
int main(){splice();cut();more();assert(bounded_binary_subsequence(S(128,'1'),~std::uint64_t(0)).size()==64);
    assert(longest_periodic_word_run("abc","bcabca").unbounded);
    auto s=S(200000,'x');assert(undo_reverse_word_insert(s)->word.size()==100000);
    assert(mirrored_chunk_partition("ghiabcdefhelloadamhelloabcdefghi").size()==7);
    assert(mirrored_chunk_partition("merchant").size()==1);
    std::cout<<"Independent checks: "<<checks<<"\n";
}
