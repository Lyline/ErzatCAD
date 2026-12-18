add_library(erzatcad_domain
    src/document.cpp
)
add_library(erzatcad::domain ALIAS erzatcad_domain)

# Couverture (OpenCppCoverage) : infos de debug meme en Release, uniquement
# sur nos cibles (les deps OCCT/Qt restent sans PDB, on ne les mesure pas).
if(MSVC)
    target_compile_options(erzatcad_domain PRIVATE /Zi)
    target_link_options(erzatcad_domain INTERFACE /DEBUG)
endif()

target_include_directories(erzatcad_domain
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(erzatcad_domain PUBLIC cxx_std_20)

find_package(OpenCASCADE CONFIG REQUIRED)
target_link_libraries(erzatcad_domain
        PUBLIC
            TKernel
        TKMath
        TKG2d
        TKG3d
        TKGeomBase
        TKBRep
        TKGeomAlgo
        TKTopAlgo
        TKPrim
        TKBO
        TKBool
        TKFillet
        TKShHealing
        TKXSBase
        TKDESTEP
)

add_subdirectory(tests)