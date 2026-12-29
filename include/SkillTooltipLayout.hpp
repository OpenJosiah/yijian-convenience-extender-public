#pragma once
#include <algorithm>
#include <cmath>

namespace ConvenienceExtender::SkillTooltipScroll
{
    // 滚动条的目标厚度；最终布局采用原生样式的实际测量占位。
    inline constexpr double kScrollbarThickness = 4.0;
    inline constexpr double kBodyScrollbarGap = 8.0;
    struct Layout
    {
        double body_width{};
        double body_height{};
        double max_scroll{};
        bool scrollable{};
    };
    // 参数均为原生 UMG 布局单位，像素尺寸须先除以视口 DPI。
    // 标题保持原高，正文最多占整屏九成减去标题、底部操作提示。
    [[nodiscard]] inline auto layout(double screen_height, double header_height,
        double content_width, double content_height, double scrollbar_width = kScrollbarThickness,
        double hint_height = 24.0) noexcept -> Layout
    {
        if (!std::isfinite(screen_height) || !std::isfinite(header_height) ||
            !std::isfinite(content_width) || !std::isfinite(content_height) || screen_height <= 0 ||
            header_height < 0 || content_width <= 0 || content_height <= 0 ||
            !std::isfinite(scrollbar_width) || scrollbar_width < 0) return {};
        if (header_height + content_height <= screen_height * 0.9)
            return {content_width, content_height, 0, false};
        const auto height = std::max(1.0, screen_height * 0.9 - header_height - hint_height);
        return {content_width + kBodyScrollbarGap + scrollbar_width,
            height, std::max(0.0, content_height - height), true};
    }
    [[nodiscard]] inline auto scroll_offset(double offset, double delta, double maximum) noexcept -> double
    {
        return std::clamp(offset - delta / 120.0 * 96.0, 0.0, std::max(0.0, maximum));
    }
    [[nodiscard]] inline auto fit_delta(double origin, double size, double viewport) noexcept -> double
    {
        const auto margin = std::min(12.0, viewport * 0.02);
        return std::clamp(origin, margin, std::max(margin, viewport - size - margin)) - origin;
    }
}
