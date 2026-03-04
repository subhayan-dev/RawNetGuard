/*
 * RawSysNet Framework
 * Secure syscall-based networking for Android
 *
 * Author: Subhayan Mandal
 * Created: 04-03-2026
 */

#include <jni.h>
#include <string>
#include <time.h>
#include "include.h"

extern "C"
JNIEXPORT jstring JNICALL
Java_pro_syscall_rawnetguard_MainActivity_runDemo(
        JNIEnv* env,
        jobject thiz)
{

    if(!CHECK_CALLER())
        return env->NewStringUTF("Caller validation failed");

    DETECT_INLINE_HOOK((void*)Java_pro_syscall_rawnetguard_MainActivity_runDemo);

    std::string result = "RawGuard Framework\n\n";

    result += "Caller Check: OK\n";
    result += "Inline Hook Check: OK\n\n";

    const char* host = "httpbin.org";

    // ----------------------------
    // DNS Resolve
    // ----------------------------

    uint32_t ip = raw_dns_resolve(host);

    if(!ip)
        return env->NewStringUTF("DNS resolve failed");

    result += "DNS Resolve: OK\n\n";


    // ----------------------------
    // Custom Headers
    // ----------------------------

    RawHttpHeaders headers;

    headers.user_agent = "RawSysNet-Demo/1.0";
    headers.cookie = "session=abc123; device=android";
    headers.accept = "application/json";
    headers.content_type = "application/json";

    result += "Custom Headers Set:\n";
    result += "User-Agent: RawSysNet-Demo/1.0\n";
    result += "Cookie: session=abc123\n\n";


    // ----------------------------
    // HTTPS GET Demo
    // ----------------------------

    struct timespec start_get{}, end_get{};

    clock_gettime(CLOCK_MONOTONIC,&start_get);

    std::string https_get =
            RAW_HTTPS_GET(ip,host,"/get",&headers);

    clock_gettime(CLOCK_MONOTONIC,&end_get);

    double get_time_ms =
            (end_get.tv_sec - start_get.tv_sec) * 1000.0 +
            (end_get.tv_nsec - start_get.tv_nsec) / 1000000.0;

    if(https_get.size() > 300)
        https_get.resize(300);

    result += "HTTPS GET Response:\n";
    result += https_get;
    result += "\nGET Time: ";
    result += std::to_string(get_time_ms);
    result += " ms\n\n";


    // ----------------------------
    // HTTPS POST Demo
    // ----------------------------

    std::string post_body =
            R"({"demo":"rawsysnet","platform":"android"})";

    struct timespec start_post{}, end_post{};

    clock_gettime(CLOCK_MONOTONIC,&start_post);

    std::string https_post =
            RAW_HTTPS_POST(ip,host,"/post",post_body,&headers);

    clock_gettime(CLOCK_MONOTONIC,&end_post);

    double post_time_ms =
            (end_post.tv_sec - start_post.tv_sec) * 1000.0 +
            (end_post.tv_nsec - start_post.tv_nsec) / 1000000.0;

    if(https_post.size() > 300)
        https_post.resize(300);

    result += "HTTPS POST Response:\n";
    result += https_post;
    result += "\nPOST Time: ";
    result += std::to_string(post_time_ms);
    result += " ms\n";

    return env->NewStringUTF(result.c_str());
}