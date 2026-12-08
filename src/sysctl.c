#include "sysctl.h"
#include <stdbool.h>
#include <rk_aiq_user_api2_sysctl.h>

aiq_context* sysctl_init(const char* path, const char* iq_file_dir) {
    rk_aiq_sys_ctx_t* ctx = rk_aiq_uapi2_sysctl_init(path, iq_file_dir, NULL, NULL);
    return (aiq_context*)ctx;
}

int sysctl_prepare(aiq_context* ctx, uint32_t width, uint32_t height, aiq_working_mode_t mode) {
    if (!ctx) return -1;
    return (int)rk_aiq_uapi2_sysctl_prepare(
        (rk_aiq_sys_ctx_t*)ctx,
        width,
        height,
        (rk_aiq_working_mode_t)mode
    );
}

int sysctl_start(aiq_context* handle) {
    if (!handle) return -1;
    return (int)rk_aiq_uapi2_sysctl_start((rk_aiq_sys_ctx_t*)handle);
}

int sysctl_stop(aiq_context* handle) {
    if (!handle) return -1;
    return (int)rk_aiq_uapi2_sysctl_stop((rk_aiq_sys_ctx_t*)handle, false);
}

void sysctl_deinit(aiq_context* handle) {
    if (!handle) return;
    rk_aiq_uapi2_sysctl_deinit((rk_aiq_sys_ctx_t*)handle);
}