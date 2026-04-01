#include "Image.h"
#include <iostream>

int main() {
    Image layer1;
    layer1.Read("input/layer1.tga");
    
    layer1.Write("output/test.tga");

    std::cout << "Task 0 Complete: layer1 copied to output/test.tga" << std::endl;

    return 0;
}