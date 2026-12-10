/*******************************************************************************
Copyright (C) Altera Corporation

This code and the related documents are Altera copyrighted materials and your
use of them is governed by the express license under which they were provided to
you ("License"). This code and the related documents are provided as is, with no
express or implied warranties other than those that are expressly stated in the
License.
*******************************************************************************/

#include "Si5391Implementation.h"
#include "Si5391.h"

namespace SwApi
{

    std::shared_ptr<ISi5391> ISi5391::Create(Hapi::Hdmi21I2cPtr spHdmi21I2c)
    {
        return std::make_shared<Si5391::Si5391Implementation>(spHdmi21I2c);
    }

    namespace Si5391
    {

        Si5391Implementation::Si5391Implementation(Hapi::Hdmi21I2cPtr spHdmi21I2c)
        : _spHdmi21I2c(spHdmi21I2c)
        {
            set_si5391b_initial(_spHdmi21I2c->GetInstance());
        }

        void Si5391Implementation::Setup()
        {
            if (_spHdmi21I2c)
            {

            }
        }

        bool Si5391Implementation::OutFreqCallback(long freq, unsigned char divider5, unsigned char divider6)
        {
            if (_spHdmi21I2c)
            {
                set_si5391b_out_freq(_spHdmi21I2c->GetInstance(), freq, divider5, divider6);
            }
            return true;
        }
       
    }
}