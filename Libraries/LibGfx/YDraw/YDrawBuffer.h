/*
 * Copyright (c) 2025, the Ladybird developers.
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * YDraw buffer - simplified version for Ladybird integration
 * Based on yetty's ydraw-buffer.h
 */

#pragma once

#include "ydraw-prim-writer.gen.h"
#include "ydraw-types.gen.h"
#include <AK/NonnullOwnPtr.h>
#include <AK/Vector.h>
#include <cstdint>
#include <string>

namespace Gfx::YDraw {

// Text span for deferred text rendering
struct TextSpan {
    float x, y;
    float font_size;
    u32 color;
    u32 layer;
    Vector<u32> codepoints;  // UTF-32 codepoints
    Vector<float> x_offsets; // Per-glyph x offsets (from shaping)
};

// Image data for deferred image rendering
struct ImageData {
    float x, y, w, h;
    u32 pixel_width;
    u32 pixel_height;
    u32 layer;
    Vector<u8> pixels; // RGBA8
};

// YDrawBuffer - accumulates drawing primitives
class YDrawBuffer {
public:
    static NonnullOwnPtr<YDrawBuffer> create();

    // Primitive buffer access
    float* data() { return m_data.data(); }
    float const* data() const { return m_data.data(); }
    size_t size() const { return m_data.size(); }
    size_t primitive_count() const { return m_primitive_count; }

    void clear();

    // Add SDF primitives (uses generated writers)
    u32 add_circle(u32 layer, float cx, float cy, float r,
                   u32 fill_color, u32 stroke_color = 0,
                   float stroke_width = 0, float round = 0);

    u32 add_box(u32 layer, float cx, float cy, float hw, float hh,
                u32 fill_color, u32 stroke_color = 0,
                float stroke_width = 0, float round = 0);

    u32 add_segment(u32 layer, float x0, float y0, float x1, float y1,
                    u32 fill_color, u32 stroke_color = 0,
                    float stroke_width = 0, float round = 0);

    u32 add_bezier2(u32 layer, float x0, float y0, float x1, float y1,
                    float x2, float y2, u32 fill_color, u32 stroke_color = 0,
                    float stroke_width = 0, float round = 0);

    u32 add_bezier3(u32 layer, float x0, float y0, float x1, float y1,
                    float x2, float y2, float x3, float y3,
                    u32 fill_color, u32 stroke_color = 0,
                    float stroke_width = 0, float round = 0);

    u32 add_triangle(u32 layer, float x0, float y0, float x1, float y1,
                     float x2, float y2, u32 fill_color, u32 stroke_color = 0,
                     float stroke_width = 0, float round = 0);

    // Text (accumulated for later processing)
    void add_text_span(TextSpan span);
    Vector<TextSpan> const& text_spans() const { return m_text_spans; }

    // Images (accumulated for later processing)
    void add_image(ImageData image);
    Vector<ImageData> const& images() const { return m_images; }

    // Scene bounds (computed or explicit)
    void set_scene_bounds(float min_x, float min_y, float max_x, float max_y);
    float scene_min_x() const { return m_scene_min_x; }
    float scene_min_y() const { return m_scene_min_y; }
    float scene_max_x() const { return m_scene_max_x; }
    float scene_max_y() const { return m_scene_max_y; }

    // Serialization (wire format compatible with yetty)
    Vector<u8> serialize() const;

private:
    YDrawBuffer() = default;

    u32 allocate_primitive(size_t word_count);

    Vector<float> m_data;
    size_t m_primitive_count { 0 };
    Vector<TextSpan> m_text_spans;
    Vector<ImageData> m_images;

    float m_scene_min_x { 0 };
    float m_scene_min_y { 0 };
    float m_scene_max_x { 0 };
    float m_scene_max_y { 0 };
};

// Color helpers
constexpr u32 rgba(u8 r, u8 g, u8 b, u8 a = 255) {
    return (static_cast<u32>(a) << 24) | (static_cast<u32>(b) << 16)
         | (static_cast<u32>(g) << 8) | static_cast<u32>(r);
}

constexpr u32 rgb(u8 r, u8 g, u8 b) {
    return rgba(r, g, b, 255);
}

} // namespace Gfx::YDraw
