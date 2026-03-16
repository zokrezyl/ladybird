/*
 * Copyright (c) 2025, the Ladybird developers.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <LibGfx/Bitmap.h>
#include <LibGfx/ImmutableBitmap.h>
#include <LibGfx/PaintingSurface.h>
#include <LibGfx/Path.h>
#include <LibGfx/PathSkia.h>
#include <LibWeb/Painting/DisplayListPlayerYDraw.h>
#include <core/SkPath.h>

namespace Web::Painting {

DisplayListPlayerYDraw::DisplayListPlayerYDraw()
    : m_buffer(Gfx::YDraw::YDrawBuffer::create())
{
}

DisplayListPlayerYDraw::~DisplayListPlayerYDraw() = default;

u32 DisplayListPlayerYDraw::color_to_rgba(Gfx::Color const& color)
{
    return Gfx::YDraw::rgba(color.red(), color.green(), color.blue(), color.alpha());
}

void DisplayListPlayerYDraw::flush()
{
    // Nothing to flush for YDraw - buffer is collected at the end
}

void DisplayListPlayerYDraw::draw_glyph_run(DrawGlyphRun const& command)
{
    auto const& glyph_run = *command.glyph_run;
    auto const& glyphs = glyph_run.glyphs();

    if (glyphs.is_empty())
        return;

    Gfx::YDraw::TextSpan span;
    span.x = command.translation.x() + m_translation.x();
    span.y = command.translation.y() + m_translation.y();
    span.font_size = glyph_run.font().pixel_size();
    span.color = color_to_rgba(command.color);
    span.layer = m_current_layer;

    span.codepoints.ensure_capacity(glyphs.size());
    span.x_offsets.ensure_capacity(glyphs.size());

    for (auto const& glyph : glyphs) {
        span.codepoints.append(glyph.codepoint);
        span.x_offsets.append(glyph.position.x());
    }

    m_buffer->add_text_span(move(span));
}

void DisplayListPlayerYDraw::fill_rect(FillRect const& command)
{
    auto rect = command.rect.to_type<float>();
    float cx = rect.x() + rect.width() / 2 + m_translation.x();
    float cy = rect.y() + rect.height() / 2 + m_translation.y();
    float hw = rect.width() / 2;
    float hh = rect.height() / 2;

    m_buffer->add_box(m_current_layer, cx, cy, hw, hh,
        color_to_rgba(command.color), 0, 0, 0);
}

void DisplayListPlayerYDraw::draw_scaled_immutable_bitmap(DrawScaledImmutableBitmap const& command)
{
    auto const& immutable_bitmap = *command.bitmap;
    auto underlying_bitmap = immutable_bitmap.bitmap();

    // Skip YUV-backed bitmaps for now
    if (!underlying_bitmap)
        return;

    auto rect = command.dst_rect.to_type<float>();

    Gfx::YDraw::ImageData image;
    image.x = rect.x() + m_translation.x();
    image.y = rect.y() + m_translation.y();
    image.w = rect.width();
    image.h = rect.height();
    image.pixel_width = underlying_bitmap->width();
    image.pixel_height = underlying_bitmap->height();
    image.layer = m_current_layer;

    // Copy pixels row by row (assuming BGRA format, convert to RGBA)
    int width = underlying_bitmap->width();
    int height = underlying_bitmap->height();
    size_t pixel_count = static_cast<size_t>(width) * static_cast<size_t>(height);
    image.pixels.resize(pixel_count * 4);

    for (int y = 0; y < height; ++y) {
        auto const* src = underlying_bitmap->scanline_u8(y);
        u8* dst = image.pixels.data() + y * width * 4;
        for (int x = 0; x < width; ++x) {
            // BGRA -> RGBA
            dst[x * 4 + 0] = src[x * 4 + 2]; // R
            dst[x * 4 + 1] = src[x * 4 + 1]; // G
            dst[x * 4 + 2] = src[x * 4 + 0]; // B
            dst[x * 4 + 3] = src[x * 4 + 3]; // A
        }
    }

    m_buffer->add_image(move(image));
}

void DisplayListPlayerYDraw::draw_repeated_immutable_bitmap(DrawRepeatedImmutableBitmap const& command)
{
    // For now, treat as single image (TODO: handle repeat)
    draw_scaled_immutable_bitmap({
        .dst_rect = command.dst_rect,
        .clip_rect = command.clip_rect,
        .bitmap = command.bitmap,
        .scaling_mode = command.scaling_mode,
    });
}

void DisplayListPlayerYDraw::draw_external_content(DrawExternalContent const&)
{
    // External content not supported in YDraw mode
}

void DisplayListPlayerYDraw::add_clip_rect(AddClipRect const&)
{
    // TODO: Implement clipping
}

void DisplayListPlayerYDraw::save(Save const&)
{
    // TODO: Save transform state
}

void DisplayListPlayerYDraw::save_layer(SaveLayer const&)
{
    // TODO: Layer support
}

void DisplayListPlayerYDraw::restore(Restore const&)
{
    // TODO: Restore transform state
}

void DisplayListPlayerYDraw::translate(Translate const& command)
{
    m_translation.translate_by(command.delta.to_type<float>());
}

void DisplayListPlayerYDraw::paint_linear_gradient(PaintLinearGradient const&)
{
    // TODO: Implement gradients
}

void DisplayListPlayerYDraw::paint_outer_box_shadow(PaintOuterBoxShadow const&)
{
    // TODO: Implement shadows
}

void DisplayListPlayerYDraw::paint_inner_box_shadow(PaintInnerBoxShadow const&)
{
    // TODO: Implement shadows
}

void DisplayListPlayerYDraw::paint_text_shadow(PaintTextShadow const&)
{
    // TODO: Implement text shadows
}

void DisplayListPlayerYDraw::fill_rect_with_rounded_corners(FillRectWithRoundedCorners const& command)
{
    auto rect = command.rect.to_type<float>();
    float cx = rect.x() + rect.width() / 2 + m_translation.x();
    float cy = rect.y() + rect.height() / 2 + m_translation.y();
    float hw = rect.width() / 2;
    float hh = rect.height() / 2;

    // Average corner radius for the SDF round parameter
    float avg_radius = (command.corner_radii.top_left.horizontal_radius
                         + command.corner_radii.top_right.horizontal_radius
                         + command.corner_radii.bottom_left.horizontal_radius
                         + command.corner_radii.bottom_right.horizontal_radius)
        / 4.0f;

    m_buffer->add_box(m_current_layer, cx, cy, hw, hh,
        color_to_rgba(command.color), 0, 0, avg_radius);
}

void DisplayListPlayerYDraw::fill_path(FillPath const& command)
{
    // Convert path to YDraw primitives by iterating over SkPath segments
    auto const& path = command.path;
    auto const& path_impl = static_cast<Gfx::PathImplSkia const&>(path.impl());
    auto const& sk_path = path_impl.sk_path();

    u32 fill_color = 0;
    if (command.paint_style_or_color.has<Color>()) {
        fill_color = color_to_rgba(command.paint_style_or_color.get<Color>());
    }

    SkPath::Iter iter(sk_path, false);
    SkPoint pts[4];
    SkPath::Verb verb;

    SkPoint current_point = { 0, 0 };

    while ((verb = iter.next(pts)) != SkPath::kDone_Verb) {
        switch (verb) {
        case SkPath::kMove_Verb:
            current_point = pts[0];
            break;

        case SkPath::kLine_Verb:
            m_buffer->add_segment(m_current_layer,
                pts[0].x() + m_translation.x(), pts[0].y() + m_translation.y(),
                pts[1].x() + m_translation.x(), pts[1].y() + m_translation.y(),
                fill_color, 0, 1.0f, 0);
            current_point = pts[1];
            break;

        case SkPath::kQuad_Verb:
            m_buffer->add_bezier2(m_current_layer,
                pts[0].x() + m_translation.x(), pts[0].y() + m_translation.y(),
                pts[1].x() + m_translation.x(), pts[1].y() + m_translation.y(),
                pts[2].x() + m_translation.x(), pts[2].y() + m_translation.y(),
                fill_color, 0, 1.0f, 0);
            current_point = pts[2];
            break;

        case SkPath::kCubic_Verb:
            m_buffer->add_bezier3(m_current_layer,
                pts[0].x() + m_translation.x(), pts[0].y() + m_translation.y(),
                pts[1].x() + m_translation.x(), pts[1].y() + m_translation.y(),
                pts[2].x() + m_translation.x(), pts[2].y() + m_translation.y(),
                pts[3].x() + m_translation.x(), pts[3].y() + m_translation.y(),
                fill_color, 0, 1.0f, 0);
            current_point = pts[3];
            break;

        case SkPath::kConic_Verb:
            // Conic sections are approximated - for now skip
            current_point = pts[2];
            break;

        case SkPath::kClose_Verb:
            // Close path - nothing to emit
            break;

        case SkPath::kDone_Verb:
            break;
        }
    }
}

void DisplayListPlayerYDraw::stroke_path(StrokePath const& command)
{
    auto const& path = command.path;
    auto const& path_impl = static_cast<Gfx::PathImplSkia const&>(path.impl());
    auto const& sk_path = path_impl.sk_path();

    u32 stroke_color = 0;
    if (command.paint_style_or_color.has<Color>()) {
        stroke_color = color_to_rgba(command.paint_style_or_color.get<Color>());
    }

    float stroke_width = command.thickness;

    SkPath::Iter iter(sk_path, false);
    SkPoint pts[4];
    SkPath::Verb verb;

    while ((verb = iter.next(pts)) != SkPath::kDone_Verb) {
        switch (verb) {
        case SkPath::kMove_Verb:
            break;

        case SkPath::kLine_Verb:
            m_buffer->add_segment(m_current_layer,
                pts[0].x() + m_translation.x(), pts[0].y() + m_translation.y(),
                pts[1].x() + m_translation.x(), pts[1].y() + m_translation.y(),
                0, stroke_color, stroke_width, 0);
            break;

        case SkPath::kQuad_Verb:
            m_buffer->add_bezier2(m_current_layer,
                pts[0].x() + m_translation.x(), pts[0].y() + m_translation.y(),
                pts[1].x() + m_translation.x(), pts[1].y() + m_translation.y(),
                pts[2].x() + m_translation.x(), pts[2].y() + m_translation.y(),
                0, stroke_color, stroke_width, 0);
            break;

        case SkPath::kCubic_Verb:
            m_buffer->add_bezier3(m_current_layer,
                pts[0].x() + m_translation.x(), pts[0].y() + m_translation.y(),
                pts[1].x() + m_translation.x(), pts[1].y() + m_translation.y(),
                pts[2].x() + m_translation.x(), pts[2].y() + m_translation.y(),
                pts[3].x() + m_translation.x(), pts[3].y() + m_translation.y(),
                0, stroke_color, stroke_width, 0);
            break;

        case SkPath::kConic_Verb:
        case SkPath::kClose_Verb:
        case SkPath::kDone_Verb:
            break;
        }
    }
}

void DisplayListPlayerYDraw::draw_ellipse(DrawEllipse const& command)
{
    auto rect = command.rect.to_type<float>();
    float cx = rect.x() + rect.width() / 2 + m_translation.x();
    float cy = rect.y() + rect.height() / 2 + m_translation.y();
    float r = (rect.width() + rect.height()) / 4; // Average radius

    m_buffer->add_circle(m_current_layer, cx, cy, r,
        0, color_to_rgba(command.color), command.thickness, 0);
}

void DisplayListPlayerYDraw::fill_ellipse(FillEllipse const& command)
{
    auto rect = command.rect.to_type<float>();
    float cx = rect.x() + rect.width() / 2 + m_translation.x();
    float cy = rect.y() + rect.height() / 2 + m_translation.y();
    float r = (rect.width() + rect.height()) / 4; // Average radius

    m_buffer->add_circle(m_current_layer, cx, cy, r,
        color_to_rgba(command.color), 0, 0, 0);
}

void DisplayListPlayerYDraw::draw_line(DrawLine const& command)
{
    float x0 = command.from.x() + m_translation.x();
    float y0 = command.from.y() + m_translation.y();
    float x1 = command.to.x() + m_translation.x();
    float y1 = command.to.y() + m_translation.y();

    m_buffer->add_segment(m_current_layer, x0, y0, x1, y1,
        0, color_to_rgba(command.color), command.thickness, 0);
}

void DisplayListPlayerYDraw::apply_backdrop_filter(ApplyBackdropFilter const&)
{
    // TODO: Backdrop filters not supported
}

void DisplayListPlayerYDraw::draw_rect(DrawRect const& command)
{
    auto rect = command.rect.to_type<float>();
    float cx = rect.x() + rect.width() / 2 + m_translation.x();
    float cy = rect.y() + rect.height() / 2 + m_translation.y();
    float hw = rect.width() / 2;
    float hh = rect.height() / 2;

    // Draw as stroked box
    m_buffer->add_box(m_current_layer, cx, cy, hw, hh,
        0, color_to_rgba(command.color), 1.0f, 0);
}

void DisplayListPlayerYDraw::paint_radial_gradient(PaintRadialGradient const&)
{
    // TODO: Gradients
}

void DisplayListPlayerYDraw::paint_conic_gradient(PaintConicGradient const&)
{
    // TODO: Gradients
}

void DisplayListPlayerYDraw::add_rounded_rect_clip(AddRoundedRectClip const&)
{
    // TODO: Clipping
}

void DisplayListPlayerYDraw::paint_scrollbar(PaintScrollBar const& command)
{
    // Draw scrollbar track
    auto track_rect = command.gutter_rect.to_type<float>();
    float track_cx = track_rect.x() + track_rect.width() / 2 + m_translation.x();
    float track_cy = track_rect.y() + track_rect.height() / 2 + m_translation.y();
    m_buffer->add_box(m_current_layer, track_cx, track_cy,
        track_rect.width() / 2, track_rect.height() / 2,
        color_to_rgba(command.track_color), 0, 0, 0);

    // Draw scrollbar thumb
    auto thumb_rect = command.thumb_rect.to_type<float>();
    float thumb_cx = thumb_rect.x() + thumb_rect.width() / 2 + m_translation.x();
    float thumb_cy = thumb_rect.y() + thumb_rect.height() / 2 + m_translation.y();
    float round = AK::min(thumb_rect.width(), thumb_rect.height()) / 2;
    m_buffer->add_box(m_current_layer, thumb_cx, thumb_cy,
        thumb_rect.width() / 2, thumb_rect.height() / 2,
        color_to_rgba(command.thumb_color), 0, 0, round);
}

void DisplayListPlayerYDraw::paint_nested_display_list(PaintNestedDisplayList const&)
{
    // TODO: Handle nested display lists
}

void DisplayListPlayerYDraw::apply_effects(ApplyEffects const&)
{
    // TODO: Effects
}

void DisplayListPlayerYDraw::apply_transform(Gfx::FloatPoint, Gfx::FloatMatrix4x4 const&)
{
    // TODO: Full transform support
}

void DisplayListPlayerYDraw::add_clip_path(Gfx::Path const&)
{
    // TODO: Clipping
}

bool DisplayListPlayerYDraw::would_be_fully_clipped_by_painter(Gfx::IntRect) const
{
    // For now, never clip
    return false;
}

}
