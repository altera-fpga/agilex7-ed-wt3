/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#pragma once

#include "HapiIntelHdmi21I2cCommon.h"

#include <filesystem>


namespace SwApi
{
    class ISi5391
    {
    public:
        static std::shared_ptr<ISi5391> Create(Hapi::Hdmi21I2cPtr spHdmi21I2c);
        virtual ~ISi5391() {}

        // ISi5391 interface
        virtual void Setup() = 0;
        virtual bool OutFreqCallback(long freq, unsigned char divider5, unsigned char divider6) = 0;
    };
 
}
