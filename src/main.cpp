#include <iostream>
#include <algorithm>

class Organism {};

class Platform {
    private:

        double xSize;
        double ySize;

        double lightSources[3][2];

    public:

        void setPlatformSize(double xSize, double ySize){

            this->xSize = std::clamp(xSize, 10.0, 10000.0);
            this->ySize = std::clamp(ySize, 10,0, 10000.0);

        };

        void setLightSources(double lightSources[3][2]) {

            this->lightSources[3][2] = lightSources[3][2];

        };


};

int main(void) {

    return 0;

};