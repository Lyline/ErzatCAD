find_package(GTest CONFIG REQUIRED)
find_package(cwt-cucumber CONFIG REQUIRED)

add_executable(test_document
    test_document.cpp
)
target_link_libraries(test_document
        PRIVATE
            erzatcad::domain
            GTest::gtest_main
)
add_test(NAME test_document COMMAND test_document)


add_executable(cucumber_domain_smoke
    cucumber_steps.cpp
)
target_link_libraries(cucumber_domain_smoke
    PRIVATE
        erzatcad::domain
        cwt-cucumber::cwt-cucumber
)
add_test(
        NAME cucumber_domain_smoke
        COMMAND cucumber_domain_smoke ${CMAKE_CURRENT_SOURCE_DIR}/features
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# ---- Couverture (OpenCppCoverage, outil natif MSVC) ----
# Cible: cmake --build --preset conan-release --target coverage
find_program(OPENCPPCOVERAGE_EXE OpenCppCoverage
    HINTS "C:/Program Files/OpenCppCoverage"
)
if(OPENCPPCOVERAGE_EXE)
    set(COV_DIR ${CMAKE_BINARY_DIR}/coverage)
    file(TO_NATIVE_PATH ${COV_DIR} COV_DIR_NATIVE)
    file(TO_NATIVE_PATH ${CMAKE_SOURCE_DIR}/domain DOMAIN_DIR_NATIVE)

    add_custom_target(coverage
        COMMAND ${CMAKE_COMMAND} -E make_directory ${COV_DIR}
        # Passe 1: TU -> resultat binaire intermediaire
        COMMAND ${OPENCPPCOVERAGE_EXE}
                --sources ${DOMAIN_DIR_NATIVE}
                --export_type binary:${COV_DIR_NATIVE}\\test_document.cov
                -- $<TARGET_FILE:test_document>
        # Passe 2: BDD, avec agregation du resultat de la passe 1
        COMMAND ${OPENCPPCOVERAGE_EXE}
                --sources ${DOMAIN_DIR_NATIVE}
                --input_coverage ${COV_DIR_NATIVE}\\test_document.cov
                --export_type html:${COV_DIR_NATIVE}\\report
                --export_type cobertura:${COV_DIR_NATIVE}\\coverage.xml
                -- $<TARGET_FILE:cucumber_domain_smoke> ${CMAKE_CURRENT_SOURCE_DIR}/features
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        DEPENDS test_document cucumber_domain_smoke
        COMMENT "Mesure de couverture de domain (OpenCppCoverage)"
        VERBATIM
        USES_TERMINAL
    )
endif()
