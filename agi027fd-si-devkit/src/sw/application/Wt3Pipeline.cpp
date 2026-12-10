/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Wt3Pipeline.h"
#include <chrono>
#include <iostream>
#include <cmath>
#include <map>
#include <utility>
#include <string>
#include <vector>
#include <filesystem>

#include "CommonApplicationBase.h"
#include "HapiVvpWarp.h"
#include "IHdmi21Tx.h"
#include "IHdmi21Rx.h"
#include "ISi5391.h"
#include "ICrs.h"
#include "Logging.h"

#include "hdmi21_utils.h"
#include "WarpDemo.h"

// For printing scds debug registers
#include "Hdmi21TxImplementation.h"

using namespace SwApi; 


static const std::string easyWarpSourceError = "To demonstrate easy-warp, the input "
                                               "source must fit within your monitors "
                                               "maximum supported size";
static const std::string easyWarpRotationError = "To demonstrate easy-warp 90 or 270 degree rotation, "
                                                 "the width of your input source must fit "
                                                 "within your monitors maximum supported height";
                                               
static const std::string warpOffResolutionWarning = "Input resolution must be supported by your "
                                                    "monitor when warp is turned off";

namespace
{
    using namespace std::chrono_literals;

    //-- Shorthand for UHD8K/UHD/HD resolutions
    static constexpr ImageConfig UHD8K_DIM   = {7680, 4320, 6000, {TColourSpace::Y420, TColourDepth::BPC8, 0, 1}};
    static constexpr ImageConfig UHD_DIM     = {3840, 2160, 6000, {TColourSpace::RGB, TColourDepth::BPC8, 0, 1}};
    static constexpr ImageConfig HD_DIM      = {1920, 1080, 6000, {TColourSpace::RGB, TColourDepth::BPC8, 0, 1}};

    //--max resolution we will support
    static constexpr ImageConfig MAX_DIM = UHD8K_DIM;

    //-- Size of the Icon being used.
    static constexpr uint32_t   ICON_SIZE   = 144;
    static constexpr uint32_t   ICON_OFFSET = 28;

    static const std::filesystem::path RBF_DIR = "/mnt/boot";
    static const std::filesystem::path WARP_FULL_RBF = RBF_DIR / "wt3-full-agilex.core.rbf";
    static const std::filesystem::path WARP_EASY_RBF = RBF_DIR / "wt3-easy-agilex.core.rbf";

}  // namespace

Wt3Pipeline::Wt3Pipeline(WarpDemo* pWarpDemo, std::shared_ptr<Hapi::IHapi> spHapi)
:   m_pWarpDemo(pWarpDemo)
,	m_spHapi(spHapi)
{
    if(!m_pWarpDemo)
        throw std::runtime_error("Unable to create pipeline: App pointer is null!");

    constexpr uint32_t width = UHD_DIM.Width();
    constexpr uint32_t height = UHD_DIM.Height();

    m_spState = std::make_shared<PipelineState>();

    std::vector<std::string> failedBlocks;
    auto checkInit = [&failedBlocks](bool ok, const std::string& name) {
        if (!ok) {
            ERR << name << " - Failed to initialise.\n";
            failedBlocks.push_back(name);
        }
    };

    // Prepare FPGA and HW access objects
    m_spHapiVvpWarp = m_spHapi->Create<Hapi::VvpWarp>();
    checkInit(m_spHapiVvpWarp != nullptr, "Warp");

    m_spWarpAdapter = SwApi::WarpAdapter::Create(m_spHapiVvpWarp, m_pWarpDemo->_we_num);
    checkInit(m_spWarpAdapter != nullptr, "Warp Adapter");

    m_spHapiVvpTmo  = m_spHapi->Create<Hapi::VvpTmo>();
    checkInit(m_spHapiVvpTmo != nullptr, "TMO");

    checkInit(Init3DLut(), "3D Lut");
    checkInit(InitProtocolConverterLtoF(width, height), "Protocol Converter L to F");
    checkInit(InitSi5391b(), "InitSi5391b");

    static constexpr uint32_t REFCLK_PIO_ID = 1u;
    m_refClkPio = m_spHapi->CreateByUniqueID<Hapi::Pio>(REFCLK_PIO_ID);
    checkInit(m_refClkPio != nullptr, "Reference Clock PIO");

    // Enabling HDMI reference clock
    if(m_refClkPio)
        intel_pio_write(m_refClkPio->GetInstance(), 0x1);

    static constexpr uint32_t HDMI_TX_5V_PIO_ID = 0u;
    m_hdmiTx5VPio = m_spHapi->CreateByUniqueID<Hapi::Pio>(HDMI_TX_5V_PIO_ID);
    checkInit(m_hdmiTx5VPio != nullptr, "HDMI Tx 5V PIO");

    checkInit(InitHdmiRedriver(), "InitHdmiRedriver");
    checkInit(InitHdmi21Tx(), "HDMI 2.1 Tx");
    checkInit(InitHdmi21Rx(), "HDMI 2.1 Rx");
    checkInit(InitMixer(width, height), "Mixer");
    checkInit(InitCrsOut(width, height), "CRS Out");
    checkInit(InitCscIn(width, height), "CSC In");
    checkInit(InitCscOut(width, height), "CSC Out");
    checkInit(InitTpg(width, height), "TPG");

    if (failedBlocks.empty()) {
        INFO << "All pipeline blocks initialised.\n";
    } else {
        auto& msg = ERR << failedBlocks.size() << " pipeline block(s) failed to initialise:";
        for (const auto& name : failedBlocks)
            msg << " " << name << ";";
        msg << " the output may be black or wrong. Check the FPGA image and driver versions.\n";
    }

    if (m_spWarpAdapter)
    {
        m_spWarpAdapter->SetBypass(true, width, height);
        m_spState->m_warpEnabled = false;

        m_easyWarp = m_spWarpAdapter->IsEasyWarp();
        if (m_easyWarp)
        {
            auto spTrigger = GetNextTrigger();
            spTrigger->AddOutputSizeTrigger(HdmiOutputSetting::UHD);
            ReprogramPipeAction(spTrigger);
        }
    }

    for(std::size_t i = 0; i <  NUM_MIXER_INPUTS; ++i)
        m_mixerEnableState[i] = true;
}

Wt3Pipeline::~Wt3Pipeline()
{
}

bool Wt3Pipeline::Init3DLut() 
{
    m_spHapiVvp3dLut = m_spHapi->Create<Hapi::Vvp3dLut>();
    if (not m_spHapiVvp3dLut) {
        return false;
    }

    m_spLut3d = SwApi::ILut3d::Create(m_spHapiVvp3dLut);
    if (not m_spLut3d) {
        return false;
    }

    m_spLut3d->SetEnable(false);

    return true;
}

bool Wt3Pipeline::InitTpg(uint32_t width, uint32_t height) 
{
    auto tpgUID = 0; 

    m_spHapiVvpTpg = m_spHapi->CreateByUniqueID<Hapi::VvpTpg>(tpgUID);

    if (not m_spHapiVvpTpg) {
        return false;
    }


    m_spTpg = Tpg::Create(m_spHapiVvpTpg, width, height);
    if (not m_spTpg) {
        return false;
    }

    m_spTpg->SetColorsForUniformPattern(255,0, 0); // Blue, Green, Red

    return true;
}

