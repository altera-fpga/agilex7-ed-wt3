/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once
#include "CommonApplicationBase.h"
#include "HapiOCS.h"
#include "HapiVvpWarp.h"
#include "WebServer.h"
#include "Wt3Pipeline.h"

// Forware declarations:
namespace Hapi { class IHapi; }

class Wt3UiControls;
class WarpFullControls;
class WarpEasyControls;
class TmoControls;
class Lut3dControls;
class WebServer;
class CommandLine;
class NetworkMonitor;


class WarpDemo : public CommonApplicationBase,
                 public Hapi::ILogCallback
{
public:
	WarpDemo(int argument_count, char* argument_array[]);
	~WarpDemo();

	static WarpDemo* Get();
	void StartShutdown() override;

	bool Startup(StartupPhase phase) override;
	bool Shutdown(ShutdownPhase phase) override;
    std::vector<std::string> GetLogMessages() override;
    void UiConnected(uint32_t clientID) override;

    // Receive log message from HAPI system
    void LogMessage(std::string& message) override;

    void UpdateInputParams(const ImageConfig& params);
    void UpdateOutputParams(const ImageConfig& outputConfig,
                            const ResolutionSupport& resolutionSupport);
    void SetOutputSupport(ResolutionSupport resolutionSupport);
    void SetOutputResolutionDropdown(HdmiOutputSetting resolution);
    void CaptureInput();
    bool ErrorMessage(const std::string& errorString);
    void ClearErrorMessage(const std::string& errorString);
    void EnableEasyWarpControls(bool state);
    void SetEasyWarpRotationControl(SwApi::WarpAdapter::EasyWarpRotation rotation);
    std::shared_ptr<CommandLine> GetCommandLine() { return _spCommandLine; }

    // This is only temporary here for the pipeline bringup
    std::pair<uint32_t, uint32_t> _frame_dim;
    uint32_t _we_num;

private:
    std::shared_ptr<Hapi::IHapi>            m_spHapi;
    std::shared_ptr<Wt3UiControls>          m_spWt3Controls;
    std::shared_ptr<WarpFullControls>       m_spWarpControls;
    std::shared_ptr<WarpEasyControls>       m_spWarpEasyControls;
    std::shared_ptr<TmoControls>            m_spTmoControls;
    std::shared_ptr<Lut3dControls>          m_sp3dLutControls;
    bool _extendedControls = false;

    static WarpDemo* m_pInstance;
    std::vector<std::string> m_logMessages;
    std::string m_ipAddress;
    std::vector<std::string> m_errorStrings;

    std::shared_ptr<Wt3Pipeline> m_spWt3Pipeline;
};


