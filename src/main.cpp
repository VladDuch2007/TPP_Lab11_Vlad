#include "Functional.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

int main() {
    using namespace lab11vlad;
    const std::vector<int> source{8,-5,3,-2,0,9,-1,4};
    const auto odd=oddOnly(source);
    std::cout << "PART 1 | Odd elements:";
    std::for_each(odd.begin(),odd.end(),[](int x){std::cout << ' ' << x;});
    std::cout << '\n';
    const auto squares1=powerFunctor({2,-3,4},2);
    const auto squares2=powerLambda({2,-3,4},2);
    std::cout << "PART 2 | Power functor:";
    std::for_each(squares1.begin(),squares1.end(),[](auto x){std::cout << ' ' << x;});
    std::cout << "\nPART 2 | Lambda equal: " << std::boolalpha << (squares1==squares2) << '\n';
    const auto sorted=sortedCopy(source);
    std::cout << "PART 3 | Original:";
    std::for_each(source.begin(),source.end(),[](int x){std::cout << ' ' << x;});
    std::cout << "\nPART 3 | Sorted copy:";
    std::for_each(sorted.begin(),sorted.end(),[](int x){std::cout << ' ' << x;});
    std::cout << "\nPART 3 | Empty handled: " << sortedCopy({}).empty() << '\n';
    const auto classic=negativeAbsoluteAverageClassic(source);
    const auto ranges=negativeAbsoluteAverageRanges(source);
    std::cout << std::setprecision(6) << std::fixed;
    std::cout << "PART 4 | Classic average: " << (classic ? std::to_string(*classic) : "nullopt") << '\n';
    std::cout << "PART 4 | Ranges average: " << (ranges ? std::to_string(*ranges) : "nullopt") << '\n';
    std::cout << "PART 4 | Match: " << (classic==ranges) << '\n';
    std::cout << "PART 4 | No negatives: " << (!negativeAbsoluteAverageRanges({1,2,3})) << '\n';
}
