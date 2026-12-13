#pragma once

#include "IDice.h"

#include <queue>
#include <stdexcept>

class MockDice : public IDice
{
public:
    void Enqueue(int value)
    {
        m_values.push(value);
    }

    void EnqueueAll(std::initializer_list<int> values)
    {
        for (int v : values)
        {
            m_values.push(v);
        }
    }

    int Roll() override
    {
        if (m_values.empty())
        {
            throw std::logic_error("MockDice: nu mai sunt valori in coada");
        }
        int value = m_values.front();
        m_values.pop();
        ++m_rollCount;
        return value;
    }

    int GetRollCount() const { return m_rollCount; }
    bool IsEmpty() const { return m_values.empty(); }

private:
    std::queue<int> m_values;
    int m_rollCount = 0;
};