bool Wt3Pipeline::InitMixer(uint32_t width, uint32_t height)
{
    auto mixerUID = 0; 

    m_spHapiVvpMixer = m_spHapi->CreateByUniqueID<Hapi::VvpMixer>(mixerUID);
    if (not m_spHapiVvpMixer)
    {  
        return false;
    }

    m_spMixer = IMixer::Create(m_spHapiVvpMixer);
    if ( not m_spMixer)
    {
        return false;
    }
    
    m_spMixer->SetOutputWidth(width);
    m_spMixer->SetOutputHeight(height);
    
    // Warp layer initially disabled until the warp core gets
    // valid video input and output
    m_spMixer->SetLayerOffsetPosition(1, 0, 0);
    m_spMixer->SetLayerEnableState(1, SwApi::MixerLayerState::MixerLayerDisabled);
    m_spMixer->SetLayerBlendMode(1, SwApi::MixerBlendMode::MixerBlendModeStaticAlpha);
    m_spMixer->SetLayerStaticAlphaViaUnorm(1, 1023u);
    
    // Logo is visible, 75% opacity
    m_spMixer->SetLayerOffsetPosition(2, 0, 0);
    m_spMixer->SetLayerEnableState(2, SwApi::MixerLayerState::MixerLayerDisabled);
    m_spMixer->SetLayerBlendMode(2, SwApi::MixerBlendMode::MixerBlendModeStaticAlpha);
    m_spMixer->SetLayerStaticAlphaViaUnorm(2, 767u);

    ::intel_vvp_core_set_img_info_subsampling(m_spHapiVvpMixer->GetInstance(), 0x3);
    
    return true;
}

bool Wt3Pipeline::InitCrsOut(uint32_t width, uint32_t height) 
{
    uint32_t crsID = 0x0;

    m_spHapiVvpCrsOut = m_spHapi->CreateByUniqueID<Hapi::VvpCrs>(crsID);
    if (not m_spHapiVvpCrsOut) {
        return false;
    }

    m_spCrsOut = ICrs::Create(m_spHapiVvpCrsOut, width, height);
    if (not m_spCrsOut) {
        return false;
    }

    m_spCrsOut->SetOutputSubsampling(kIntelVvpCrsSubsampling444);

    return true;
}

bool Wt3Pipeline::InitCscIn(uint32_t width, uint32_t height) 
{
    uint32_t cscID = 0x0;

    m_spHapiVvpCscIn = m_spHapi->CreateByUniqueID<Hapi::VvpCsc>(cscID);
    if (not m_spHapiVvpCscIn) {
        return false;
    }

    m_spCscIn = ICsc::Create(m_spHapiVvpCscIn, width, height);
    if (not m_spCscIn) {
        return false;
    }

    m_spCscIn->ApplyConversion(kIntelVvpCscPassthrough); // Passthrough

    return true;
}

bool Wt3Pipeline::InitCscOut(uint32_t width, uint32_t height) 
{
    uint32_t cscID = 0x1;

    m_spHapiVvpCscOut = m_spHapi->CreateByUniqueID<Hapi::VvpCsc>(cscID);
    if (!m_spHapiVvpCscOut) {
        return false;
    }

    m_spCscOut = ICsc::Create(m_spHapiVvpCscOut, width, height);
    if (not m_spCscOut) {
        return false;
    }

    m_spCscOut->ApplyConversion(kIntelVvpCscPassthrough); // Passthrough

    return true;
}

bool Wt3Pipeline::InitHdmi21Rx() 
{
    uint32_t hdmi21RxPhyID = 0x0;
    uint32_t hdmi21RxID = 0x0;

    m_spHapiHdmi21RxPhy = m_spHapi->CreateByUniqueID<Hapi::Hdmi21RxPhy>(hdmi21RxPhyID);
    if (!m_spHapiHdmi21RxPhy) 
    {
        ERR << "Failed to find Hdmi Rx Phy.\n";
    }

    m_spHapiHdmi21Rx = m_spHapi->CreateByUniqueID<Hapi::Hdmi21Rx>(hdmi21RxID, m_spHapiHdmi21RxPhy);
    if (!m_spHapiHdmi21Rx) 
    {
        ERR << "Failed to find Hdmi Rx.\n";
    }

    m_spHdmi21Rx = IHdmi21Rx::Create(m_spHapiHdmi21Rx, m_spHapiHdmi21RxPhy );  
    if (!m_spHdmi21Rx) {
        ERR << "Failed to initialise Hdmi Rx.\n";
    }

    return true;
}

bool Wt3Pipeline::InitSi5391b() 
{
    static constexpr uint32_t i2cMaster1ID = 0x0u;

    m_spHapiI2cSi5391b = m_spHapi->CreateByUniqueID<Hapi::Hdmi21I2c>(i2cMaster1ID, 100000000);
    if (!m_spHapiI2cSi5391b) 
    {
        ERR << "Failed to find i2c Master.\n";
    }

    m_spSi5391 = ISi5391::Create(m_spHapiI2cSi5391b);  
    if (!m_spSi5391) {
        ERR << "Failed to initialise Si5391.\n";
    }

    return true;
}  

bool Wt3Pipeline::InitHdmiRedriver() 
{
    static constexpr uint32_t i2cMaster1ID = 0x1u;

    m_spHapiI2cHdmiRedriver = m_spHapi->CreateByUniqueID<Hapi::Hdmi21I2c>(i2cMaster1ID, 100000000);
    if (!m_spHapiI2cHdmiRedriver) 
    {
        ERR << "Failed to find i2c Master.\n";
    }

    m_spHdmiRedriver = IHdmiRedriver::Create(m_spHapiI2cHdmiRedriver);  
    if (!m_spHdmiRedriver) {
        ERR << "Failed to initialise Hdmi Redriver.\n";
    }

    return true;
}


bool Wt3Pipeline::InitProtocolConverterLtoF(uint32_t width, uint32_t height)
{
    uint32_t protocolConverterID = 0x0;

    m_spHapiVvpProtocolConverterLtoF = m_spHapi->CreateByUniqueID<Hapi::VvpProtocolConverter>(protocolConverterID);
    if (!m_spHapiVvpProtocolConverterLtoF) 
    {
        ERR << "Failed to find Protocol Converter L to F.\n";
    }

    // Enable and start the core here
    m_spProtocolConverterLtoF = std::make_shared<SwApi::ProtocolConverter>(m_spHapiVvpProtocolConverterLtoF);
    
    if (!m_spProtocolConverterLtoF) {
        ERR << "Failed to initialise Protocol Converter L to F.\n";
    }

    m_spProtocolConverterLtoF->Start();

    return true;
}


bool Wt3Pipeline::InitHdmi21Tx() 
{
    bool ret = false;

    uint32_t hdmi21TxPhyID = 0x0;
    uint32_t hdmi21TxID = 0x0;

    m_spHapiHdmi21TxPhy = m_spHapi->CreateByUniqueID<Hapi::Hdmi21TxPhy>(hdmi21TxPhyID);
    if (!m_spHapiHdmi21TxPhy) 
    {
        ERR << "Failed to find Hdmi Tx Phy.\n";
    }

    m_spHapiHdmi21Tx = m_spHapi->CreateByUniqueID<Hapi::Hdmi21Tx>(hdmi21TxID, m_spHapiHdmi21TxPhy);
    if (!m_spHapiHdmi21Tx) 
    {
        ERR << "Failed to find Hdmi Tx.\n";
    }

    m_spHdmi21Tx = IHdmi21Tx::Create(m_spHapiHdmi21Tx, m_spHapiHdmi21TxPhy );

    if(m_spHdmi21Tx)
    {
        m_spHdmi21Tx->SetOutFreqCallback([this](long freq, unsigned char divider5, unsigned char divider6)->void
        {
            m_spSi5391->OutFreqCallback(freq, divider5, divider6);
        });

        m_spHdmi21Tx->EnableTx(false);

        ret = true;
    }
    else
        ERR << "Failed to initialise Hdmi Tx.\n";
        

    return ret;
}

