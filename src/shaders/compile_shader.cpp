// June 2010 fxc /E main /Od /Zi with a reproducible SDBG source filename.
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>

int wmain(int argc, wchar_t** argv) {
    if (argc != 5) {
        std::fputs("Usage: compile_dk4_shader INPUT LOGICAL_NAME PROFILE OUTPUT\n", stderr);
        return 1;
    }

    std::ifstream input(argv[1], std::ios::binary);
    if (!input) {
        std::fwprintf(stderr, L"Could not open %ls\n", argv[1]);
        return 1;
    }
    const std::string source((std::istreambuf_iterator<char>(input)), {});
    char logicalName[MAX_PATH], profile[32];
    if (!WideCharToMultiByte(CP_UTF8, 0, argv[2], -1, logicalName, sizeof(logicalName), nullptr, nullptr) ||
        !WideCharToMultiByte(CP_UTF8, 0, argv[3], -1, profile, sizeof(profile), nullptr, nullptr)) {
        std::fputs("Invalid shader source label or profile\n", stderr);
        return 1;
    }

    Microsoft::WRL::ComPtr<ID3DBlob> code, errors;
    HRESULT result = D3DCompile(source.data(), source.size(), logicalName, nullptr, nullptr, "main", profile,
                                D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &code, &errors);
    if (errors) {
        std::fwrite(errors->GetBufferPointer(), 1, errors->GetBufferSize(), stderr);
    }
    if (FAILED(result)) {
        std::fprintf(stderr, "D3DCompile failed: 0x%08lx\n", static_cast<unsigned long>(result));
        return 1;
    }

    std::ofstream output(argv[4], std::ios::binary);
    output.write(static_cast<const char*>(code->GetBufferPointer()), code->GetBufferSize());
    output.close();
    if (!output) {
        std::fwprintf(stderr, L"Could not write %ls\n", argv[4]);
        return 1;
    }
    return 0;
}
