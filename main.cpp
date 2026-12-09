// #include <iostream>

// int main()
// {
//   int Blue = {0,0,255};
  
//   return 0;
// }

#include <iostream>

int main() {
    const int width = 60;
    const int height = 30; 

    for (int y = 0; y < height; y += 2) {
        for (int x = 0; x < width; ++x) {
            // Top pixel RGB (Foreground)
            int r1 = (x * 255) / width;
            int g1 = (y * 255) / height;
            int b1 = 128;

            // Bottom pixel RGB (Background)
            int r2 = (x * 255) / width;
            int g2 = ((y + 1) * 255) / height;
            int b2 = 128;

            // Set foreground (38;2) and background (48;2), then print upper half-block
            std::cout << "\x1b[38;2;" << r1 << ";" << g1 << ";" << b1 << "m"
                      << "\x1b[48;2;" << r2 << ";" << g2 << ";" << b2 << "m"
                      << "\xE2\x96\x80"; // UTF-8 bytes for '▀'
        }
        std::cout << "\x1b[0m\n"; // Reset colors at the end of each row
    }
    return 0;
}
