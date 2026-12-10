// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and/or to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/**
 * @file test_runtime.hpp
 * @brief Minimal GPU runtime helper wrapping Tart for runtime validation tests.
 *
 * This header provides a lightweight wrapper around the Tart GPGPU framework
 * to execute SPIR-V compute shaders from raw binary bytes.
 *
 * Usage:
 *   @code
 *   // Compile GLSL → raw SPIR-V (or load from test_shader.h)
 *   auto spirv = CompileGlslToSpv("#version 450 ...");
 *
 *   // Run on GPU
 *   auto result = test_runtime::RunShader({
 *       .spv = spirv,
 *       .inputs = {
 *           std::vector<float>{1.0f, 2.0f, 3.0f},
 *           std::vector<float>{4.0f, 5.0f, 6.0f},
 *       },
 *   });
 *
 *   if (result.success) {
 *       auto outputs = result.outputs<float>();
 *       // compare with expected
 *   }
 *   @endcode
 */

#ifndef SPIRV_REWRITER_TEST_RUNTIME_HPP
#define SPIRV_REWRITER_TEST_RUNTIME_HPP

#include <tart/tart.hpp>
#include <spirv_rewriter/spirv_rewriter_core.hpp>
#include <stdexcept>
#include <cstring>
#include <optional>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <cstdint>
#include <array>

namespace test_runtime
{

// ─── Shader input specification ───────────────────────────────────────

/**
 * @brief Describes the inputs for a single shader execution.
 */
struct ShaderInputs
{
    /** Raw SPIR-V binary words (from Module::serialize() or glslc output). */
    std::vector<uint32_t> spv;

    /**
     * @brief GLSL source to compile to SPIR-V.
     * If set, spv is ignored and this source is compiled via Tart's
     * embedded glslang.
     */
    std::optional<std::string> glsl_source;

    /**
     * @brief Input buffers (bound as descriptor sets by Tart SPIR-V reflection).
     * Each element is the host data to copy into a GPU buffer.
     * The number must match the shader's descriptor bindings.
     */
    std::vector<std::vector<uint8_t>> buffers;

    /** Optional push constant data (padded to 128-byte multiples). */
    std::vector<uint8_t> push_constants;

    /** Global work-group dimensions [x, y, z] (default: {1,1,1}). */
    std::array<uint32_t, 3> workgroup = {1, 1, 1};

    /** Entry point name in the SPIR-V module (default: "main"). */
    std::string entry_point = "main";

    /** Shader language when using glsl_source (default: "glsl"). */
    std::string lang = "glsl";

    /** Compiler options passed to glslc (default: {}). */
    std::vector<std::string> compiler_options;

    /**
     * @brief Skip structural validation before GPU execution.
     *
     * Use when the SPIR-V contains decorations or capabilities that the
     * current SPIRV-Headers/Tools don't recognize yet (e.g. DecorationPrecise
     * = 52 in older headers).
     */
    bool skip_validation = false;
};

// ─── Shader result ────────────────────────────────────────────────────

/**
 * @brief Result of a shader execution.
 *
 * @code
 * auto result = RunShader(inputs);
 * if (result.success) {
 *     auto data = result.outputs<float>();
 *     EXPECT_EQ(data.size(), expected.size());
 *     for (size_t i = 0; i < data.size(); ++i) {
 *         EXPECT_NEAR(data[i], expected[i], 1e-5f);
 *     }
 * } else {
 *     ADD_FAILURE() << "Shader failed: " << result.error;
 * }
 * @endcode
 */
struct ShaderResult
{
    /** Whether execution succeeded. */
    bool success = false;

    /** Error message (empty if success). */
    std::string error;

    /** Output buffers — data copied back from GPU. */
    std::vector<std::vector<uint8_t>> raw_outputs;

