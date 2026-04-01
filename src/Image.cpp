#include "Image.h"
#include <fstream>
#pragma once
#include <string>
#include <vector>
using namespace std;


void Image::Read(const string& filename) {
    std::ifstream file(filename, ios_base::binary);
    
    file.read(&header.idLength, 1);
    file.read(&header.colorMapType, 1);
    file.read(&header.dataTypeCode, 1);
    file.read((char*)&header.colorMapOrigin, 2);
    file.read((char*)&header.colorMapLength, 2);
    file.read(&header.colorMapDepth, 1);
    file.read((char*)&header.xOrigin, 2);
    file.read((char*)&header.yOrigin, 2);
    file.read((char*)&header.width, 2);
    file.read((char*)&header.height, 2);
    file.read(&header.bitsPerPixel, 1);
    file.read(&header.imageDescriptor, 1);

    int numPixels = header.width * header.height;
    pixels.resize(numPixels);
    for (int i = 0; i < numPixels; i++) {
        file.read((char*)&pixels[i].blue, 1);
        file.read((char*)&pixels[i].green, 1);
        file.read((char*)&pixels[i].red, 1);
    }
}

void Image::Write(const string& filename) {
    std::ofstream file(filename, ios_base::binary);
    
    file.write(&header.idLength, 1);
    file.write(&header.colorMapType, 1);
    file.write(&header.dataTypeCode, 1);
    file.write((char*)&header.colorMapOrigin, 2);
    file.write((char*)&header.colorMapLength, 2);
    file.write(&header.colorMapDepth, 1);
    file.write((char*)&header.xOrigin, 2);
    file.write((char*)&header.yOrigin, 2);
    file.write((char*)&header.width, 2);
    file.write((char*)&header.height, 2);
    file.write(&header.bitsPerPixel, 1);
    file.write(&header.imageDescriptor, 1);

    // Write pixels
    for (unsigned int i = 0; i < pixels.size(); i++) {
        file.write((char*)&pixels[i].blue, 1);
        file.write((char*)&pixels[i].green, 1);
        file.write((char*)&pixels[i].red, 1);
    }