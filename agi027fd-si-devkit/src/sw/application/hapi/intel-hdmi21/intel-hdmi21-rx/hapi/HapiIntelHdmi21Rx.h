/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

//--------------------------------------------------------------------------
//!
//! @brief HDMI 2.1 Rx class definitions
//!
//! @file HapiIntelHdmi21Rx.h
//!
//! @class HapiIntelHdmi21Rx
//!
//--------------------------------------------------------------------------

#pragma once

#include "intel_hdmi21_rx.h"
#include "HapiItem.h"
#include "HapiIntelHdmi21RxPhy.h"


namespace Hapi
{
    //----------------------------------------------------------------------
    //!
    //! @brief Hdmi21Rx - Class definiont for the HDMI 2.1 Rx
    //!
    //----------------------------------------------------------------------
    class Hdmi21Rx : public HapiItem<int, intel_hdmi21_rx_instance_t, nullptr, {FPGA_CAPABILITY::IntelHDMI21Rx,"hdmi_rx"}>
	{
	public:

        //----------------------------------------------------------------------
        //!
        //! @brief Hdmi21Rx - Class constructor
        //!
        //! @pre - The RX Phy has already been constructed
        //!
        //! @param[in] hdmi21RxPhy - Hdmi21RxPhyPtr - Point to the RX Phy call
        //!
        //----------------------------------------------------------------------
        Hdmi21Rx( Hdmi21RxPhyPtr hdmi21RxPhy)
        :  _hdmi21RxPhy{hdmi21RxPhy}
        {
        }

        //----------------------------------------------------------------------
        //!
        //! @brief InitializeInstance - Implemtation to call the driver initialisation
        //!
        //! @return bool - The result of calling InitializeInstance 
        //! @retval true - Initialization was successful
        //! @retval false - Initialization failed
        //!
        //----------------------------------------------------------------------
        bool InitializeInstance() override
        {
            int rv = intel_hdmi21_rx_init(GetInstance(), this, _hdmi21RxPhy->GetInstance());
            return rv == 0;
        }

    private:
        Hdmi21RxPhyPtr _hdmi21RxPhy;  //!< Point to Rx Phy instance
    };

    using Hdmi21RxPtr = std::shared_ptr<Hdmi21Rx>;
    
}