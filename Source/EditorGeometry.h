#pragma once
#include <algorithm>
namespace live {
struct EditorGeometry {
    static constexpr int base=660, minimum=495, maximum=1320;
    static int limit(int side) noexcept {return std::clamp(side,minimum,maximum);}
    // JUCE userArea is already in logical coordinates, including OS DPI scaling.
    static int fitToScreen(int side,int availableWidth,int availableHeight) noexcept {
        const int room=std::max(minimum,std::min(availableWidth,availableHeight)-64);
        return std::min(limit(side),room);
    }
};
}
