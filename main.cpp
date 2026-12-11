#include <iostream>
#include <vector>
#include <cmath>

using namespace std;


int scalar_product(int* vektor1, int* vektor2, int size){
    int result = 0;
    for (int i=0; i<size; i++){
        result += vektor1[i] * vektor2[i];
    }
    return result;
}

struct coordinate{
    int x;
    int y;
    float z;
};




std::vector<coordinate> create_1Dgrid(int radius) {
    std::vector<coordinate> grid;
    coordinate point;
    for (int i = -radius; i<radius + 1; i++) {
        for (int j = -radius; j<radius + 1; j++){
            point.x = i;
            point.y = j;
            float z_ = radius*radius - i*i - j*j;
            if (z_>0){
                point.z = sqrt(z_);
            } else {
                point.z = 0;
            };
            grid.push_back(point);
        }
    }
    return grid;
}

std::vector<float> calculate_brightness(std::vector<coordinate> grid, coordinate lightsource){
    std::vector<float> brightness;
    for (coordinate point: grid){
        float scalar = point.x * lightsource.x + point.y * lightsource.y + point.z * lightsource.z;
        scalar /= (point.x*point.x + point.y*point.y + point.z*point.z);
        if ((scalar > 0) && (point.z != 0)) {
            brightness.push_back(scalar);
        } else {
            brightness.push_back(0);
        };
    }
    return brightness;
}

int ascii_index(float value, int length){
    float var = value * length;
    int index = static_cast<int>(var);
    return index;
}


int main() {
    int radius = 25;
    std::vector<coordinate> grid = create_1Dgrid(radius);
    string ASCII_GRAYSCALE = " .:-=+*#%@";
    coordinate lightsource;
    lightsource.x = 13;
    lightsource.y = 13;
    lightsource.z = sqrt(radius*radius - 338);
    std::vector<float> brightness = calculate_brightness(grid, lightsource);
    int diameter = 2 * radius+1;
    for (int i = 0; i < diameter; i++) {
        for (int j = 0; j < 2*radius + 1; j++) {
            std::cout << ASCII_GRAYSCALE[ascii_index(brightness[i * diameter + j], 10)] << ASCII_GRAYSCALE[ascii_index(brightness[i * diameter + j], 10)];
        };
        std::cout << endl;
    }

    return 0;
}

