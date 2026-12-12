#ifndef GEOMETRY2_H
#define GEOMETRY2_H

#include "ray2.hpp"

class wall {
    public:
        wall() : a_(vec2{0,0}), b_(vec2{1,0}), n_(vec2{0,1}) {}
        wall(const vec2& a1, const vec2& b1) : a_(a1), b_(b1), n_(unit_vector(perpendicular(b1-a1))) {}
        const vec2& a() const {return a_;}
        const vec2& b() const {return b_;}
        const vec2& normal() const {return n_;}



        bool intersect(const ray& r, double& t) const {
            constexpr double eps = 1e-8;
            vec2 s = b_ - a_;
            vec2 P = r.origin();
            vec2 d = r.direction();
            vec2 q = a_ - P;
            double denom =  cross(d, s);
            double uu;

            if (std::abs(denom) < eps) {t = 0; return false;}

            t = cross(q,s)/denom; uu = cross(q,d)/denom;
            if (t > eps && uu <= 1 && uu >= 0) return true;

            return false;
        }

    private:
        vec2 a_, b_, n_;

};


class liste
#endif