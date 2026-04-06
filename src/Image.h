#include <fstream>
#pragma once
#include <string>
#include <vector>
using namespace std;

struct Header
{
 char idLength = 0;
 char colorMapType = 0;
 char dataTypeCode = 2;
 short colorMapOrigin = 0;
 short colorMapLength = 0;
 char colorMapDepth = 0;
 short xOrigin = 0;
 short yOrigin = 0;
 short width = 308;
 short height = 214;
 char bitsPerPixel = 24;
 char imageDescriptor = 0;
};

struct Pixel
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

struct Image
{
    Header header;
    vector<Pixel> pixels;

    void Read(const string& filename);
    void Write(const string& filename);

    void Multiply(const Image& other);
    void Subtract(const Image& other);
    void Screen(const Image& other);
    void Overlay(const Image& other);

    void AddGreen(int amount);
    void ScaleChannels(float r, float g, float b);

    void Flip180();
};
