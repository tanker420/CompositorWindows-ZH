#pragma once
#include <QString>
#include <QStringList>

namespace compositor::ui {
// Chinese display names for the adjustment kinds stored in adjustmentJson and
// in the adjustment menu. The stored `kind` values stay English.
inline QString adjustmentDisplayName(const QString& kind) {
    static const struct { const char* kind; const char* name; } names[] = {
        {"Hue/Saturation", "色相/饱和度"}, {"Levels", "色阶"}, {"Curves", "曲线"},
        {"Exposure", "曝光度"}, {"Gradient Map", "渐变映射"}, {"Grain", "颗粒"},
        {"Invert", "反相"}, {"Black & White", "黑白"}, {"Color Balance", "色彩平衡"},
        {"Gaussian Blur", "高斯模糊"}, {"Motion Blur", "动感模糊"}, {"Add Noise", "添加杂色"},
        {"Progressive Blur", "渐进模糊"}, {"Bloom / Glow", "泛光/辉光"}, {"RGB Split", "RGB 分离"},
        {"Vignette", "暗角"}, {"Tonal Contrast", "色调对比度"}, {"Lens Effects", "镜头效果"},
        {"Sharpen", "锐化"}, {"Reduce Noise", "减少杂色"}};
    for (const auto& entry : names)
        if (kind == QLatin1String(entry.kind)) return QString::fromUtf8(entry.name);
    return kind;
}
}
