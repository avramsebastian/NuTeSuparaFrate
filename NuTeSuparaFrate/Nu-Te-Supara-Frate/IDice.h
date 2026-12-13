#pragma once

class IDice
{
public:
    virtual ~IDice() = default;

    virtual int Roll() = 0;
};
