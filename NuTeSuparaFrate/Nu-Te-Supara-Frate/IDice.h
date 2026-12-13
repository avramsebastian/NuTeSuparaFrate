#pragma once

#include "BoardConstants.h"

class IDice
{
public:
    virtual ~IDice() = default;

    virtual int Roll() = 0;
};
