// #include <iostream>

// int main()
// {
//   int Blue = {0,0,255};
  
//   return 0;
// }

// #include <iostream>
// #include <include/Perlin.h>

// int main() {
//     Perlin p1;
//     const int width = 10;
//     const int height = 10;
    
//     std::vector<std::vector<float>> result = p1.PerlinNoise10X10();

//     for (auto y: result) {
//         for (float x: y) {
//             // Top pixel RGB (Foreground)
//             int r1 = 128;
//             int g1 =  (x * 255) / width;
//             int b1 = (y * 255) / height;

//             // Bottom pixel RGB (Background)
//             int r2 = 128;
//             int g2 = (x * 255) / width;
//             int b2 = ((y + 1) * 255) / height;
             

//             // Set foreground (38;2) and background (48;2), then print upper half-block
//             std::cout << "\x1b[38;2;" << r1 << ";" << g1 << ";" << b1 << "m"
//                       << "\x1b[48;2;" << r2 << ";" << g2 << ";" << b2 << "m"
//                       << "\xE2\x96\x80"; // UTF-8 bytes for '▀'
//         }
//         std::cout << "\x1b[0m\n"; // Reset colors at the end of each row
//     }
//     return 0;
// }

#include <cstddef>
#include <array>
#include <iostream>
#include "include/Perlin.h"

int main() {
    Perlin p1;
    const auto result = p1.PerlinNoise100X100();

    const std::size_t height = result.size();
    const std::size_t width = height ? result.front().size() : 0;

    float minValue = result[0][0];
    float maxValue = result[0][0];
    for (const auto& row : result) {
        for (float value : row) {
            if (value < minValue) minValue = value;
            if (value > maxValue) maxValue = value;
        }
    }

    auto toRgb = [minValue, maxValue](float value) {
        float t = maxValue > minValue
            ? (value - minValue) / (maxValue - minValue)
            : 0.5f;

        if (t < 0.5f) {
            const int green = static_cast<int>(t * 510.0f);
            return std::array<int, 3>{0, green, 255 - green};
        }

        const int red = static_cast<int>((t - 0.5f) * 510.0f);
        return std::array<int, 3>{red, 255 - red, 0};
    };

    for (std::size_t y = 0; y < height; y += 2) {
        for (std::size_t x = 0; x < width; ++x) {
            const auto top = toRgb(result[y][x]);
            const auto bottom = (y + 1 < height)
                ? toRgb(result[y + 1][x])
                : top;

            std::cout << "\x1b[38;2;" << top[0] << ";" << top[1] << ";" << top[2] << "m"
                      << "\x1b[48;2;" << bottom[0] << ";" << bottom[1] << ";" << bottom[2] << "m"
                      << "\xE2\x96\x80";
        }
        std::cout << "\x1b[0m\n";
    }

    return 0;
}
