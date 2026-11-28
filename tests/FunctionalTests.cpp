#include "Functional.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <vector>

int total=0;
void check(bool ok, const char* name) {
    ++total;
    if (!ok){ std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
    std::cout << "[PASS] " << name << '\n';
}
int main(){
#ifdef LAB_VLAD
    using namespace lab11vlad;
    const std::vector<int> initial{8,-5,3,-2,0,9,-1,4};
    check(oddOnly(initial) == std::vector<int>({-5,3,9,-1}), "Part1 odd elements");
    check(oddOnly({}).empty(), "Part1 empty");
    check(Power{3}(2)==8 && Power{0}(5)==1, "Part2 Power functor");
    check(powerFunctor({-2,1,3},2)==std::vector<long long>({4,1,9}), "Part2 functor transform");
    check(powerFunctor({-2,1,3},2)==powerLambda({-2,1,3},2), "Part2 lambda equality");
    check(sortedCopy(initial)==std::vector<int>({-5,-2,-1,0,3,4,8,9}), "Part3 sorted copy");
    check(initial==std::vector<int>({8,-5,3,-2,0,9,-1,4}), "Part3 original unchanged");
    check(sortedCopy({}).empty(), "Part3 empty");
    auto a=negativeAbsoluteAverageClassic(initial);
    auto b=negativeAbsoluteAverageRanges(initial);
    check(a && b && std::abs(*a-8.0/3.0)<1e-12 && std::abs(*b-*a)<1e-12,"Part4 equal averages");
    check(!negativeAbsoluteAverageClassic({1,2,3}), "Part4 classic empty selection");
    check(!negativeAbsoluteAverageRanges({1,2,3}), "Part4 ranges empty selection");
    const std::vector<int> extreme{std::numeric_limits<int>::min()};
    const auto edge=negativeAbsoluteAverageRanges(extreme);
    check(edge && *edge == 2147483648.0, "Part4 INT_MIN safe");
#else
    using namespace lab11daniela;
    const std::vector<int> initial{8,3,8,-2,10,3,15,12,20};
    check(uniqueSorted(initial)==std::vector<int>({-2,3,8,10,12,15,20}), "Part1 unique sorted");
    check(uniqueSorted({}).empty(), "Part1 empty");
    check(LessThan{10}(9) && !LessThan{10}(10), "Part2 LessThan functor");
    check(lessFunctor(initial,10)==std::vector<int>({8,3,8,-2,3}),"Part2 functor filter");
    check(lessFunctor(initial,10)==lessLambda(initial,10),"Part2 lambda equality");
    check(withoutLast(initial)==std::vector<int>({8,3,8,-2,10,3,15,12}), "Part3 pop last");
    check(initial==std::vector<int>({8,3,8,-2,10,3,15,12,20}), "Part3 original unchanged");
    check(withoutLast({}).empty(),"Part3 empty");
    check(withoutLast({4}).empty(),"Part3 one element");
    check(aboveTenMinusTwoClassic(initial)==41, "Part4 classic sum");
    check(aboveTenMinusTwoRanges(initial)==41, "Part4 ranges sum");
    check(aboveTenMinusTwoClassic({})==0 && aboveTenMinusTwoRanges({})==0,"Part4 empty sum");
#endif
    std::cout << "Summary: " << total << '/' << total << " PASSED\n";
}
