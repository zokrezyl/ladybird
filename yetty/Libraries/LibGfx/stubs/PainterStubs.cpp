/*
 * Yetty Painter Stub - minimal implementation without Skia
 */

#include <LibGfx/Painter.h>
#include <LibGfx/Bitmap.h>
#include <LibGfx/ImmutableBitmap.h>
#include <LibGfx/Path.h>
#include <LibGfx/PaintStyle.h>
#include <LibGfx/Filter.h>

namespace Gfx {

class StubPainter final : public Painter {
public:
    explicit StubPainter(NonnullRefPtr<Gfx::Bitmap> bitmap)
        : m_target(move(bitmap))
    {
    }

    ~StubPainter() override = default;

    void clear_rect(Gfx::FloatRect const&, Gfx::Color) override { }
    void fill_rect(Gfx::FloatRect const&, Gfx::Color) override { }

    void draw_bitmap(Gfx::FloatRect const&, Gfx::ImmutableBitmap const&, Gfx::IntRect const&, Gfx::ScalingMode, Optional<Gfx::Filter>, float, Gfx::CompositingAndBlendingOperator) override { }

    void stroke_path(Gfx::Path const&, Gfx::Color, float) override { }
    void stroke_path(Gfx::Path const&, Gfx::Color, float, float, Gfx::CompositingAndBlendingOperator, Gfx::Path::CapStyle, Gfx::Path::JoinStyle, float, Vector<float> const&, float) override { }
    void stroke_path(Gfx::Path const&, Gfx::PaintStyle const&, Optional<Gfx::Filter>, float, float, Gfx::CompositingAndBlendingOperator) override { }
    void stroke_path(Gfx::Path const&, Gfx::PaintStyle const&, Optional<Gfx::Filter>, float, float, Gfx::CompositingAndBlendingOperator, Gfx::Path::CapStyle const&, Gfx::Path::JoinStyle const&, float, Vector<float> const&, float) override { }

    void fill_path(Gfx::Path const&, Gfx::Color, Gfx::WindingRule) override { }
    void fill_path(Gfx::Path const&, Gfx::Color, Gfx::WindingRule, float, Gfx::CompositingAndBlendingOperator) override { }
    void fill_path(Gfx::Path const&, Gfx::PaintStyle const&, Optional<Gfx::Filter>, float, Gfx::CompositingAndBlendingOperator, Gfx::WindingRule) override { }

    void set_transform(Gfx::AffineTransform const&) override { }

    void save() override { }
    void restore() override { }

    void clip(Gfx::Path const&, Gfx::WindingRule) override { }

    void reset() override { }

private:
    NonnullRefPtr<Gfx::Bitmap> m_target;
};

NonnullOwnPtr<Painter> Painter::create(NonnullRefPtr<Gfx::Bitmap> bitmap)
{
    return adopt_own(*new StubPainter(move(bitmap)));
}

Painter::~Painter() = default;

}
