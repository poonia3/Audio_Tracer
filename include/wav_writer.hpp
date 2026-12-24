#ifndef WAV_WRITER_H
#define WAV_WRITER_H

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

inline void write_wav(const std::string& filename,
                      const std::vector<double>& samples,
                      int sample_rate = 44100) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        std::cerr << "Failed to open WAV file: " << filename << "\n";
        return;
    }

    uint16_t num_channels = 1;
    uint16_t bits_per_sample = 16;
    uint32_t byte_rate = sample_rate * num_channels * (bits_per_sample / 8);
    uint16_t block_align = num_channels * (bits_per_sample / 8);
    uint32_t data_size = static_cast<uint32_t>(samples.size() * sizeof(int16_t));
    uint32_t chunk_size = 36 + data_size;

    // 44-byte standard PCM WAV header
    out.write("RIFF", 4);
    out.write(reinterpret_cast<const char*>(&chunk_size), 4);
    out.write("WAVE", 4);

    out.write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    uint16_t audio_format = 1; // 1 = uncompressed PCM
    out.write(reinterpret_cast<const char*>(&subchunk1_size), 4);
    out.write(reinterpret_cast<const char*>(&audio_format), 2);
    out.write(reinterpret_cast<const char*>(&num_channels), 2);
    out.write(reinterpret_cast<const char*>(&sample_rate), 4);
    out.write(reinterpret_cast<const char*>(&byte_rate), 4);
    out.write(reinterpret_cast<const char*>(&block_align), 2);
    out.write(reinterpret_cast<const char*>(&bits_per_sample), 2);

    out.write("data", 4);
    out.write(reinterpret_cast<const char*>(&data_size), 4);

    // Convert normalized [-1.0, 1.0] doubles to 16-bit signed integers
    for (double s : samples) {
        double clamped = std::clamp(s, -1.0, 1.0);
        int16_t pcm = static_cast<int16_t>(clamped * 32767.0);
        out.write(reinterpret_cast<const char*>(&pcm), sizeof(int16_t));
    }
}

inline void write_wav_stereo(const std::string& filename,
                             const std::vector<double>& left,
                             const std::vector<double>& right,
                             int sample_rate = 44100) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        std::cerr << "Failed to open WAV file: " << filename << "\n";
        return;
    }

    size_t num_frames = std::min(left.size(), right.size());
    uint16_t num_channels = 2;
    uint16_t bits_per_sample = 16;
    uint16_t block_align = num_channels * (bits_per_sample / 8); // 4 bytes
    uint32_t byte_rate = sample_rate * block_align;
    uint32_t data_size = static_cast<uint32_t>(num_frames * block_align);
    uint32_t chunk_size = 36 + data_size;
    uint32_t subchunk1_size = 16;
    uint16_t audio_format = 1; // PCM

    // RIFF header
    out.write("RIFF", 4);
    out.write(reinterpret_cast<const char*>(&chunk_size), 4);
    out.write("WAVE", 4);

    // fmt subchunk
    out.write("fmt ", 4);
    out.write(reinterpret_cast<const char*>(&subchunk1_size), 4);
    out.write(reinterpret_cast<const char*>(&audio_format), 2);
    out.write(reinterpret_cast<const char*>(&num_channels), 2);
    out.write(reinterpret_cast<const char*>(&sample_rate), 4);
    out.write(reinterpret_cast<const char*>(&byte_rate), 4);
    out.write(reinterpret_cast<const char*>(&block_align), 2);
    out.write(reinterpret_cast<const char*>(&bits_per_sample), 2);

    // data subchunk
    out.write("data", 4);
    out.write(reinterpret_cast<const char*>(&data_size), 4);

    for (size_t n = 0; n < num_frames; ++n) {
        double sL = std::clamp(left[n], -1.0, 1.0);
        double sR = std::clamp(right[n], -1.0, 1.0);
        int16_t pcm_L = static_cast<int16_t>(sL * 32767.0);
        int16_t pcm_R = static_cast<int16_t>(sR * 32767.0);
        out.write(reinterpret_cast<const char*>(&pcm_L), 2);
        out.write(reinterpret_cast<const char*>(&pcm_R), 2);
    }
}

#endif