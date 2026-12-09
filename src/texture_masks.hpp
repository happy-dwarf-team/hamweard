#pragma once

#include <cstdint>

namespace hamweard {

// A texture ID's transparency mask is a vector of bits whose words a resize never
// shrinks, and IDs pass from texture to texture as textures load again: the mask
// kept the buffer of the largest texture its ID was ever given. The loader writes
// every bit of the texture after the resize, so a buffer larger than the texture
// needs can go first and the resize makes one of the texture's size.

// The bytes of 32-bit words a mask of `bits` bits needs.
constexpr std::uint64_t mask_bytes_needed(std::uint64_t bits) noexcept {
    return (bits + 31) / 32 * 4;
}

// Whether a mask's buffer of `capacity_bytes` goes before a resize to `bits`.
constexpr bool mask_buffer_too_large(std::uint64_t capacity_bytes, std::uint64_t bits) noexcept {
    return capacity_bytes > mask_bytes_needed(bits);
}

}  // namespace hamweard
