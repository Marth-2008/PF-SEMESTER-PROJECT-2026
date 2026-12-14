#pragma once
#include "util.h"
#include <map>
#include <string>
#include <FreeImage.h>
#include <cstdio>

GLuint GetTexture(const char* filename) {
    static std::map<std::string, GLuint> cache;
    if (cache.count(filename)) return cache[filename];

    FIBITMAP* dib = FreeImage_Load(FreeImage_GetFileType(filename, 0), filename);
    if (!dib) {
        printf("IMAGE NOT FOUND: %s\n", filename);
        return 0;
    }
    FIBITMAP* dib32 = FreeImage_ConvertTo32Bits(dib);
    int w = FreeImage_GetWidth(dib32);
    int h = FreeImage_GetHeight(dib32);
    BYTE* data = FreeImage_GetBits(dib32);

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_BGRA, GL_UNSIGNED_BYTE, data);

    FreeImage_Unload(dib);
    FreeImage_Unload(dib32);
    cache[filename] = tex;
    return tex;
}

void DrawImageFile(const char* filename, float x, float y, float width, float height) {
    GLuint tex = GetTexture(filename);
    if (tex == 0) return;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glColor3f(1, 1, 1);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + width, y);
    glTexCoord2f(1, 1); glVertex2f(x + width, y + height);
    glTexCoord2f(0, 1); glVertex2f(x, y + height);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}
 
// inline