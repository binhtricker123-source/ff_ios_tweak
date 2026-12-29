#import <Foundation/Foundation.h>
#include <thread>
#include <chrono>
#include "Il2CppRuntimeDumper.hpp"

extern "C" void ff_install_overlay(void);
extern "C" void ff_install_hud_menu(void);

__attribute__((constructor))
static void ff_tweak_entry() {
    std::thread([] {
        // Wait for UnityFramework & IL2CPP domain initialization
        std::this_thread::sleep_for(std::chrono::seconds(5));

        NSArray<NSString*>* paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
        NSString* docs = paths.firstObject ?: @"/tmp";
        NSString* dumpPath = [docs stringByAppendingPathComponent:@"ff_dump.txt"];
        run_il2cpp_runtime_dump([dumpPath UTF8String]);

        ff_install_overlay();
        ff_install_hud_menu();
    }).detach();
}
