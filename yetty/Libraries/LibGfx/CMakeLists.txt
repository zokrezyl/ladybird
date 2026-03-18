# LibGfx for Yetty - Minimal: images, shapes only
# NO Skia, NO SVG, NO video

set(LIBGFX_DIR "${LADYBIRD_SOURCE_DIR}/Libraries/LibGfx")

set(SOURCES
    # Core types (shapes, colors)
    ${LIBGFX_DIR}/AffineTransform.cpp
    ${LIBGFX_DIR}/Color.cpp
    ${LIBGFX_DIR}/Point.cpp
    ${LIBGFX_DIR}/Rect.cpp
    ${LIBGFX_DIR}/Size.cpp
    ${LIBGFX_DIR}/Triangle.cpp
    ${LIBGFX_DIR}/PaintStyle.cpp
    ${LIBGFX_DIR}/Palette.cpp
    ${LIBGFX_DIR}/SystemTheme.cpp
    ${LIBGFX_DIR}/GradientPainting.cpp
    ${LIBGFX_DIR}/Cursor.cpp

    # Bitmap basics (Skia-free)
    ${LIBGFX_DIR}/BitmapSequence.cpp
    ${LIBGFX_DIR}/CMYKBitmap.cpp
    ${LIBGFX_DIR}/ShareableBitmap.cpp
    # Yetty stubs for Skia-dependent functions
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/BitmapStubs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/ColorSpaceStubs.cpp

    # YDraw (our rendering)
    ${LIBGFX_DIR}/YDraw/YDrawBuffer.cpp

    # Font support (Skia-free parts only)
    ${LIBGFX_DIR}/Font/FontData.cpp
    ${LIBGFX_DIR}/Font/FontSupport.cpp
    ${LIBGFX_DIR}/Font/PathFontProvider.cpp
    ${LIBGFX_DIR}/Font/WOFF/Loader.cpp
    ${LIBGFX_DIR}/Font/WOFF2/Loader.cpp
    ${LIBGFX_DIR}/FontCascadeList.cpp
    # EXCLUDED (Skia-dependent): Font.cpp, FontDatabase.cpp, Typeface.cpp, TypefaceSkia.cpp

    # Image loaders (raster only)
    ${LIBGFX_DIR}/ImageFormats/ImageDecoder.cpp
    ${LIBGFX_DIR}/ImageFormats/PNGLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/PNGWriter.cpp
    ${LIBGFX_DIR}/ImageFormats/JPEGLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/JPEGWriter.cpp
    ${LIBGFX_DIR}/ImageFormats/GIFLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/BMPLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/BMPWriter.cpp
    ${LIBGFX_DIR}/ImageFormats/ICOLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/WebPLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/WebPSharedLossless.cpp
    ${LIBGFX_DIR}/ImageFormats/WebPWriter.cpp
    ${LIBGFX_DIR}/ImageFormats/WebPWriterLossless.cpp
    ${LIBGFX_DIR}/ImageFormats/TIFFLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/CCITTDecoder.cpp
    ${LIBGFX_DIR}/ImageFormats/JPEGXLLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/AVIFLoader.cpp
    ${LIBGFX_DIR}/ImageFormats/BooleanDecoder.cpp

    # Generated TIFF tag handler from upstream build
    ${LADYBIRD_SOURCE_DIR}/Build/release/Lagom/Libraries/LibGfx/ImageFormats/TIFFTagHandler.cpp

    # Skia-dependent stubs
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/PainterStubs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/ImmutableBitmapStubs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/FilterStubs.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/stubs/TinyVGStubs.cpp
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

# Third-party
find_package(PkgConfig REQUIRED)
pkg_check_modules(WOFF2 REQUIRED IMPORTED_TARGET libwoff2dec)
find_package(JPEG REQUIRED)
find_package(PNG REQUIRED)
find_package(WebP REQUIRED)
find_package(harfbuzz REQUIRED)
find_package(LIBAVIF REQUIRED)
pkg_check_modules(Jxl IMPORTED_TARGET libjxl)

target_link_libraries(LibGfx PRIVATE
    PkgConfig::WOFF2
    JPEG::JPEG
    PNG::PNG
    WebP::webp
    WebP::webpdecoder
    WebP::webpdemux
    WebP::libwebpmux
    harfbuzz
    avif
)

if(Jxl_FOUND)
    target_link_libraries(LibGfx PRIVATE PkgConfig::Jxl)
    target_compile_definitions(LibGfx PRIVATE HAVE_JPEGXL)
endif()
