#!/bin/bash
# Pack Ladybird ydraw mode - optimized

set -e

BUILDDIR="${1:-Build/release}"
OUTDIR="${2:-ladybird-ydraw}"
VCPKG="$BUILDDIR/vcpkg_installed/x64-linux-dynamic/lib"

rm -rf "$OUTDIR"
mkdir -p "$OUTDIR"/{bin,libexec,lib}

echo "Copying binaries..."
cp "$BUILDDIR/bin/Ladybird" "$OUTDIR/bin/"
for exe in ImageDecoder RequestServer WebContent WebWorker; do
    cp "$BUILDDIR/libexec/$exe" "$OUTDIR/libexec/"
done

echo "Copying lagom libs..."
# Copy .so.0.0.0 files and create .so.0 symlinks
for f in "$BUILDDIR"/lib/liblagom-*.so.0.0.0; do
    [ -f "$f" ] && cp "$f" "$OUTDIR/lib/"
done
(cd "$OUTDIR/lib" && for f in *.so.0.0.0; do
    [ -f "$f" ] && ln -sf "$f" "${f%.0.0}"
done)

echo "Copying vcpkg libs..."
# Copy only actual versioned .so files (skip symlinks), then create needed symlinks
for f in "$VCPKG"/*.so*; do
    [ -L "$f" ] && continue  # skip symlinks
    [ -f "$f" ] && cp "$f" "$OUTDIR/lib/"
done
# Create .so symlinks for soname resolution
(cd "$OUTDIR/lib"
for f in *.so.*; do
    [ -f "$f" ] || continue
    # libfoo.so.1.2.3 -> libfoo.so.1 -> libfoo.so
    base="${f%.so.*}.so"
    soname=$(echo "$f" | sed 's/\(\.so\.[0-9]*\).*/\1/')
    [ "$soname" != "$f" ] && [ ! -e "$soname" ] && ln -sf "$f" "$soname"
    [ ! -e "$base" ] && ln -sf "$f" "$base"
done)

echo "Stripping binaries..."
strip --strip-unneeded "$OUTDIR/bin/"* "$OUTDIR/libexec/"* "$OUTDIR/lib/"*.so* 2>/dev/null || true

# Run script
cat > "$OUTDIR/ydraw" << 'RUNSCRIPT'
#!/bin/bash
cd "$(dirname "$0")"
LD_LIBRARY_PATH="$PWD/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" exec ./bin/Ladybird --headless=ydraw "$@"
RUNSCRIPT
chmod +x "$OUTDIR/ydraw"

echo "=== Packed to $OUTDIR ==="
du -sh "$OUTDIR"

# Create tarball
tar czf "${OUTDIR}.tar.gz" "$OUTDIR"
echo "=== Tarball ==="
ls -lh "${OUTDIR}.tar.gz"
