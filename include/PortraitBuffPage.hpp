#pragma once

#include <algorithm>
#include <array>
#include <cstdint>

namespace ConvenienceExtender::PortraitBuffPaging
{
    inline constexpr int kHudSlots = 40;

    struct Page
    {
        int capacity{}, index{}, visible{}, size{};
        std::array<int, kHudSlots> sources{};
        [[nodiscard]] int pages() const noexcept { return visible ? 1 + (visible - 1) / capacity : 0; }
    };

    // 输入顺序就是游戏展示顺序。保留目标页和最后一页，状态减少时一次遍历即可回退。
    template<class Visible>
    [[nodiscard]] Page select_page(int count, int limit, int requested, int capacity, Visible&& matches)
    {
        Page result;
        if (capacity <= 0 || capacity > kHudSlots) return result;
        result.capacity = capacity;
        std::array<int, kHudSlots> last{};
        requested = std::max(0, requested);
        for (int i = 0; i < count && result.visible < limit; ++i)
        {
            if (!matches(i)) continue;
            const int page = result.visible / capacity, cell = result.visible % capacity;
            last[cell] = i;
            if (page == requested) result.sources[cell] = i;
            ++result.visible;
        }
        if (!result.visible) return result;
        result.index = std::min(requested, result.pages() - 1);
        if (result.index != requested) result.sources = last;
        result.size = std::min(capacity, result.visible - result.index * capacity);
        return result;
    }
}