    /**
     * @brief Copy output buffer as a typed vector.
     * @tparam T Element type.
     * @param output_index Which output buffer (0 = first output).
     * @return std::vector<T> with the deserialized data.
     */
    template <typename T>
    std::vector<T> outputs(size_t output_index = 0) const
    {
        if (output_index >= raw_outputs.size())
        {
            throw std::runtime_error(
                "ShaderResult::outputs<T>(" + std::to_string(output_index) +
                "): only " + std::to_string(raw_outputs.size()) +
                " output(s) available");
        }
        const auto& buf = raw_outputs[output_index];
        const size_t count = buf.size() / sizeof(T);
        std::vector<T> result(count);
        std::memcpy(result.data(), buf.data(), buf.size());
        return result;
    }
};

// ─── Singleton device manager ─────────────────────────────────────────

/**
 * @brief Lazy singleton wrapping Tart::Instance and Tart::Device.
 *
 * Creates a Tart GPU device on first access. Subsequent calls return
 * the same device. Thread-safe via static local mutex.
 */
class RuntimeDevice
{
public:
    /** @brief Get the singleton runtime device. */
    static RuntimeDevice& Instance()
    {
        static RuntimeDevice dev;
        return dev;
    }

    /** @brief Check whether a GPU is available. */
    bool IsAvailable() const noexcept { return device_ != nullptr; }

    /**
     * @brief Get the raw Tart device pointer (for advanced use).
     * @throws std::runtime_error if no GPU available.
     */
    tart::device_ptr GetTartDevice() const
    {
        if (!device_)
            throw std::runtime_error("No GPU device available (Tart runtime)");
        return device_;
    }

private:
    RuntimeDevice()
    {
        try
        {
            instance_ = std::make_shared<tart::Instance>();
            if (instance_->getNumDevices() == 0)
            {
                return; // device_ stays nullptr
            }
            device_ = instance_->getDevice(0);
        }
        catch (const std::exception&)
        {
            // device_ stays nullptr — IsAvailable() returns false
        }
    }

    RuntimeDevice(const RuntimeDevice&) = delete;
    RuntimeDevice& operator=(const RuntimeDevice&) = delete;