bool Wt3Pipeline::Start()
{
    if (!m_spHapi or !m_spState)
    {
        ERR << "\n";
        return false;
    }

    // HDMI TX 5V Off
    intel_pio_write(m_hdmiTx5VPio->GetInstance(), 0x0);

    m_spHdmi21Tx->Setup(HD_DIM);

    // HDMI TX 5V On
    intel_pio_write(m_hdmiTx5VPio->GetInstance(), 0x1);

    // wait for initial transceiver calibration to complete using external (definitely running) ref
    // clks
    std::this_thread::sleep_for(500ms);

    // Separate queue thread for reading the HDMI output as it is slow reading from i2c
    m_watchHdmiOutputQueue = std::make_shared<AtUtils::MessageQueue>("HdmiQ");

    if (!m_watchHdmiOutputQueue)
        return false;

    if(m_spHdmi21Tx)
    {
        AtUtils::VariableRepeatCommandQueueCB watchOutputCB = [this]()->int32_t 
        {  
            WatchOutput();
            return HDMI21_LINK_TRAINING_INTERVAL;
        };

        m_watchHdmiOutputQueue->Add(watchOutputCB, HDMI21_LINK_TRAINING_INTERVAL);
    }

    if(m_spHdmi21Rx)
    {
        // Add polling command to watch the input video
        AtUtils::VariableRepeatCommandQueueCB watchInputCB = [this]()->int32_t 
        {  
            WatchInput(); 
            return 250;
        };

        m_pWarpDemo->AddCommand(watchInputCB, 250);
    }

    std::cout << "WT3 pipeline started\n";

    return true;
}

void Wt3Pipeline::Stop()
{
}

void Wt3Pipeline::StartShutdown()
{
    m_watchHdmiOutputQueue.reset();

    // Fade in the video
    static float half_pi = std::acos(-1.0f) / 2.0f;
    auto fadeDownCB = [this](uint32_t& counter)->bool 
    { 
        static std::pair<uint32_t, uint32_t> transition_start{};
        static std::pair<uint32_t, uint32_t> transition_end{};

        if (counter == 0)
        {

            transition_start = m_spMixer->GetLayerOffsetPosition(2);
            transition_end.first = (m_spState->m_mixerOutput.Width() - ICON_SIZE) / 2;
            transition_end.second = (m_spState->m_mixerOutput.Height() - ICON_SIZE) / 2;
        }

        if (counter <= 40)
        {
            float transitionFactor = (float)counter / 40.0f;
            transitionFactor = std::sin(transitionFactor * half_pi);

            float x = transition_start.first + ((float)transition_end.first - (float)transition_start.first) * transitionFactor;
            float y = transition_start.second + ((float)transition_end.second - (float)transition_start.second) * transitionFactor;            

             m_spMixer->SetLayerOffsetPosition((uint8_t) MixerInput::Icon, (uint32_t)x, (uint32_t)y);

            float opacity = (float)(40 - counter) / 40.0f;
            m_spMixer->SetLayerStaticAlphaViaDouble(1, 10, opacity);
        }

        if (counter == 40)
        {
            m_spMixer->SetLayerEnableState((uint8_t) MixerInput::Warp, MixerLayerState::MixerLayerDisabled);
 
            // Call the specific overridden function CommonApplicationBase::StartShutdown
            // otherwise WarpDemo::StartShutdown will be called, and it goes infinite                                                 
            m_pWarpDemo->CommonApplicationBase::StartShutdown();
        }
        return (counter < 40);
    };

    m_pWarpDemo->AddCommand(fadeDownCB, 17);

}

void Wt3Pipeline::SetMixerLayerOffset(MixerInput mixerInput, uint32_t x, uint32_t y)
{
    uint8_t layerIndex = static_cast<uint8_t>(mixerInput);
    
    m_spMixer->SetLayerOffsetPosition(layerIndex,x, y);
}

void Wt3Pipeline::ProgramInput(const ImageConfig& inputImageConfig)
{
    // Update the CSC
    if (m_spCscIn)
    {

        m_spCscIn->SetOutputWidth(inputImageConfig.Width());
        m_spCscIn->SetOutputHeight(inputImageConfig.Height());

        if (inputImageConfig.ColourSpace() == TColourSpace::RGB) { //-- Passthrough for RGB, convert for YCbCr
            m_spCscIn->ApplyConversion(kIntelVvpCscPassthrough); // Passthrough
        } else {
            m_spCscIn->ApplyConversion(kIntelVvpCscSdtvComputer); // 8 bit RGB -> 8 bit YCbCr kIntelVvpCscComputerSdtv
        }
    }
}

void Wt3Pipeline::EnableMixerInput(MixerInput mixerInput, bool enable)
{    
    uint8_t inputIndex = static_cast<uint8_t>(mixerInput);

    if (inputIndex < NUM_MIXER_INPUTS)
    {
        m_mixerEnableState[inputIndex] = enable;

        if(!m_waitingForHotPlug)
            EnableMixerInputPrivate(inputIndex, enable);
    }
}

void Wt3Pipeline::EnableMixerInputPrivate(const uint32_t mixerInputIdx, const bool enable)
{
    if (!m_spMixer)
        return;
    
    if (enable)
        m_spMixer->SetLayerEnableState(mixerInputIdx, MixerLayerState::MixerLayerEnabledSoftStart);
    else
        m_spMixer->SetLayerEnableState(mixerInputIdx, MixerLayerState::MixerLayerConsumedEnabledSoftStart);
}

void Wt3Pipeline::SetMixerInputOpacity(MixerInput mixerInput, float opacity)
{
    if (!m_spMixer)
        return;

    uint8_t inputIndex = static_cast<uint8_t>(mixerInput);
    if (inputIndex < NUM_MIXER_INPUTS)
    {
        uint32_t alpha = (uint32_t)((opacity / 100.0f) * 1023.0f);

        m_spMixer->SetLayerStaticAlphaViaUnorm(inputIndex,alpha);
    }  
}

std::shared_ptr<PipelineTrigger> Wt3Pipeline::GetNextTrigger()
{
    if (!m_spNextTrigger)
        m_spNextTrigger = std::make_shared<PipelineTrigger>();

    return m_spNextTrigger;
}

// State change triggers
void Wt3Pipeline::ChangeHdmiOutput(HdmiOutputSetting hdmiOutputSetting)
{
    auto spTrigger = GetNextTrigger();
    spTrigger->AddOutputSizeTrigger(hdmiOutputSetting);
    ReprogramPipeAction(spTrigger);
}

void Wt3Pipeline::WarpEnabled(bool state)
{
    auto spTrigger = GetNextTrigger();
    spTrigger->AddWarpEnableTrigger(state);
    ReprogramPipeAction(spTrigger);
}

