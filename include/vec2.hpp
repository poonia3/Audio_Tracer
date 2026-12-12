#ifndef VEC2_H
#define VEC2_H

#include <cmath>
#include <iostream>

class vec2 {
    public:
    double e[2];

    vec2() : e{0,0} {}
    vec2(double e1, double e2) : e{e1, e2} {}
    double x() const {return e[0];}
    double y() const {return e[1];}

    vec2 operator-() const {return vec2(-e[0], -e[1]);}
    double operator[](int i) const {return e[i];}
    double& operator[](int i) {return e[i];}

    vec2& operator+= (const vec2& v){
        e[0] += v.e[0];
        e[1] += v.e[1];
        return *this;
    }
    vec2& operator*= (double t){
        e[0] *= t;
        e[1] *= t;
        return *this;
    }
    vec2& operator/= (double t){
        return *this*=1/t;
    }

    double length() const{
        return std::sqrt(length_squared());
    }

    double length_squared() const {
        return (e[0]*e[0] + e[1]*e[1]);
    }
};

inline std::ostream& operator<<(std::ostream& out, const vec2& v){ return out << v.e[0] << ' ' << v.e[1]; }
inline vec2 operator+(const vec2& u, const vec2& v){ return vec2(u.e[0] + v.e[0], u.e[1] + v.e[1]); }
inline vec2 operator-(const vec2& u, const vec2& v){ return vec2(u.e[0] - v.e[0], u.e[1] - v.e[1]); }
inline vec2 operator*(const vec2& u, const vec2& v){ return vec2(u.e[0] * v.e[0], u.e[1] * v.e[1]); }
inline vec2 operator*(const vec2& u, double t){ return vec2(u.e[0] * t, u.e[1] * t); }
inline vec2 operator*(double t, const vec2& u){ return vec2(u.e[0] * t, u.e[1] * t); }
inline vec2 operator/(const vec2& u, double t){ return u*(1/t);}
inline vec2 perpendicular (const vec2& u){ return vec2(-u.e[1], u.e[0]); }

inline vec2 unit_vector(const vec2& u){ 
    double l = u.length();
    constexpr double eps = 1e-8;
    if(l > eps) 
        return u / l; 
    else 
        return vec2(0,0);
}

inline double dot(const vec2& u, const vec2& v){ return u.e[0]*v.e[0]+u.e[1]*v.e[1]; }
inline double cross(const vec2& u, const vec2& v){ return u.e[0]*v.e[1]-u.e[1]*v.e[0]; }

inline vec2 reflect_normal (const vec2& d, const vec2& n){ return (d - 2*n*dot(d,n)); }
inline vec2 reflect_plane (const vec2& d, const vec2& p){ return reflect_normal(d, perpendicular(unit_vector(p))); }

#endif