#include "GooseUI/font/fontAtlas.h"

#include <cstring>


namespace GooseUI // Public
{
    fontAtlas::fontAtlas(int width, int height, int channels) : _width(width), _height(height), _x(0), _y(0), _rowHeight(0), _colorChannel(channels), _id(0), _pixels(width * height * channels, 0) {}
    fontAtlas::~fontAtlas(){}

    bool fontAtlas::addGlyphData(int width, int height, int padding, const uint8_t *data, float &u0, float &u1, float &v0, float &v1)
    {
        // Do we need to start new row?
        if(_x + width >= _width)
        {
            _x = 0;
            _y += _rowHeight + padding;
            _rowHeight = 0;
        }

        // Is Atlas full?
        if(_y + height >= _height){ return false; }

        for(int row = 0; row < height; ++row) 
        { 
            memcpy(&_pixels[(_y + row) * _width + _x], &data[row * width], width);
        }

        u0 = (float)_x / (float)_width;
        u1 = (float)(_x + width) / (float)_width;
        v0 = (float)_y / (float)_height;
        v1 = (float)(_y + height) / (float)_height;

        // Update Cursor
        _x += width + padding;
        if(height > _rowHeight) { _rowHeight = height; }

        _uploaded = false;
        return true;
    }

    void fontAtlas::uploaded(){ _uploaded = true; }
    void fontAtlas::setid(unsigned int id){ _id = id; }

    std::vector<uint8_t>& fontAtlas::getPixels(){ return _pixels; }
    unsigned int fontAtlas::getId(){ return _id; }
    bool fontAtlas::isUploaded(){ return _uploaded; }
    int fontAtlas::getWidth(){ return _width; }
    int fontAtlas::getHeight(){ return _height; }
    int fontAtlas::getColorChannels(){ return _colorChannel; }
}