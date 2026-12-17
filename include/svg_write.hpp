#ifndef SVG_WRITER_H
#define SVG_WRITER_H

#include "geometry.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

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

#endif