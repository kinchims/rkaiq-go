package rkaiq

/*
#cgo CFLAGS: -I/usr/include/rkaiq -I/usr/include/rkaiq/uAPI2 -I/usr/include/rkaiq/common -I/usr/include/rkaiq/xcore -I/usr/include/rkaiq/algos -I /usr/include/rkaiq/isp -I /usr/include/rkaiq/iq_parser -I /usr/include/rkaiq/iq_parser_v2
#cgo LDFLAGS: -lrkaiq
#include "sysctl.h"
*/
import "C"
import "runtime"

type RKAIQ struct {
	IqfileDir string
}

type RKAIQDeviceContext struct {
	Device  string
	ctx     *C.aiq_context
	cleanup runtime.Cleanup
}

func DefaultRKAIQ() *RKAIQ {
	return &RKAIQ{IqfileDir: "/etc/iqfiles"}
}

func NewRKAIQ(iqDirectory string) *RKAIQ {
	return &RKAIQ{IqfileDir: iqDirectory}
}