void Wt3Pipeline::ChangeWarpOutput(WarpOutputSetting warpOutputSetting)
{
    auto spTrigger = GetNextTrigger();
    spTrigger->AddWarpOutputSizeTrigger(warpOutputSetting);
    ReprogramPipeAction(spTrigger);
}


void Wt3Pipeline::WatchInput()
{
    ImageConfig currentInput{};

    if(m_spHdmi21Rx->cviIsLocked())
    {
        currentInput = m_spHdmi21Rx->GetInputImageConfig();

        if(!m_cviIsStable)
        {
            m_cviIsStable = true;
            m_spHdmi21Rx->RestartCvi();        
            VERBOSE_PRINTF("\nVideo input established:\n");
            VERBOSE_PRINTF("\t%s\n", currentInput.ToString().c_str());
        }
    }
    else
    {
        if(m_cviIsStable)
        {
            m_cviIsStable = false;
            m_spHdmi21Rx->StopCvi();
            VERBOSE_PRINTF("\nVideo input lost:\n");
        }
    }

    if(currentInput.IsValid())
    {
        // TODO FIXME why is colorimerty comng back as 16?
        currentInput.SetColourimetry(0);

        currentInput.SetWidth((currentInput.Width() > MAX_DIM.Width() ? 0 : currentInput.Width()));
        currentInput.SetHeight((currentInput.Height() > MAX_DIM.Height() ? 0 : currentInput.Height()));
    }

    // Reprogramming the pipeline blanks the warp layer, so ignore frame rate jitter
    ImageConfig compareInput = currentInput;
    const uint32_t lastFrameRate = m_spState->m_lastInput.FrameRate();
    const uint32_t frameRateDiff = (currentInput.FrameRate() > lastFrameRate) ?
                                   (currentInput.FrameRate() - lastFrameRate) :
                                   (lastFrameRate - currentInput.FrameRate());
    if (frameRateDiff <= INPUT_FRAME_RATE_TOLERANCE)
        compareInput.SetFrameRate(lastFrameRate);

    if(compareInput != m_spState->m_lastInput)
    {
        m_spState->m_lastInput = currentInput;

        auto spTrigger = GetNextTrigger();
        spTrigger->AddInputTrigger(currentInput);
        ReprogramPipeAction(spTrigger);
    }
}


std::string Wt3Pipeline::ReadSinkName(const ResolutionSupport& hdmiSupport)
{
    std::string sinkName;
    
    for (uint32_t i = 0; i < 13; i++)
    {
        if (hdmiSupport._sinkName[i] == 0)
            break;
        sinkName += hdmiSupport._sinkName[i];
    }

    return sinkName;
}

bool Wt3Pipeline::ResolutionSupportChanged(const ResolutionSupport& first, 
                                               const ResolutionSupport& second)
{
    if ((first._uhd8k_supported != second._uhd8k_supported) or
        (first._uhd_supported != second._uhd_supported) or
        (first._hd_supported != second._hd_supported) or
        (first._y444_supported != second._y444_supported) or
        (first._y422_supported != second._y422_supported) or
        (first._ten_bpc_supported != second._ten_bpc_supported))
    {
        return true;
    }

    std::string firstSinkName = ReadSinkName(first);
    std::string secondSinkName = ReadSinkName(second);

    return (firstSinkName != secondSinkName);
}

// Called repeatedly via command queue. 
// Return true if state has changed
bool Wt3Pipeline::WatchOutput()
{ 
    // Check if TX hot plug event has happened
    bool bHotPlugDetected = m_spHdmi21Tx->HotplugDetected();

    static ResolutionSupport lastOutputSupport{};

    const ResolutionSupport outputSupport = m_spHdmi21Tx->GetResolutionSupport();

    bool bResolutionChanged = ResolutionSupportChanged(outputSupport, lastOutputSupport);

    if (bHotPlugDetected or bResolutionChanged)
    {
         lastOutputSupport = outputSupport;

        // Program the pipe on the main command queue
        auto updateOutputSupportCB = [=, this]() { UpdateOutputSupport(lastOutputSupport); };

        m_pWarpDemo->AddCommand(updateOutputSupportCB);
    }
    
    m_spHdmi21Tx->CheckLinkTrained();

    return true;
}

void Wt3Pipeline::UpdateOutputSupport(ResolutionSupport outputSupport)
{
    auto spTrigger = GetNextTrigger();
    spTrigger->AddOutputSupportTrigger(outputSupport);
    ReprogramPipeAction(spTrigger);
}

void Wt3Pipeline::SetEasyWarpRotation(SwApi::WarpAdapter::EasyWarpRotation rotation)
{
    auto spTrigger = GetNextTrigger();
    spTrigger->AddEasyWarpTrigger(rotation);
    ReprogramPipeAction(spTrigger);
}

void Wt3Pipeline::ShowMessage(const std::string& message, 
                                  std::shared_ptr<PipelineTrigger> spTrigger)
{
    m_errorMessage = message;
    UiMessage(m_errorMessage);

    // Add pending message for new clients
    m_pWarpDemo->ErrorMessage(message);

    if(spTrigger)
    {
        m_spNextTrigger.reset();
    }
}

void Wt3Pipeline::ClearMessage(const std::string& message)
{
    if (m_errorMessage == message)
        UiMessage("");

    // Remove pending message for new clients
    m_pWarpDemo->ClearErrorMessage(message);
}

std::pair<uint32_t, uint32_t> Wt3Pipeline::GetWarpOutputDimensions(const WarpOutputSetting& setting)
{
    static const std::map<WarpOutputSetting, std::pair<uint32_t, uint32_t> > res_map = {
        {WarpOutputSetting::W1024x576, {1024, 576}},
        {WarpOutputSetting::W1280x720, {1280, 720}},
        {WarpOutputSetting::W1440x900, {1440, 900}},
        {WarpOutputSetting::W1440x904, {1440, 904}},
        {WarpOutputSetting::W1920x1080, {1920, 1080}},
        {WarpOutputSetting::W2048x1080, {2048, 1080}},
        {WarpOutputSetting::W1600x1200, {1600, 1200}},
        {WarpOutputSetting::W1920x1200, {1920, 1200}},
        {WarpOutputSetting::W2560x1600, {2560, 1600}},
        {WarpOutputSetting::W3440x1440, {3440, 1440}},
        {WarpOutputSetting::W3836x2156, {3836, 2156}},
        {WarpOutputSetting::W3840x2160, {3840, 2160}},
        {WarpOutputSetting::W4096x2160, {4096, 2160}},
        {WarpOutputSetting::W7680x4320, {7680, 4320}}
    };

    // Default to pipeline output resolution
    auto warp_dim = std::make_pair(m_spState->m_mixerOutput.Width(), m_spState->m_mixerOutput.Height());

    if(setting == WarpOutputSetting::FOLLOW_HDMI_INPUT)
    {
        warp_dim.first = m_spState->m_warpInput.Width();
        warp_dim.second = m_spState->m_warpInput.Height();
    }
    else
    {
        if(const auto p = res_map.find(setting); p != res_map.end())
            warp_dim = p->second;
    }

    return warp_dim;
}

