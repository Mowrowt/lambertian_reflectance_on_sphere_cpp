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




int main() {
    std::vector<coordinate> grid = create_1Dgrid(500);
    for (auto i: grid){
        std::cout <<  "(" << i.x << ", " << i.y << ", " << i.z << ")" ;
    }
    return 0;
}

