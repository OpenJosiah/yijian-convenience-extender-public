#pragma once

// WindowLayoutModel.hpp —— F1/F2/L 窗口的可见边界与响应式剩余空间

#include <algorithm>
#include <cmath>

namespace QuestExtender::WindowLayout {
struct Size {
  float width{};
  float height{};
};

struct Spec {
  Size preferred;
  Size minimum;
};

struct Constraints {
  Size minimum;
  Size maximum;
};

struct ScaleRange {
  float minimum{1.00f};
  float maximum{2.00f};
};

[[nodiscard]] inline auto constrain(Size current,
                                    Constraints constraints) noexcept -> Size {
  return {
      std::clamp(current.width, constraints.minimum.width,
                 constraints.maximum.width),
      std::clamp(current.height, constraints.minimum.height,
                 constraints.maximum.height),
  };
}

[[nodiscard]] inline auto fit_to_display(Size requested_minimum, Size display,
                                         float margin) noexcept -> Constraints {
  if (!std::isfinite(display.width) || !std::isfinite(display.height) ||
      display.width <= 0.0f || display.height <= 0.0f) {
    display = {
        std::max(1.0f, requested_minimum.width),
        std::max(1.0f, requested_minimum.height),
    };
  }
  if (!std::isfinite(requested_minimum.width) ||
      requested_minimum.width <= 0.0f) {
    requested_minimum.width = 1.0f;
  }
  if (!std::isfinite(requested_minimum.height) ||
      requested_minimum.height <= 0.0f) {
    requested_minimum.height = 1.0f;
  }

  const float safe_margin =
      std::max(0.0f, std::isfinite(margin) ? margin : 0.0f);
  const Size maximum{
      std::max(1.0f, display.width - safe_margin * 2.0f),
      std::max(1.0f, display.height - safe_margin * 2.0f),
  };
  return {
      .minimum =
          {
              std::min(requested_minimum.width, maximum.width),
              std::min(requested_minimum.height, maximum.height),
          },
      .maximum = maximum,
  };
}

// 初次显示放大窗口和内容，不改变原始排版基准。手动拖动仍可独立改变宽和高。
inline constexpr float kOpeningScale = 1.25f;

struct Opening {
  Size size;
  Constraints bounds;

  // 首帧使用将要提交给 ImGui 的尺寸，之后使用玩家上帧实际调出的尺寸。
  [[nodiscard]] auto for_frame(Size previous) const noexcept -> Size {
    return previous.width > 0.f && previous.height > 0.f
               ? constrain(previous, bounds) : size;
  }
};

[[nodiscard]] inline auto opening(Spec spec, Size display, float margin,
                                  Size saved = {}) noexcept -> Opening {
  auto bounds = fit_to_display(spec.minimum, display, margin);
  const auto ref = spec.preferred;
  // 旧文件有明确尺寸时原样沿用，即使刚好等于旧版默认值。
  const bool manual = saved.width > 0.f && saved.height > 0.f &&
      (saved.width != ref.width * kOpeningScale ||
       saved.height != ref.height * kOpeningScale);
  Size size{};
  if (manual) {
    size = constrain(saved, bounds);
  } else {
    const auto ratio = std::min({kOpeningScale, bounds.maximum.width / ref.width,
                                 bounds.maximum.height / ref.height});
    size = {ref.width * ratio, ref.height * ratio};
  }
  // 与 ImGui 的整像素窗口一致，避免一次普通松键被误判成手动缩放。
  size.width = std::max(1.f, std::floor(size.width + .0001f));
  size.height = std::max(1.f, std::floor(size.height + .0001f));
  bounds.minimum.width = std::min(bounds.minimum.width, size.width);
  bounds.minimum.height = std::min(bounds.minimum.height, size.height);
  return {size, bounds};
}

[[nodiscard]] inline auto flexible_extent(float available, float reserved,
                                          float minimum) noexcept -> float {
  const float safe_available =
      std::isfinite(available) ? std::max(0.0f, available) : 0.0f;
  const float safe_reserved =
      std::isfinite(reserved) ? std::max(0.0f, reserved) : 0.0f;
  const float safe_minimum =
      std::isfinite(minimum) ? std::max(1.0f, minimum) : 1.0f;
  return std::max(safe_minimum, safe_available - safe_reserved);
}

[[nodiscard]] inline auto scale_for(Size current, Size reference,
                                    ScaleRange range = {}) noexcept -> float {
  const float safe_minimum =
      std::isfinite(range.minimum) ? std::max(1.00f, range.minimum) : 1.00f;
  const float safe_maximum = std::isfinite(range.maximum)
                                 ? std::max(safe_minimum, range.maximum)
                                 : std::max(safe_minimum, 2.00f);
  if (!std::isfinite(current.width) || !std::isfinite(current.height) ||
      !std::isfinite(reference.width) || !std::isfinite(reference.height) ||
      current.width <= 0.0f || current.height <= 0.0f ||
      reference.width <= 0.0f || reference.height <= 0.0f) {
    return std::clamp(1.0f, safe_minimum, safe_maximum);
  }

  // 推荐尺寸以内保持一倍自然密度；窗口宽高都超过推荐尺寸后，使用较短边
  // 的真实比例连续放大整套界面。单轴多出的空间继续交给列表和正文区域，
  // 不会把非等比拖动强行改造成另一种纵横比，也不吸附到固定缩放档位。
  return std::clamp(std::min(current.width / reference.width,
                             current.height / reference.height),
                    safe_minimum, safe_maximum);
}

[[nodiscard]] inline auto scale_value(float logical_value,
                                      float scale) noexcept -> float {
  const float safe_value =
      std::isfinite(logical_value) ? logical_value : 0.0f;
  const float safe_scale =
      std::isfinite(scale) && scale > 0.0f ? scale : 1.0f;
  return safe_value * safe_scale;
}
} // namespace QuestExtender::WindowLayout
