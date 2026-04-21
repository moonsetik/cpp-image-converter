#include "bmp_image.h"
#include "pack_defines.h"

#include <fstream>
#include <vector>

using namespace std;

namespace img_lib {

PACKED_STRUCT_BEGIN BitmapFileHeader {
    char     bfType[2] = {'B', 'M'};
    uint32_t bfSize = 0;
    uint16_t bfReserved1 = 0;
    uint16_t bfReserved2 = 0;
    uint32_t bfOffBits = 0; 
} PACKED_STRUCT_END

PACKED_STRUCT_BEGIN BitmapInfoHeader {
    uint32_t biSize = 0; 
    int32_t  biWidth = 0;
    int32_t  biHeight = 0;
    uint16_t biPlanes = 1;
    uint16_t biBitCount = 24;
    uint32_t biCompression = 0;
    uint32_t biSizeImage = 0;
    int32_t  biXPelsPerMeter = 11811;
    int32_t  biYPelsPerMeter = 11811;
    uint32_t biClrUsed = 0;
    uint32_t biClrImportant = 0x1000000;
} PACKED_STRUCT_END

static int GetBMPStride(int w) {
    return 4 * ((w * 3 + 3) / 4);
}

bool SaveBMP(const Path& file, const Image& image) {
    ofstream out(file, ios::binary);
    if (!out) {
        return false;
    }

    const int w = image.GetWidth();
    const int h = image.GetHeight();
    const int stride = GetBMPStride(w);

    BitmapFileHeader file_header;
    BitmapInfoHeader info_header;

    file_header.bfOffBits = sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader);
    file_header.bfSize = file_header.bfOffBits + stride * h;

    info_header.biSize = sizeof(BitmapInfoHeader);
    info_header.biWidth = w;
    info_header.biHeight = h;
    info_header.biSizeImage = stride * h;

    out.write(reinterpret_cast<const char*>(&file_header), sizeof(file_header));
    out.write(reinterpret_cast<const char*>(&info_header), sizeof(info_header));

    vector<char> buff(stride, 0);

    for (int y = h - 1; y >= 0; --y) {
        const Color* line = image.GetLine(y);
        for (int x = 0; x < w; ++x) {
            buff[x * 3 + 0] = static_cast<char>(line[x].b);
            buff[x * 3 + 1] = static_cast<char>(line[x].g);
            buff[x * 3 + 2] = static_cast<char>(line[x].r);
        }
        out.write(buff.data(), stride);
    }

    return out.good();
}

Image LoadBMP(const Path& file) {
    ifstream in(file, ios::binary);
    if (!in) return {};

    BitmapFileHeader file_header;
    BitmapInfoHeader info_header;

    if (!in.read(reinterpret_cast<char*>(&file_header), sizeof(file_header))) return {};
    if (file_header.bfType[0] != 'B' || file_header.bfType[1] != 'M') return {};
    if (!in.read(reinterpret_cast<char*>(&info_header), sizeof(info_header))) return {};

    const int w = info_header.biWidth;
    const int h = info_header.biHeight;
    const int stride = GetBMPStride(w);

    Image result(w, h, Color::Black());
    vector<char> buff(stride);

    for (int y = h - 1; y >= 0; --y) {
        if (!in.read(buff.data(), stride)) break;
        Color* line = result.GetLine(y);
        for (int x = 0; x < w; ++x) {
            line[x].b = static_cast<byte>(buff[x * 3 + 0]);
            line[x].g = static_cast<byte>(buff[x * 3 + 1]);
            line[x].r = static_cast<byte>(buff[x * 3 + 2]);
            line[x].a = byte{255};
        }
    }

    return result;
}

}  // namespace img_lib