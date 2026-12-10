/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include <ctime>
#include <cstdio>
#include <iostream>
#include <algorithm>
#include <unistd.h>
#include "HapiOCS.h"
#include "WarpDemo.h"

// From HapiUI - these pull in the HAPI interfaces
#include "WarpFullControls.h"
#include "TmoControls.h"
#include "Lut3dControls.h"
#include "WebServer.h"
#include "Wt3UiControls.h"
#include "version.h"
#include "Logging.h"

static std::string MakeSoftwareVersion()
{
    std::string softwaveVersion = AtUtils::FormatString("%d.%d.%d.%d", version_major, version_minor, version_build, version_sub_build);
    return softwaveVersion;
}

int main(int argumentCount, char* argumentArray[])
{
    // start.sh pipes stdout through tee, which would otherwise make it block-buffered
    setvbuf(stdout, nullptr, _IOLBF, 0);

	WarpDemo WarpDemo(argumentCount, argumentArray);
    return WarpDemo.Run();
}

WarpDemo* WarpDemo::m_pInstance = nullptr;
static uint32_t overlayLayerIndex = 1;
static constexpr int startupDelaySeconds = 0;

WarpDemo::WarpDemo(int argumentCount, char* argumentArray[])
:	CommonApplicationBase(argumentCount, argumentArray, 
                          "Warp, Tone Mapping, 3D LUT Demo",  
                          MakeSoftwareVersion().c_str(),
                          startupDelaySeconds)
{
    m_pInstance = this;
    _extendedControls = _spCommandLine->HaveOption("debug");
    
    // Default to 8K
    _frame_dim = std::make_pair(7680, 4320);

    if(_spCommandLine->HaveOption("uhd"))
        _frame_dim = std::make_pair(3840, 2160);
    else if(_spCommandLine->HaveOption("hd"))
        _frame_dim = std::make_pair(1920, 1080);

    _we_num = 4;

    auto we_num_str = _spCommandLine->GetOptionValue("we");

    if(we_num_str == "1")
        _we_num = 1;
    else if(we_num_str == "2")
        _we_num = 2;
}

WarpDemo::~WarpDemo()
{
    m_pInstance = nullptr;
}

WarpDemo* WarpDemo::Get()
{
    return m_pInstance;
}

bool WarpDemo::Startup(StartupPhase phase)
{
    if (phase == StartupPhase::ONE)
    {
        bool showCapabilities = _spCommandLine->HaveOption("caps");

        m_spHapi = Hapi::IHapiOCS::Create();

        if (!m_spHapi)
            return false;
        
        if(showCapabilities)
        {
            m_spHapi->LogDevices();
            return false;
        }

        if (showCapabilities)
        {
            m_spHapi->LogDevices();
            return false;
        }

        // Register for log messages so we can capture them
        m_spHapi->SetLogCallback(this);

        // Not interested in log messages after initialisation
        m_spHapi->SetLogCallback(nullptr);       

        m_spWt3Pipeline = std::make_shared<Wt3Pipeline>(this, m_spHapi);
     
        auto spWarpAdapter = m_spWt3Pipeline->GetWarpAdapter();
        bool dialogControls = true;
        CapturePictureCB captureCB = nullptr;
        if (_spCommandLine->HaveOption("capture"))
            captureCB = [this]() { CaptureInput(); };

        auto easyWarpRotateCB = [this](SwApi::WarpAdapter::EasyWarpRotation rotation)
        {
            m_spWt3Pipeline->SetEasyWarpRotation(rotation);
        };

        auto warpEnableCB = [this](bool enable) 
        { 
            m_spWt3Pipeline->WarpEnabled(enable);
        };

        if(spWarpAdapter)
        {
            if (spWarpAdapter->IsEasyWarp())
            {
                m_spWarpEasyControls = AddHapiControl<WarpEasyControls>(spWarpAdapter, captureCB, easyWarpRotateCB);
                std::cout << "Easy warp support\n";
            }
            else
            {
                m_spWarpControls = AddHapiControl<WarpFullControls>(spWarpAdapter, dialogControls, captureCB, warpEnableCB);
                m_spWarpControls->EnableDebugControls(_extendedControls);
                std::cout << "Full warp support\n";
            }
        }

        auto spVvpTmo = m_spWt3Pipeline->GetTmo();
        auto sp3dLut = m_spWt3Pipeline->GetLut3d();
        
        if (spVvpTmo)
            m_spTmoControls = AddHapiControl<TmoControls>(spVvpTmo);

        if (sp3dLut)
            m_sp3dLutControls = AddHapiControl<Lut3dControls>(sp3dLut);
            
        m_spWt3Controls = AddHapiControl<Wt3UiControls>(m_spWt3Pipeline, dialogControls);
        m_spWt3Controls->EnableDebugControls(_extendedControls);
     
    }
    else if (phase == StartupPhase::TWO)
    {
        if (m_spWt3Pipeline)
		{
            // Continue even if Start fails
            m_spWt3Pipeline->Start();
		}

        LogUiMessage("Application started");
        LogUiMessage("Have fun");

        // The toolkit's "Connect your browser" message is printed once at startup, usually
        // before DHCP has assigned an address, so report the address when it arrives.
        // Wait for IPv4: the IPv6 link-local address appears first but is awkward to use in a
        // browser, so it is only reported if no IPv4 address arrives in time.
        static constexpr int32_t WEB_ADDRESS_POLL_MS = 1000;
        static constexpr uint32_t WEB_ADDRESS_POLL_LIMIT = 120;
        AtUtils::VariableRepeatCommandQueueCB reportWebAddressCB = [this, attempts = 0u]() mutable -> int32_t
        {
            const auto addresses = GetNetworkAddresses();
            const auto ipv4 = std::find_if(addresses.begin(), addresses.end(),
                                           [](const WebServerNetworkAddress& address)
                                           { return !address._stringAddress.empty() && address._stringAddress.front() != '['; });
            const bool lastAttempt = (++attempts >= WEB_ADDRESS_POLL_LIMIT);

            if (ipv4 == addresses.end() && !lastAttempt)
                return WEB_ADDRESS_POLL_MS;

            std::string url = GetURL(false);
            if (ipv4 != addresses.end())
            {
                // GetURL(true) is "http://<hostname>[:<port>]"; keep its port suffix
                char hostName[0x100]{};
                ::gethostname(hostName, sizeof(hostName) - 1);
                const std::string hostnameURL = GetURL(true);
                const std::string prefix = std::string("http://") + hostName;
                const std::string portSuffix = (hostnameURL.rfind(prefix, 0) == 0) ? hostnameURL.substr(prefix.size()) : "";
                url = "http://" + ipv4->_stringAddress + portSuffix;
            }
            if (!url.empty())
                std::cout << "Web GUI: " << url << std::endl;
            return -1;
        };
        AddCommand(reportWebAddressCB, WEB_ADDRESS_POLL_MS);
    }

    return true;
}

