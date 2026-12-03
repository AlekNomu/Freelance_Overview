# ---------------------------------------------------------------- GoogleTest
include(FetchContent)

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    URL_HASH SHA256=40d4ec942217dcc84a9ebe2a68584ada7d4a33a8ee958755763278ea1c5e18ff
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

# ---------------------------------------------------------------- Tests
add_executable(freelance_tests
    main.cpp
    test_activity_validation.cpp
    test_average.cpp
    test_bill_term.cpp
    test_billing_database.cpp
    test_cap.cpp
    test_invoice_vat.cpp
    test_month_charges.cpp
    test_month_revenue.cpp
    test_quarters.cpp
    test_tva.cpp
)

target_link_libraries(freelance_tests PRIVATE
    freelance_core
    GTest::gtest
)

# Discover the tests when CTest runs, so the Qt DLLs only need to be on PATH at test time
gtest_discover_tests(freelance_tests DISCOVERY_MODE PRE_TEST)
