#ifndef RAY2_H
#define RAY2_H

#include "vec2.hpp"

class ray {
    public:
        ray() : o(vec2{0,0}) , d(vec2{1,0}) {}
        ray(const vec2& orig, const vec2& dir) : o(orig) , d(unit_vector(dir)) {}
        const vec2& origin() const {return o;}
        const vec2& direction() const {return d;}
        vec2 at(double t) const{return o + t*d;}

    private:
        vec2 o;
        vec2 d;
};

#endif
