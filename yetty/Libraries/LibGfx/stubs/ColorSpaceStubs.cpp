/*
 * Yetty ColorSpace Implementation - Skia-free stub version
 * Provides minimal ColorSpace functionality without Skia
 */

#include <AK/ByteBuffer.h>
#include <AK/Types.h>
#include <LibGfx/ColorSpace.h>
#include <LibIPC/Decoder.h>
#include <LibIPC/Encoder.h>

namespace Gfx {

namespace Details {

struct ColorSpaceImpl {
    // Empty implementation - no actual color space data in yetty build
    ByteBuffer serialized_data;
};

}

ColorSpace::ColorSpace()
    : m_color_space(make<Details::ColorSpaceImpl>())
{
}

ColorSpace::ColorSpace(ColorSpace const& other)
    : m_color_space(make<Details::ColorSpaceImpl>())
{
    m_color_space->serialized_data = other.m_color_space->serialized_data;
}

ColorSpace& ColorSpace::operator=(ColorSpace const& other)
{
    if (this != &other) {
        m_color_space = make<Details::ColorSpaceImpl>();
        m_color_space->serialized_data = other.m_color_space->serialized_data;
    }
    return *this;
}

ColorSpace::ColorSpace(ColorSpace&& other) = default;
ColorSpace& ColorSpace::operator=(ColorSpace&&) = default;
ColorSpace::~ColorSpace() = default;

ColorSpace::ColorSpace(NonnullOwnPtr<Details::ColorSpaceImpl>&& color_space)
    : m_color_space(move(color_space))
{
}

ErrorOr<ColorSpace> ColorSpace::from_cicp(Media::CodingIndependentCodePoints)
{
    // Stub: just return empty color space
    return ColorSpace {};
}

ErrorOr<ColorSpace> ColorSpace::load_from_icc_bytes(ReadonlyBytes icc_bytes)
{
    // Stub: store the raw ICC bytes for serialization round-trip
    auto impl = make<Details::ColorSpaceImpl>();
    impl->serialized_data = TRY(ByteBuffer::copy(icc_bytes));
    return ColorSpace { move(impl) };
}

}

namespace IPC {

template<>
ErrorOr<void> encode(Encoder& encoder, Gfx::ColorSpace const& color_space)
{
    auto const& data = color_space.m_color_space->serialized_data;
    TRY(encoder.encode<u64>(data.size()));
    if (data.size() > 0)
        TRY(encoder.append(data.bytes().data(), data.size()));
    return {};
}

template<>
ErrorOr<Gfx::ColorSpace> decode(Decoder& decoder)
{
    static constexpr u64 MAX_COLOR_SPACE_SIZE = 1 * MiB;

    auto size = TRY(decoder.decode<u64>());
    if (size == 0)
        return Gfx::ColorSpace {};

    if (size > MAX_COLOR_SPACE_SIZE)
        return Error::from_string_literal("IPC: Color space size exceeds maximum allowed");

    auto buffer = TRY(ByteBuffer::create_uninitialized(size));
    TRY(decoder.decode_into(buffer.bytes()));

    auto impl = make<Gfx::Details::ColorSpaceImpl>();
    impl->serialized_data = move(buffer);
    return Gfx::ColorSpace { move(impl) };
}

}
