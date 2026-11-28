#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string>
#include <vector>
struct Player {std::string name; int score; int matches;};
struct Performance {std::string name; double pointsPerMatch;};
// Optional Part 6 / variant 8: filter, transform, materialize, sort and take five.
std::vector<Performance> topPlayers(const std::vector<Player>& players){
    auto view=players | std::views::filter([](const Player& p){return p.matches>10;})
                      | std::views::transform([](const Player& p){
                          return Performance{p.name,static_cast<double>(p.score)/p.matches};});
    std::vector<Performance> result;
    std::ranges::copy(view,std::back_inserter(result));
    std::ranges::sort(result,[](const Performance& a,const Performance& b){
        if(a.pointsPerMatch!=b.pointsPerMatch) return a.pointsPerMatch>b.pointsPerMatch;
        return a.name<b.name;
    });
    if(result.size()>5) result.resize(5);
    return result;
}
int main(){
    const std::vector<Player> data{{"Andrii",420,12},{"Sofia",340,20},{"Maksym",530,15},
        {"Iryna",220,10},{"Olena",515,13},{"Danylo",900,30},{"Yulia",250,11}};
    const auto result=topPlayers(data);
    for(const auto& p:result) std::cout << p.name << ' ' << std::fixed
      << std::setprecision(2) << p.pointsPerMatch << '\n';
    std::cout << "Selected: " << result.size() << " | Empty input: " << topPlayers({}).size() << '\n';
}
