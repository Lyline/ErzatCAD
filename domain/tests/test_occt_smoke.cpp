#include <gtest/gtest.h>

#include <BRepGProp.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <GProp_GProps.hxx>

TEST(OcctSmoke, BoxVolumeMatchesDimensions)
{
    BRepPrimAPI_MakeBox makeBox(1.0, 2.0, 3.0);
    const TopoDS_Shape box = makeBox.Shape();

    GProp_GProps properties;
    BRepGProp::VolumeProperties(box, properties);

    EXPECT_NEAR(properties.Mass(), 6.0, 1e-9);
}
