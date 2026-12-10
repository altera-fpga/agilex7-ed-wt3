/*******************************************************************************
Copyright (C) Altera Corporation
 
This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include <cstdint>
#include <memory>
#include "HapiVvpTpg.h"
#include "TpgUtils.h"

namespace SwApi {

class Tpg
{
public:

    static std::shared_ptr<Tpg> Create(Hapi::VvpTpgPtr spTpg,
                                        uint32_t initialOutputWidth, uint32_t initialOutputHeight);

    Tpg(Hapi::VvpTpgPtr spTpg,
                      uint32_t initialOutputWidth, uint32_t initialOutputHeight,
                      bool isProgressive = true);

    /// Enables/disables the core depending on the value of `enable`, returning
    /// whether the operation succeeded.
    bool SetEnable(bool enable);
    bool GetEnable();

    uint8_t GetBitsPerSample();

    uint8_t GetNumberOfPatternsAvailable();
    std::vector<intel_vvp_tpg_pattern> GetAvailablePatterns() const { return _patterns; }
    bool SetSelectedPattern(const intel_vvp_tpg_pattern& pattern);
    intel_vvp_tpg_pattern GetLastSelectedPattern();

    bool SetOutputResolution(uint32_t width, uint32_t height);
    std::pair<uint32_t, uint32_t> GetOutputResolution();

    bool SetColorsForUniformPattern(uint16_t color1, uint16_t color2, uint16_t color3);
    std::tuple<uint16_t, uint16_t, uint16_t> GetColorsForUniformPattern();

    bool SetZonePlateOrigin(uint16_t x_coord, uint16_t y_coord);
    std::pair<uint16_t, uint16_t> GetZonePlateOrigin(void);
    bool SetZonePlateFactors(uint16_t scaling_factor, uint16_t fine_tune_factor);
    std::pair<uint16_t, uint16_t> GetZonePlateFactors(void);
    
private:
    bool CommitWrites();

    Hapi::VvpTpgPtr _spTpg = nullptr;
    bool _isEnabled = false;
    intel_vvp_tpg_pattern _lastSelectedPattern{kIntelVvpTpgInvalidPattern, kIntelVvpTpgInvalidColor};
    uint32_t _outputWidth{0};
    uint32_t _outputHeight{0};

    std::map<eIntelVvpTpgPatternType, uint8_t> _availablePatterns;
    std::vector<intel_vvp_tpg_pattern> _patterns;

    /// Colors for the uniform pattern
    uint16_t _color1;
    uint16_t _color2;
    uint16_t _color3;
};

//} // namespace Tpg

} // namespace SwApi
