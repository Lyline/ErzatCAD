#include "erzatcad/document.hpp"

namespace erzatcad
{
    std::size_t Document::objectCount() const noexcept
    {
       return m_objectCount;
    }
}