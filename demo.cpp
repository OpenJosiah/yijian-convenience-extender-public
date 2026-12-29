#include "WindowLayoutModel.hpp"
#include "SkillTooltipLayout.hpp"
#include "PortraitBuffPage.hpp"
#include <iostream>

int main()
{
    using namespace QuestExtender::WindowLayout;
    const Spec panel{{960, 640}, {640, 400}};
    const auto window = opening(panel, {1280, 720}, 24);
    const auto tip = ConvenienceExtender::SkillTooltipScroll::layout(720, 72, 300, 960);
    const auto page = ConvenienceExtender::PortraitBuffPaging::select_page(
        13, 13, 2, 4, [](int i) { return i % 2 == 0; });
    std::cout << "window " << window.size.width << " x " << window.size.height
              << "\ntooltip " << tip.body_height << ", scroll " << tip.max_scroll
              << "\npage " << page.index + 1 << '/' << page.pages() << ", indices";
    for (int i = 0; i < page.size; ++i) std::cout << ' ' << page.sources[i];
    std::cout << '\n';
}
