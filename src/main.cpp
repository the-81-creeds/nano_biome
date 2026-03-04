#include <iostream>
#include <algorithm>
#include <vector>
#include <math.h>
#include <list>

class Organism{

};

class World{

    private:

        int xSize;
        int ySize;
        int zSize;

        struct Factors{
            float lightSources;
            float relief;
            float O2Density;
            float N2Density;
            float CO2Density;
            char ground;
        };
        
        std::vector<Factors> coOrdinateProperty;

        // Functions

        int getIndex(int x, int y, int z) {
            int index = (z * xSize * ySize) + (y * xSize) + x;
            return index;
        };

        int getX(int index) {
            int x = index % xSize;
            return x;
        };

        int getY(int index) {
            int y = (index % (xSize * ySize))/xSize;
            return y;
        };

        int getZ(int index) {
            int z = index / (xSize * ySize);
            return z;
        }

        std::list<int> circleLattice(int x, int y, int z, double radius){

            int boundBoxMaxX = x + M_SQRT2 * radius;
            int boundBoxMaxY = y + M_SQRT2 * radius;
            int boundBoxMinX = x - M_SQRT2 * radius;
            int boundBoxMinY = y -  M_SQRT2 * radius;

            std::list<int> latticeList;

            for (boundBoxMinY; boundBoxMinY <= boundBoxMaxY; ++boundBoxMaxY){
                for (boundBoxMinX; boundBoxMinX <= boundBoxMaxX; ++boundBoxMinX){
                    // Since we are using the boundbox values as the current x and y values
                    // we perform operations on them instead of reassigning new variables

                    if ((pow((boundBoxMinX - x), 2)) + (pow((boundBoxMinY - y), 2)) <= pow(int(radius), 2)) {
                        int index = getIndex(boundBoxMinX, boundBoxMinY, z);
                        latticeList.push_back(index);
                    }
                    else if (boundBoxMinX > boundBoxMaxX || boundBoxMinY > boundBoxMaxY){
                        break;
                    }
                    else continue;
                }
            }
            return latticeList;
        };


    public:

        World(int xSize, int ySize, int zSize){
            this->xSize = std::clamp(xSize, 10, 10000);
            this->ySize = std::clamp(ySize, 10, 10000);
            this->zSize = std::clamp(zSize, -100, 100);

            float volume = this->xSize * this->ySize * this->zSize;

            coOrdinateProperty.assign(volume, {0.0, 0.0, 0.0, 0.0, 0.0, '0'});
        };

        void setGround(int z = -100) {

            //setting the ground upto a flat plane at a given z maximum

            for (int x = 0; x < xSize; ++x){
                for (int y = 0; y < ySize; ++y){
                    for (int z = 0; z < zSize; ++z){
                        if (z <= zSize) {
                            int index = getIndex(x, y, z);
                            coOrdinateProperty.at(index).ground = '1';
                        }
                    }
                }
            }
        };

        void setElevation(int x, int y, int vertex_z, int base_z, float theta) {

            /*
            First use trigonometric functions to load a ground cluster with the relief features using a for loop (i think)
            Then check the depression or raise [with higher priorit to the relieved features] (maybe use a reverse and, where
            if the two structures overlap, remove it from the ground, and if they dont, add it)
            */

            for (int shifting_base=0; shifting_base < base_z; --shifting_base){

                double height = double(abs(vertex_z - shifting_base));
                double radius = height * tan(theta);
                std::list<int> circle = circleLattice(x, y, shifting_base, radius);
                for (const int &point : circle){
                    coOrdinateProperty.at(point).ground = '1';
                };
            }
        };

        void setDepression(int x, int y, int vertex_z, int base_z, float theta) {

            for (int shifting_base=0; shifting_base < base_z; ++shifting_base){

                double height = double(abs(vertex_z - shifting_base));
                double radius = height * tan(theta);
                std::list<int> circle = circleLattice(x, y, shifting_base, radius);
                for (const int &point : circle){
                    coOrdinateProperty.at(point).ground = '0';
                };
            }
        };
};





int main(void){

    return 0;
};