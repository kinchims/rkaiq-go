package rkaiq

/*
	#include "sysctl.h"
	#include "rkaiq.h"
	#include <stdlib.h>
*/
import "C"

import (
	"runtime"
	"unsafe"
)

func (r *RKAIQ) GetSensor(device string) *RKAIQDeviceContext {
	cStr := C.CString(device)
	cIqDir := C.CString(r.IqfileDir)
	defer C.free(unsafe.Pointer(cStr))
	defer C.free(unsafe.Pointer(cIqDir))

	ctx := C.sysctl_init(cStr, cIqDir)
	C.sysctl_prepare(ctx, 0, 0, C.AIQ_WORKING_MODE_NORMAL)
	C.sysctl_start(ctx)

	dev := &RKAIQDeviceContext{Device: device, ctx: ctx}
	dev.cleanup = runtime.AddCleanup(dev, func(ctx *C.aiq_context) {
		C.sysctl_stop(ctx)
		C.sysctl_deinit(ctx)
	}, dev.ctx)

	return dev
}

func (r *RKAIQDeviceContext) SetScene(scene string, subscene string) bool {
	cScene := C.CString(scene)
	defer C.free(unsafe.Pointer(cScene))
	cSubScene := C.CString(subscene)
	defer C.free(unsafe.Pointer(cSubScene))

	ret := C.sysctl_switch_scene(r.ctx, cScene, cSubScene)

	return ret == 0
}

func (r *RKAIQDeviceContext) Close() {
	r.cleanup.Stop()
	C.sysctl_stop(r.ctx)
	C.sysctl_deinit(r.ctx)
}
