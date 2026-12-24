#ifndef BIQUAD_HPP
#define BIQUAD_HPP

#include <array>
#include <cmath>

class Biquad {
public:
    Biquad() = default;

    Biquad(double b0, double b1, double b2, double a0, double a1, double a2)
        : b0_(b0 / a0), b1_(b1 / a0), b2_(b2 / a0),
          a1_(a1 / a0), a2_(a2 / a0) {}

    static Biquad lowpass(double sample_rate, double fc, double q = 0.7071067811865476) {
        constexpr double PI = 3.14159265358979323846;
        double w0 = 2.0 * PI * fc / sample_rate;
        double c = std::cos(w0);
        double alpha = std::sin(w0) / (2.0 * q);

        double b0 = (1.0 - c) * 0.5;
        double b1 = 1.0 - c;
        double b2 = (1.0 - c) * 0.5;
        double a0 = 1.0 + alpha;
        double a1 = -2.0 * c;
        double a2 = 1.0 - alpha;

        return Biquad(b0, b1, b2, a0, a1, a2);
    }

    static Biquad bandpass(double sample_rate, double fc, double q = 0.7071067811865476) {
        constexpr double PI = 3.14159265358979323846;
        double w0 = 2.0 * PI * fc / sample_rate;
        double c = std::cos(w0);
        double alpha = std::sin(w0) / (2.0 * q);

        double b0 = alpha;
        double b1 = 0.0;
        double b2 = -alpha;
        double a0 = 1.0 + alpha;
        double a1 = -2.0 * c;
        double a2 = 1.0 - alpha;

        return Biquad(b0, b1, b2, a0, a1, a2);
    }

    static Biquad highpass(double sample_rate, double fc, double q = 0.7071067811865476) {
        constexpr double PI = 3.14159265358979323846;
        double w0 = 2.0 * PI * fc / sample_rate;
        double c = std::cos(w0);
        double alpha = std::sin(w0) / (2.0 * q);

        double b0 = (1.0 + c) * 0.5;
        double b1 = -(1.0 + c);
        double b2 = (1.0 + c) * 0.5;
        double a0 = 1.0 + alpha;
        double a1 = -2.0 * c;
        double a2 = 1.0 - alpha;

        return Biquad(b0, b1, b2, a0, a1, a2);
    }

    double process(double x) {
        double y = b0_ * x + b1_ * x1_ + b2_ * x2_ - a1_ * y1_ - a2_ * y2_;
        x2_ = x1_;
        x1_ = x;
        y2_ = y1_;
        y1_ = y;
        return y;
    }

    void reset() {
        x1_ = x2_ = y1_ = y2_ = 0.0;
    }

private:
    double b0_ = 1.0, b1_ = 0.0, b2_ = 0.0;
    double a1_ = 0.0, a2_ = 0.0;
    double x1_ = 0.0, x2_ = 0.0;
    double y1_ = 0.0, y2_ = 0.0;
};

inline std::array<Biquad, 4> make_4band_filterbank(double sample_rate) {
    return {
        Biquad::lowpass(sample_rate, 250.0),    // Band 0: <250 Hz
        Biquad::bandpass(sample_rate, 500.0),   // Band 1: 250-1k Hz
        Biquad::bandpass(sample_rate, 2000.0),  // Band 2: 1k-4k Hz
        Biquad::highpass(sample_rate, 4000.0)   // Band 3: >4k Hz
    };
}

#endif