    std::shared_ptr<tart::Instance> instance_;
    tart::device_ptr device_;
};

// ─── Inline helpers ───────────────────────────────────────────────────

/** @brief Pad push constant data to 128-byte alignment. */
inline std::vector<uint8_t> PadPushConstants(const std::vector<uint8_t>& data)
{
    constexpr size_t push_constant_align = 128;
    if (data.size() % push_constant_align != 0)
    {
        std::vector<uint8_t> padded(push_constant_align);
        std::memcpy(padded.data(), data.data(), data.size());
        return padded;
    }
    return data;
}

// ─── Compile GLSL to SPIR-V bytes ─────────────────────────────────────

/**
 * @brief Compile GLSL source to SPIR-V binary words.
 *
 * Uses Tart's embedded glslang (if TART_ENABLE_SHADER_COMPILERS=ON)
 * or external glslc subprocess.
 *
 * @param glsl_source GLSL compute shader source code.
 * @param options Compiler options (e.g., {"-O", "-DMY_DEFINE=1"}).
 * @return SPIR-V binary words, or empty vector on failure.
 */
inline std::vector<uint32_t> CompileGlslToSpv(
    const std::string& glsl_source,
    const std::vector<std::string>& options = {})
{
    if (!RuntimeDevice::Instance().IsAvailable())
    {
        return {};
    }
    try
    {
        auto device = RuntimeDevice::Instance().GetTartDevice();
        auto shader = device->compileGLSL(glsl_source, options, "compile_shader");
        return shader->getSpv();
    }
    catch (const std::exception&)
    {
        return {};
    }
}

// ─── Core execution function ──────────────────────────────────────────

/**
 * @brief Execute a SPIR-V compute shader on the GPU.
 *
 * The shader is compiled (if glsl_source is set), loaded, and executed.
 * Input buffers are copied to GPU, the kernel is dispatched, and output
 * buffers are read back.
 *
 * @param inputs ShaderInputs describing the shader and its inputs.
 * @return ShaderResult with outputs and error status.
 */
inline ShaderResult RunShader(const ShaderInputs& inputs)
{
    ShaderResult result;
    result.success = false;

    // Check GPU availability
    if (!RuntimeDevice::Instance().IsAvailable())
    {
        result.error = "No GPU device available";
        return result;
    }

    auto device = RuntimeDevice::Instance().GetTartDevice();

    try
    {
        // Step 1: Get SPIR-V bytes (compile GLSL if needed)
        std::vector<uint32_t> spv_words = inputs.spv;
        if (inputs.glsl_source.has_value())
        {
            spv_words = CompileGlslToSpv(inputs.glsl_source.value(),
                                         inputs.compiler_options);
            if (spv_words.empty())
            {
                result.error = "Failed to compile GLSL to SPIR-V";
                return result;
            }
        }
        if (spv_words.empty())
        {
            result.error = "No SPIR-V bytes provided";
            return result;
        }

        // Step 2: Validate SPIR-V structurally before loading on GPU (skip if requested)
        if (!inputs.skip_validation)
        {
            const size_t word_count = spv_words.size();
            std::vector<uint8_t> binary(word_count * sizeof(uint32_t));
            std::memcpy(binary.data(), spv_words.data(), binary.size());

            auto val_module = spirv_rewriter::Module::load(
                std::span(reinterpret_cast<const uint8_t*>(spv_words.data()),
                          binary.size()));
            if (!val_module || !val_module->validate())
            {
                result.error = "SPIR-V validation failed before GPU execution: " + val_module->validate_string();
                return result;
            }
        }

        // Step 4: Load shader module
        auto shader = device->loadShader(spv_words, "test_shader");

        // Step 5: Create pipeline
        auto pipeline = device->createPipeline(
            shader, inputs.entry_point, {}, PadPushConstants(inputs.push_constants));

        // Step 6: Allocate and populate GPU buffers
        std::vector<tart::buffer_ptr> gpu_buffers;
        gpu_buffers.reserve(inputs.buffers.size());

        for (const auto& buf : inputs.buffers)
        {
            auto gpu_buf = device->allocateBuffer(buf.size());
            gpu_buf->copyIn(const_cast<uint8_t*>(buf.data()), buf.size());
            gpu_buffers.push_back(gpu_buf);
        }

        // Step 7: Dispatch
        device->enqueuePipeline(pipeline,
                                {inputs.workgroup[0], inputs.workgroup[1], inputs.workgroup[2]},
                                gpu_buffers,
                                inputs.push_constants);
        device->sync();

        // Step 8: Read back outputs
        result.raw_outputs.resize(gpu_buffers.size());
        for (size_t i = 0; i < gpu_buffers.size(); ++i)
        {
            result.raw_outputs[i].resize(gpu_buffers[i]->getSize());
            gpu_buffers[i]->copyOut(
                result.raw_outputs[i].data(), result.raw_outputs[i].size());
        }

        result.success = true;
    }
    catch (const std::exception& e)
    {
        result.error = std::string("Runtime error: ") + e.what();
    }

    return result;
}

// ─── Convenience: compare two shader executions ───────────────────────

/**
 * @brief Run two shaders and compare their outputs for equality.
 *
 * Convenience function for running a pair of shaders with identical inputs
 * and comparing their outputs.
 *
 * @param original_inputs Original shader inputs.
 * @param decomp_inputs Decomposed shader inputs (SPIRV should differ, buffers same).
 * @param output_index Which output buffer to compare (default: 0).
 * @param comparison_fn Comparison function for float tolerance, etc.
 * @return true if outputs match, false otherwise.
 */
inline bool CompareShaderOutputs(
    const ShaderInputs& original_inputs,
    const ShaderInputs& decomp_inputs,
    size_t output_index = 0,
    std::function<bool(const uint8_t*, const uint8_t*, size_t)> comparison_fn = nullptr)
{
    // Run original
    auto orig_result = RunShader(original_inputs);
    if (!orig_result.success)
    {
        return false;
    }

    // Run decomposed
    auto decomp_result = RunShader(decomp_inputs);
    if (!decomp_result.success)
    {
        return false;
    }

    // Compare output buffer sizes
    if (orig_result.raw_outputs.size() <= output_index ||
        decomp_result.raw_outputs.size() <= output_index)
    {
        return false;
    }

    const auto& orig_buf = orig_result.raw_outputs[output_index];
    const auto& decomp_buf = decomp_result.raw_outputs[output_index];

    if (orig_buf.size() != decomp_buf.size())
    {
        return false;
    }

    if (orig_buf.empty())
    {
        return true; // empty outputs match
    }

    if (comparison_fn)
    {
        return comparison_fn(orig_buf.data(), decomp_buf.data(), orig_buf.size());
    }

    // Default: byte-exact comparison
    return std::memcmp(orig_buf.data(), decomp_buf.data(), orig_buf.size()) == 0;
}

} // namespace test_runtime

#endif // SPIRV_REWRITER_TEST_RUNTIME_HPP
