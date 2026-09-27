#ifndef COLORMAPMANAGER_H
#define COLORMAPMANAGER_H

#include <QString>
#include <QColor>
#include <algorithm>

#include "lut/autumn.h"
#include "lut/blue.h"
#include "lut/bone.h"
#include "lut/cool.h"
#include "lut/copper.h"
#include "lut/gray.h"
#include "lut/green.h"
#include "lut/hot.h"
#include "lut/jet.h"
#include "lut/pink.h"
#include "lut/rainbow.h"
#include "lut/red.h"
#include "lut/spring.h"
#include "lut/summer.h"
#include "lut/winter.h"

class ColorMapManager {
public:
    static QColor getColor(const QString &mapName, double val) {
        val = std::clamp(val, 0.0, 1.0);
        double rgb[3] = {0.0, 0.0, 0.0};

        if (mapName == "Autumn") autumn(val, rgb);
        else if (mapName == "Blue") blue(val, rgb);
        else if (mapName == "Bone") bone(val, rgb);
        else if (mapName == "Cool") cool(val, rgb);
        else if (mapName == "Copper") copper(val, rgb);
        else if (mapName == "Gray") gray(val, rgb);
        else if (mapName == "Green") green(val, rgb);
        else if (mapName == "Hot") hot(val, rgb);
        else if (mapName == "Pink") pink(val, rgb);
        else if (mapName == "Rainbow") rainbow(val, rgb);
        else if (mapName == "Red") red(val, rgb);
        else if (mapName == "Spring") spring(val, rgb);
        else if (mapName == "Summer") summer(val, rgb);
        else if (mapName == "Winter") winter(val, rgb);
        else jet(val, rgb); // Default Jet

        return QColor::fromRgbF(
            std::clamp(rgb[0], 0.0, 1.0),
            std::clamp(rgb[1], 0.0, 1.0),
            std::clamp(rgb[2], 0.0, 1.0)
        );
    }
};

#endif // COLORMAPMANAGER_H
