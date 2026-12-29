#pragma once
#include <string>

// Dumps IL2CPP classes, field offsets, and method RVAs at runtime to Documents/ff_dump.txt
void run_il2cpp_runtime_dump(const std::string& output_path);
