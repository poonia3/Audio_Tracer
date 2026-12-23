#include "geometry.hpp"
#include "svg_write.hpp"
#include "wav_writer.hpp"
#include <vector>
#include <limits>
#include <random>
#include <algorithm>

int main(){

    constexpr double PI = 3.1415926535897932384;
    constexpr double dPI = 2*PI;
    

    vec2 a{0,0}, b{10,0}, c{10,8}, d{0,8};
    vec2 source{2,4}; 
    listener me{vec2{8,4}, 0.25};
    double decay = 0.5;
    wall wall_south(a,b,decay), wall_east(b,c,decay), wall_north(c,d,decay), wall_west(d,a,decay);
    std::vector<wall> scene = { wall_south, wall_east, wall_north, wall_west };
    std::vector<std::vector<vec2>> paths;

    double duration = 2.0;
    double dt = 0.001;
    int num_bins = static_cast<int>(duration/dt);
    std::vector<double> energy_hist(num_bins, 0.0);

    int num_rays = 10000;
    int mod_rays = 2000;
    int max_bounce = 100;
    for(int i = 0; i < num_rays; i++){

        double theta = dPI*i/num_rays;
        int bounce = 0;
        double total_dist = 0;
        double energy = 1;
        vec2 src_cast = source;
        vec2 dir_cast = vec2{std::cos(theta),std::sin(theta)};
        std::vector<vec2> current_path;

        if(i%mod_rays == 0) current_path.push_back(src_cast);
        while (bounce < max_bounce){
            ray cast(src_cast, dir_cast);
            vec2 facing_normal;
            double t_hit; double t_closest = std::numeric_limits<double>::infinity();
            double hit_reflectivity = 0.0;
            for(const auto& w : scene){
                if(w.intersect(cast, t_hit)){
                    if(t_hit < t_closest){
                        t_closest = t_hit;
                        hit_reflectivity = w.reflectivity();
                        facing_normal = w.normal();
                        facing_normal = (dot(cast.direction(), facing_normal) > 0)?-facing_normal:facing_normal;
                    }
                }
            }
            if(!std::isfinite(t_closest)) break;

            if (me.intersect(cast, t_hit)) {
                if(t_hit < t_closest) {
                    // t_listener = t_hit;
                    double t_arrival = (total_dist + t_hit)/343.0;
                    int bin = static_cast<int>(t_arrival/dt);
                    if(bin >= 0 && bin < num_bins) energy_hist[bin] += energy;
                    // std::cout << "Ray " <<  i << " Bounce " << bounce << " Time " << (t_arrival) << " Listener " << t_listener <<"\n";
                }
            }
            total_dist += t_closest;
            src_cast = cast.at(t_closest) + 1e-4*facing_normal;
            dir_cast = reflect_normal(dir_cast, facing_normal);
            bounce++;
            energy *= hit_reflectivity;
            if(i%mod_rays == 0)    current_path.push_back(cast.at(t_closest)); 
            if (energy < 1e-6) break;
            if (total_dist/343.0 > duration) break;
        }
        if(i%mod_rays == 0){
            paths.push_back(current_path);
        }
    }

    write_svg("output/rays.svg", 10.0, 8.0, 80.0, scene, paths, source, me);

    write_histogram_svg("output/histogram.svg", energy_hist, dt);

    constexpr int sample_rate = 44100;
    std::vector<double> ir(static_cast<int>(sample_rate*duration));
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> dist(-1.0,1.0);
    double max_abs = 0.0;
    
    for(size_t n = 0; n < ir.size(); ++n){
        int bin = static_cast<int>((static_cast<double>(n)/sample_rate)/dt);
        if(bin < num_bins && energy_hist[bin] > 0.0){
            ir[n] = dist(rng) * std::sqrt(energy_hist[bin]);
            max_abs = std::max(max_abs, std::abs(ir[n]));
        }
    }
    if(max_abs > 0.0){
        for(double& s: ir){
            s *= (0.95)/max_abs;
        }
    }

    write_wav("output/ir.wav", ir, sample_rate);
}