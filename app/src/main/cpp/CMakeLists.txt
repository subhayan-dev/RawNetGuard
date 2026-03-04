cmake_minimum_required(VERSION 3.22.1)

project(rawnetguard)

# ------------------------------------------------------
# OpenSSL paths
# ------------------------------------------------------

set(OPENSSL_ROOT ${CMAKE_SOURCE_DIR}/include/openssl)

set(LIBSSL_PATH   ${OPENSSL_ROOT}/lib/libssl.a)
set(LIBCRYPTO_PATH ${OPENSSL_ROOT}/lib/libcrypto.a)

# ------------------------------------------------------
# Include directories
# ------------------------------------------------------

include_directories(${OPENSSL_ROOT}/include)

# ------------------------------------------------------
# Import OpenSSL static libraries
# ------------------------------------------------------

add_library(ssl STATIC IMPORTED)
set_target_properties(ssl PROPERTIES
        IMPORTED_LOCATION ${LIBSSL_PATH})

add_library(crypto STATIC IMPORTED)
set_target_properties(crypto PROPERTIES
        IMPORTED_LOCATION ${LIBCRYPTO_PATH})

# ------------------------------------------------------
# Source files
# ------------------------------------------------------

set(SRC_FILES
        native-lib.cpp
)

# ------------------------------------------------------
# Create shared library
# ------------------------------------------------------

add_library(${PROJECT_NAME} SHARED
        ${SRC_FILES}
)

# ------------------------------------------------------
# Include directories (project headers)
# ------------------------------------------------------

target_include_directories(${PROJECT_NAME} PRIVATE
        .
        arch
        core
        anti_hook
        net
)

# ------------------------------------------------------
# Link libraries
# ------------------------------------------------------

target_link_libraries(${PROJECT_NAME}
        ssl
        crypto
        android
        log
        z
)
