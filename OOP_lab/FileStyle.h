#pragma once
#include "RenderStyle.h"

class FileStyle {
public:
    RenderStyle Create() const {
        RenderStyle style;
        style.Load("style.txt");
        return style;
    }
};