// Mixer configuration
void Wt3Pipeline::ConfigureMixer(const ImageConfig& imageConfig)
{
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Update the Mixer
    if (m_spMixer)
    {
        std::cout << "Mixer: " << imageConfig.ToString() << "\n";

        uint32_t imageWidth = imageConfig.Width();
        uint32_t imageHeight = imageConfig.Height();

        m_spMixer->SetOutputWidth(imageWidth);
        m_spMixer->SetOutputHeight(imageHeight);
        
        // Configure the background resolution
        m_spMixer->SetLayerResolution((uint8_t)MixerInput::Icon, imageWidth, imageHeight);
    }
}

void Wt3Pipeline::ConfigureCscOut(const ImageConfig& imageConfig)
{
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Update the CSC
    if (m_spCscOut)
    {
        std::cout << "CSC: " << imageConfig.ToString() << "\n";

        uint32_t imageWidth = imageConfig.Width();
        uint32_t imageHeight = imageConfig.Height();

        m_spCscOut->SetOutputWidth(imageWidth);
        m_spCscOut->SetOutputHeight(imageHeight);

        if (imageConfig.ColourSpace() == TColourSpace::RGB) { //-- Passthrough for RGB, convert for YCbCr
            m_spCscOut->ApplyConversion(kIntelVvpCscPassthrough); // Passthrough
        } else {
            m_spCscOut->ApplyConversion(kIntelVvpCscComputerSdtv); // 8 bit RGB -> 8 bit YCbCr
        }
    }
}

void Wt3Pipeline::ConfigureCrsOut(const ImageConfig& imageConfig)
{
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Update the CRS
    if (m_spCrsOut)
    {
        std::cout << "CRS: " << imageConfig.ToString() << "\n";

        uint32_t imageWidth = imageConfig.Width();
        uint32_t imageHeight = imageConfig.Height();

        // In full mode cores take image size from meta-packets.
        m_spCrsOut->SetOutputWidth(imageWidth);
        m_spCrsOut->SetOutputHeight(imageHeight);

        //-- Alter the RGB->YCbCr conversion at the back end as required (Chroma Resampler and Color Space Converter).
      
        if (imageConfig.ColourSpace() == TColourSpace::Y422)  {
            m_spCrsOut->SetOutputSubsampling(kIntelVvpCrsSubsampling422);
        } else if (imageConfig.ColourSpace() == TColourSpace::Y420) {
            m_spCrsOut->SetOutputSubsampling(kIntelVvpCrsSubsampling420);
        } else {
            m_spCrsOut->SetOutputSubsampling(kIntelVvpCrsSubsampling444);
        }
    }
}


void Wt3Pipeline::ConfigureTpg(const ImageConfig& imageConfig)
{
    if (m_spTpg)
    {
        std::cout << "TPG: " << imageConfig.ToString() << "\n";

        uint32_t imageWidth = imageConfig.Width();
        uint32_t imageHeight = imageConfig.Height();

        // Configure TPG Output Width/Height
        m_spTpg->SetOutputResolution(imageWidth, imageHeight);

        // HDMI Tx locks up if there is input data present before it is enabled
        // TPG drives the Mixer output and therefore must be enabled after
        // HDMI Tx has been configured and enabled.
        if(imageWidth && imageHeight)
            m_spTpg->SetEnable(true);
    }
}


ImageConfig Wt3Pipeline::GetOutputVideoFormat(const HdmiOutputSetting& uiOutputSetting, const ImageConfig& inputVideoFormat)
{
    // Default to 4Kp60
    ImageConfig outputVideoFormat{
        UHD_DIM.Width(), UHD_DIM.Height(), 6000,
        TColourInfo{TColourSpace::RGB, TColourDepth::BPC8, 0, 0}
    };

    const bool validInput = inputVideoFormat.IsValid();

    switch(uiOutputSetting)
    {
        case HdmiOutputSetting::FOLLOW_HDMI_INPUT:
            outputVideoFormat.SetWidth(validInput ? inputVideoFormat.Width() : outputVideoFormat.Width());
            outputVideoFormat.SetHeight(validInput ? inputVideoFormat.Height() : outputVideoFormat.Height());
            outputVideoFormat.SetFrameRate(6000);
        break;
        case HdmiOutputSetting::UHD8K:
        case HdmiOutputSetting::UHD8K30:
            outputVideoFormat.SetWidth(UHD8K_DIM.Width());
            outputVideoFormat.SetHeight(UHD8K_DIM.Height());
            outputVideoFormat.SetFrameRate((uiOutputSetting == HdmiOutputSetting::UHD8K ? 6000 : 3000));
        break;
        case HdmiOutputSetting::UHD120:
        case HdmiOutputSetting::UHD:
        case HdmiOutputSetting::UHD30:
            outputVideoFormat.SetWidth(UHD_DIM.Width());
            outputVideoFormat.SetHeight(UHD_DIM.Height());
            outputVideoFormat.SetFrameRate(uiOutputSetting == HdmiOutputSetting::UHD120 ? 12000 : (uiOutputSetting == HdmiOutputSetting::UHD? 6000 : 3000));
        break;
        case HdmiOutputSetting::HD:
            outputVideoFormat.SetWidth(HD_DIM.Width());
            outputVideoFormat.SetHeight(HD_DIM.Height());
            outputVideoFormat.SetFrameRate(6000);
        break;
        default:
        break;
    }       

    // Replicate colorimetry, bitdepth and range if valid input is present
    if(validInput)
    {
        outputVideoFormat.SetColourimetry(inputVideoFormat.Colourimetry());
        outputVideoFormat.SetColourRange(inputVideoFormat.ColourRange());
        outputVideoFormat.SetColourDepth(inputVideoFormat.ColourDepth());
    }

    return outputVideoFormat;
}


