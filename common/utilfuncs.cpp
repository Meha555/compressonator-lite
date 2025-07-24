//=====================================================================
// Copyright 2020-2024 (c), Advanced Micro Devices, Inc. All rights reserved.
// Copyright 2008 (c), ATI Technologies Inc. All rights reserved.
//=====================================================================
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files(the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and / or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions :
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//
// UtilFuncs.cpp : Source file for utility functions
//

#include "utilfuncs.h"

#ifndef ASSERT
#include <assert.h>
#define ASSERT assert
#endif  // !ASSERT

#ifdef _WIN32
#pragma warning(disable : 4201)  //nameless struct/union
#endif

void SwizzleBytes(void* src, unsigned long numBytes)
{
    unsigned char tmp[8];  // large enough to hold a double
    unsigned long max, i;

    ASSERT(src);
    if ((numBytes == 0) || (numBytes == 1) || (numBytes > 8))
        return;

    char* pSrc = (char*)src;
    max        = numBytes - 1;
    for (i = 0; i < numBytes; i++)
        tmp[(max - i)] = pSrc[i];

    for (i = 0; i < numBytes; i++)
        pSrc[i] = tmp[i];
}

float HalfToFloat(uint16_t h)
{
    union FP32
    {
        uint32_t u;
        float    f;
        struct
        {
            unsigned Mantissa : 23;
            unsigned Exponent : 8;
            unsigned Sign : 1;
        };
    };

    const FP32 magic      = {(254 - 15) << 23};
    const FP32 was_infnan = {(127 + 16) << 23};

    FP32 o;
    o.u = (h & 0x7fff) << 13;  // exponent/mantissa bits
    o.f *= magic.f;            // exponent adjust
    if (o.f >= was_infnan.f)   // check Inf/NaN
        o.u |= 255 << 23;
    o.u |= (h & 0x8000) << 16;  // sign bit
    return o.f;
}
