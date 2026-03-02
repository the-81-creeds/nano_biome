#include <iostream>
#include <algorithm>
#include <vector>
#include <math.h>

class Organism{

};

class World{

    public:
        
        int xSize;
        int ySize;
        int zSize;

        struct Factors{
            double lightSources;
            double relief;
            double O2Density;
            double N2Density;
            double CO2Density;
            char ground;
            };

        double z_max = 0.0;

        std::vector<Factors> coOrdinateProperty;

        World(double xSize, double ySize, double zSize){
            this->xSize = std::clamp(xSize, 10.0, 10000.0);
            this->ySize = std::clamp(ySize, 10.0, 10000.0);
            this->zSize = std::clamp(zSize, -100.0, 100.0);

            double volume = this->xSize * this->ySize * this->zSize;

            coOrdinateProperty.assign(volume, {0.0, 0.0, 0.0, 0.0, 0.0, '0'});
        };

        void setGround(double z_max) {

            //setting the ground upto a flat plane at a given z maximum

            for (int x = 0; x < xSize; ++x){
                for (int y = 0; y < ySize; ++y){
                    for (int z = 0; z < zSize; ++z){
                        if (z <= zSize) {
                            int index = (z * xSize * ySize) + (y * xSize) + x;
                            coOrdinateProperty.at(index).ground = '1';
                        }
                    }
                    
                }
            }

        }

        void setRelief(int x, int y, int z, float theta) {

            /*
            First use trigonometric functions to load a ground cluster with the relief features using a for loop (i think)
            Then check the depression or raise [with higher priorit to the relieved features] (maybe use a reverse and, where
            if the two structures overlap, remove it from the ground, and if they dont, add it)
            */

            double index = (z * xSize * ySize) + (y * xSize) + x;

        };
};

int main(void){

    return 0;

};