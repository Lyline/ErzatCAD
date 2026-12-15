#include <cstddef>

#include <cwt-cucumber/asserts.hpp>
#include <cwt-cucumber/cucumber.hpp>

#include <erzatcad/document.hpp>

namespace {

erzatcad::Document currentDocument;

}

GIVEN(an_empty_document, "an empty document")
{
    currentDocument = erzatcad::Document{};
}

THEN(the_document_is_empty, "the document contains 0 objects")
{
    cuke::equal(currentDocument.objectCount(), std::size_t{0});
}
