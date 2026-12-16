#include <cstddef>
#include <cwt-cucumber/asserts.hpp>
#include <cwt-cucumber/cucumber.hpp>
#include <erzatcad/document.hpp>

namespace
{
    erzatcad::Document current_document;
}

GIVEN(an_empty_document,"un document vide")
{
    current_document = erzatcad::Document();
}

THEN(the_document_is_empty, "le document contient 0 objet")
{
    cuke::equal(current_document.objectCount(), std::size_t{0});
}
