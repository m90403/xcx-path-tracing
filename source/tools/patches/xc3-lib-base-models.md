# Private map-export dependency patch

Apply `xc3-lib-base-models.patch` to ScanMountGoat/xc3_lib commit
`3e47cf2f20bc4bee35d804058f659507208e2d01`. The repository is MIT-licensed;
the accompanying license is retained. No game content is included.

The map correction follows prop -> base LOD record -> model index when
selecting highest-detail models. A synthetic Rust regression includes different
LOD and model indices, flags and shared model references. It uses no game data.

The Cargo change selects the image/DDs decoding features used by the exporter,
without the unused texture compression backend. That backend distributes MSVC
kernels but no Windows GNU kernels and prevents this machine's GNU Rust
toolchain from linking. PNG export still uses the image crate's PNG encoder.

This is an import correction, not a change to native in-game LOD selection.
The library's inferred glTF material assignments still require separate
verification before becoming live ray-hit materials.
