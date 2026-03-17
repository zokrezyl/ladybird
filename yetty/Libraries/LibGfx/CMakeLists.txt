# LibGfx for Yetty - NO Skia, only YDraw

set(LIBGFX_DIR "${LADYBIRD_SOURCE_DIR}/Libraries/LibGfx")

set(SOURCES
    # Core types (KEEP)
    ${LIBGFX_DIR}/AffineTransform.cpp
    ${LIBGFX_DIR}/Color.cpp
    ${LIBGFX_DIR}/Point.cpp
    ${LIBGFX_DIR}/Rect.cpp
    ${LIBGFX_DIR}/Size.cpp
    ${LIBGFX_DIR}/Triangle.cpp
    ${LIBGFX_DIR}/Path.cpp
    ${LIBGFX_DIR}/PaintStyle.cpp
    ${LIBGFX_DIR}/TextLayout.cpp
    ${LIBGFX_DIR}/Palette.cpp
    ${LIBGFX_DIR}/SystemTheme.cpp

    # Bitmap support (minimal - needed for some APIs)
    ${LIBGFX_DIR}/Bitmap.cpp
    ${LIBGFX_DIR}/ImmutableBitmap.cpp
    ${LIBGFX_DIR}/ShareableBitmap.cpp
    ${LIBGFX_DIR}/BitmapSequence.cpp
    ${LIBGFX_DIR}/CMYKBitmap.cpp
    ${LIBGFX_DIR}/ColorSpace.cpp

    # YDraw (KEEP - our rendering)
    ${LIBGFX_DIR}/YDraw/YDrawBuffer.cpp

    # Font support (needed for text metrics)
    ${LIBGFX_DIR}/Font/Font.cpp
    ${LIBGFX_DIR}/Font/FontData.cpp
    ${LIBGFX_DIR}/Font/FontDatabase.cpp
    ${LIBGFX_DIR}/Font/FontSupport.cpp
    ${LIBGFX_DIR}/Font/PathFontProvider.cpp
    ${LIBGFX_DIR}/Font/Typeface.cpp
    ${LIBGFX_DIR}/Font/WOFF/Loader.cpp
    ${LIBGFX_DIR}/Font/WOFF2/Loader.cpp
    ${LIBGFX_DIR}/FontCascadeList.cpp

    # Minimal graphics
    ${LIBGFX_DIR}/VectorGraphic.cpp
    ${LIBGFX_DIR}/GradientPainting.cpp
    ${LIBGFX_DIR}/Cursor.cpp

    # We need these for now until yetty handles images natively
    ${LIBGFX_DIR}/ImageFormats/ImageDecoder.cpp
    ${LIBGFX_DIR}/ImageFormats/PNGLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/PNGWriter.cpp
    ${LIBGFX_DIR}/ImageFormats/JPEGLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/GIFLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/BMPLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/ICOLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/WebPLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/WebPSharedLossless.cpp

    # EXCLUDED - Skia:
    # ${LIBGFX_DIR}/PainterSkia.cpp
    # ${LIBGFX_DIR}/PathSkia.cpp
    # ${LIBGFX_DIR}/SkiaBackendContext.cpp
    # ${LIBGFX_DIR}/SkiaUtils.cpp
    # ${LIBGFX_DIR}/Font/TypefaceSkia.cpp
    # ${LIBGFX_DIR}/PaintingSurface.cpp  # Skia-dependent
    # ${LIBGFX_DIR}/Filter.cpp           # Skia-dependent
    # ${LIBGFX_DIR}/VulkanContext.cpp
)

add_library(LibGfx STATIC ${SOURCES})
add_library(Lagom::gfx ALIAS LibGfx)

target_include_directories(LibGfx PUBLIC
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Libraries
)

target_compile_definitions(LibGfx PUBLIC YDRAW_RENDERING_ONLY)

# Dependencies
target_link_libraries(LibGfx PUBLIC
    AK
    LibCore
    LibCompress
    LibCrypto
    LibFileSystem
    LibTextCodec
    LibIPC
    LibUnicode
)

# Third-party (minimal set)
find_package(PkgConfig REQUIRED)
pkg_check_modules(WOFF2 REQUIRED IMPORTED_TARGET libwoff2dec)
find_package(JPEG REQUIRED)
find_package(PNG REQUIRED)
find_package(WebP REQUIRED)
find_package(harfbuzz REQUIRED)

target_link_libraries(LibGfx PRIVATE
    PkgConfig::WOFF2
    JPEG::JPEG
    PNG::PNG
    WebP::webp
    WebP::webpdecoder
    WebP::webpdemux
    harfbuzz
)
