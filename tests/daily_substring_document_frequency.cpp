#include "../daily/string/SubstringDocumentFrequency.hpp"
#include <cassert>
#include <random>
#include <string>
#include <string_view>
#include <vector>
using namespace eez::daily;
void check(const SubstringDocumentFrequency& index,std::span<const std::string_view> corpus,std::string_view p) {
    std::size_t docs=0,occ=0;
    for (auto d:corpus) {
        if (p.empty()) { ++docs; occ+=d.size()+1; continue; }
        bool hit=false;
        for (auto a=d.find(p);a!=std::string_view::npos;a=d.find(p,a+1)) {
            ++occ; hit=true;
        }
        docs+=hit;
    }
    const auto r=index.query(p);
    assert(r.documents==docs && r.occurrences==occ);
}
int main() {
    std::mt19937 rng(61443);
    const unsigned char alphabet[]={0,5,7,128,255};
    for (int t=0;t<3000;++t) {
        std::vector<std::string> input(rng()%12);
        for (auto& s:input) {
            s.resize(rng()%25);
            for (auto& c:s) c=static_cast<char>(alphabet[rng()%5]);
            if (&s!=input.data() && rng()%5==0) s=input[0];
        }
        std::vector<std::string_view> corpus(input.begin(),input.end());
        const SubstringDocumentFrequency index(corpus);
        for (int q=0;q<35;++q) {
            if (!corpus.empty() && q%2==0) {
                auto s=corpus[rng()%corpus.size()];
                check(index,corpus,s.substr(rng()%(s.size()+1),rng()%8));
            } else {
                std::string p(rng()%8,'\0');
                for (auto& c:p) c=static_cast<char>(alphabet[rng()%5]);
                check(index,corpus,p);
            }
        }
    }
    std::string bytes(256,'\0');
    for (int i=0;i<256;++i) bytes[i]=static_cast<char>(i);
    const std::vector<std::string_view> explicit_corpus={bytes,bytes,"ab","cd","","x",std::string_view("\0",1)};
    const SubstringDocumentFrequency explicit_index(explicit_corpus);
    for (std::size_t i=0;i<256;++i) check(explicit_index,explicit_corpus,std::string_view(bytes).substr(i,3));
    check(explicit_index,explicit_corpus,"bc");
    check(explicit_index,explicit_corpus,"");
    check(explicit_index,explicit_corpus,std::string_view("\0",1));
    const std::string word(120,'x');
    const std::vector<std::string_view> big(2400,word);
    const SubstringDocumentFrequency rich(big);
    const auto r=rich.query(std::string(100,'x'));
    assert(r.documents==2400 && r.occurrences==2400*21);
}
