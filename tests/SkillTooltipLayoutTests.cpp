#include "SkillTooltipLayout.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace ConvenienceExtender::SkillTooltipScroll;
void check(bool ok) { if (!ok) throw std::runtime_error("技能提示框自适应边界失败"); }
int main()
{
    // 模型接收换算后的可用高度；相同高度只验证一次。
    for (const double viewport : {1080.0, 900.0})
    {
        const auto result = layout(viewport, 60, 800, 2400);
        check(result.scrollable && result.max_scroll > 0);
        check(result.body_height + 60 + 24 <= viewport * 0.9 + 0.001);
        double scroll{};
        for (int i = 0; i < 100; ++i) scroll = scroll_offset(scroll, -120, result.max_scroll);
        check(scroll == result.max_scroll);
        for (int i = 0; i < 100; ++i) scroll = scroll_offset(scroll, 120, result.max_scroll);
        check(scroll == 0);
        const auto height = result.body_height + 60 + 24;
        for (const double origin : {-900.0, 0.0, 90.0, viewport - 20, viewport + 100})
        {
            const auto fitted = origin + fit_delta(origin, height, viewport);
            check(fitted >= 0 && fitted + height <= viewport + 0.001);
        }
        check(!layout(viewport, 60, 800, 200).scrollable);
    }
    // 宽正文与小数测量尺寸：滚动区域应保留正文宽度和完整滚动范围。
    const auto backpack = layout(1080, 90, 962, 983.4, 8);
    check(backpack.scrollable);
    check(backpack.body_width - 8 - 8 >= 962);
    check(backpack.body_height + 90 + 24 <= 972);
    check(std::abs(backpack.body_height + backpack.max_scroll - 983.4) < 0.001);
    // 原生样式的实际占位可以大于设定厚度，所有宽度仍须完整留给正文。
    for (const double bar : {4.0, 8.0, 12.0, 20.0})
        check(layout(1080, 90, 962, 983.4, bar).body_width - bar - 8 >= 962);
    // 同一个提示框换用较窄内容时，尺寸随本次测量收回，不能复用上一条说明宽度。
    const auto changed = layout(1080, 90, 800, 2000);
    check(changed.body_width < backpack.body_width);
    check(changed.body_width - 12 >= 800);
    check(layout(1080, 90, 962, 200).body_width == 962);
    check(!layout(0, 60, 800, 1000).scrollable);
    check(!layout(1080, 60, 0, 1000).scrollable);
    std::cout << "SkillTooltipLayout: viewport, resize, full scroll range, short descriptions, measured width passed\n";
}
