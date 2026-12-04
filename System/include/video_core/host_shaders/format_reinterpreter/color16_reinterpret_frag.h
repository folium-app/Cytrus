// Copyright 2022 Citra Emulator Project
// Licensed under GPLv2 or any later version
// Refer to the misc/licenses/gplv2.txt file included.

#pragma once

#include <string_view>

namespace HostShaders {

constexpr std::string_view COLOR16_REINTERPRET_FRAG = {
"// Copyright 2026 Citra Emulator Project / Azahar Emulator Project\n"
"// Licensed under GPLv3 or any later version\n"
"// Refer to the LICENSE.txt file included.\n"
"\n"
"//? #version 430 core\n"
"\n"
"// Reinterprets the bits of a RGB565, RGB5A1 or RGBA4 surface as another of these formats.\n"
"// Each pair of formats is a variant built with SRC_FORMAT and DST_FORMAT defined.\n"
"\n"
"#define RGB565 0\n"
"#define RGB5A1 1\n"
"#define RGBA4 2\n"
"\n"
"precision highp int;\n"
"precision highp float;\n"
"\n"
"layout(location = 0) in mediump vec2 tex_coord;\n"
"layout(location = 0) out vec4 frag_color;\n"
"\n"
"layout(binding = 0) uniform highp sampler2D source;\n"
"\n"
"void main() {\n"
"    ivec2 coord = ivec2(tex_coord * vec2(textureSize(source, 0)));\n"
"    uvec4 color = uvec4(round(texelFetch(source, coord, 0) * 255.0));\n"
"\n"
"#if SRC_FORMAT == RGB565\n"
"    uvec3 src = (color.rgb >> uvec3(3u, 2u, 3u)) << uvec3(11u, 5u, 0u);\n"
"    uint raw = src.r | src.g | src.b;\n"
"#elif SRC_FORMAT == RGB5A1\n"
"    uvec4 src = (color >> uvec4(3u, 3u, 3u, 7u)) << uvec4(11u, 6u, 1u, 0u);\n"
"    uint raw = src.r | src.g | src.b | src.a;\n"
"#elif SRC_FORMAT == RGBA4\n"
"    uvec4 src = (color >> 4u) << uvec4(12u, 8u, 4u, 0u);\n"
"    uint raw = src.r | src.g | src.b | src.a;\n"
"#endif\n"
"\n"
"    // Repeat the bits as the PICA does, so that RGBA8 backed surfaces get the same values\n"
"#if DST_FORMAT == RGB565\n"
"    uvec3 dst = (uvec3(raw) >> uvec3(11u, 5u, 0u)) & uvec3(0x1Fu, 0x3Fu, 0x1Fu);\n"
"    uvec4 result = uvec4((dst << uvec3(3u, 2u, 3u)) | (dst >> uvec3(2u, 4u, 2u)), 255u);\n"
"#elif DST_FORMAT == RGB5A1\n"
"    uvec4 dst = (uvec4(raw) >> uvec4(11u, 6u, 1u, 0u)) & uvec4(0x1Fu, 0x1Fu, 0x1Fu, 0x1u);\n"
"    uvec4 result = uvec4((dst.rgb << 3u) | (dst.rgb >> 2u), dst.a * 255u);\n"
"#elif DST_FORMAT == RGBA4\n"
"    uvec4 result = ((uvec4(raw) >> uvec4(12u, 8u, 4u, 0u)) & 0xFu) * 17u;\n"
"#endif\n"
"\n"
"    frag_color = vec4(result) / 255.0;\n"
"}\n"
"\n"

};

} // namespace HostShaders