void Wt3Pipeline::ReprogramPipeAction(std::shared_ptr<PipelineTrigger> spTrigger)
{
    if (!spTrigger or !m_spHdmi21Tx)
        return;

    // Do nothing until we get the first HDMI hot-plug trigger with a valid output
    bool isHotPlug = spTrigger->Check(PipelineTrigger::Trigger::HdmiOutputHotPlug);

    if (m_waitingForHotPlug)
    {
        if (isHotPlug)
            m_waitingForHotPlug = false;
        else
            return;
    }

    if (isHotPlug)
    {
        m_spState->m_outputSupport = spTrigger->m_resolutionSupport;

        if ((!m_spState->m_outputSupport._uhd8k_supported) and
            (!m_spState->m_outputSupport._uhd_supported)  and
            (!m_spState->m_outputSupport._hd_supported))
        {
            // Give up as there is no valid output
            m_waitingForHotPlug = true;
            m_pWarpDemo->UpdateOutputParams(ImageConfig{}, ResolutionSupport{});
            return;
        }
    }

    auto lastState = m_spState->Clone();

    bool inputChanged = spTrigger->Check(PipelineTrigger::Trigger::InputChange);
    bool outputSettingChanged = spTrigger->Check(PipelineTrigger::Trigger::UiOutputResolution);
        
    if (outputSettingChanged)
    {
        m_spState->m_hdmiOutputSetting = spTrigger->m_hdmiOutput;
    }

    bool mixerOutputChanged = false;

    // Check for invalid input/output configurations
    if(isHotPlug or outputSettingChanged)
    {
        // HDMI Output setting
        // Generate desired output video format using UI settings and current video input
        ImageConfig hdmiOutput = GetOutputVideoFormat(m_spState->m_hdmiOutputSetting, m_spState->m_warpInput);

        hdmiOutput = NegotiateOutputFormat(hdmiOutput, m_spState->m_outputSupport);
        
        // Hardcoded for the demo (Samsung/Sony 8K TV)
        if(m_spState->m_outputSupport._uhd8k_supported)
        {
            if(hdmiOutput.Width() > 3840 || hdmiOutput.Height() > 2160)
            {
                hdmiOutput.SetFrameRate(3000);
            }
        }

        m_spState->m_hdmiOutput = hdmiOutput;
        m_spState->m_hdmiOutputFrameRate = hdmiOutput.FrameRate();

        bool hdmiOutputChanged = isHotPlug or
                DetectResolutionChange(lastState->m_hdmiOutput, m_spState->m_hdmiOutput) or
                (lastState->m_hdmiOutputFrameRate != m_spState->m_hdmiOutputFrameRate);

        // Reconfigure the output if the HDMI output video standard changed,
        // or on a hot plug event (sink may have changed e.g. TMDS/FRL)
        if(hdmiOutputChanged)
        {
            std::cout << "HDMI Tx: " << m_spState->m_hdmiOutput.ToString() << "\n";
            SetHdmiOutputFormat(m_spState->m_hdmiOutput);
        }

        m_spState->m_mixerOutput = hdmiOutput;

        mixerOutputChanged = DetectResolutionChange(lastState->m_mixerOutput, m_spState->m_mixerOutput);

        if (mixerOutputChanged)
        {
            EnableMixerInputPrivate(static_cast<uint32_t>(MixerInput::Icon), false);
            EnableMixerInputPrivate(static_cast<uint32_t>(MixerInput::Warp), false);

            ConfigureCrsOut(m_spState->m_hdmiOutput);
            ConfigureCscOut(m_spState->m_hdmiOutput);        
            ConfigureMixer(m_spState->m_mixerOutput);
            ConfigureTpg(m_spState->m_mixerOutput);

            // Set the mixer's icon position
            SetMixerLayerOffset(MixerInput::Icon, m_spState->m_mixerOutput.Width() - ICON_SIZE - ICON_OFFSET, ICON_OFFSET);
            EnableMixerInputPrivate(static_cast<uint32_t>(MixerInput::Icon), true);            
        }        

        m_pWarpDemo->UpdateOutputParams(m_spState->m_hdmiOutput, m_spState->m_outputSupport);
        m_pWarpDemo->SetOutputSupport(m_spState->m_outputSupport);

        if(isHotPlug)
            spTrigger->ResetOutputSupportTrigger();

        if(outputSettingChanged)
            spTrigger->ResetOutputSizeTrigger();            
    }

    // Has the input changed?
    if(inputChanged)
    {
        m_spState->m_actualInput = spTrigger->m_imageConfig;

        if (m_spState->m_actualInput.IsValid())
        {
            // Program the chroma resampler, the colorspace converter
            // and the clocked video input
            ProgramInput(m_spState->m_actualInput);
        }

        EnableMixerInputPrivate(static_cast<uint32_t>(MixerInput::Warp), false);
        
        m_spState->m_warpInput = m_spState->m_actualInput;
        // Update the UI control to show the input resolution
        m_pWarpDemo->UpdateInputParams(m_spState->m_actualInput);
    }

    // Update the Warp
    if(m_spState->m_actualInput.IsValid())
    {
        bool enableWarpMixerChannel = true;

        // Warp UI output setting changed
        if (spTrigger->Check(PipelineTrigger::Trigger::UiWarpOutputResolution))
        {
            m_spState->m_warpOutputSetting = spTrigger->m_warpOutput;
        }

        // Work out warp output resolution
        // Warp output frame rate is the same as the warp input
        m_spState->m_warpOutput = m_spState->m_warpInput;

        auto [x, y] = GetWarpOutputDimensions( m_spState->m_warpOutputSetting);

        m_spState->m_warpOutput.SetWidth(x);
        m_spState->m_warpOutput.SetHeight(y);
        m_spState->m_warpOutput.SetFrameRate(m_spState->m_warpInput.FrameRate());

        if(m_easyWarp)
        {
            bool easyWarpModeChanged = spTrigger->Check(PipelineTrigger::Trigger::UiEasyWarpMode);
            if (easyWarpModeChanged)
                m_spState->m_easyWarpRotation = spTrigger->m_rotation;

            SwApi::WarpAdapter::EasyWarpRotation useRotation = m_spState->m_easyWarpRotation;

            bool rotationRequest = ((m_spState->m_easyWarpRotation == SwApi::WarpAdapter::EasyWarpRotation::R90) or 
                                    (m_spState->m_easyWarpRotation == SwApi::WarpAdapter::EasyWarpRotation::R270));

            // A 90 degree rotated input must fit in the output resolution,
            // ie the width of the input must fit in the height of the output.
            if (inputChanged or isHotPlug or easyWarpModeChanged)
            {
                if (rotationRequest)
                {
                    // Disallow rotation if it doesn't fit
                    if (m_spState->m_actualInput.Width() > m_spState->m_mixerOutput.Height())
                    {
                        ShowMessage(easyWarpRotationError);
                        useRotation = SwApi::WarpAdapter::EasyWarpRotation::None;
                        m_spState->m_easyWarpRotation = useRotation;

                        m_pWarpDemo->SetEasyWarpRotationControl(SwApi::WarpAdapter::EasyWarpRotation::None);
                    }
                    else
                    {
                        ClearMessage(easyWarpRotationError);
                    }
                }

                uint32_t requiredOutputWidth = m_spState->m_actualInput.Width();
                uint32_t requiredOutputHeight = m_spState->m_actualInput.Height();

                if ((useRotation == SwApi::WarpAdapter::EasyWarpRotation::R90) or 
                    (useRotation == SwApi::WarpAdapter::EasyWarpRotation::R270))
                {
                    requiredOutputWidth = m_spState->m_actualInput.Height();
                    requiredOutputHeight = m_spState->m_actualInput.Width();
                }

                if ((requiredOutputHeight > m_spState->m_mixerOutput.Height()) or (requiredOutputWidth > m_spState->m_mixerOutput.Width()))
                {
                    if (!rotationRequest)
                        ShowMessage(easyWarpSourceError);

                    // Turn off input
                    enableWarpMixerChannel = false;
                }
                else
                {
                    m_pWarpDemo->EnableEasyWarpControls(true);
                    ClearMessage(easyWarpSourceError);
                }
            }

            if ((useRotation == SwApi::WarpAdapter::EasyWarpRotation::R90) or 
                (useRotation == SwApi::WarpAdapter::EasyWarpRotation::R270))
            {
                // Swap input width/height for output if rotated 90 or 270 degrees
                const uint32_t tmp_width = m_spState->m_warpOutput.Width();
                m_spState->m_warpOutput.SetWidth(m_spState->m_warpOutput.Height());
                m_spState->m_warpOutput.SetHeight(tmp_width);
            }

            //m_spWarpAdapter->SetEasyWarpRotation(useRotation);            
        }

        // Check if the warp resolution changed and update the core accordingly
        bool warpInputChanged =   DetectResolutionChange(lastState->m_warpInput, m_spState->m_warpInput);
        bool warpOutputChanged =  DetectResolutionChange(lastState->m_warpOutput, m_spState->m_warpOutput);
        bool currentWarpOutputChanged = warpOutputChanged;

        if (warpInputChanged or warpOutputChanged)
        {
            std::cout << "WarpAdapter:\n";
            std::cout << "\tin: " << m_spState->m_warpInput.ToString() << "\n";
            std::cout << "\tout: " << m_spState->m_warpOutput.ToString() << "\n";

            m_spWarpAdapter->SetVideoResolution(m_spState->m_warpInput.Width(), m_spState->m_warpInput.Height(),
                                    m_spState->m_warpOutput.Width(), m_spState->m_warpOutput.Height(),
                                    m_spState->m_outputFullHeight, m_spState->m_mixerOutput.FrameRate());

            m_spState->m_warpCurrentOutput = m_spState->m_warpOutput;

            // Refactor into a separate function which also accounts for easyWarp rotation and is called whenever the warp or mixer output changes
            if(!m_spState->m_warpEnabled)
            {
                // If Warp in the Bypass mode calculate current width and height overrides and update the core accordingly
                const uint32_t overrideWidth = std::min(m_spState->m_warpInput.Width(), m_spState->m_mixerOutput.Width());
                const uint32_t overrideHeight = std::min(m_spState->m_warpInput.Height(), m_spState->m_mixerOutput.Height());
                 m_spState->m_warpCurrentOutput.SetWidth(overrideWidth);
                 m_spState->m_warpCurrentOutput.SetHeight(overrideHeight);                
            }

            // If the current warp output has changed update ProtocolConverterLtoF
            if(m_spState->m_warpCurrentOutput != lastState->m_warpCurrentOutput)
            {
                if (m_spProtocolConverterLtoF)
                {
                    std::cout << "PCLF: " << m_spState->m_warpCurrentOutput.ToString() << "\n";
                    m_spProtocolConverterLtoF->SetVideoStandard(m_spState->m_warpCurrentOutput);                                   
                }

                currentWarpOutputChanged = true;
            }

            // Bypass always on in easyWarp
            if(m_easyWarp)
            {
                m_spWarpAdapter->SetEasyWarpRotation(m_spState->m_easyWarpRotation);
            }
            else
            {
                if(m_spState->m_warpEnabled)
                {
                    m_spWarpAdapter->Update();
                }
                else
                {
                    m_spWarpAdapter->SetBypass(!m_spState->m_warpEnabled, m_spState->m_warpCurrentOutput.Width(), m_spState->m_warpCurrentOutput.Height());
                }
            }
                
        }        
      
        // Warp enabled / disabled
        if (spTrigger->Check(PipelineTrigger::Trigger::UiWarpEnable))
        {
            m_spState->m_warpEnabled = spTrigger->m_enableWarp;

            if(m_spState->m_warpEnabled != lastState->m_warpEnabled)
            {
                uint32_t overrideWidth = m_spState->m_warpEnabled ? m_spState->m_warpOutput.Width() : m_spState->m_warpInput.Width();
                uint32_t overrideHeight = m_spState->m_warpEnabled ? m_spState->m_warpOutput.Height() : m_spState->m_warpInput.Height();

                overrideWidth = std::min(overrideWidth, m_spState->m_mixerOutput.Width());
                overrideHeight = std::min(overrideHeight, m_spState->m_mixerOutput.Height());

                m_spState->m_warpCurrentOutput = m_spState->m_warpOutput;
                m_spState->m_warpCurrentOutput.SetWidth(overrideWidth);
                m_spState->m_warpCurrentOutput.SetHeight(overrideHeight);

                if(m_spState->m_warpCurrentOutput != lastState->m_warpCurrentOutput)
                {
                    EnableMixerInputPrivate(static_cast<uint32_t>(MixerInput::Warp), false);

                    if (m_spProtocolConverterLtoF)
                    {
                        std::cout << "PCLF: " << m_spState->m_warpCurrentOutput.ToString() << "\n";
                        m_spProtocolConverterLtoF->SetVideoStandard(m_spState->m_warpCurrentOutput);                                   
                    }

                    currentWarpOutputChanged = true;                    
                }

                m_spWarpAdapter->SetBypass(!m_spState->m_warpEnabled, overrideWidth, overrideHeight);
            }
        }

        if (m_spHapiVvpTmo and warpInputChanged)
        {
            std::cout << "TMO: " << m_spState->m_warpInput.ToString() << "\n";
            ::intel_vvp_tmo_set_resolution(m_spHapiVvpTmo->GetInstance(), m_spState->m_warpInput.Width(), m_spState->m_warpInput.Height());
        }

        if (mixerOutputChanged or currentWarpOutputChanged)
        {
            EnableMixerInputPrivate(static_cast<uint32_t>(MixerInput::Warp), false);
            SetMixerLayerOffset(MixerInput::Warp, (m_spState->m_mixerOutput.Width() - m_spState->m_warpCurrentOutput.Width()) / 2, 
                                                (m_spState->m_mixerOutput.Height() - m_spState->m_warpCurrentOutput.Height()) / 2);
        }

        // Finally re-enable warp mixer channel if necessary
        auto deferEnableMixerCB = [this, enableWarpMixerChannel](){
            const uint32_t warpInputMixerIdx = static_cast<uint32_t>(MixerInput::Warp);
            const bool warpInputEnabledByUser = m_mixerEnableState[warpInputMixerIdx];

            if(enableWarpMixerChannel and warpInputEnabledByUser)
                EnableMixerInputPrivate(warpInputMixerIdx, true);
        };

        m_pWarpDemo->AddCommand(deferEnableMixerCB, 17);
    }
    else
        return;

    m_spNextTrigger.reset();
}

