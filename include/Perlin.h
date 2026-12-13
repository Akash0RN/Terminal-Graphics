#pragma once
#include <vector>
#include <array>
#include <random>
//what presicion do i generate the noise values; is 1 decimal point ok for now
using Vector2D = std::vector<std::vector<std::array<float,2>>>;
class Perlin
{
    private:
        Vector2D grid = {{}};
        std::array<float,4> Gradient = {0.0f,0.0f,0.0f,0.0f};

    public:
        Perlin(): grid(2, std::vector<std::array<float, 2>>(2)),
        Gradient{0.0f, 0.0f, 0.0f, 0.0f} {

            grid.resize(2, std::vector<std::array<float, 2>> (2));
            // Gradient.resize(2);
            // std::random_device rd; // no random device as the borders need to be same instead of different as to have a sequential arrows in the borders;
            std::mt19937 gen(42);

            //std::uniform_int_distribution<float> dist_int(1.0f,10.0f);
            std::uniform_real_distribution<float> dist_float(-1.0f,1.0f);

            for(int i = 0; i < 2; i++){
                for(int j = 0; j < 2; j++){
                    grid[i][j][0] = dist_float(gen);
                    grid[i][j][1] = dist_float(gen);
                }
            }
            std::uniform_real_distribution<float> gradient_float(0.0f,360.0f);
            for(int i = 0; i < Gradient.size(); i++) {
                Gradient[i] = gradient_float(gen);
            }

        }

        std::array<float,4> dotProduct(std::array<float,2> input)
        {
            std::array<float,4> result;
            for(int i = 0; i < 4; i++) {
                result[i] = input[0] * std::cos(0.0174533 * Gradient[i]) + input[1] * std::sin(0.0174533 * Gradient[i]);
            }
            return result;
        }
        
        float BilinearInterpolate(std::array<float,2> input) {
            float x1 = 0.0f, x2 = 0.0f, result = 0.0f;
            std::array<float,4> DP = dotProduct(input);
            // X-axis linear interpolation:
                x1 = (1 - input[0]) * DP[0] + input[0] * DP[2];
                x2 = (1 - input[0]) * DP[1] + input[0] * DP[3];
                result = (1 - input[1]) * x1 + input[1] * x2;
            return result;
        }

        std::vector<std::vector<float>> PerlinNoise10X10(){
            std::vector<std::vector<float>> result;
            result.resize(10,std::vector<float> (10));
            for(float i = 0; i < 10; i++){
                for(float j = 0; j < 10; j++){
                    float x1 = i /10.0f;
                    float x2 = j /10.0f;
                    result[i][j] = BilinearInterpolate({x1,x2});
                }
            } 
            return result;
        }
        std::vector<std::vector<float>> PerlinNoise100X100(){
            std::vector<std::vector<float>> result;
            result.resize(100,std::vector<float> (100));
            for(float i = 0; i < 100; i++){
                for(float j = 0; j < 100; j++){
                    float x1 = i /100.0f;
                    float x2 = j /100.0f;
                    result[i][j] = BilinearInterpolate({x1,x2});
                }
            } 
            return result;
        }

        float clamp(float x, float upperLimit = 1.0f, float lowerLimit = 0.0f) 
        {
            if(x > upperLimit) return upperLimit;
            if(x < lowerLimit) return lowerLimit;
            return x;
        }

        float SmoothStep(float x1, float x2, float range) 
        {
            range = clamp((range - x1)/ (x1 - x2));
            return range * range * (3.0f - 2.0f * range);
        }

       
};