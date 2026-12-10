/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "HapiItem.h"
#include "intel_hdmi21_tx.h"
#include "intel_hdmi21_tx_io.h"
#include "intel_hdmi21_tx_phy.h"

#include "HapiIntelHdmi21Tx.h"
#include "HapiIntelHdmi21TxPhy.h"

namespace Hapi
{

    class Hdmi21Tx : public HapiItem<int, intel_hdmi21_tx_instance_t, nullptr, {FPGA_CAPABILITY::IntelHDMI21Tx}>
	{
	public:

        Hdmi21Tx( Hdmi21TxPhyPtr hdmi21TxPhy)
        :  m_hdmi21TxPhy{hdmi21TxPhy}
        {
           // this->LogRegisterWrites(true);
        }

        bool InitializeInstance() override
        {
            int rv = intel_hdmi21_tx_init(GetInstance(), this, m_hdmi21TxPhy->GetInstance());
            return rv == 0;
        }

    private:
        Hdmi21TxPhyPtr m_hdmi21TxPhy;
	};

    using Hdmi21TxPtr = std::shared_ptr<Hdmi21Tx>;
    
}