#include <list>
#include <vector>
#include <cstring>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <string>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.hpp"
#include "Menu/Menu.hpp"
#include "Menu/Jni.hpp"
#include "Includes/Macros.h"
#include "dobby.h"

// Do not change or translate the first text unless you know what you are doing
// Assigning feature numbers is optional. Without it, it will automatically count for you, starting from 0
// Assigned feature numbers can be like any numbers 1,3,200,10... instead in order 0,1,2,3,4,5...
// ButtonLink, Category, RichTextView and RichWebView is not counted. They can't have feature number assigned
// Toggle, ButtonOnOff and Checkbox can be switched on by default, if you add True_. Example: CheckBox_True_The Check Box
// To learn HTML, go to this page: https://www.w3schools.com/

jobjectArray GetFeatureList(JNIEnv *env, jobject context) {
    jobjectArray ret;

    const char *features[] = {
            OBFUSCATE("Toggle_God Mode (no enemy damage)"),
            OBFUSCATE("Toggle_No DoT damage"),
            OBFUSCATE("Toggle_No tension damage"),
            OBFUSCATE("Toggle_10x player damage"),
    };

    int Total_Feature = (sizeof features / sizeof features[0]);
    ret = (jobjectArray)
            env->NewObjectArray(Total_Feature, env->FindClass(OBFUSCATE("java/lang/String")),
                                env->NewStringUTF(""));

    for (int i = 0; i < Total_Feature; i++)
        env->SetObjectArrayElement(ret, i, env->NewStringUTF(features[i]));

    return (ret);
}

//Target main lib here
#define targetLibName OBFUSCATE("libil2cpp.so")

bool damageMultOn = false;

void Changes(JNIEnv *env, jclass clazz, jobject obj, jint featNum, jstring featName, jint value, jlong Lvalue, jboolean boolean, jstring text) {

    switch (featNum) {
        case 0:
            PATCH_SWITCH(targetLibName, "0xF82D00", "C0 03 5F D6", boolean);
            break;
        case 1:
            PATCH_SWITCH(targetLibName, "0xF83334", "C0 03 5F D6", boolean);
            break;
        case 2:
            PATCH_SWITCH(targetLibName, "0xF7D2E8", "C0 03 5F D6", boolean);
            break;
        case 3:
            damageMultOn = boolean;
            break;
        default:
            break;
    }
}

// Your game: Unity 2022.3.41f1, libil2cpp.so (ARM64). RVAs from YOUR dump.
// If the game crashes when YOU deal damage, fix this signature vs dump.cs
// BattleManager.PlayerDealHit at 0xF82854.
extern bool damageMultOn;

float (*old_PlayerDealHit)(void *instance, void *target, float damage) = nullptr;
float New_PlayerDealHit(void *instance, void *target, float damage) {
    if (damageMultOn) {
        damage *= 10.0f;
    }
    return old_PlayerDealHit(instance, target, damage);
}


// we will run our hacks in a new thread so our while loop doesn't block process main thread
void hack_thread() {
    // This loop should be always enabled in unity game
    // because libil2cpp.so is not loaded into memory immediately.
    while (!isLibraryLoaded(targetLibName)) {
        sleep(1); // Wait for target lib be loaded.
    }

    // In Android Studio, to switch between arm64-v8a and armeabi-v7a syntax highlighting,
    // You can modify the "Active ABI" in "Build Variants" to switch to another architecture for parsing.
#if defined(__aarch64__)
    HOOK(targetLibName, "0xF82854", New_PlayerDealHit, old_PlayerDealHit);
#elif defined(__arm__)
    //Put your code here if you want the code to be compiled for armv7 only
#endif

    LOGI(OBFUSCATE("Done"));
}

// Functions with `__attribute__((constructor))` are executed immediately when System.loadLibrary("lib_name") is called.
// If there are multiple such functions at the same time, `constructor(priority)` (the priority is an integer)
// will determine the execution priority, otherwise the execution order is undefined behavior.
__attribute__((constructor))
void lib_main() {
    // Create a new thread so it does not block the main thread, means the game would not freeze
    // In modern C++, you should use std::thread(yourFunction).detach() instead of pthread_create
    std::thread(hack_thread).detach();
}