bool Wt3Pipeline::DetectResolutionChange(const ImageConfig& first, const ImageConfig& second)
{
    return ((first.Width() != second.Width()) or (first.Height() != second.Height()));
}                                             

void Wt3Pipeline::SetHdmiOutputFormat(const ImageConfig& image_config)
{
    if(m_watchHdmiOutputQueue)
    {
        auto setHdmiOutputCB = [=, this]()
        {
            const auto spHdmiTxImpl = std::dynamic_pointer_cast<Hdmi21Tx::Hdmi21TxImplementation>(m_spHdmi21Tx);

            if(spHdmiTxImpl)
            {
                spHdmiTxImpl->SetVideoStandard(image_config);
                // Full output height required for correct warp latency settings
                const auto timing = spHdmiTxImpl->GetCurrentTiming();
                m_spState->m_outputFullHeight = timing ? (timing->f0_line_count + timing->v_blanking) : 0;
            }
        };

        m_watchHdmiOutputQueue->AddAndWait(new AtUtils::SingleCallbackCmd(setHdmiOutputCB));
    }
}

ImageConfig Wt3Pipeline::NegotiateOutputFormat(const ImageConfig& requestedOutputImageConfig,
                                                   const ResolutionSupport& outputSupport)
{
    // by default lets assume we can have what has been requested
    ImageConfig outputImageConfig = requestedOutputImageConfig;

    // Interlaced mode unsupported
    outputImageConfig.SetInterlaced(false);

    // now some validation against the TX edid
    // this is pretty basic validation and users may wish to do a more thorough job
    uint32_t maximumWidth = 0;
    uint32_t maximumHeight = 0;

    if (outputSupport._uhd8k_supported)
    {
        maximumWidth = UHD8K_DIM.Width();
        maximumHeight = UHD8K_DIM.Height();
    } 
    else if (outputSupport._uhd_supported) 
    {
        maximumWidth = UHD_DIM.Width();
        maximumHeight = UHD_DIM.Height();
    }
    else 
    {
        maximumWidth = HD_DIM.Width();
        maximumHeight = HD_DIM.Height();
    }
    
    outputImageConfig.SetWidth(std::min(outputImageConfig.Width(), maximumWidth));
    outputImageConfig.SetHeight(std::min(outputImageConfig.Height(), maximumHeight));

    const auto allowed_bpc = (outputSupport._ten_bpc_supported) ? TColourDepth::BPC10 : TColourDepth::BPC8;  // 0 = 8 bit, 1 = 10 bit

    // now we validate the requested bpc
    if(ColourDepthToNumber(outputImageConfig.ColourDepth()) > ColourDepthToNumber(allowed_bpc))
    {
        outputImageConfig.SetColourDepth(allowed_bpc);
    }

    if ((outputImageConfig.Width() == UHD_DIM.Width()) and (outputImageConfig.FrameRate() == 6000))
    {
        // not enough bandwidth for 4k60 at 10bpc
        outputImageConfig.SetColourDepth(TColourDepth::BPC8);
    }

    if ((outputImageConfig.Width() != requestedOutputImageConfig.Width()) or
        (outputImageConfig.ColourSpace() != requestedOutputImageConfig.ColourSpace()) or
        (outputImageConfig.ColourDepth() != requestedOutputImageConfig.ColourDepth()))
    {
        std::cout << "*** Requested output format not supported in TX EDID ***\n";
        std::cout << "\tRequested output width  : " << std::dec << requestedOutputImageConfig.Width()   << " -> " << outputImageConfig.Width() << std::endl;
        std::cout << "\tRequested output height : " << std::dec << requestedOutputImageConfig.Height()   << " -> " << outputImageConfig.Height() << std::endl;
        std::cout << "\tRequested output fps    : " << std::dec << requestedOutputImageConfig.FrameRate() << " -> " << outputImageConfig.FrameRate() << std::endl;
        std::cout << "\tRequested output bpc    : " << std::dec << ColourDepthToNumber(requestedOutputImageConfig.ColourDepth()) << " -> " << ColourDepthToNumber(outputImageConfig.ColourDepth()) << std::endl;
    }

    return outputImageConfig;
}


