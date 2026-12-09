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

// MSVC's allocator gives a buffer of this many bytes or more from a larger block, aligned to 32
// bytes, with the block's start stored in the 8 bytes before the buffer. Its delete frees that
// start, and so must Hamweard: freeing the buffer itself corrupts the heap (hamweard#152, the
// game crashed at its start with 0xC0000374). The loader's own delete of a mask does the same.
constexpr std::uint64_t mask_big_buffer = 0x1000;

// Whether `shift`, the bytes from a big buffer's block start to the buffer, is one the allocator
// writes (its own check: 8 to 8 + 31); any other means the buffer is not laid out as known.
constexpr bool mask_block_shift_valid(std::uint64_t shift) noexcept {
    return shift >= 8 && shift - 8 <= 0x1F;
}

}  // namespace hamweard
