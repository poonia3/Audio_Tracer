#include "geometry.hpp"
#include "svg_write.hpp"
#include "wav_writer.hpp"
#include "biquad.hpp"
#include <vector>
#include <array>
#include <limits>
#include <random>
#include <algorithm>

int main(){

    constexpr double PI = 3.1415926535897932384;
    constexpr double dPI = 2*PI;
    

    vec2 a{0,0}, b{10,0}, c{10,8}, d{0,8};
    vec2 source{2,4}; 
    listener me{vec2{8,4}, 0.25};
    std::array<double,4> decay = {0.7, 0.9, 0.8, 0.5};
    wall wall_south(a,b,decay), wall_east(b,c,decay), wall_north(c,d,decay), wall_west(d,a,decay);
    std::vector<wall> scene = { wall_south, wall_east, wall_north, wall_west };
    std::vector<std::vector<vec2>> paths;

    double duration = 2.0;
    double dt = 0.001;
    int num_bins = static_cast<int>(duration/dt);
    std::array<std::vector<double>, 4> hist_L, hist_R;
    hist_L.fill(std::vector<double>(num_bins, 0.0));
    hist_R.fill(std::vector<double>(num_bins, 0.0));

    int num_rays = 10000;
    int mod_rays = 2000;
    int max_bounce = 100;
    for(int i = 0; i < num_rays; i++){

        double theta = dPI*i/num_rays;
        int bounce = 0;
        double total_dist = 0;
        std::array<double,4> energy = {1,1,1,1};
        vec2 src_cast = source;
        vec2 dir_cast = vec2{std::cos(theta),std::sin(theta)};
        std::vector<vec2> current_path;

        if(i%mod_rays == 0) current_path.push_back(src_cast);
        while (bounce < max_bounce){
            ray cast(src_cast, dir_cast);
            vec2 facing_normal;
            double t_hit; double t_closest = std::numeric_limits<double>::infinity();
            std::array<double,4> hit_reflectivity = {0.0,0.0,0.0,0.0};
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
                if (t_hit < t_closest) {
                    double t_arrival = (total_dist + t_hit) / 343.0;
                    int bin = static_cast<int>(t_arrival / dt);
                    if (bin >= 0 && bin < num_bins) {
                        double pan = std::clamp(cross(-dir_cast, me.fwd()), -1.0, 1.0);
                        double w_R = 0.5 * (1.0 + pan);
                        double w_L = 1.0 - w_R;

                        for (int ii = 0; ii < 4; ++ii) {
                            hist_L[ii][bin] += energy[ii] * w_L;
                            hist_R[ii][bin] += energy[ii] * w_R;
                        }
                    }
                }
            }

            double max_e = 0.0;
            for (int ii = 0; ii < 4; ++ii) {
                energy[ii] *= hit_reflectivity[ii];
                max_e = std::max(max_e, energy[ii]);
            }

            total_dist += t_closest;
            src_cast = cast.at(t_closest) + 1e-4*facing_normal;
            dir_cast = reflect_normal(dir_cast, facing_normal);
            bounce++;
            
            if(i%mod_rays == 0)    current_path.push_back(cast.at(t_closest)); 
            if (max_e < 1e-6) break;
            if (total_dist/343.0 > duration) break;
        }
        if(i%mod_rays == 0){
            paths.push_back(current_path);
        }
    }

    write_svg("output/rays.svg", 10.0, 8.0, 80.0, scene, paths, source, me);

    write_histogram_svg("output/histogram_L.svg", hist_L, dt);
    write_histogram_svg("output/histogram_R.svg", hist_R, dt);

    constexpr int sample_rate = 44100;
    size_t num_samples = static_cast<size_t>(sample_rate * duration);
    std::vector<double> ir_L(num_samples, 0.0);
    std::vector<double> ir_R(num_samples, 0.0);

    auto filters_L = make_4band_filterbank(sample_rate);
    auto filters_R = make_4band_filterbank(sample_rate);

    std::mt19937 rng(42);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    double max_abs = 0.0;

    for (size_t n = 0; n < num_samples; ++n) {
        int bin = static_cast<int>((static_cast<double>(n) / sample_rate) / dt);
        double noise_L = dist(rng);
        double noise_R = dist(rng);

        double sum_L = 0.0;
        double sum_R = 0.0;

        for (int b = 0; b < 4; ++b) {
            double fL = filters_L[b].process(noise_L);
            double fR = filters_R[b].process(noise_R);

            if (bin >= 0 && bin < num_bins) {
                if (hist_L[b][bin] > 0.0) sum_L += fL * std::sqrt(hist_L[b][bin]);
                if (hist_R[b][bin] > 0.0) sum_R += fR * std::sqrt(hist_R[b][bin]);
            }
        }

        ir_L[n] = sum_L;
        ir_R[n] = sum_R;
        max_abs = std::max({max_abs, std::abs(sum_L), std::abs(sum_R)});
    }

    if (max_abs > 0.0) {
        double scale = 0.95 / max_abs;
        for (size_t n = 0; n < num_samples; ++n) {
            ir_L[n] *= scale;
            ir_R[n] *= scale;
        }
    }

    write_wav_stereo("output/ir_stereo.wav", ir_L, ir_R, sample_rate);
}