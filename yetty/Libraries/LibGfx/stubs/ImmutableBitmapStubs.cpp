/*
 * Yetty ImmutableBitmap Stub - minimal implementation without Skia
 */

#include <LibGfx/ImmutableBitmap.h>
#include <LibGfx/Bitmap.h>

namespace Gfx {

StringView export_format_name(ExportFormat format)
{
    switch (format) {
#define ENUMERATE_EXPORT_FORMAT(format) \
    case Gfx::ExportFormat::format:     \
        return #format##sv;
        ENUMERATE_EXPORT_FORMATS(ENUMERATE_EXPORT_FORMAT)
#undef ENUMERATE_EXPORT_FORMAT
    }
    VERIFY_NOT_REACHED();
}

struct ImmutableBitmapImpl {
    RefPtr<Gfx::Bitmap> bitmap;
    ColorSpace color_space;
    AlphaType alpha_type { AlphaType::Premultiplied };
};

NonnullRefPtr<ImmutableBitmap> ImmutableBitmap::create(NonnullRefPtr<Bitmap> bitmap, ColorSpace color_space)
{
    return create(bitmap, bitmap->alpha_type(), move(color_space));
}

NonnullRefPtr<ImmutableBitmap> ImmutableBitmap::create(NonnullRefPtr<Bitmap> bitmap, AlphaType alpha_type, ColorSpace color_space)
{
    auto impl = make<ImmutableBitmapImpl>();
    impl->bitmap = move(bitmap);
    impl->color_space = move(color_space);
    impl->alpha_type = alpha_type;
    return adopt_ref(*new ImmutableBitmap(move(impl)));
}

NonnullRefPtr<ImmutableBitmap> ImmutableBitmap::create_snapshot_from_painting_surface(NonnullRefPtr<PaintingSurface>)
{
    // Stub - create empty bitmap
    auto bitmap = MUST(Bitmap::create(BitmapFormat::BGRA8888, { 1, 1 }));
    return create(bitmap);
}

ErrorOr<NonnullRefPtr<ImmutableBitmap>> ImmutableBitmap::create_from_yuv(NonnullOwnPtr<YUVData>)
{
    return Error::from_string_literal("YUV not supported in yetty build");
}

ImmutableBitmap::ImmutableBitmap(NonnullOwnPtr<ImmutableBitmapImpl> impl)
    : m_impl(move(impl))
{
}

ImmutableBitmap::~ImmutableBitmap() = default;

bool ImmutableBitmap::is_yuv_backed() const
{
    return false;
}

bool ImmutableBitmap::ensure_sk_image(SkiaBackendContext&) const
{
    return false;
}

int ImmutableBitmap::width() const
{
    return m_impl->bitmap ? m_impl->bitmap->width() : 0;
}

int ImmutableBitmap::height() const
{
    return m_impl->bitmap ? m_impl->bitmap->height() : 0;
}

IntRect ImmutableBitmap::rect() const
{
    return { {}, size() };
}

IntSize ImmutableBitmap::size() const
{
    return { width(), height() };
}

AlphaType ImmutableBitmap::alpha_type() const
{
    return m_impl->alpha_type;
}

SkImage const* ImmutableBitmap::sk_image() const
{
    return nullptr;
}

ErrorOr<BitmapExportResult> ImmutableBitmap::export_to_byte_buffer(ExportFormat, int, Optional<int>, Optional<int>) const
{
    return Error::from_string_literal("export_to_byte_buffer not implemented in yetty build");
}

Color ImmutableBitmap::get_pixel(int x, int y) const
{
    if (m_impl->bitmap)
        return m_impl->bitmap->get_pixel(x, y);
    return Color::Black;
}

RefPtr<Bitmap const> ImmutableBitmap::bitmap() const
{
    return m_impl->bitmap;
}

void ImmutableBitmap::lock_context()
{
}

void ImmutableBitmap::unlock_context()
{
}

}
