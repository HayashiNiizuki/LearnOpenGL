#include <learn/assets/Assets.h>

#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace learn {

std::filesystem::path executableDirectory() {
  static const auto directory = [] {
#ifdef _WIN32
    wchar_t path[32768];
    const auto size = GetModuleFileNameW(nullptr, path, 32768);
    if (size == 0 || size == 32768)
      throw std::runtime_error("Cannot locate the executable");
    return std::filesystem::path(path).parent_path();
#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    std::string path(size, '\0');
    if (_NSGetExecutablePath(path.data(), &size) != 0)
      throw std::runtime_error("Cannot locate the executable");
    return std::filesystem::canonical(path.c_str()).parent_path();
#else
    return std::filesystem::read_symlink("/proc/self/exe").parent_path();
#endif
  }();
  return directory;
}

}  // namespace learn
