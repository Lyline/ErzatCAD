#pragma once
#include <cstddef>

namespace erzatcad
{
    class Document
    {
        public:
        Document()=default;
        [[nodiscard]] std::size_t objectCount() const noexcept;

        private:
        std::size_t m_objectCount=0;
    };
}