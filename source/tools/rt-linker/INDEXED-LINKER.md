# Indexed metadata deduplication

`spirv_remove_duplicates.cpp` is adapted from SPIRV-Tools revision
b1d2dc272aee6e6c9454d202fe88cbcbbeaab72c,
`source/opt/remove_duplicates_pass.cpp`, under Apache-2.0.
Copyright and notices remain in the file; the license is LICENSE-SPIRV-Tools.
The pinned thirdparty checkout remains unchanged.

The original pass scans all previously visited types and annotations for every
new declaration. A 563-program bank spent hundreds of seconds in linker phase 4.
Type hash buckets narrow candidates; the original type equality still decides.
Decoration target buckets narrow candidates; the original exact operand comparison
(including the target) still decides. No-input annotations remain untouched.
Forward-pointer handling, instruction removal, validation and optimization remain
upstream behaviour. Hash collisions do not cause merges.

The target compiles this adapted implementation before the static upstream
library, replacing that one object's implementation in this isolated DLL.
No runtime native shader instruction, sampling policy or precision is changed.

Measured complete corpus preparation: 508.735873 seconds before, 38.089681 after.
Final 10019112-byte shader SHA256 (identical in both):
EDD15A8804731692D9391F5F0679F3F5EF3B596477F32B2BA9B2A8F7A71D7E6B.
Unflattened output is also byte-identical. The matching shader has been measured
on the RTX 5080 Laptop GPU and compared with split and fused references; see the
material-pipeline performance gate. This is compile-time improvement, not FPS.
A hierarchical-link experiment did not fix phase 4 and was not adopted.
