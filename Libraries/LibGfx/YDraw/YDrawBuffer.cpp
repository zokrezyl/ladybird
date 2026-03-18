/*
 * Copyright (c) 2025, the Ladybird developers.
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "YDrawBuffer.h"
#include <AK/ByteString.h>
#include <AK/StringBuilder.h>
#include <cstring>

namespace Gfx::YDraw {

NonnullOwnPtr<YDrawBuffer> YDrawBuffer::create()
{
    return adopt_own(*new YDrawBuffer());
}

void YDrawBuffer::clear()
{
    m_data.clear();
    m_primitive_count = 0;
    m_text_spans.clear();
    m_images.clear();
    m_scene_min_x = 0;
    m_scene_min_y = 0;
    m_scene_max_x = 0;
    m_scene_max_y = 0;
}

u32 YDrawBuffer::allocate_primitive(size_t word_count)
{
    size_t offset = m_data.size();
    m_data.resize(offset + word_count);
    m_primitive_count++;
    return static_cast<u32>(offset);
}

u32 YDrawBuffer::add_circle(u32 layer, float cx, float cy, float r,
                            u32 fill_color, u32 stroke_color,
                            float stroke_width, float round)
{
    constexpr size_t WORD_COUNT = 9; // From ydraw-prim-writer.gen.h
    u32 offset = allocate_primitive(WORD_COUNT);
    yetty::sdf::writeCircle(m_data.data() + offset, layer, cx, cy, r,
                            fill_color, stroke_color, stroke_width, round);
    return offset;
}

u32 YDrawBuffer::add_box(u32 layer, float cx, float cy, float hw, float hh,
                         u32 fill_color, u32 stroke_color,
                         float stroke_width, float round)
{
    constexpr size_t WORD_COUNT = 10;
    u32 offset = allocate_primitive(WORD_COUNT);
    yetty::sdf::writeBox(m_data.data() + offset, layer, cx, cy, hw, hh,
                         fill_color, stroke_color, stroke_width, round);
    return offset;
}

u32 YDrawBuffer::add_segment(u32 layer, float x0, float y0, float x1, float y1,
                             u32 fill_color, u32 stroke_color,
                             float stroke_width, float round)
{
    constexpr size_t WORD_COUNT = 10;
    u32 offset = allocate_primitive(WORD_COUNT);
    yetty::sdf::writeSegment(m_data.data() + offset, layer, x0, y0, x1, y1,
                             fill_color, stroke_color, stroke_width, round);
    return offset;
}

u32 YDrawBuffer::add_bezier2(u32 layer, float x0, float y0, float x1, float y1,
                             float x2, float y2, u32 fill_color, u32 stroke_color,
                             float stroke_width, float round)
{
    constexpr size_t WORD_COUNT = 12;
    u32 offset = allocate_primitive(WORD_COUNT);
    yetty::sdf::writeBezier2(m_data.data() + offset, layer, x0, y0, x1, y1,
                             x2, y2, fill_color, stroke_color, stroke_width, round);
    return offset;
}

u32 YDrawBuffer::add_bezier3(u32 layer, float x0, float y0, float x1, float y1,
                             float x2, float y2, float x3, float y3,
                             u32 fill_color, u32 stroke_color,
                             float stroke_width, float round)
{
    constexpr size_t WORD_COUNT = 14;
    u32 offset = allocate_primitive(WORD_COUNT);
    yetty::sdf::writeBezier3(m_data.data() + offset, layer, x0, y0, x1, y1,
                             x2, y2, x3, y3, fill_color, stroke_color,
                             stroke_width, round);
    return offset;
}

u32 YDrawBuffer::add_triangle(u32 layer, float x0, float y0, float x1, float y1,
                              float x2, float y2, u32 fill_color, u32 stroke_color,
                              float stroke_width, float round)
{
    constexpr size_t WORD_COUNT = 12;
    u32 offset = allocate_primitive(WORD_COUNT);
    yetty::sdf::writeTriangle(m_data.data() + offset, layer, x0, y0, x1, y1,
                              x2, y2, fill_color, stroke_color, stroke_width, round);
    return offset;
}

void YDrawBuffer::add_text_span(TextSpan span)
{
    m_text_spans.append(move(span));
}

void YDrawBuffer::add_image(ImageData image)
{
    // Expand scene bounds to include this image
    float img_max_x = image.x + image.w;
    float img_max_y = image.y + image.h;
    if (image.x < m_scene_min_x) m_scene_min_x = image.x;
    if (image.y < m_scene_min_y) m_scene_min_y = image.y;
    if (img_max_x > m_scene_max_x) m_scene_max_x = img_max_x;
    if (img_max_y > m_scene_max_y) m_scene_max_y = img_max_y;

    m_images.append(move(image));
}

void YDrawBuffer::set_scene_bounds(float min_x, float min_y, float max_x, float max_y)
{
    m_scene_min_x = min_x;
    m_scene_min_y = min_y;
    m_scene_max_x = max_x;
    m_scene_max_y = max_y;
}

// Serialization format (compatible with yetty):
// [magic:4][version:4]
// [primCount:4][totalWords:4][primData...]
// [fontCount:4][fonts...]
// [spanCount:4][spans...]
// [bgColor:4][flags:4][hasSceneBounds:1][minX:4][minY:4][maxX:4][maxY:4]
// V2 additions:
// [imageCount:4][images...]
//   image: [x:4][y:4][w:4][h:4][pixelWidth:4][pixelHeight:4][layer:4][pixelDataLen:4][pixels...]
static constexpr u32 SERIALIZE_MAGIC = 0x59445246; // "YDRF"
static constexpr u32 SERIALIZE_VERSION = 1;

Vector<u8> YDrawBuffer::serialize() const
{
    Vector<u8> out;

    auto write_u32 = [&](u32 v) {
        out.append(static_cast<u8>(v & 0xFF));
        out.append(static_cast<u8>((v >> 8) & 0xFF));
        out.append(static_cast<u8>((v >> 16) & 0xFF));
        out.append(static_cast<u8>((v >> 24) & 0xFF));
    };
    auto write_f32 = [&](float v) {
        u32 bits;
        memcpy(&bits, &v, 4);
        write_u32(bits);
    };
    auto write_u8 = [&](u8 v) {
        out.append(v);
    };
    auto write_bytes = [&](u8 const* data, size_t len) {
        for (size_t i = 0; i < len; i++)
            out.append(data[i]);
    };

    // Magic & version
    write_u32(SERIALIZE_MAGIC);
    write_u32(SERIALIZE_VERSION);

    // Primitives - write as contiguous data
    write_u32(static_cast<u32>(m_primitive_count));
    write_u32(static_cast<u32>(m_data.size()));
    if (!m_data.is_empty()) {
        write_bytes(reinterpret_cast<u8 const*>(m_data.data()),
                    m_data.size() * sizeof(float));
    }

    // Fonts - we don't have font blobs in this simplified version
    write_u32(0);

    // Text spans
    write_u32(static_cast<u32>(m_text_spans.size()));
    for (auto const& s : m_text_spans) {
        write_f32(s.x);
        write_f32(s.y);
        write_f32(s.font_size);
        write_u32(s.color);
        write_u32(s.layer);
        write_u32(0); // fontId - not used in simplified version
        write_f32(0); // rotation - not stored in simplified version

        // Convert codepoints to UTF-8 string for serialization
        StringBuilder sb;
        for (auto cp : s.codepoints)
            sb.append_code_point(cp);
        auto text = sb.to_byte_string();
        write_u32(static_cast<u32>(text.length()));
        write_bytes(reinterpret_cast<u8 const*>(text.characters()), text.length());
    }

    // Scene metadata
    write_u32(0); // bgColor
    write_u32(0); // flags
    write_u8(1);  // hasSceneBounds = true
    write_f32(m_scene_min_x);
    write_f32(m_scene_min_y);
    write_f32(m_scene_max_x);
    write_f32(m_scene_max_y);

    // Images (V2)
    write_u32(static_cast<u32>(m_images.size()));
    for (auto const& img : m_images) {
        write_f32(img.x);
        write_f32(img.y);
        write_f32(img.w);
        write_f32(img.h);
        write_u32(img.pixel_width);
        write_u32(img.pixel_height);
        write_u32(img.layer);
        write_u32(static_cast<u32>(img.pixels.size()));
        write_bytes(img.pixels.data(), img.pixels.size());
    }

    return out;
}

} // namespace Gfx::YDraw