bool Wt3Pipeline::IsFirmwareSwitchAvailable() const
{
    std::error_code ec; // To use a non-throwing overload of "std::filesystem::exists()"
    return std::filesystem::exists(WARP_FULL_RBF, ec) and std::filesystem::exists(WARP_EASY_RBF, ec);
}


void Wt3Pipeline::SwitchFirmware()
{
    auto switchFirmwareCB = [this]() 
    {
        const auto srcRbfPath = m_easyWarp ? WARP_FULL_RBF: WARP_EASY_RBF;
        const auto dstRbfPath = RBF_DIR / "wt3-agilex.core.rbf";
        
        const auto copyOptions = std::filesystem::copy_options::overwrite_existing;
        std::error_code ec;
        std::filesystem::copy(srcRbfPath, dstRbfPath, copyOptions, ec);

        ::sync();

        auto closeDialogCB = [this](uint32_t, bool) { UiMessage(""); StartShutdown(); };
        UiMessage("Please power cycle the board to load the new firmware", closeDialogCB);
    };
    m_pWarpDemo->AddCommand(switchFirmwareCB);
}

bool Wt3Pipeline::IsWarpEnabled()
{
    return m_spState->m_warpEnabled;
}

void Wt3Pipeline::HdmiOutputDebug()
{
    const auto hdmi_tx = std::dynamic_pointer_cast<Hdmi21Tx::Hdmi21TxImplementation>(m_spHdmi21Tx);

    if(hdmi_tx)
        hdmi_tx->Debug();
}


///////////////////////////////////////////////////////////////////////////////

PipelineTrigger::PipelineTrigger()
{
    // Default these on so that a change is detected
    // if they are not supported
    m_resolutionSupport._uhd8k_supported = true;
    m_resolutionSupport._uhd_supported = true;
    m_resolutionSupport._hd_supported = true;
    m_resolutionSupport._y444_supported = true;
    m_resolutionSupport._y422_supported = true;
    m_resolutionSupport._ten_bpc_supported = true;
}

void PipelineTrigger::AddInputTrigger(const ImageConfig& imageConfig)
{
    m_triggers.insert(Trigger::InputChange);
    m_imageConfig = imageConfig;
}

void PipelineTrigger::AddOutputSupportTrigger(const ResolutionSupport& resolutionSupport)
{
    m_triggers.insert(Trigger::HdmiOutputHotPlug);
    m_resolutionSupport = resolutionSupport;
}

void PipelineTrigger::ResetOutputSupportTrigger()
{
    m_triggers.erase(Trigger::HdmiOutputHotPlug);
    m_resolutionSupport = {};
}

void PipelineTrigger::AddOutputSizeTrigger(const HdmiOutputSetting& hdmiOutputSetting)
{
    m_triggers.insert(Trigger::UiOutputResolution);
    m_hdmiOutput = hdmiOutputSetting;
}

void PipelineTrigger::ResetOutputSizeTrigger()
{
    m_triggers.erase(Trigger::UiOutputResolution);
}

void PipelineTrigger::AddWarpEnableTrigger(bool state)
{
    m_triggers.insert(Trigger::UiWarpEnable);
    m_enableWarp = state;
}

void PipelineTrigger::AddWarpOutputSizeTrigger(const WarpOutputSetting& warpOutputSetting)
{
    m_triggers.insert(Trigger::UiWarpOutputResolution);
    m_warpOutput = warpOutputSetting;
}

void PipelineTrigger::AddEasyWarpTrigger(SwApi::WarpAdapter::EasyWarpRotation easyWarpRotation)
{
    m_triggers.insert(Trigger::UiEasyWarpMode);
    m_rotation = easyWarpRotation;
}

bool PipelineTrigger::Check(Trigger trigger)
{
    return (m_triggers.find(trigger) != m_triggers.end());
}

void PipelineTrigger::Dump()
{
    for(const auto& t: m_triggers)
    {
        switch(t)
        {
            case Trigger::InputChange:
                printf("Trigger::InputChange\n");
            break;
            case Trigger::HdmiOutputHotPlug:
                printf("Trigger::HdmiOutputHotPlug\n");
            break;
            case Trigger::UiOutputResolution:
                printf("Trigger::UiOutputResolution\n");
            break;
            case Trigger::UiWarpEnable:
                printf("Trigger::UiWarpEnable\n");
            break;
            case Trigger::UiEasyWarpMode:
                printf("Trigger::UiEasyWarpMode\n");
            break;
            case Trigger::UiWarpOutputResolution:
                printf("Trigger::UiWarpOutputResolution\n");
            break;                                                                      
            case Trigger::None:
            default:
                printf("NONE\n");
        }
    }
}

///////////////////////////////////////////////////////////////////////////////

PipelineState::PipelineState()
{
}

std::shared_ptr<PipelineState> PipelineState::Clone()
{
    auto spClone = std::make_shared<PipelineState>();
    *spClone = *this;
    return spClone;
}

