#include "geometry.hpp"

int main(){
    ray r_in{vec2{0,0},vec2(1,1)};
    wall wall_top{vec2{0,1}, vec2{-2,1}};
    double t;
    std::cout << wall_top.intersect(r_in, t) << " " << t << "\n";
}