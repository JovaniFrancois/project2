#include "Image.h"
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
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

  
    for (unsigned int i = 0; i < pixels.size(); i++) {
        file.write((char*)&pixels[i].blue, 1);
        file.write((char*)&pixels[i].green, 1);
        file.write((char*)&pixels[i].red, 1);
    }
}

void Image::Multiply(const Image& bottomLayer) {
    for (size_t i = 0; i < pixels.size(); i++) {
        float redA = (float)this->pixels[i].red / 255.0f;
        float redB = (float)bottomLayer.pixels[i].red / 255.0f;
        this->pixels[i].red = (unsigned char)((redA * redB) * 255.0f + 0.5f);

        float greenA = (float)this->pixels[i].green / 255.0f;
        float greenB = (float)bottomLayer.pixels[i].green / 255.0f;
        this->pixels[i].green = (unsigned char)((greenA * greenB) * 255.0f + 0.5f);

        float blueA = (float)this->pixels[i].blue / 255.0f;
        float blueB = (float)bottomLayer.pixels[i].blue / 255.0f;
        this->pixels[i].blue = (unsigned char)((blueA * blueB) * 255.0f + 0.5f);

    }
}

void Image::Subtract(const Image& topLayer) {
    for (size_t i = 0; i < pixels.size(); i++) {
        int resRed = (int)this->pixels[i].red - (int)topLayer.pixels[i].red;
        if (resRed < 0) resRed = 0;
        this->pixels[i].red = (unsigned char)resRed;

        int resGreen = (int)this->pixels[i].green - (int)topLayer.pixels[i].green;
        if (resGreen < 0) resGreen = 0;
        this->pixels[i].green = (unsigned char)resGreen;

        int resBlue = (int)this->pixels[i].blue - (int)topLayer.pixels[i].blue;
        if (resBlue < 0) resBlue = 0;
        this->pixels[i].blue = (unsigned char)resBlue;
    }

}

void Image::Screen(const Image& topLayer) {
    for (unsigned int i = 0; i < pixels.size(); i++) {

        float a = (float)this->pixels[i].red / 255.0f;
        float b = (float)topLayer.pixels[i].red / 255.0f;
        this->pixels[i].red = (unsigned char)((1.0f - (1.0f - a) * (1.0f - b)) * 255.0f + 0.5f);

        float ga = (float)this->pixels[i].green / 255.0f;
        float gb = (float)topLayer.pixels[i].green / 255.0f;
        this->pixels[i].green = (unsigned char)((1.0f - (1.0f - ga) * (1.0f - gb)) * 255.0f + 0.5f);

        float ba = (float)this->pixels[i].blue / 255.0f;
        float bb = (float)topLayer.pixels[i].blue / 255.0f;
        this->pixels[i].blue = (unsigned char)((1.0f - (1.0f - ba) * (1.0f - bb)) * 255.0f + 0.5f);
    }
}

void Image::Overlay(const Image& topLayer) {
    for (unsigned int i = 0; i < pixels.size(); i++) {

        float a = (float)topLayer.pixels[i].red / 255.0f;
        float b = (float)this->pixels[i].red / 255.0f; 

        if (b <= 0.5f) {
            this->pixels[i].red = (unsigned char)((2.0f * a * b) * 255.0f + 0.5f);
        } else {
            this->pixels[i].red = (unsigned char)((1.0f - 2.0f * (1.0f - a) * (1.0f - b)) * 255.0f + 0.5f);
        }

        float ga = (float)topLayer.pixels[i].green / 255.0f;
        float gb = (float)this->pixels[i].green / 255.0f;
        if (gb <= 0.5f) {
            this->pixels[i].green = (unsigned char)((2.0f * ga * gb) * 255.0f + 0.5f);
        } else {
            this->pixels[i].green = (unsigned char)((1.0f - 2.0f * (1.0f - ga) * (1.0f - gb)) * 255.0f + 0.5f);
        }

        float ba = (float)topLayer.pixels[i].blue / 255.0f;
        float bb = (float)this->pixels[i].blue / 255.0f;
        if (bb <= 0.5f) {
            this->pixels[i].blue = (unsigned char)((2.0f * ba * bb) * 255.0f + 0.5f);
        } else {
            this->pixels[i].blue = (unsigned char)((1.0f - 2.0f * (1.0f - ba) * (1.0f - bb)) * 255.0f + 0.5f);
        }
    }
}

void Image::AddGreen(int amount) {
    for (unsigned int i = 0; i < pixels.size(); i++) {
        int g = (int)pixels[i].green + amount;
        if (g > 255) g = 255;
        if (g < 0) g = 0;
        pixels[i].green = (unsigned char)g;
    }
}

void Image::ScaleChannels(float rScale, float gScale, float bScale) {
    for (unsigned int i = 0; i < pixels.size(); i++) {

        float r = (float)pixels[i].red * rScale;
        float g = (float)pixels[i].green * gScale;
        float b = (float)pixels[i].blue * bScale;

        if (r > 255.0f) r = 255.0f;
        if (r < 0.0f) r = 0.0f;
        
        if (g > 255.0f) g = 255.0f;
        if (g < 0.0f) g = 0.0f;

        if (b > 255.0f) b = 255.0f;
        if (b < 0.0f) b = 0.0f;

        pixels[i].red = (unsigned char)(r + 0.5f);
        pixels[i].green = (unsigned char)(g + 0.5f);
        pixels[i].blue = (unsigned char)(b + 0.5f);
    }
}

void Image::Flip180() {
    std::reverse(pixels.begin(), pixels.end());
}