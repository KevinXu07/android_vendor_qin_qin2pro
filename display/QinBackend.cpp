/*
 * Copyright (C) 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */
#include <algorithm>

#include "backend/GenericBackend.h"
#include "compositor/GenericCompositionPlanner.h"
#include "compositor/ICompositorDisplay.h"
#include "hwc/HwcLayer.h"

namespace android::drm_hwcomposer {
namespace {

// The generic planner, except that the GPU gets windows that fade in or out.
// DPU r2p0 shows them in wrong colors: they have premultiplied colors and an
// alpha value for the whole window.
class QinCompositionPlanner : public GenericCompositionPlanner {
 public:
  ValidatedComposition ValidateDisplay(
      const ICompositorDisplay* display) override {
    auto result = GenericCompositionPlanner::ValidateDisplay(display);
    auto& types = result.composition_types;
    const auto layers = display->GetOrderLayersByZPos();

    size_t first = layers.size();
    size_t last = 0;
    bool fading = false;
    for (size_t z = 0; z < layers.size(); ++z) {
      const bool client = types[layers[z]] == CompositionType::kClient;
      const bool fades = !client && IsFading(layers[z]->GetLayerData());
      fading |= fades;
      if (client || fades) {
        first = std::min(first, z);
        last = z;
      }
    }
    if (!fading)
      return result;

    // The GPU makes one picture, so everything in between has to go with it.
    for (size_t z = first; z <= last; ++z)
      types[layers[z]] = CompositionType::kClient;
    result.composition_plan.reset();
    if (last - first + 1 < layers.size() && !display->TestComposition(result))
      return GetFlattenedComposition(layers, FlattenReason::kValidateFailed);
    return result;
  }

 private:
  static bool IsFading(const LayerData& data) {
    return data.pi.alpha != kAlphaOpaque && data.bi &&
           data.bi->blend_mode == BufferBlendMode::kPreMult;
  }
};

// Chosen by the name of the DRM driver.
class QinBackend : public GenericBackend {
 public:
  std::unique_ptr<CompositionPlanner> CreateCompositionPlanner() override {
    return std::make_unique<QinCompositionPlanner>();
  }

 private:
  QinBackend() : GenericBackend("sprd") {
  }

  static QinBackend instance;
};

// NOLINTNEXTLINE(cert-err58-cpp)
QinBackend QinBackend::instance;

}  // namespace
}  // namespace android::drm_hwcomposer
