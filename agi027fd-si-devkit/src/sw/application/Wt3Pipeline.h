/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "WarpAdapter.h"
#include "HapiVvpTmo.h"
#include "HapiPio.h"
#include "ILut3d.h"
#include "AtUtils.h"
#include "CommonCommands.h"
#include "ISi5391.h"
#include "IHdmi21Tx.h"
#include "IHdmi21Rx.h"
#include "IHdmiRedriver.h"
#include "Tpg.h"
#include "ICrs.h"
#include "ICsc.h"
#include "IMixer.h"
#include "ProtocolConverter.h"


namespace SwApi {
    class ITpg;
    class IHdmi21Tx;
    class IHdmi21Rx;
    class IHdmi21TxPhy;
    class ISi5391;
    class IHdmiRedriver;
    class ICrs;
    class ICsc;
    class IMixer;
}

class WarpDemo;

enum class HdmiOutputSetting
{
    HD,
    UHD30,
    UHD,
    UHD120,
    UHD8K30,
    UHD8K,
    FOLLOW_HDMI_INPUT
};

enum class WarpOutputSetting
{
    W1024x576,          // PAL
    W1280x720,          // HD
    W1440x900,          // WSXGA
    W1440x904,          // Single bounce supported height WSXGA
    W1920x1080,         // FullHD
    W2048x1080,         // 2K
    W1600x1200,         // UXGA
    W1920x1200,         // WUXGA
    W2560x1600,         // WQXGA
    W3440x1440,         // UWQHD
    W3836x2156,         // Test resolution
    W3840x2160,         // UHD
    W4096x2160,         // True UHD
    W7680x4320,         // UHD8K
    FOLLOW_HDMI_OUTPUT,
    FOLLOW_HDMI_INPUT,
};


class PipelineTrigger
{
public:
    enum class Trigger
    {
        None,
        InputChange,            // m_imageConfig updated
        HdmiOutputHotPlug,      // m_resolutionSupport updated
        UiOutputResolution,     // m_hdmiOutputSetting updated
        UiWarpEnable,           // m_warpEnabled updated
        UiEasyWarpMode,         // m_easyWarpRotation updated
        UiWarpOutputResolution  // m_warpOutputSetting updated
    };
    
    PipelineTrigger();

    void AddInputTrigger(const ImageConfig& imageConfig);
    void AddOutputSupportTrigger(const ResolutionSupport& resolutionSupport);
    void ResetOutputSupportTrigger();
    void AddOutputSizeTrigger(const HdmiOutputSetting& hdmiOutputSetting);
    void ResetOutputSizeTrigger();
    void AddWarpOutputSizeTrigger(const WarpOutputSetting& hdmiOutputSetting);
    void AddWarpEnableTrigger(bool state);
    void AddEasyWarpTrigger(SwApi::WarpAdapter::EasyWarpRotation easyWarpRotation);
    bool Check(Trigger trigger);
    void Dump();

    ImageConfig m_imageConfig = {};
    ResolutionSupport m_resolutionSupport = {};
    HdmiOutputSetting m_hdmiOutput = HdmiOutputSetting::FOLLOW_HDMI_INPUT;
    WarpOutputSetting m_warpOutput = WarpOutputSetting::FOLLOW_HDMI_OUTPUT;
    bool m_enableWarp = true;
    SwApi::WarpAdapter::EasyWarpRotation m_rotation = SwApi::WarpAdapter::EasyWarpRotation::None;
    std::set<Trigger> m_triggers;
};

class PipelineState
{
public:
    PipelineState();
    std::shared_ptr<PipelineState> Clone();

    ImageConfig m_actualInput = {};
    ImageConfig m_warpInput = {};
    // Warp output as guided by the system video input/output
    ImageConfig m_warpOutput = {};
    // Current warp core output which could differ from the one above
    // in certain scenarios e.g. bypass or easy warp rotation
    // For example in warp bypass with HD in and 4K out
    // warp output resolution is set to HD (same as input)
    ImageConfig m_warpCurrentOutput = {};
    ImageConfig m_mixerOutput = {};
    ImageConfig m_hdmiOutput = {};
    ImageConfig m_lastInput = {};

