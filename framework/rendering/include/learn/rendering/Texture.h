#pragma once

#include <filesystem>

namespace learn {

// Requires a current context. The caller owns the returned texture name.
unsigned int loadTexture(const std::filesystem::path& path);

}  // namespace learn
