#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>

class World{

    private:

        int xSize;
        int ySize;

        struct Factors{
            double elevation;
            float lightSources;
            float relief;
            float O2Density;
            float N2Density;
            float CO2Density;
            float waterLevel;
        };
        
        std::vector<Factors> coOrdinateProperty;

        // Functions

        std::vector<int> circleLattice(int x, int y, double radius){

            int boundBoxMaxX = std::clamp(x + int(radius), 0, xSize -1);
            int boundBoxMaxY = std::clamp(y + int(radius), 0, ySize - 1);
            int boundBoxMinX = std::clamp(x - int(radius), 0, xSize -1);
            int boundBoxMinY = std::clamp(y - int(radius), 0, ySize - 1);

            std::vector<int> latticeList;

            for (int i = boundBoxMinY; i <= boundBoxMaxY; ++i){
                for (int j = boundBoxMinX; j <= boundBoxMaxX; ++j){
                    // Since we are using the boundbox values as the current x and y values
                    // we perform operations on them instead of reassigning new variables

                    if ((pow((j - x), 2)) + (pow((i - y), 2)) <= pow(int(radius), 2)) {
                        int index = getIndex(j, i);
                        latticeList.push_back(index);
                    }
                    else continue;
                }
            }
            return latticeList;
        };


    public:

        // The World Itself

        World(int xSize, int ySize, double sea_level) {
            this->xSize = std::clamp(xSize, 10, 1500);
            this->ySize = std::clamp(ySize, 10, 1500);
            size_t area = (this->xSize * this->ySize);
            coOrdinateProperty.assign(area, {
                sea_level, 
                0.0f, 
                0.0f, 
                0.0f, 
                0.0f, 
                0.0f, 
                0.0f
            });
        };

        //Functions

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

        void setElevation(int x, int y, double vertexZ, double baseZ, float theta) {
            //I bet these could be cleaner

            for (int shiftingBase=vertexZ; shiftingBase < baseZ; --shiftingBase){

                double height = abs(vertexZ - shiftingBase);
                double radius = height * tan(theta);
                std::vector<int> circle = circleLattice(x, y, radius);
                for (const int &point : circle){
                    coOrdinateProperty.at(point).elevation = shiftingBase;
                };
            }
        };

        void setDepression(int x, int y, double vertexZ, double baseZ, float theta) {
            //I bet these could be cleaner

            for (int shiftingBase=vertexZ; shiftingBase < baseZ; ++shiftingBase){

                double height = abs(vertexZ - shiftingBase);
                double radius = height * tan(theta);
                std::vector<int> circle = circleLattice(x, y, radius);
                for (const int &point : circle){
                    coOrdinateProperty.at(point).elevation = shiftingBase;
                };
            }
        };
};

class Organism{





};




int main(void){

    return 0;
};