#include <gtest/gtest.h>

#include <erzatcad/document.hpp>

TEST(Document, NewDocumentIsEmpty)
{
    erzatcad::Document document;
    EXPECT_EQ(document.objectCount(), std::size_t{0});
}
