#ifndef GEOMETRY2_H
#define GEOMETRY2_H

#include "ray2.hpp"
#include <array>

class wall {
    public:
        wall() : a_(vec2{0,0}), b_(vec2{1,0}), n_(vec2{0,1}), ref_({1,1,1,1}) {}
        wall(const vec2& a1, const vec2& b1) : a_(a1), b_(b1), n_(unit_vector(perpendicular(b1-a1))), ref_({1,1,1,1}) {}
        wall(const vec2& a1, const vec2& b1, double ref) : a_(a1), b_(b1), n_(unit_vector(perpendicular(b1-a1))), ref_({ref, ref, ref, ref}) {}
        wall(const vec2& a1, const vec2& b1,const std::array<double,4>& ref) : a_(a1), b_(b1), n_(unit_vector(perpendicular(b1-a1))), ref_(ref) {}
        const vec2& a() const {return a_;}
        const vec2& b() const {return b_;}
        const vec2& normal() const {return n_;}
        const std::array<double, 4>& reflectivity() const {return ref_;}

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
        std::array<double, 4> ref_;

};


class listener {
    private:
        vec2 c_;
        double r_;
        vec2 fwd_;

    public:

        listener() : c_(vec2{0,0}), r_(1.0), fwd_(vec2{0,1}) {}
        listener(const vec2& center, double radius) : c_(center), r_(radius), fwd_(vec2{0,1}) {}
        listener(const vec2& center, double radius, const vec2& fwd) : c_(center), r_(radius), fwd_(unit_vector(fwd)) {}

        const vec2& c() const {return c_;}
        double r() const {return r_;}
        const vec2& fwd() const {return fwd_;}


        bool intersect(const ray& r, double& t) const {
            constexpr double eps = 1e-8;
            vec2 P = r.origin();
            vec2 d = r.direction();
            vec2 oc = P - c_;
            double a = 1.0; //Directions of ray is normalised so dot(d,d) = 1;
            double b = 2*dot(oc, d);
            double c = oc.length_squared() - r_*r_;
            double discriminant = b*b - 4*a*c;
            double delta, t1, t2;
            
            if(discriminant < 0) return false;
            delta = std::sqrt(discriminant);
            
            t1 = (-b - delta)/(a+a);
            if(t1 > eps) {t = t1; return true;}
            t2 = (-b + delta)/(a+a);
            if(t2 > eps) {t = t2; return true;}
            return false;

        }
      
};


#endif