    bool m_warpEnabled = false;
    ResolutionSupport m_outputSupport = {};
    HdmiOutputSetting m_hdmiOutputSetting = HdmiOutputSetting::FOLLOW_HDMI_INPUT;
    WarpOutputSetting m_warpOutputSetting = WarpOutputSetting::FOLLOW_HDMI_OUTPUT;
    uint32_t m_hdmiOutputFrameRate = 30;
    SwApi::WarpAdapter::EasyWarpRotation m_easyWarpRotation = SwApi::WarpAdapter::EasyWarpRotation::None;
    uint32_t m_outputFullHeight = 0;
};

class Wt3Pipeline
{
public:
    enum class MixerInput : uint8_t
    {
        Warp = 1,
        Icon = 2
    };

    Wt3Pipeline(WarpDemo* pWarpDemo, std::shared_ptr<Hapi::IHapi> spHapi);
    virtual ~Wt3Pipeline();

    bool Start();
    void Stop();

    // UI triggers
    void ChangeHdmiOutput(HdmiOutputSetting hdmiOutputSetting);
    void WarpEnabled(bool state);
    void ChangeWarpOutput(WarpOutputSetting warpOutputSetting);

    void EnableMixerInput(MixerInput mixerInput, bool enable);
    void SetMixerInputOpacity(MixerInput mixerInput, float opacity);
    
    std::shared_ptr<SwApi::WarpAdapter> GetWarpAdapter() { return m_spWarpAdapter; }
    std::shared_ptr<SwApi::ILut3d> GetLut3d() { return m_spLut3d; }
    Hapi::VvpTmoPtr GetTmo() { return m_spHapiVvpTmo; }
    std::shared_ptr<SwApi::IMixer> GetMixer() { return m_spMixer; }
    std::shared_ptr<SwApi::ICrs> GetCrsOut() { return m_spCrsOut; }

    void StartShutdown();
    void SetEasyWarpRotation(SwApi::WarpAdapter::EasyWarpRotation rotation);
    void SwitchFirmware();
    bool IsWarpEnabled();
    static std::string ReadSinkName(const ResolutionSupport& hdmiSupport);
    static bool ResolutionSupportChanged(const ResolutionSupport& first, 
                                         const ResolutionSupport& second);

    void HdmiOutputDebug();

    bool IsFirmwareSwitchAvailable() const;
    
private:
    bool Init3DLut();
    bool InitMixer(uint32_t width, uint32_t height);
    bool InitCscIn(uint32_t width, uint32_t height);
    bool InitCscOut(uint32_t width, uint32_t height);
    bool InitCrsOut(uint32_t width, uint32_t height);
    bool InitTpg(uint32_t width, uint32_t height);
    bool InitProtocolConverterLtoF(uint32_t width, uint32_t height);
    bool InitSi5391b();
    bool InitHdmiRedriver();
    bool InitHdmi21Tx();
    bool InitHdmi21Rx();

    void WatchInput();
    bool WatchOutput();

    void ConfigureMixer(const ImageConfig& imageConfig);
    void ConfigureCscOut(const ImageConfig& imageConfig);
    void ConfigureCrsOut(const ImageConfig& imageConfig);
    void ConfigureTpg(const ImageConfig& imageConfig);

    void SetHdmiOutputFormat(const ImageConfig& image_config);
    
    std::shared_ptr<PipelineTrigger> GetNextTrigger();

    void ReprogramPipeAction(std::shared_ptr<PipelineTrigger> spNewInputState);
    void ProgramInput(const ImageConfig& inputImageConfig);
    ImageConfig NegotiateOutputFormat(const ImageConfig& requestedOutputImageConfig, const ResolutionSupport& outputSupport);
    void SetMixerLayerOffset(MixerInput mixerInput, uint32_t x, uint32_t y);

    void ShowMessage(const std::string& message, std::shared_ptr<PipelineTrigger> spNewInputState = nullptr);
    void ClearMessage(const std::string& message);
    bool DetectResolutionChange(const ImageConfig& first, const ImageConfig& second);
    void UpdateOutputSupport(ResolutionSupport outputSupport);
    std::pair<uint32_t, uint32_t> GetWarpOutputDimensions(const WarpOutputSetting& setting);

