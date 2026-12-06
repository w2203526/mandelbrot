#include "ComplexPlane.h"
#include <cmath>
#include <sstream>
#include <complex>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
    : m_pixel_size(pixelWidth, pixelHeight)
    , m_plane_center(0, 0)
    , m_plane_size(BASE_WIDTH, BASE_HEIGHT * m_aspectRatio)

{
    m_aspectRatio  = pixelHeight * 1.0 / pixelWidth;
    m_zoomCount    = 0;
    m_State        = State::CALCULATING;
    m_vArray.setPrimitiveType(Points);
    m_vArray.resize(pixelWidth * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const {target.draw(m_vArray);}

void ComplexPlane::updateRender() {
    if (m_State == State::CALCULATING) {
        for (int i = 0; i < m_pixel_size.y; i++) {
            for (int j = 0; j < m_pixel_size.y; j++) {
                m_vArray[j + i * m_pixel_size.y].position = { (float)j,(float)i };
                int iterations = ComplexPlane::countIterations(ComplexPlane::mapPixelToCoords(Vector2i(j, i)));
                Uint8 r, g, b;
                ComplexPlane::iterationsToRGB(iterations, r, g, b);
                m_vArray[j + i * m_pixel_size.y].color = { r,g,b };
            }
        }
        m_State = State::CALCULATING;
    }
}

void ComplexPlane::zoomIn() {
    m_zoomCount++;
    m_plane_size.x = BASE_WIDTH  * pow(BASE_ZOOM, m_zoomCount);
    m_plane_size.y = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
}

void ComplexPlane::zoomOut() {
    m_zoomCount--;
    m_plane_size.x = BASE_WIDTH  * pow(BASE_ZOOM, m_zoomCount);
    m_plane_size.y = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
}

void ComplexPlane::setMouseLocation(Vector2i mousPixel) {
    m_mouseLocation = ComplexPlane::mapPixelToCoords(mousPixel);
}

void ComplexPlane::loadText(Text& text) {
    ostringstream s;
    s << "Mandelbrot Set" << endl;
    s << "Center: (" << m_plane_center.x  << "," << m_plane_center.y  << ")" << endl;
    s << "Cursor: (" << m_mouseLocation.x << "," << m_mouseLocation.y << ")" << endl;
    s << "Left-click to Zoom in"   << endl;
    s << "Right-click to Zoom out" << endl;
}

size_t ComplexPlane::countIterations(Vector2f coord) { //coord is a complex plane coord, not a screen coord
    complex<double> c(coord.x, coord.y);
    complex<double> z = c;
    size_t i = 0;
    while ((z.real() * z.real() + z.imag() * z.imag()) < 4.0 && i < MAX_ITER)
    {
        z = z * z + c;
        i++;
    }
    return i;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
    if (count >= MAX_ITER)
    {
        r = 0;
        g = 0;
        b = 0;
        return;
    }
    else
    {
        int regionSize = MAX_ITER / 5;
        int region = count / regionSize;
        if (region == 0) // purple // blue
        {
            r = 75;
            g = 0;
            b = 255;
        }
        else if (region == 1) // turquoise
        {
            r = 0;
            g = 200;
            b = 255;
        }
        else if (region == 2) // green
        {
            r = 0;
            g = 255;
            b = 0;
        }
        else if (region == 3) // yellow
        {
            r = 255;
            g = 255;
            b = 0;
        }
        else // red
        {
            r = 255;
            g = 0;
            b = 0;
        }
    }
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel)
{
    float x_out = ((mousePixel.x - 0) / (m_pixel_size.x - 0)) * (m_plane_size.x) + (m_plane_center.x - m_plane_size.x / 2.0);
    float y_out = ((mousePixel.y - 0) / (m_pixel_size.y - 0)) * (m_plane_size.y) + (m_plane_center.y - m_plane_size.y / 2.0);
    Vector2f out(x_out, y_out);
    return out;
}