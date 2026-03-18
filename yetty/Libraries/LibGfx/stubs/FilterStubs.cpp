/*
 * Yetty Filter Stub - minimal implementation without Skia
 */

#include <LibGfx/Filter.h>

namespace Gfx {

struct FilterImpl {
    // Empty stub implementation
};

Filter::Filter(NonnullOwnPtr<FilterImpl>&& impl)
    : m_impl(move(impl))
{
}

Filter::Filter(Filter const& other)
    : m_impl(make<FilterImpl>())
{
}

Filter& Filter::operator=(Filter const&)
{
    return *this;
}

Filter::~Filter() = default;

FilterImpl const& Filter::impl() const
{
    return *m_impl;
}

static Filter make_stub_filter()
{
    return Filter::flood(Color::Transparent, 0.0f);
}

Filter Filter::arithmetic(Optional<Filter const&>, Optional<Filter const&>, float, float, float, float)
{
    return make_stub_filter();
}

Filter Filter::compose(Filter const&, Filter const&)
{
    return make_stub_filter();
}

Filter Filter::blend(Optional<Filter const&>, Optional<Filter const&>, CompositingAndBlendingOperator)
{
    return make_stub_filter();
}

Filter Filter::flood(Gfx::Color, float)
{
    auto impl = make<FilterImpl>();
    return Filter(move(impl));
}

Filter Filter::displacement_map(Optional<Filter const&>, Optional<Filter const&>, float, ChannelSelector, ChannelSelector)
{
    return make_stub_filter();
}

Filter Filter::drop_shadow(float, float, float, Gfx::Color, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::blur(float, float, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::color(ColorFilterType, float, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::color_matrix(float[20], Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::color_table(Optional<ReadonlyBytes>, Optional<ReadonlyBytes>, Optional<ReadonlyBytes>, Optional<ReadonlyBytes>, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::saturate(float, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::hue_rotate(float, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::image(Gfx::ImmutableBitmap const&, Gfx::IntRect const&, Gfx::IntRect const&, Gfx::ScalingMode)
{
    return make_stub_filter();
}

Filter Filter::merge(Vector<Optional<Filter>> const&)
{
    return make_stub_filter();
}

Filter Filter::offset(float, float, Optional<Filter const&>)
{
    return make_stub_filter();
}

Filter Filter::erode(float, float, Optional<Filter> const&)
{
    return make_stub_filter();
}

Filter Filter::dilate(float, float, Optional<Filter> const&)
{
    return make_stub_filter();
}

Filter Filter::turbulence(TurbulenceType, float, float, i32, float, Gfx::IntSize const&)
{
    return make_stub_filter();
}

}
