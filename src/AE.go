package rkaiq

/*
	#include "ae.h"
	#include <stdlib.h>
*/
import "C"

import (
	"errors"
)

func (r *RKAIQDeviceContext) GetExposureInfo() (ExposureInfo, error) {
	var info C.aiq_expQueryInfo
	if ret := C.ae_queryExpResInfo(r.ctx, &info); ret != 0 {
		return ExposureInfo{}, errors.New("Failed to get exposure info")
	}

	expInfo := ExposureInfo{
		IsConverged:         bool(info.IsConverged),
		EnvChange:           bool(info.EnvChange),
		IsExpMax:            bool(info.IsExpMax),
		LinePeriodsPerField: float64(info.LinePeriodsPerField),
		PixelClockFreqMHZ:   float64(info.PixelClockFreqMHZ),
		GlobalEnvLv:         float64(info.GlobalEnvLv),
		MeanLuma:            float64(info.MeanLuma),
		OverExpROIPdf:       float64(info.OverExpROIPdf),
		HighLightROIPdf:     float64(info.HighLightROIPdf),
		LowLightROIPdf:      float64(info.LowLightROIPdf),
		Fps:                 float64(info.Fps),
		LumaDeviation:       float64(info.LumaDeviation),
		IntegrationTime:     float64(info.IntegrationTime),
		AnalogGain:          float64(info.AnalogGain),
		DigitalGain:         float64(info.DigitalGain),
		IspDGain:            float64(info.IspDGain),
		MinExposureTime:     float64(info.MinExposureTime),
		MaxExposureTime:     float64(info.MaxExposureTime),
		MinGain:             float64(info.MinGain),
		MaxGain:             float64(info.MaxGain),
		MinIspGain:          float64(info.MinIspGain),
		MaxIspGain:          float64(info.MaxIspGain),
		ISO:                 int(info.ISO),
		DcgMode:             int(info.DcgMode),
		LongfrmMode:         int(info.LongfrmMode),
	}
	minExposure := expInfo.MinExposureTime * expInfo.MinGain * expInfo.MinIspGain * 1.01 //add 1.01 for fuzzy factor
	expInfo.IsExpMin = minExposure > 0 && expInfo.IntegrationTime*expInfo.AnalogGain*expInfo.DigitalGain*expInfo.IspDGain <= minExposure

	return expInfo, nil
}

type ExposureInfo struct {
	IsConverged         bool
	EnvChange           bool
	IsExpMax            bool
	IsExpMin            bool
	LinePeriodsPerField float64
	PixelPeriodsPerLine float64
	PixelClockFreqMHZ   float64
	GlobalEnvLv         float64
	OverExpROIPdf       float64
	HighLightROIPdf     float64
	LowLightROIPdf      float64
	Fps                 float64
	LumaDeviation       float64
	MeanLuma            float64
	IntegrationTime     float64
	AnalogGain          float64
	DigitalGain         float64
	IspDGain            float64
	MinExposureTime     float64
	MaxExposureTime     float64
	MinGain             float64
	MaxGain             float64
	MinIspGain          float64
	MaxIspGain          float64
	ISO                 int
	DcgMode             int
	LongfrmMode         int
}
