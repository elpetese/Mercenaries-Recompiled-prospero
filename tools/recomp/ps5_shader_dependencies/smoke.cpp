/* Host-only synthetic smoke test. No title shaders, GPU, or game input. */
#include "shader_compiler.h"
#include <glslang/Public/ShaderLang.h>
#include <glslang/Public/ResourceLimits.h>
#include <SPIRV/GlslangToSpv.h>
#include <spirv-tools/libspirv.hpp>
#include <cstdlib>
#include <cstdio>
#include <vector>

static bool valid(const uint32_t *p, size_t bytes) {
    if (!p || bytes < 20 || bytes % 4 || p[0] != 0x07230203u) return false;
    spvtools::SpirvTools tools(SPV_ENV_VULKAN_1_0);
    return tools.Validate(p, bytes / 4);
}

int main() {
    resot_shader_cache_init(nullptr);
    const char *vertex = "#version 450\nvoid main(){ gl_Position=vec4(0.0,0.0,0.0,1.0); }\n";
    size_t bytes = 0;
    uint32_t *output = resot_compile_vertex(vertex, &bytes);
    if (!valid(output, bytes)) {
        std::fprintf(stderr, "Synthetic vertex translation failed\n");
        std::free(output); return 1;
    }
    std::printf("Synthetic vertex SPIR-V validated (%zu bytes)\n", bytes);
    std::free(output);

    // Produce a fragment module from a small original test program.
    const char *fragment =
        "#version 450\nlayout(location=0) out vec4 color;\n"
        "void main(){ color=vec4(0.25,0.5,0.75,1.0); }\n";
    glslang::TShader shader(EShLangFragment);
    shader.setStrings(&fragment, 1);
    shader.setEnvInput(glslang::EShSourceGlsl, EShLangFragment, glslang::EShClientVulkan, 450);
    shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
    shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);
    const auto messages = EShMessages(EShMsgSpvRules | EShMsgVulkanRules);
    if (!shader.parse(GetDefaultResources(), 450, false, messages)) return 2;
    glslang::TProgram program;
    program.addShader(&shader);
    if (!program.link(messages)) return 3;
    std::vector<uint32_t> raw;
    glslang::SpvOptions options;
    options.disableOptimizer = true;
    glslang::GlslangToSpv(*program.getIntermediate(EShLangFragment), raw, &options);
    output = resot_optimize_fragment(raw.data(), raw.size() * 4, &bytes);
    if (!valid(output, bytes)) {
        std::fprintf(stderr, "Synthetic fragment optimization failed\n");
        std::free(output); return 4;
    }
    std::printf("Synthetic fragment SPIR-V validated (%zu bytes)\n", bytes);
    std::free(output);
    return 0;
}
