#include "../daily/string/BlockRewritesAndMirrors.hpp"
#include <cassert>
#include <deque>
#include <iostream>
#include <map>
#include <set>

using namespace eez::daily;
using S=std::string; using V=std::vector<std::size_t>; using I=std::pair<std::size_t,std::size_t>;
static std::size_t checks;
template<class F> static void words(S a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}
static bool palindrome(const S& s){return S(s.rbegin(),s.rend())==s;}
static bool dyck(std::string_view s){int d=0;for(char c:s){d+=c=='1'?1:-1;if(d<0)return false;}return d==0;}
static S dyck_max(S s) {
    std::set<S> seen{s}; std::deque<S> q{s};
    while(!q.empty()) {
        auto w=q.front();q.pop_front();
        for(std::size_t i=0;i<w.size();++i)for(std::size_t j=i+1;j<w.size();++j)if(dyck(std::string_view(w).substr(i,j-i)))
            for(std::size_t k=j+1;k<=w.size();++k)if(dyck(std::string_view(w).substr(j,k-j))) {
                auto t=w;std::rotate(t.begin()+i,t.begin()+j,t.begin()+k);
                if(seen.insert(t).second)q.push_back(t);
            }
    }
    return *seen.rbegin();
}
static void nested() {
    words("10",10,[](const S& s){if(dyck(s)){assert(maximize_sibling_dyck_blocks(s)==dyck_max(s));++checks;}});
    words("ab()",8,[](const S& s){
        S w=s; bool possible=true;
        while(w.find_first_of("()")!=S::npos) {
            auto r=w.find(')'),l=r==S::npos?S::npos:w.rfind('(',r);
            if(l==S::npos){possible=false;break;}
            auto mid=w.substr(l+1,r-l-1);std::reverse(mid.begin(),mid.end());w.replace(l,r-l+1,mid);
        }
        try {auto got=nested_parenthesis_reverse(s);assert(possible&&w==got);}catch(const std::invalid_argument&){assert(!possible);}
        ++checks;
    });
}
static void palcuts() {
    words("ab",6,[](const S& s){
        words("ab",static_cast<int>(s.size()),[&](const S& t){
            if(s.size()!=t.size())return;
            bool yes=false;
            for(std::size_t i=0;i<=s.size();++i)
                yes|=palindrome(s.substr(0,i)+t.substr(i))||palindrome(t.substr(0,i)+s.substr(i));
            auto res=cross_palindrome_cut(s,t);assert(bool(res)==yes);
            if(res){auto [e,k]=*res;assert(palindrome((e?t:s).substr(0,k)+(e?s:t).substr(k)));}++checks;
        });
        if(palindrome(s)){
            std::optional<S> best;
            for(std::size_t i=0;i<s.size();++i)for(char c='a';c<='z';++c){
                auto w=s;w[i]=c;if(!palindrome(w)&&(!best||w<*best))best=w;
            }
            assert(break_palindrome_once(s)==best);++checks;
        }
    });
}
static void blocks() {
    words("abc",7,[](const S& s){
        std::vector<I> all;
        for(std::size_t l=0;l<s.size();++l)for(std::size_t r=l+1;r<=s.size();++r){
            const auto p=s.substr(l,r-l);bool valid=true;
            for(std::size_t j=0;j<s.size();++j)if((j<l||r<=j)&&p.find(s[j])!=S::npos)valid=false;
            if(valid)all.emplace_back(l,r);
        }
        std::pair<int,int> best{0,0};
        auto solve=[&](auto&& f,std::size_t i,int cnt,int minuslen)->void{
            best=std::max(best,{cnt,minuslen});
            for(auto [l,r]:all)if(i<=l)f(f,r,cnt+1,minuslen-int(r-l));
        };
        solve(solve,0,0,0);
        const auto got=closed_letter_blocks(s);int len=0;std::size_t last=0;
        for(auto p:got){assert(last<=p.first&&std::find(all.begin(),all.end(),p)!=all.end());len+=int(p.second-p.first);last=p.second;}
        assert((best==std::pair<int,int>(int(got.size()),-len)));++checks;
        for(std::size_t k=0;k<=s.size()+1;++k){
            std::map<S,std::size_t> rep;
            for(std::size_t i=0;i+k<=s.size();++i)rep.try_emplace(s.substr(0,i)+s.substr(i+k),i);
            V expected;for(const auto& x:rep)expected.push_back(x.second);std::sort(expected.begin(),expected.end());
            assert(expected==fixed_erase_representatives(s,k));++checks;
        }
    });
    std::vector<S> dict{"","aa","b","aba","aab","ba","bbb"};
    auto check=[&](auto&& f,std::vector<S> w)->void{
        S a;
        for(const auto& t:w) {
            auto k=std::min(a.size(),t.size());while(k&&a.substr(a.size()-k)!=t.substr(0,k))--k;a+=t.substr(k);
        }
        assert(greedy_overlap_append(w)==a);++checks;
        if(w.size()<5)for(const auto& x:dict){auto v=w;v.push_back(x);f(f,std::move(v));}
    };
    check(check,{});
}
static void rotate_bits(S& s,const V& pos) {
    if(pos.empty())return;
    auto prev=s[pos.back()];
    for(auto j:pos)std::swap(prev,s[j]);
}
static void rotates() {
    for(int n=0;n<=7;++n) {
        std::vector<S> all;words("01",n,[&](const S& s){if(int(s.size())==n)all.push_back(s);});
        for(const auto& s:all) {
            std::map<S,std::size_t> dist{{s,0}};std::deque<S> q{s};
            while(!q.empty()) {
                auto w=q.front();q.pop_front();
                for(int m=1;m<1<<n;++m){
                    auto t=w; V at;for(int i=0;i<n;++i)if(m>>i&1)at.push_back(i);
                    rotate_bits(t,at);if(dist.emplace(t,dist.at(w)+1).second)q.push_back(t);
                }
            }
            for(const auto& t:all) {
                auto plan=binary_subsequence_rotation_plan(s,t);assert(bool(plan)==dist.contains(t));
                if(plan){
                    auto w=s;assert(plan->size()==dist.at(t));for(auto p:*plan){assert(std::is_sorted(p.begin(),p.end()));rotate_bits(w,p);}assert(w==t);
                }++checks;
            }
        }
    }
    words("01",13,[](const S& s){
        for(std::size_t k=1;k<=std::max<std::size_t>(1,s.size());++k)if(s.size()%k==0) {
            V yes;
            for(std::size_t p=1;p<=s.size();++p) {
                auto pref=s.substr(0,p);std::reverse(pref.begin(),pref.end());auto t=s.substr(p)+pref;
                bool good=true;for(std::size_t j=0;j<t.size();++j)good&=t[j]==char('0'+((t[0]-'0')^((j/k)%2)));
                if(good)yes.push_back(p);
            }
            assert(reverse_append_alternating_cuts(s,k)==yes);++checks;
        }
    });
}
static void shuffles() {
    words("ab",8,[](const S& s){
        if(s.size()%2)return;
        TwoHalfPalindromeShuffle idx(s); const auto h=s.size()/2;
        for(std::size_t a=0;a<=h;++a)for(std::size_t b=a;b<=h;++b)
        for(std::size_t c=h;c<=s.size();++c)for(std::size_t d=c;d<=s.size();++d){
            auto x=s.substr(a,b-a),y=s.substr(c,d-c);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());
            auto w=s;bool yes=false;
            do {w.replace(a,b-a,x);do{w.replace(c,d-c,y);if(palindrome(w))yes=true;}while(std::next_permutation(y.begin(),y.end()));}
            while(std::next_permutation(x.begin(),x.end()));
            assert(idx.possible(a,b,c,d)==yes);++checks;
        }
    });
}
int main(){
    nested();palcuts();blocks();rotates();shuffles();
    assert(binary_subsequence_rotation_plan("010000","000001")->size()==1);
    assert(binary_subsequence_rotation_plan("1111100000","0000011111")->size()==5);
    assert(binary_subsequence_rotation_plan("10101010","01010101")->size()==1);
    assert(!binary_subsequence_rotation_plan("1111100000","1111100001"));
    assert(!TwoHalfPalindromeShuffle("abbcdecbba").possible(0,3,7,10));
    assert(TwoHalfPalindromeShuffle("acbcab").possible(1,3,4,6));
    for(auto [s,n]:std::vector<std::pair<S,std::size_t>>{{"aaabcc",4},{"aaaaaaaaaa",1},{"abcdef",5},{"abacaba",3},{"cccfff",3},{"abba",3},{"ababa",1}})
        assert(fixed_erase_representatives(s,2).size()==n);
    auto s=S(200000,'a');assert(fixed_erase_representatives(s,99999)==V({0}));
    std::cout<<"Independent checks: "<<checks<<"\n";
}