    void EnableMixerInputPrivate(const uint32_t mixerInputIdx, const bool enable);

    // Create required output video format using UI setting and available video input
    ImageConfig GetOutputVideoFormat(const HdmiOutputSetting& uiOutputSetting, const ImageConfig& inputVideoFormat);

    static constexpr uint32_t HDMI21_LINK_TRAINING_INTERVAL = 50;

    // The measured input frame rate (x100) jitters, e.g. 5999/6000 for a 60 Hz source.
    // Differences up to this are not treated as an input change.
    static constexpr uint32_t INPUT_FRAME_RATE_TOLERANCE = 5;

    int32_t m_fadeInOpacity = 0;
    bool m_firstFadeIn = true;
    bool m_easyWarp = false;

    bool m_cviIsStable = false;
    bool m_waitingForHotPlug = true;
    std::string m_errorMessage;
    std::shared_ptr<AtUtils::MessageQueue> m_watchHdmiOutputQueue;

    // Pipeline state
    std::shared_ptr<PipelineTrigger> m_spNextTrigger;
    std::shared_ptr<PipelineState> m_spState;

    WarpDemo* m_pWarpDemo;
    std::shared_ptr<Hapi::IHapi>            m_spHapi;
    std::shared_ptr<SwApi::ILut3d>          m_spLut3d;
    std::shared_ptr<SwApi::WarpAdapter>     m_spWarpAdapter;
    std::shared_ptr<SwApi::Tpg>             m_spTpg;
    std::shared_ptr<SwApi::ICrs>            m_spCrsOut;
    std::shared_ptr<SwApi::ICsc>            m_spCscIn;
    std::shared_ptr<SwApi::ICsc>            m_spCscOut;
    std::shared_ptr<SwApi::IMixer>          m_spMixer;
    std::shared_ptr<SwApi::ISi5391>         m_spSi5391;
    std::shared_ptr<SwApi::IHdmiRedriver>   m_spHdmiRedriver;
    
    std::shared_ptr<SwApi::IHdmi21Tx>       m_spHdmi21Tx;
    std::shared_ptr<SwApi::IHdmi21Rx>       m_spHdmi21Rx;
    std::shared_ptr<SwApi::IHdmi21TxPhy>    m_spHdmi21TxPhy;
    std::shared_ptr<SwApi::IHdmi21RxPhy>    m_spHdmi21RxPhy;
    std::shared_ptr<SwApi::ProtocolConverter>  m_spProtocolConverterLtoF;
    
    Hapi::Hdmi21TxPtr               m_spHapiHdmi21Tx;
    Hapi::Hdmi21TxPhyPtr            m_spHapiHdmi21TxPhy;
    Hapi::Hdmi21I2cPtr              m_spHapiI2cSi5391b;
    Hapi::Hdmi21I2cPtr              m_spHapiI2cHdmiRedriver;

    Hapi::Hdmi21RxPtr               m_spHapiHdmi21Rx;
    Hapi::Hdmi21RxPhyPtr            m_spHapiHdmi21RxPhy;
    Hapi::VvpMixerPtr               m_spHapiVvpMixer;
    Hapi::VvpCscPtr                 m_spHapiVvpCscOut;
    Hapi::VvpCscPtr                 m_spHapiVvpCscIn;
    Hapi::VvpCrsPtr                 m_spHapiVvpCrsOut;
    Hapi::Vvp3dLutPtr               m_spHapiVvp3dLut;
    Hapi::VvpTpgPtr                 m_spHapiVvpTpg;
    Hapi::VvpWarpPtr                m_spHapiVvpWarp;
    Hapi::VvpTmoPtr                 m_spHapiVvpTmo;    
    Hapi::VvpProtocolConverterPtr	m_spHapiVvpProtocolConverterLtoF;

    Hapi::PioPtr                    m_refClkPio;
    Hapi::PioPtr                    m_hdmiTx5VPio;

    static constexpr std::size_t NUM_MIXER_INPUTS = 3;
    bool m_mixerEnableState[NUM_MIXER_INPUTS];
};

