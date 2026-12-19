#ifndef BITMAP_H
#define BITMAP_H

#include <vector>
#include <iostream>

struct Pixel {
    int R = 0;
    int G = 0;
    int B = 0;
    int Y = 0;
};


class Bitmap {
private:
    int width = 0;
    int height = 0;
    std::vector<Pixel> pixels;

    Pixel decode_pixel(unsigned char* bytes);
    void PrintPeaks(const char* name, int* hist);

public:
    // Конструктор
    Bitmap(const char* path) {
        Load(path);
    }

    Bitmap() = default;

    void PrintHeaders(const char* path);
    bool Load(const char* path);
    
    Pixel GetPixel(int x, int y) const;
    int GetWidth() const;
    int GetHeight() const;

    void EvaluateExposure();
    void EvaluateWhiteBalance();
    void PrintHistograms();
};

#endif
