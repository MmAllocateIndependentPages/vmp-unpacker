#pragma once
#include "iat.hxx"

// offline loader
auto initialize_static_imports( const std::vector< std::uint8_t >& packed,
    const std::vector< std::uint8_t >& decompressed, std::uint32_t timeout_ms = 180000 ) -> runtime_image;
