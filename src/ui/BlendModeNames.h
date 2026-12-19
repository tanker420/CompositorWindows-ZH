#pragma once
#include <QString>
#include <array>
#include <cstddef>

namespace compositor::ui {
// Display names for the 24 stored blend modes. The stored names stay English
// because `.comp` manifests write them; only the interface shows these.
inline constexpr std::array<const char*, 24> blendDisplayNames{
    "正常", "正片叠底", "滤色", "叠加", "变暗", "变亮", "差值", "颜色减淡",
    "颜色加深", "色相", "饱和度", "颜色", "明度", "线性加深", "线性减淡(添加)",
    "柔光", "强光", "亮光", "线性光", "点光", "实色混合", "排除", "减去", "划分"};

inline QString blendDisplayName(std::size_t index) {
    return index < blendDisplayNames.size() ? QString::fromUtf8(blendDisplayNames[index]) : QString();
}
}
