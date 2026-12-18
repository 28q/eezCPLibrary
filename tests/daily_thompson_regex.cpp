#include "../daily/string/ThompsonRegex.hpp"
#include <cassert>
#include <random>
#include <string>
using namespace eez::daily;
using Z=std::size_t;
struct Node { char kind; int left,right; char literal; };
using B=std::vector<unsigned char>;
int main() {
    std::mt19937 rng(699421);
    for (int t=0;t<4500;++t) {
        std::vector<Node> nodes;
        auto make=[&](auto&& self,int depth)->int {
            const char options[]={'e','l','d','c','a','*','+','?'};
            char k=options[rng()%(depth?8:3)];
            int l=-1,r=-1;
            if (k!='e' && k!='l' && k!='d') {
                l=self(self,depth-1);
                if (k=='c' || k=='a') r=self(self,depth-1);
            }
            const char chars[]={'a','b','|','.','(',0,static_cast<char>(255)};
            nodes.push_back({k,l,r,chars[rng()%7]});
            return int(nodes.size())-1;
        };
        const auto root=make(make,4);
        std::vector<std::string> form;
        const char chars[]={'a','b','|','.','(',0,static_cast<char>(255)};
        std::string text(rng()%13,'a');
        for (auto& c:text) c=chars[rng()%7];
        const auto n=text.size(),side=n+1;
        auto idx=[&](Z l,Z r){return l*side+r;};
        std::vector<B> language;
        for (auto [kind,left,right,byte]:nodes) {
            B values(side*side,0);
            auto l=[&](Z a,Z b){return language[left][idx(a,b)]!=0;};
            auto r=[&](Z a,Z b){return language[right][idx(a,b)]!=0;};
            if (kind=='e') form.push_back("()");
            else if (kind=='l') form.push_back(std::string("\\")+byte);
            else if (kind=='d') form.push_back(".");
            else if (kind=='c') form.push_back("("+form[left]+form[right]+")");
            else if (kind=='a') form.push_back("("+form[left]+"|"+form[right]+")");
            else form.push_back("("+form[left]+")"+kind);
            B star(side*side,0);
            if (kind=='*' || kind=='+') {
                for (Z a=side;a--;) for (Z b=a;b<=n;++b) {
                    bool yes=a==b;
                    for (Z k=a+1;k<=b && !yes;++k) yes=l(a,k) && star[idx(k,b)];
                    star[idx(a,b)]=yes;
                }
            }
            for (Z a=0;a<=n;++a) for (Z b=a;b<=n;++b) {
                bool yes=false;
                if (kind=='e') yes=a==b;
                else if (kind=='d' || kind=='l') yes=b==a+1 && (kind=='d' || text[a]==byte);
                else if (kind=='a') yes=l(a,b) || r(a,b);
                else if (kind=='?') yes=a==b || l(a,b);
                else if (kind=='*') yes=star[idx(a,b)];
                else for (Z k=a;k<=b && !yes;++k)
                    yes=l(a,k) && (kind=='c'?r(k,b):bool(star[idx(k,b)]));
                values[idx(a,b)]=yes;
            }
            language.push_back(std::move(values));
        }
        const ThompsonRegex re(form[root]);
        std::vector<Z> prefixes;
        bool any=false;
        for (Z l=0;l<=n;++l) for (Z r=l;r<=n;++r) if (language[root][idx(l,r)]) {
            any=true;
            if (!l) prefixes.push_back(r);
        }
        assert(re.full_match(text)==bool(language[root][idx(0,n)]));
        assert(re.prefix_lengths(text)==prefixes && re.contains_match(text)==any);
    }
    const ThompsonRegex precedence("a|b+c?d");
    assert(precedence.full_match("a") && precedence.full_match("bbcd"));
    assert(!precedence.full_match("bb") && precedence.contains_match("zzbd"));
    const ThompsonRegex empty("a|");
    assert(empty.full_match("") && empty.contains_match("z"));
    for (auto p:{"(",")","a*+","?a","a\\"}) {
        try { ThompsonRegex invalid(p); assert(false); }
        catch (const std::invalid_argument&) {}
    }
    const ThompsonRegex adversarial("(a|aa|aaa)*b");
    const std::string repeated(125000,'a');
    assert(!adversarial.full_match(repeated));
    assert(adversarial.full_match(repeated+"b"));
    const ThompsonRegex deep(std::string(40000,'(')+"a"+std::string(40000,')'));
    assert(deep.full_match("a"));
}
