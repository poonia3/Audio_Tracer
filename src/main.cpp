#include "geometry.hpp"
#include "svg_write.hpp"
#include <vector>
#include <limits>

int main(){

    constexpr double PI = 3.1415926535897932384;
    constexpr double dPI = 2*PI;

    vec2 a{0,0}, b{10,0}, c{10,8}, d{0,8};
    vec2 source{2,4}; 
    listener me{vec2{8,4}, 0.25};

    wall wall_south(a,b), wall_east(b,c), wall_north(c,d), wall_west(d,a);
    std::vector<wall> scene = { wall_south, wall_east, wall_north, wall_west };
    std::vector<std::vector<vec2>> paths;

    int num_rays = 100;
    for(int i = 0; i < num_rays; i++){
        double theta = dPI*i/num_rays;
        int bounce = 0;
        double total_dist = 0;
        vec2 src_cast = source;
        vec2 dir_cast = vec2{std::cos(theta),std::sin(theta)};
        std::vector<vec2> current_path;
        if(i%5 == 0) { current_path.push_back(src_cast); }
        while (bounce < 5){
            ray cast(src_cast, dir_cast);
            vec2 facing_normal;
            double t_hit, t_listener; double t_closest = std::numeric_limits<double>::infinity();
            for(const auto& w : scene){
                if(w.intersect(cast, t_hit)){
                    if(t_hit < t_closest){
                        t_closest = t_hit;
                        facing_normal = w.normal();
                        facing_normal = (dot(cast.direction(), facing_normal) > 0)?-facing_normal:facing_normal;
                    }
                }
            }
            if(!std::isfinite(t_closest)) break;

            if (me.intersect(cast, t_hit)) {
                if(t_hit < t_closest) {
                    t_listener = t_hit;
                    std::cout << "Ray " <<  i << " Bounce " << bounce << " Time " << (total_dist + t_hit)/343.0 << " Listener " << t_listener <<"\n";
                }
            }
            total_dist += t_closest;
            src_cast = cast.at(t_closest) + 1e-4*facing_normal;
            dir_cast = reflect_normal(dir_cast, facing_normal);
            bounce++;
            if(i%5 == 0) { 
                current_path.push_back(cast.at(t_closest)); 
            }
        }
        if(i%5 == 0){
            paths.push_back(current_path);
        }
    }

    write_svg("output/rays.svg", 10.0, 8.0, 80.0, scene, paths, source, me);
}