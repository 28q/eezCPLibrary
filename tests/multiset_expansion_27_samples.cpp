#include "daily/algorithm/SquareSumStackPrefix.hpp"
#include "daily/algorithm/StrengthLimitedTurtleStack.hpp"
#include "daily/algorithm/DailyReceiptExtrema.hpp"
#include "daily/algorithm/ModalCourseBundles.hpp"
#include "daily/algorithm/BalancedBagNesting.hpp"
#include "daily/algorithm/RoundedTripReimbursements.hpp"
#include "daily/algorithm/LeastOverpayDistinctNotes.hpp"
#include "daily/algorithm/PassingCourseHourAllocation.hpp"
#include "daily/algorithm/UnitOrHalvingWorkFees.hpp"
#include "daily/algorithm/AdversarialCardSupplement.hpp"
#include "daily/algorithm/RotatingPriorityPrintOrder.hpp"
#include "daily/algorithm/DistinctTableTeamSeating.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <set>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string s = argv[1];
    unsigned n;
    if (s == "10276") {
        cin >> n;
        while (n--) {
            unsigned p;
            cin >> p;
            cout << square_sum_stack_prefix(p).count << '\n';
        }
    } else if (s == "10154") {
        vector<pair<uint32_t, uint32_t>> a;
        unsigned w, l;
        while (cin >> w >> l)
            a.emplace_back(w, l);
        cout << strength_limited_turtle_stack(a);
    } else if (s == "11136") {
        while (cin >> n && n) {
            vector<vector<uint32_t>> d(n);
            for (auto &row : d) {
                unsigned k;
                cin >> k;
                row.resize(k);
                for (auto &x : row)
                    cin >> x;
            }
            cout << daily_receipt_extrema(d)->total << '\n';
        }
    } else if (s == "11286") {
        while (cin >> n && n) {
            vector<vector<int32_t>> a(n, vector<int32_t>(5));
            for (auto &row : a)
                for (auto &x : row)
                    cin >> x;
            cout << modal_course_bundles(a).people << '\n';
        }
    } else if (s == "11100") {
        while (cin >> n && n) {
            vector<int32_t> a(n);
            for (auto &x : a)
                cin >> x;
            auto z = balanced_bag_nesting(a);
            size_t h = 0;
            set<size_t> seen;
            for (const auto &row : z) {
                h = max(h, row.size());
                for (size_t j = 0; j < row.size(); ++j) {
                    assert(row[j] < n && seen.insert(row[j]).second);
                    if (j)
                        assert(a[row[j - 1]] < a[row[j]]);
                }
            }
            assert(seen.size() == n);
            cout << z.size() << ' ' << h << '\n';
        }
    } else if (s == "10137") {
        while (cin >> n && n) {
            vector<uint64_t> a(n);
            for (auto &x : a) {
                unsigned dollars, cents;
                char dot;
                cin >> dollars >> dot >> cents;
                assert(dot == '.');
                x = dollars * 100ULL + cents;
            }
            auto x = rounded_trip_reimbursements(a).transferred;
            cout << '$' << x / 100 << '.' << setw(2) << setfill('0') << x % 100 << '\n';
        }
    } else if (s == "11517") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned p;
            cin >> p >> n;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            auto z = least_overpay_distinct_notes(a, p);
            cout << z->amount << ' ' << z->count << '\n';
        }
    } else if (s == "11341") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned h;
            cin >> n >> h;
            vector<vector<int32_t>> a(n, vector<int32_t>(h));
            for (auto &row : a)
                for (auto &x : row)
                    cin >> x;
            auto z = passing_course_hour_allocation(a, h);
            if (z)
                cout << "Maximal possible average mark - " << fixed << setprecision(2) << double(z->marks) / n
                     << ".\n";
            else
                cout << "Peter, you shouldn't have played billiard that much.\n";
        }
    } else if (s == "10670") {
        unsigned t;
        cin >> t;
        for (unsigned cas = 1; cas <= t; ++cas) {
            unsigned m, k;
            cin >> n >> m >> k;
            vector<pair<uint64_t, string>> scores;
            while (k--) {
                string a;
                cin >> a;
                auto i = a.find(':'), j = a.find(',');
                auto u = stoul(a.substr(i + 1, j - i - 1)), v = stoul(a.substr(j + 1));
                scores.emplace_back(unit_or_halving_work_fees(n, m, u, v).cost, a.substr(0, i));
            }
            sort(scores.begin(), scores.end());
            cout << "Case " << cas << '\n';
            for (const auto &[cost, name] : scores)
                cout << name << ' ' << cost << '\n';
        }
    } else if (s == "12247") {
        while (cin >> n && n) {
            vector<uint32_t> a(3), b(2);
            a[0] = n;
            cin >> a[1] >> a[2] >> b[0] >> b[1];
            auto z = adversarial_card_supplement(a, b, 52, 2);
            cout << (z ? int(*z) : -1) << '\n';
        }
    } else if (s == "12100") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned i;
            cin >> n >> i;
            vector<int32_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << rotating_priority_print_order(a).rank[i] << '\n';
        }
    } else if (s == "10249") {
        unsigned m;
        while (cin >> n >> m && n) {
            vector<unsigned> a(n), b(m);
            for (auto &x : a)
                cin >> x;
            for (auto &x : b)
                cin >> x;
            auto z = distinct_table_team_seating(a, b);
            if (z) {
                for (unsigned i = 0; i < n; ++i) {
                    auto &r = z->at(i);
                    assert(r.size() == a[i]);
                    set<size_t> used;
                    for (auto j : r) {
                        assert(j < m && b[j] && used.insert(j).second);
                        --b[j];
                    }
                }
            }
            cout << bool(z) << '\n';
        }
    } else
        return 1;
}