bool WarpDemo::Shutdown(ShutdownPhase phase)
{
    if (phase == ShutdownPhase::ONE)
    {
        if(m_spWt3Pipeline)
            m_spWt3Pipeline->Stop();
    }

    return true;
}

std::vector<std::string> WarpDemo::GetLogMessages()
{
    return m_logMessages;
}

// Receive log message from HAPI system
void WarpDemo::LogMessage(std::string& message)
{
    m_logMessages.push_back(message);
}

void WarpDemo::UpdateInputParams(const ImageConfig& inputConfig)
{
    if (m_spWt3Controls)
        m_spWt3Controls->UpdateInputConfig(inputConfig);
    
}

void WarpDemo::UpdateOutputParams(const ImageConfig& outputConfig,
                                  const ResolutionSupport& resolutionSupport)
{
    if (m_spWt3Controls)
        m_spWt3Controls->UpdateOutputConfig(outputConfig, resolutionSupport);
        
    if (m_spWarpControls)
	    m_spWarpControls->UpdateOutputResolution(outputConfig.Width(), outputConfig.Height());
    
}

void WarpDemo::SetOutputSupport(ResolutionSupport resolutionSupport)
{
    if (m_spWt3Controls)
        m_spWt3Controls->UpdateOutputResolutionDropdown(resolutionSupport);

}

void WarpDemo::SetOutputResolutionDropdown(HdmiOutputSetting resolution)
{
    if (m_spWt3Controls)
        m_spWt3Controls->SetOutputResolutionDropdown(resolution);
}

void WarpDemo::EnableEasyWarpControls(bool state)
{
    if (m_spWarpEasyControls)
        m_spWarpEasyControls->EnableControls(state);
}

void WarpDemo::SetEasyWarpRotationControl(SwApi::WarpAdapter::EasyWarpRotation rotation)
{
    if (m_spWarpEasyControls)
        m_spWarpEasyControls->SetRotationControl(rotation);

}

void WarpDemo::StartShutdown()
{
	// Override StartShutdown to fade out video
    if (m_spWt3Pipeline)
	    m_spWt3Pipeline->StartShutdown();
    else
        CommonApplicationBase::StartShutdown();    
}

void WarpDemo::CaptureInput()
{
    auto spWarpAdapter = m_spWt3Pipeline->GetWarpAdapter();
    if (spWarpAdapter)
{
        auto spWarpAdapterPicture = spWarpAdapter->CapturePicture10();
        if (spWarpAdapterPicture)
        {
            auto spAppToolkitPicture = std::make_shared<AppToolkit::RawRgbImage16>(spWarpAdapterPicture->GetWidth(),
                                                                                   spWarpAdapterPicture->GetHeight(),
                                                                                   spWarpAdapterPicture->GetData());
            GetImageNotifier()->Notify(spAppToolkitPicture);
        }
    }
}

bool WarpDemo::ErrorMessage(const std::string& errorString)
{
    std::cout << errorString << std::endl;
    m_errorStrings.push_back(errorString);
    return false;
}

void WarpDemo::ClearErrorMessage(const std::string& errorString)
{
    auto i = std::find(m_errorStrings.begin(), m_errorStrings.end(), errorString);
    if (i != m_errorStrings.end())
    {
        m_errorStrings.erase(i);
    }
}

void WarpDemo::UiConnected(uint32_t clientId)
{
    if (!m_errorStrings.empty())
    {
        std::string errorString;
        for (auto& message: m_errorStrings)
        {
            errorString += "<br/>";
            errorString += message;
        }
        auto showErrorCB = [errorString, clientId]() {  UiMessage(errorString, nullptr, nullptr, clientId); };
        AddCommand(showErrorCB, 4000);
    }
}
