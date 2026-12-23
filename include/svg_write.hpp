#ifndef SVG_WRITER_H
#define SVG_WRITER_H

#include "geometry.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

inline void write_svg(const std::string& filename,
                      double room_w, double room_h, double scale,
                      const std::vector<wall>& scene,
                      const std::vector<std::vector<vec2>>& paths,
                      const vec2& source, const listener& me) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Failed to open SVG output file: " << filename << "\n";
        return;
    }

    double pad = 20.0;
    double width = room_w * scale + 2.0 * pad;
    double height = room_h * scale + 2.0 * pad;

    // Convert room coordinates (meters, Y-up) to SVG pixels (Y-down)
    auto to_x = [&](double x) { return x * scale + pad; };
    auto to_y = [&](double y) { return (room_h - y) * scale + pad; };

    // SVG header and white background
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\">\n";
    out << "  <rect width=\"100%\" height=\"100%\" fill=\"white\" />\n";

    // Draw traced ray paths (rainbow by launch angle)
    for (size_t i = 0; i < paths.size(); ++i) {
        const auto& path = paths[i];
        if (path.empty()) continue;

        double hue = 360.0 * static_cast<double>(i) / paths.size();
        out << "  <polyline points=\"";
        for (const auto& p : path) {
            out << to_x(p.x()) << "," << to_y(p.y()) << " ";
        }
        out << "\" fill=\"none\" stroke=\"hsl(" << hue
            << ", 85%, 50%)\" stroke-width=\"1.2\" stroke-opacity=\"0.75\" />\n";
    }

    // Draw room walls
    for (const auto& w : scene) {
        out << "  <line x1=\"" << to_x(w.a().x()) << "\" y1=\"" << to_y(w.a().y())
            << "\" x2=\"" << to_x(w.b().x()) << "\" y2=\"" << to_y(w.b().y())
            << "\" stroke=\"black\" stroke-width=\"3\" />\n";
    }

    // Draw listener circle (scaled to physical hitbox radius)
    out << "  <circle cx=\"" << to_x(me.c().x()) << "\" cy=\"" << to_y(me.c().y())
        << "\" r=\"" << (me.r() * scale)
        << "\" fill=\"cyan\" fill-opacity=\"0.25\" stroke=\"blue\" stroke-width=\"2\" />\n";

    // Draw sound source dot
    out << "  <circle cx=\"" << to_x(source.x()) << "\" cy=\"" << to_y(source.y())
        << "\" r=\"5\" fill=\"red\" />\n";

    out << "</svg>\n";
}

inline void write_histogram_svg(const std::string& filename,
                                const std::vector<double>& energy_hist,
                                double dt,
                                double db_floor = -60.0) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Failed to open histogram SVG: " << filename << "\n";
        return;
    }

    // Find peak energy so 0 dB sits at the top of the chart
    double max_e = 0.0;
    for (double e : energy_hist) {
        if (e > max_e) max_e = e;
    }
    if (max_e <= 0.0) return;

    double width = 1000.0;
    double height = 400.0;
    double pad_l = 55.0, pad_r = 20.0, pad_t = 20.0, pad_b = 35.0;
    double plot_w = width - pad_l - pad_r;
    double plot_h = height - pad_t - pad_b;
    double duration = energy_hist.size() * dt;

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\">\n";
    out << "  <rect width=\"100%\" height=\"100%\" fill=\"white\" />\n";

    // Horizontal dB grid lines (0, -20, -40, -60 dB)
    for (int db = 0; db >= static_cast<int>(db_floor); db -= 20) {
        double frac = (db - db_floor) / (0.0 - db_floor);
        double y = pad_t + (1.0 - frac) * plot_h;
        out << "  <line x1=\"" << pad_l << "\" y1=\"" << y
            << "\" x2=\"" << (pad_l + plot_w) << "\" y2=\"" << y
            << "\" stroke=\"#dddddd\" stroke-width=\"1\" />\n";
        out << "  <text x=\"" << (pad_l - 8) << "\" y=\"" << (y + 4)
            << "\" font-family=\"monospace\" font-size=\"11\" text-anchor=\"end\" fill=\"#444\">"
            << db << " dB</text>\n";
    }

    // Vertical time grid lines every 0.25 s
    for (double t = 0.0; t <= duration + 1e-9; t += 0.25) {
        double x = pad_l + (t / duration) * plot_w;
        out << "  <line x1=\"" << x << "\" y1=\"" << pad_t
            << "\" x2=\"" << x << "\" y2=\"" << (pad_t + plot_h)
            << "\" stroke=\"#eeeeee\" stroke-width=\"1\" />\n";
        out << "  <text x=\"" << x << "\" y=\"" << (pad_t + plot_h + 18)
            << "\" font-family=\"monospace\" font-size=\"11\" text-anchor=\"middle\" fill=\"#444\">"
            << t << "s</text>\n";
    }

    // Draw one vertical bar per non-empty histogram bin
    double bar_w = std::max(1.0, plot_w / energy_hist.size());
    for (size_t i = 0; i < energy_hist.size(); ++i) {
        if (energy_hist[i] <= 0.0) continue;

        double db = 10.0 * std::log10(energy_hist[i] / max_e);
        if (db < db_floor) continue;

        double frac = (db - db_floor) / (0.0 - db_floor); // 0 at floor, 1 at 0 dB
        double bar_h = frac * plot_h;
        double x = pad_l + (static_cast<double>(i) / energy_hist.size()) * plot_w;
        double y = pad_t + (plot_h - bar_h);

        out << "  <rect x=\"" << x << "\" y=\"" << y
            << "\" width=\"" << bar_w << "\" height=\"" << bar_h
            << "\" fill=\"#2563eb\" />\n";
    }

    // Plot border
    out << "  <rect x=\"" << pad_l << "\" y=\"" << pad_t
        << "\" width=\"" << plot_w << "\" height=\"" << plot_h
        << "\" fill=\"none\" stroke=\"black\" stroke-width=\"1.5\" />\n";
    out << "</svg>\n";
}

#endif