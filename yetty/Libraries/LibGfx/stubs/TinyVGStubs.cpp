/*
 * Yetty TinyVG Stub - minimal stub since TinyVG needs Skia-dependent Path
 */

#include <LibGfx/ImageFormats/TinyVGLoader.h>

namespace Gfx {

bool TinyVGImageDecoderPlugin::sniff(ReadonlyBytes)
{
    return false;  // Never match - TinyVG not supported in yetty
}

ErrorOr<NonnullOwnPtr<ImageDecoderPlugin>> TinyVGImageDecoderPlugin::create(ReadonlyBytes)
{
    return Error::from_string_literal("TinyVG not supported in yetty build");
}

}
