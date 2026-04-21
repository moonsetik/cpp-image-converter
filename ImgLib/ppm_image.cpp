#include "ppm_image.h"
#include <fstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

namespace img_lib {

static string ReadToken(ifstream& ifs) {
    string token;
    char c;

    while (ifs.get(c)) {
        if (!isspace(static_cast<unsigned char>(c))) {
            token += c;
            break;
        }
    }

    while (ifs.get(c)) {
        if (isspace(static_cast<unsigned char>(c))) {
            break;
        }
        token += c;
    }
    
    return token;
}

Image LoadPPM(const Path& file) {
    ifstream ifs(file, ios::binary);
    if (!ifs) return {};

    string sign = ReadToken(ifs);
    if (sign != "P6") {
        return {};
    }

    string w_str = ReadToken(ifs);
    int w = stoi(w_str);

    string h_str = ReadToken(ifs);
    int h = stoi(h_str);

    string max_str = ReadToken(ifs);
    int color_max = stoi(max_str);
    
    if (color_max != 255) {
        return {};
    }


    Image result(w, h, Color::Black());
    vector<char> buff(w * 3);

    for (int y = 0; y < h; ++y) {
        Color* line = result.GetLine(y);
        ifs.read(buff.data(), w * 3);
        
        if (!ifs) return {};

        for (int x = 0; x < w; ++x) {
            line[x].r = static_cast<byte>(buff[x * 3 + 0]);
            line[x].g = static_cast<byte>(buff[x * 3 + 1]);
            line[x].b = static_cast<byte>(buff[x * 3 + 2]);
            line[x].a = byte{255};
        }
    }

    return result;
}

bool SavePPM(const Path& file, const Image& image) {
    ofstream ofs(file, ios::binary);
    if (!ofs) return false;

    const int w = image.GetWidth();
    const int h = image.GetHeight();

    ofs << "P6\n" << w << " " << h << "\n255\n";

    vector<char> buff(w * 3);
    for (int y = 0; y < h; ++y) {
        const Color* line = image.GetLine(y);
        for (int x = 0; x < w; ++x) {
            buff[x * 3 + 0] = static_cast<char>(line[x].r);
            buff[x * 3 + 1] = static_cast<char>(line[x].g);
            buff[x * 3 + 2] = static_cast<char>(line[x].b);
        }
        ofs.write(buff.data(), w * 3);
        if (!ofs) return false;
    }

    return true;
}

}  // namespace img_lib