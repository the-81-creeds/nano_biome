#include <iostream>
#include <algorithm>
#include <vector>
#include <math.h>

class Organism{};

class World{

    private:

        int xSize;
        int ySize;

        struct Factors{
            int elevation;
            float lightSources;
            float relief;
            float O2Density;
            float N2Density;
            float CO2Density;
        };
        
        std::vector<Factors> coOrdinateProperty;

        // Functions

        int getIndex(int x, int y) {
            int index = (y * xSize) + x;
            return index;
        };

        int getX(int index) {
            int x = index % xSize;
            return x;
        };

        int getY(int index) {
            int y = index / xSize;
            return y;
        };

        std::vector<int> circleLattice(int x, int y, double radius){

            int boundBoxMaxX = std::clamp(x + int(radius), 0, xSize -1);
            int boundBoxMaxY = std::clamp(y + int(radius), 0, ySize - 1);
            int boundBoxMinX = std::clamp(x - int(radius), 0, xSize -1);
            int boundBoxMinY = std::clamp(y - int(radius), 0, ySize - 1);

            std::vector<int> latticeList;

            for (boundBoxMinY; boundBoxMinY <= boundBoxMaxY; ++boundBoxMinY){
                for (boundBoxMinX; boundBoxMinX <= boundBoxMaxX; ++boundBoxMinX){
                    // Since we are using the boundbox values as the current x and y values
                    // we perform operations on them instead of reassigning new variables

                    //THIS PART IS APPARENTLY DANGEROUS SO FIX IT WHEN I AM UP TO THE TASK
                    //I SHOULDNT BE USING THE LOOP COUNTERS DIRECTLY IN MY MATH

                    if ((pow((boundBoxMinX - x), 2)) + (pow((boundBoxMinY - y), 2)) <= pow(int(radius), 2)) {
                        int index = getIndex(boundBoxMinX, boundBoxMinY);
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

        // The World Itself

        World(int xSize, int ySize, int sea_level) {
            this->xSize = std::clamp(xSize, 10, 1500);
            this->ySize = std::clamp(ySize, 10, 1500);
            size_t area = (this->xSize * this->ySize);
            coOrdinateProperty.assign(area, {sea_level, 0.0, 0.0, 0.0, 0.0, 0.0});
        };

        void setElevation(int x, int y, int vertex_z, int base_z, float theta) {

            /*
            First use trigonometric functions to load a ground cluster with the relief features using a for loop (i think)
            Then check the depression or raise [with higher priorit to the relieved features] (maybe use a reverse and, where
            if the two structures overlap, remove it from the ground, and if they dont, add it)
            */

            // This is an outdated comment for when the simulation was true 3D. I've kept it her just for context.

            for (int shifting_base=0; shifting_base < base_z; --shifting_base){

                double height = double(abs(vertex_z - shifting_base));
                double radius = height * tan(theta);
                std::vector<int> circle = circleLattice(x, y, shifting_base, radius);
                for (const int &point : circle){
                    coOrdinateProperty.at(point).elevation = shifting_base;
                };
            }
        };

        void setDepression(int x, int y, int vertex_z, int base_z, float theta) {

            for (int shifting_base=0; shifting_base < base_z; ++shifting_base){

                double height = double(abs(vertex_z - shifting_base));
                double radius = height * tan(theta);
                std::vector<int> circle = circleLattice(x, y, shifting_base, radius);
                for (const int &point : circle){
                    coOrdinateProperty.at(point).elevation = shifting_base;
                };
            }
        };
};





int main(void){

    return 0;
};