#include "Il2CppRuntimeDumper.hpp"
#include <dlfcn.h>
#include <mach-o/dyld.h>
#include <cstdint>
#include <fstream>
#include <vector>

namespace {
using Il2CppDomain = void;
using Il2CppAssembly = void;
using Il2CppImage = void;
using Il2CppClass = void;
using FieldInfo = void;
using MethodInfo = void;

struct Il2CppApi {
    Il2CppDomain* (*domain_get)() = nullptr;
    const Il2CppAssembly** (*domain_get_assemblies)(const Il2CppDomain*, size_t*) = nullptr;
    const Il2CppImage* (*assembly_get_image)(const Il2CppAssembly*) = nullptr;
    const char* (*image_get_name)(const Il2CppImage*) = nullptr;
    size_t (*image_get_class_count)(const Il2CppImage*) = nullptr;
    const Il2CppClass* (*image_get_class)(const Il2CppImage*, size_t) = nullptr;
    const char* (*class_get_name)(const Il2CppClass*) = nullptr;
    const char* (*class_get_namespace)(const Il2CppClass*) = nullptr;
    const FieldInfo* (*class_get_fields)(const Il2CppClass*, void**) = nullptr;
    const char* (*field_get_name)(const FieldInfo*) = nullptr;
    size_t (*field_get_offset)(const FieldInfo*) = nullptr;
    const MethodInfo* (*class_get_methods)(const Il2CppClass*, void**) = nullptr;
    const char* (*method_get_name)(const MethodInfo*) = nullptr;

    bool resolve() {
        void* handle = RTLD_DEFAULT;
        domain_get = reinterpret_cast<decltype(domain_get)>(dlsym(handle, "il2cpp_domain_get"));
        domain_get_assemblies = reinterpret_cast<decltype(domain_get_assemblies)>(dlsym(handle, "il2cpp_domain_get_assemblies"));
        assembly_get_image = reinterpret_cast<decltype(assembly_get_image)>(dlsym(handle, "il2cpp_assembly_get_image"));
        image_get_name = reinterpret_cast<decltype(image_get_name)>(dlsym(handle, "il2cpp_image_get_name"));
        image_get_class_count = reinterpret_cast<decltype(image_get_class_count)>(dlsym(handle, "il2cpp_image_get_class_count"));
        image_get_class = reinterpret_cast<decltype(image_get_class)>(dlsym(handle, "il2cpp_image_get_class"));
        class_get_name = reinterpret_cast<decltype(class_get_name)>(dlsym(handle, "il2cpp_class_get_name"));
        class_get_namespace = reinterpret_cast<decltype(class_get_namespace)>(dlsym(handle, "il2cpp_class_get_namespace"));
        class_get_fields = reinterpret_cast<decltype(class_get_fields)>(dlsym(handle, "il2cpp_class_get_fields"));
        field_get_name = reinterpret_cast<decltype(field_get_name)>(dlsym(handle, "il2cpp_field_get_name"));
        field_get_offset = reinterpret_cast<decltype(field_get_offset)>(dlsym(handle, "il2cpp_field_get_offset"));
        class_get_methods = reinterpret_cast<decltype(class_get_methods)>(dlsym(handle, "il2cpp_class_get_methods"));
        method_get_name = reinterpret_cast<decltype(method_get_name)>(dlsym(handle, "il2cpp_method_get_name"));
        return domain_get && domain_get_assemblies && assembly_get_image &&
               image_get_class_count && image_get_class && class_get_name;
    }
};
} // namespace

void run_il2cpp_runtime_dump(const std::string& output_path) {
    Il2CppApi api;
    if (!api.resolve()) return;

    std::ofstream out(output_path);
    if (!out.is_open()) return;

    Il2CppDomain* domain = api.domain_get();
    if (!domain) return;

    size_t asm_count = 0;
    const Il2CppAssembly** assemblies = api.domain_get_assemblies(domain, &asm_count);
    if (!assemblies) return;

    for (size_t i = 0; i < asm_count; ++i) {
        const Il2CppImage* img = api.assembly_get_image(assemblies[i]);
        if (!img) continue;
        const char* img_name = api.image_get_name ? api.image_get_name(img) : "unknown";
        size_t cls_count = api.image_get_class_count(img);
        out << "// Image: " << (img_name ? img_name : "") << " (" << cls_count << " classes)\n";

        for (size_t c = 0; c < cls_count; ++c) {
            const Il2CppClass* klass = api.image_get_class(img, c);
            if (!klass) continue;
            const char* ns = api.class_get_namespace ? api.class_get_namespace(klass) : "";
            const char* name = api.class_get_name(klass);
            out << "class " << (ns && *ns ? std::string(ns) + "." : "") << (name ? name : "") << " {\n";

            void* f_iter = nullptr;
            while (const FieldInfo* f = api.class_get_fields(klass, &f_iter)) {
                const char* fname = api.field_get_name ? api.field_get_name(f) : "?";
                size_t foff = api.field_get_offset ? api.field_get_offset(f) : 0;
                out << "  field " << (fname ? fname : "?") << " = 0x" << std::hex << foff << std::dec << ";\n";
            }

            void* m_iter = nullptr;
            while (const MethodInfo* m = api.class_get_methods(klass, &m_iter)) {
                const char* mname = api.method_get_name ? api.method_get_name(m) : "?";
                uintptr_t fn_ptr = *reinterpret_cast<const uintptr_t*>(m);
                out << "  method " << (mname ? mname : "?") << " @ 0x" << std::hex << fn_ptr << std::dec << ";\n";
            }
            out << "}\n";
        }
    }
}
