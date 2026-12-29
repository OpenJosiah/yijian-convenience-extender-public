#include "WindowLayoutModel.hpp"
#include "PortraitBuffPage.hpp"
#include <stdexcept>
#include <vector>

using namespace QuestExtender::WindowLayout;
using namespace ConvenienceExtender::PortraitBuffPaging;
void check(bool ok) { if (!ok) throw std::runtime_error("布局或页码不一致"); }

int main()
{
    const Spec panel{{960, 640}, {640, 400}};
    const auto large = opening(panel, {1920, 1080}, 24);
    check(large.size.width == 1200 && large.size.height == 800);
    const auto small = opening(panel, {1280, 720}, 24);
    check(small.size.width == 1008 && small.size.height == 672);
    const auto saved = opening(panel, {1280, 720}, 24, {900, 570});
    check(saved.size.width == 900 && saved.size.height == 570);
    check(saved.for_frame({}).height == 570);
    check(saved.for_frame({1200, 1100}).height == 672);
    check(scale_for({1800, 640}, panel.preferred) == 1.f);

    // 用直接过滤后切片的版本，核对一次遍历的分页结果。
    for (int total : {0, 1, 13, 40, 97})
      for (int capacity : {1, 4, kHudSlots})
        for (int request : {-2, 0, 1, 2, 100})
          for (int limit : {0, 7, 100}) {
              auto match = [](int i) { return i % 3 != 1; };
              std::vector<int> hits;
              for (int i = 0; i < total && int(hits.size()) < limit; ++i)
                  if (match(i)) hits.push_back(i);
              const auto result = select_page(total, limit, request, capacity, match);
              const int pages = (int(hits.size()) + capacity - 1) / capacity;
              const int page = std::min(std::max(0, pages - 1), std::max(0, request));
              check(result.visible == int(hits.size()) && result.pages() == pages);
              check(result.index == page);
              check(result.size == std::min(capacity, int(hits.size()) - page * capacity));
              for (int j = 0; j < result.size; ++j)
                  check(result.sources[j] == hits.at(page * capacity + j));
          }
    for (int invalid : {0, -1, kHudSlots + 1})
        check(select_page(3, 3, 0, invalid, [](int) { return true; }).pages() == 0);
}
